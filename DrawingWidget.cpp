#include "DrawingWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QBrush>
#include <QtMath>

namespace {

QPolygonF makeTriangle(const QRect &rect)
{
    QPointF top((rect.left() + rect.right()) / 2.0, rect.top());
    QPointF left(rect.left(), rect.bottom());
    QPointF right(rect.right(), rect.bottom());
    QPolygonF poly;
    poly << top << left << right;
    return poly;
}

QPolygonF makeStar(const QRect &rect)
{
    QPointF center(rect.center());
    qreal radiusOuter = qMin(rect.width(), rect.height()) / 2.0;
    qreal radiusInner = radiusOuter * 0.5;

    QPolygonF poly;
    for (int i = 0; i < 10; ++i) {
        qreal angleDeg = -90.0 + i * 36.0;
        qreal angleRad = qDegreesToRadians(angleDeg);
        qreal radius = (i % 2 == 0) ? radiusOuter : radiusInner;
        QPointF p(center.x() + radius * qCos(angleRad),
                  center.y() + radius * qSin(angleRad));
        poly << p;
    }
    return poly;
}

}

DrawingWidget::DrawingWidget(QWidget *parent)
    : QWidget(parent),
      m_isDrawing(false),
      m_currentTool(ToolType::Line),
      m_penColor(Qt::blue),
      m_brushColor(Qt::red)
{
    setMouseTracking(true);
    setAutoFillBackground(true);
    
    setStyleSheet(
        "DrawingWidget {"
        "    background-color: #2b2b2b;"
        "    border: 2px solid #404040;"
        "    border-radius: 8px;"
        "}"
    );
}

DrawingWidget::~DrawingWidget() = default;

void DrawingWidget::setCurrentTool(ToolType tool)
{
    m_currentTool = tool;
}

void DrawingWidget::setPenColor(const QColor &color)
{
    m_penColor = color;
    update();
}

void DrawingWidget::setBrushColor(const QColor &color)
{
    m_brushColor = color;
    update();
}

void DrawingWidget::clearAll()
{
    m_shapes.clear();
    m_redoStack.clear();
    m_currentPoints.clear();
    m_isDrawing = false;
    update();
}

void DrawingWidget::undoLast()
{
    if (!m_shapes.isEmpty()) {
        Shape lastShape = m_shapes.last();
        m_shapes.removeLast();
        m_redoStack.append(lastShape);
        update();
    }
}

void DrawingWidget::redoLast()
{
    if (!m_redoStack.isEmpty()) {
        Shape redoShape = m_redoStack.last();
        m_redoStack.removeLast();
        m_shapes.append(redoShape);
        update();
    }
}

void DrawingWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isDrawing = true;
        m_startPoint = event->pos();
        m_endPoint = event->pos();
        m_currentPoints.clear();
        if (m_currentTool == ToolType::Freehand) {
            m_currentPoints.append(event->pos());
        }
        emit mousePositionChanged(event->pos());
        update();
    }
}

void DrawingWidget::mouseMoveEvent(QMouseEvent *event)
{
    emit mousePositionChanged(event->pos());

    if (m_isDrawing) {
        if (m_currentTool == ToolType::Freehand) {
            m_currentPoints.append(event->pos());
        } else {
            m_endPoint = event->pos();
        }
        update();
    }
}

void DrawingWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_isDrawing) {
        m_isDrawing = false;
        m_endPoint = event->pos();

        m_redoStack.clear();

        Shape shape;
        shape.type = m_currentTool;
        shape.start = m_startPoint;
        shape.end = m_endPoint;
        shape.penColor = m_penColor;
        shape.brushColor = m_brushColor;
        if (m_currentTool == ToolType::Freehand) {
            if (m_currentPoints.isEmpty()) {
                m_currentPoints.append(event->pos());
            }
            shape.points = m_currentPoints;
        }
        m_shapes.append(shape);

        emit mousePositionChanged(event->pos());
        update();
    }
}

