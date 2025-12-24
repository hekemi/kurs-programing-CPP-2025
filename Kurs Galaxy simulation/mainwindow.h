#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    bool ellipse = false;
    const QString textB[2] = {"Старт", "Стоп"};
    QTimer *timer = new QTimer(this);

private:
    Ui::MainWindow *ui;

    double systemTime;
    int totalDays;
    int totalYears;
    int topStarsToShow;  // Сколько звезд показывать в топ-листе

protected:
    void paintEvent(QPaintEvent *event);
    void saveSimulationState();
    void loadSimulationState();
    void updateInfoPanel();  // Обновление информационной панели
    void updateTopStarsList();  // Обновление списка топ-звезд
    void updateLeftPanel();    // Обновление левой панели параметров

private slots:
    void buttonText();
    void on_pushButtonStart_clicked();
    void createNewGalaxy();
    void on_pushButtonReStart_clicked();
    void on_pushButtonSave_clicked();
    void on_pushButtonLoad_clicked();
    void on_pushButtonGalaxyInfo_clicked();

    void on_horMinDIst_valueChanged(int value);
    void on_horDistConnect_valueChanged(int value);
    void on_pushButton_clicked();

    // Новый слот для изменения количества звезд в топ-листе
    void on_topStarsCountChanged(int value);
};

#endif // MAINWINDOW_H
