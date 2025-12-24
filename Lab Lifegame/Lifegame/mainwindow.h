#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QVector>
#include <QPair>

#include "gamefield.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // слоты под действия тулбара
    void on_actionPlay_triggered();
    void on_actionStep_triggered();
    void on_actionClear_triggered();
    void on_actionRandom_triggered();
    void on_actionOpen_triggered();
    void on_actionSave_triggered();
    void on_actionStats_triggered();

    void onSpeedChanged(int value);
    void updateGenerationLabel();
    void updateStats();

private:
    Ui::MainWindow *ui;
    GameField *scene;
    QTimer *timer;

    QVector<QPair<int,int>> stats; // (generation, alive)
    bool playing = false;
};

#endif // MAINWINDOW_H