void DrawingWidget::paintEvent(QPaintEvent * /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    for (const Shape &shape : qAsConst(m_shapes)) {
        QPen pen(shape.penColor.isValid() ? shape.penColor : Qt::blue, 2);
        painter.setPen(pen);

        QRect rect(QPoint(qMin(shape.start.x(), shape.end.x()),
                          qMin(shape.start.y(), shape.end.y())),
                   QPoint(qMax(shape.start.x(), shape.end.x()),
                          qMax(shape.start.y(), shape.end.y())));

        switch (shape.type) {
        case ToolType::Line:
            painter.drawLine(shape.start, shape.end);
            break;
        case ToolType::Rectangle:
            painter.drawRect(rect);
            break;
        case ToolType::Ellipse:
            painter.drawEllipse(rect);
            break;
        case ToolType::FilledRectangle:
            painter.setBrush(QBrush(shape.brushColor.isValid() ? shape.brushColor : Qt::red));
            painter.drawRect(rect);
            painter.setBrush(Qt::NoBrush);
            break;
        case ToolType::FilledEllipse:
            painter.setBrush(QBrush(shape.brushColor.isValid() ? shape.brushColor : Qt::red));
            painter.drawEllipse(rect);
            painter.setBrush(Qt::NoBrush);
            break;
        case ToolType::Triangle: {
            QPolygonF poly = makeTriangle(rect);
            painter.drawPolygon(poly);
            break;
        }
        case ToolType::FilledTriangle: {
            painter.setBrush(QBrush(shape.brushColor.isValid() ? shape.brushColor : Qt::red));
            QPolygonF poly = makeTriangle(rect);
            painter.drawPolygon(poly);
            painter.setBrush(Qt::NoBrush);
            break;
        }
        case ToolType::Star: {
            QPolygonF poly = makeStar(rect);
            painter.drawPolygon(poly);
            break;
        }
        case ToolType::FilledStar: {
            painter.setBrush(QBrush(shape.brushColor.isValid() ? shape.brushColor : Qt::red));
            QPolygonF poly = makeStar(rect);
            painter.drawPolygon(poly);
            painter.setBrush(Qt::NoBrush);
            break;
        }
        case ToolType::Freehand: {
            if (!shape.points.isEmpty()) {
                painter.drawPolyline(shape.points.constData(), shape.points.size());
            }
            break;
        }
        }
    }

    if (m_isDrawing) {
        QPen penPreview(m_penColor, 2, Qt::DashLine);
        painter.setPen(penPreview);

        QRect rect(QPoint(qMin(m_startPoint.x(), m_endPoint.x()),
                          qMin(m_startPoint.y(), m_endPoint.y())),
                   QPoint(qMax(m_startPoint.x(), m_endPoint.x()),
                          qMax(m_startPoint.y(), m_endPoint.y())));

        switch (m_currentTool) {
        case ToolType::Line:
            painter.drawLine(m_startPoint, m_endPoint);
            break;
        case ToolType::Rectangle:
            painter.drawRect(rect);
            break;
        case ToolType::Ellipse:
            painter.drawEllipse(rect);
            break;
        case ToolType::FilledRectangle:
            painter.setBrush(m_brushColor);
            painter.drawRect(rect);
            painter.setBrush(Qt::NoBrush);
            break;
        case ToolType::FilledEllipse:
            painter.setBrush(m_brushColor);
            painter.drawEllipse(rect);
            painter.setBrush(Qt::NoBrush);
            break;
        case ToolType::Triangle: {
            QPolygonF poly = makeTriangle(rect);
            painter.drawPolygon(poly);
            break;
        }
        case ToolType::FilledTriangle: {
            painter.setBrush(m_brushColor);
            QPolygonF poly = makeTriangle(rect);
            painter.drawPolygon(poly);
            painter.setBrush(Qt::NoBrush);
            break;
        }
        case ToolType::Star: {
            QPolygonF poly = makeStar(rect);
            painter.drawPolygon(poly);
            break;
        }
        case ToolType::FilledStar: {
            painter.setBrush(m_brushColor);
            QPolygonF poly = makeStar(rect);
            painter.drawPolygon(poly);
            painter.setBrush(Qt::NoBrush);
            break;
        }
        case ToolType::Freehand: {
            if (!m_currentPoints.isEmpty()) {
                painter.drawPolyline(m_currentPoints.constData(), m_currentPoints.size());
            }
            break;
        }
        }
    }
}


