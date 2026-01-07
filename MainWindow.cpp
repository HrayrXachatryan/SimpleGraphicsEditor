#include "MainWindow.h"
#include "DrawingWidget.h"

#include <QListWidget>
#include <QListWidgetItem>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>
#include <QIcon>
#include <QPixmap>
#include <QToolBar>
#include <QAction>
#include <QColorDialog>
#include <QStyle>
#include <QPalette>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_toolListWidget(nullptr),
      m_drawingWidget(nullptr),
      m_currentTool(ToolType::Line)
{
    resize(1000, 700);
    setWindowTitle("Simple Graphics Editor");
    setWindowIcon(QIcon(QPixmap(":/splash_image.png")));
    
    setStyleSheet(
        "QMainWindow {"
        "    background-color: #1e1e1e;"
        "}"
        "QListWidget {"
        "    background-color: #2b2b2b;"
        "    border: 2px solid #404040;"
        "    border-radius: 8px;"
        "    padding: 5px;"
        "    font-size: 12px;"
        "    color: #e0e0e0;"
        "    selection-background-color: #4a90e2;"
        "    selection-color: white;"
        "}"
        "QListWidget::item {"
        "    padding: 8px;"
        "    border-radius: 4px;"
        "    margin: 2px;"
        "    color: #e0e0e0;"
        "}"
        "QListWidget::item:hover {"
        "    background-color: #3a3a3a;"
        "}"
        "QListWidget::item:selected {"
        "    background-color: #4a90e2;"
        "    color: white;"
        "}"
        "QToolBar {"
        "    background-color: #252525;"
        "    border: none;"
        "    border-bottom: 2px solid #404040;"
        "    spacing: 5px;"
        "    padding: 5px;"
        "}"
        "QToolBar QToolButton {"
        "    background-color: #4a90e2;"
        "    color: white;"
        "    border: none;"
        "    border-radius: 6px;"
        "    padding: 8px 16px;"
        "    font-weight: bold;"
        "    min-width: 80px;"
        "}"
        "QToolBar QToolButton:hover {"
        "    background-color: #5aa0f2;"
        "}"
        "QToolBar QToolButton:pressed {"
        "    background-color: #357abd;"
        "}"
        "QStatusBar {"
        "    background-color: #252525;"
        "    border-top: 1px solid #404040;"
        "    color: #e0e0e0;"
        "    font-size: 11px;"
        "}"
    );

    QWidget *central = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(central);

    createToolbox();
    layout->addWidget(m_toolListWidget);

    m_drawingWidget = new DrawingWidget(this);
    layout->addWidget(m_drawingWidget, 1);

    central->setLayout(layout);
    setCentralWidget(central);

    createColorTools();

    statusBar()->showMessage("Ready");

    connectSignals();
}

MainWindow::~MainWindow() = default;

void MainWindow::createToolbox()
{
    m_toolListWidget = new QListWidget(this);
    m_toolListWidget->setFixedWidth(150);

    auto *freehandItem = new QListWidgetItem("Freehand", m_toolListWidget);
    freehandItem->setData(Qt::UserRole, static_cast<int>(ToolType::Freehand));

    auto *lineItem = new QListWidgetItem("Line", m_toolListWidget);
    lineItem->setData(Qt::UserRole, static_cast<int>(ToolType::Line));

    auto *rectItem = new QListWidgetItem("Rectangle", m_toolListWidget);
    rectItem->setData(Qt::UserRole, static_cast<int>(ToolType::Rectangle));

    auto *ellipseItem = new QListWidgetItem("Ellipse", m_toolListWidget);
    ellipseItem->setData(Qt::UserRole, static_cast<int>(ToolType::Ellipse));

    auto *filledRectItem = new QListWidgetItem("Filled Rectangle", m_toolListWidget);
    filledRectItem->setData(Qt::UserRole, static_cast<int>(ToolType::FilledRectangle));

    auto *filledEllipseItem = new QListWidgetItem("Filled Ellipse", m_toolListWidget);
    filledEllipseItem->setData(Qt::UserRole, static_cast<int>(ToolType::FilledEllipse));

    auto *triangleItem = new QListWidgetItem("Triangle", m_toolListWidget);
    triangleItem->setData(Qt::UserRole, static_cast<int>(ToolType::Triangle));

    auto *filledTriangleItem = new QListWidgetItem("Filled Triangle", m_toolListWidget);
    filledTriangleItem->setData(Qt::UserRole, static_cast<int>(ToolType::FilledTriangle));

    auto *starItem = new QListWidgetItem("Star", m_toolListWidget);
    starItem->setData(Qt::UserRole, static_cast<int>(ToolType::Star));

    auto *filledStarItem = new QListWidgetItem("Filled Star", m_toolListWidget);
    filledStarItem->setData(Qt::UserRole, static_cast<int>(ToolType::FilledStar));

    m_toolListWidget->setCurrentItem(freehandItem);
}

