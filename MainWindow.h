#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QListWidget;
class QListWidgetItem;
class DrawingWidget;
class QPoint;

enum class ToolType {
    Line,
    Rectangle,
    Ellipse,
    FilledRectangle,
    FilledEllipse,
    Triangle,
    FilledTriangle,
    Star,
    FilledStar,
    Freehand
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onToolItemClicked(QListWidgetItem *item);
    void onMousePositionChanged(const QPoint &pos);

private:
    void createToolbox();
    void createColorTools();
    void connectSignals();
    void updateStatusBarTool(ToolType tool);

    QListWidget *m_toolListWidget;
    DrawingWidget *m_drawingWidget;
    ToolType m_currentTool;
};

#endif // MAINWINDOW_H


