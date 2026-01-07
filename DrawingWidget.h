#ifndef DRAWINGWIDGET_H
#define DRAWINGWIDGET_H

#include <QWidget>
#include <QVector>
#include <QColor>
#include "MainWindow.h"

class DrawingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DrawingWidget(QWidget *parent = nullptr);
    ~DrawingWidget() override;

    void setCurrentTool(ToolType tool);
    void setPenColor(const QColor &color);
    void setBrushColor(const QColor &color);

public slots:
    void clearAll();
    void undoLast();
    void redoLast();

signals:
    void mousePositionChanged(const QPoint &pos);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    struct Shape {
        ToolType type;
        QPoint start;
        QPoint end;
        QColor penColor;
        QColor brushColor;
        QVector<QPoint> points;
    };

    QVector<Shape> m_shapes;
    QVector<Shape> m_redoStack;
    QPoint m_startPoint;
    QPoint m_endPoint;
    QVector<QPoint> m_currentPoints;
    bool m_isDrawing;
    ToolType m_currentTool;
    QColor m_penColor;
    QColor m_brushColor;
};

#endif // DRAWINGWIDGET_H