void MainWindow::createColorTools()
{
    QToolBar *colorToolBar = addToolBar("Tools");
    colorToolBar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    QAction *penColorAction = colorToolBar->addAction("Pen Color");
    QAction *brushColorAction = colorToolBar->addAction("Brush Color");
    colorToolBar->addSeparator();
    QAction *undoAction = colorToolBar->addAction("Undo");
    QAction *redoAction = colorToolBar->addAction("Redo");
    QAction *clearAction = colorToolBar->addAction("Clear");

    connect(penColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::blue, this, "Select Pen Color");
        if (color.isValid() && m_drawingWidget) {
            m_drawingWidget->setPenColor(color);
            statusBar()->showMessage("Pen color selected", 2000);
        }
    });

    connect(brushColorAction, &QAction::triggered, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::red, this, "Select Brush Color");
        if (color.isValid() && m_drawingWidget) {
            m_drawingWidget->setBrushColor(color);
            statusBar()->showMessage("Brush color selected", 2000);
        }
    });

    connect(undoAction, &QAction::triggered, this, [this]() {
        if (m_drawingWidget) {
            m_drawingWidget->undoLast();
            statusBar()->showMessage("Undo", 1500);
        }
    });

    connect(redoAction, &QAction::triggered, this, [this]() {
        if (m_drawingWidget) {
            m_drawingWidget->redoLast();
            statusBar()->showMessage("Redo", 1500);
        }
    });

    connect(clearAction, &QAction::triggered, this, [this]() {
        if (m_drawingWidget) {
            m_drawingWidget->clearAll();
            statusBar()->showMessage("Canvas cleared", 1500);
        }
    });
}

void MainWindow::connectSignals()
{
    connect(m_toolListWidget, &QListWidget::itemClicked,
            this, &MainWindow::onToolItemClicked);

    connect(m_drawingWidget, &DrawingWidget::mousePositionChanged,
            this, &MainWindow::onMousePositionChanged);
}

void MainWindow::onToolItemClicked(QListWidgetItem *item)
{
    if (!item)
        return;

    int toolValue = item->data(Qt::UserRole).toInt();
    m_currentTool = static_cast<ToolType>(toolValue);

    if (m_drawingWidget) {
        m_drawingWidget->setCurrentTool(m_currentTool);
    }

    updateStatusBarTool(m_currentTool);
}

void MainWindow::onMousePositionChanged(const QPoint &pos)
{
    statusBar()->showMessage(QString("Coordinates: (%1, %2)")
                             .arg(pos.x())
                             .arg(pos.y()));
}

void MainWindow::updateStatusBarTool(ToolType tool)
{
    QString toolName;
    switch (tool) {
    case ToolType::Line:
        toolName = "Line";
        break;
    case ToolType::Rectangle:
        toolName = "Rectangle";
        break;
    case ToolType::Ellipse:
        toolName = "Ellipse";
        break;
    case ToolType::FilledRectangle:
        toolName = "Filled Rectangle";
        break;
    case ToolType::FilledEllipse:
        toolName = "Filled Ellipse";
        break;
    case ToolType::Triangle:
        toolName = "Triangle";
        break;
    case ToolType::FilledTriangle:
        toolName = "Filled Triangle";
        break;
    case ToolType::Star:
        toolName = "Star";
        break;
    case ToolType::FilledStar:
        toolName = "Filled Star";
        break;
    case ToolType::Freehand:
        toolName = "Freehand";
        break;
    }

    statusBar()->showMessage(QString("Selected tool: %1").arg(toolName), 2000);
}


