#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qcustomplot.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

struct Vec2 {
    double x;
    double y;
};

double f1(const Vec2& v);
Vec2   grad1(const Vec2& v);

double f2(const Vec2& v);
Vec2   grad2(const Vec2& v);

double norm2(const Vec2& v);

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_startButton_clicked();

private:
    Ui::MainWindow *ui;
    void plotPath(const QVector<Vec2>& path);
};
#endif // MAINWINDOW_H
