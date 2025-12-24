#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "statsdialog.h"

#include <QGraphicsView>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    scene(new GameField(100, 100, 8, this)),
    timer(new QTimer(this))
{
    ui->setupUi(this); // привязка к mainwindow.ui

    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    ui->graphicsView->setDragMode(QGraphicsView::NoDrag);

    // Скорость
    ui->speedSlider->setRange(50, 1000);
    ui->speedSlider->setValue(200);
    connect(ui->speedSlider, &QSlider::valueChanged,
            this, &MainWindow::onSpeedChanged);

    // Таймер
    connect(timer, &QTimer::timeout, scene, &GameField::nextGeneration);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateGenerationLabel);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateStats);

    ui->generationLabel->setText("Поколение: 0, живых: 0");
    ui->speedLabel->setText(
        QString("Скорость: %1 ms").arg(ui->speedSlider->value()));

    stats.clear();
    stats.append({scene->generation(), scene->liveCount()});

    setWindowTitle("Игра жизнь (Qt)");
}

MainWindow::~MainWindow()
{
    delete ui;
}

// --- действия тулбара ---

void MainWindow::on_actionPlay_triggered()
{
    if (!playing) {
        timer->start(ui->speedSlider->value());
        playing = true;
        ui->actionPlay->setText("⏸ Pause");
    } else {
        timer->stop();
        playing = false;
        ui->actionPlay->setText("▶ Play");
    }
}

void MainWindow::on_actionStep_triggered()
{
    scene->nextGeneration();
    updateGenerationLabel();
    updateStats();
}

void MainWindow::on_actionClear_triggered()
{
    scene->clear();
    updateGenerationLabel();
    stats.clear();
    stats.append({scene->generation(), scene->liveCount()});

    if (playing) {
        timer->stop();
        playing = false;
        ui->actionPlay->setText("▶ Play");
    }
}

void MainWindow::on_actionRandom_triggered()
{
    scene->randomFill(0.25);
    updateGenerationLabel();
    stats.clear();
    stats.append({scene->generation(), scene->liveCount()});
}

void MainWindow::on_actionOpen_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Открыть конфигурацию",
        QString(),
        "Текстовые файлы (*.txt);;Все файлы (*.*)");
    // статические методы QFileDialog описаны в документации [web:105][web:108]

    if (fileName.isEmpty())
        return;

    if (scene->loadFromFile(fileName)) {
        updateGenerationLabel();
        stats.clear();
        stats.append({scene->generation(), scene->liveCount()});
    }
}

void MainWindow::on_actionSave_triggered()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Сохранить конфигурацию",
        QString(),
        "Текстовые файлы (*.txt);;Все файлы (*.*)");

    if (fileName.isEmpty())
        return;

    // если нет точки в имени — добавим .txt
    if (!fileName.contains('.'))
        fileName += ".txt";    // типичный приём, когда defaultSuffix не помогает [web:172][web:173]

    scene->saveToFile(fileName);
}


void MainWindow::on_actionStats_triggered()
{
    StatsDialog dlg(stats, this);
    dlg.exec();
}

// --- прочие слоты ---

void MainWindow::onSpeedChanged(int value)
{
    ui->speedLabel->setText(QString("Скорость: %1 ms").arg(value));
    if (timer->isActive())
        timer->setInterval(value);
}

void MainWindow::updateGenerationLabel()
{
    ui->generationLabel->setText(
        QString("Поколение: %1, живых: %2")
            .arg(scene->generation())
            .arg(scene->liveCount()));
}

void MainWindow::updateStats()
{
    stats.append({scene->generation(), scene->liveCount()});
}
