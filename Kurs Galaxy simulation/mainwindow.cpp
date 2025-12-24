
#include "mainwindow.h"
#include "math.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QTime>
#include <QDebug>
#include <QDateTime>
#include <QStatusBar>
#include <QFileDialog>
#include "star.h"


int calculationStep = 0;
bool simulationRunning = false;
bool beginSimulation = false;
double newMinDist;
double newDistConnect;
galaxy *galactika = new galaxy;

MainWindow::MainWindow(QWidget *parent):
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    systemTime(0.0),
    totalDays(0),
    totalYears(0),
    topStarsToShow(3)  // По умолчанию показываем 3 звезды
{
    ui->setupUi(this);
    connect(timer, &QTimer::timeout, this, QOverload<>::of(&MainWindow::update));
    timer->stop();

    update();

    // Настройка spinBox для количества звезд в топ-листе
    ui->spinBox->setSuffix(" звезд в топ-листе");
    ui->spinBox->setRange(0, 100);  // 0 - не показывать, максимум 100
    ui->spinBox->setValue(3);       // Значение по умолчанию
    ui->spinBox->setToolTip("0 - не показывать топ-звезды\n1-100 - количество звезд в списке");

    // Настройка диапазонов для создания галактики
    ui->spinStarsCount->setRange(0, 50000);
    ui->spinBorder->setRange(0, 100);  // Изменено: 0-100% тяжелых звезд

    // Настройка ползунков
    ui->horMinDIst->setRange(0, 100);
    ui->horDistConnect->setRange(0, 100);

    // Установка начальных значений
    ui->spinStarsCount->setValue(300);
    ui->spinBorder->setValue(10);  // 10% тяжелых звезд по умолчанию
    ui->spinBorder->setToolTip("Процент тяжелых звезд в галактике:\n"
                               "0% - все звезды легкие\n"
                               "50% - половина тяжелых, половина легких\n"
                               "100% - все звезды тяжелые");

    ui->horMinDIst->setValue(57); // 5.7e10
    ui->spinBox_2->setValue(9);
    ui->lineEdit_12->setText("5.7e10 м");

    ui->horDistConnect->setValue(1);
    ui->spinBox_3->setValue(9);
    ui->lineEdit_13->setText("1.00e+09 м");

    // Устанавливаем цветную легенду с диапазонами масс
    // Список цветов из star.h
    QStringList legendColors = {
        "#6495ED",  // Cornflower Blue
        "#4169E1",  // Royal Blue
        "#1E90FF",  // Dodger Blue
        "#00BFFF",  // Deep Sky Blue
        "#20B2AA",  // Light Sea Green
        "#32CD32",  // Lime Green
        "#FFD700",  // Gold
        "#FFA500",  // Orange
        "#FF4500",  // Orange Red
        "#FF0000"   // Red
    };

    // Названия цветов
    QStringList colorNames = {
        "Светло-синий",
        "Синий",
        "Голубой",
        "Небесно-голубой",
        "Бирюзовый",
        "Зеленый",
        "Желтый",
        "Оранжевый",
        "Оранжево-красный",
        "Красный"
    };

    // Диапазоны масс для каждого цвета в кг
    QStringList massRanges = {
        "4.87e24 - 5.97e25 кг",           // Венера - 10 Земель
        "5.97e25 - 5.97e26 кг",           // 10 Земель - 100 Земель
        "5.97e26 - 2.99e27 кг",           // 100 Земель - 500 Земель
        "2.99e27 - 8.68e25 кг",           // 500 Земель - Уран
        "8.68e25 - 1.90e27 кг",           // Уран - Юпитер
        "1.90e27 - 1.99e29 кг",           // Юпитер - 0.1 Солнца
        "1.99e29 - 1.99e30 кг",           // 0.1 Солнца - Солнце
        "1.99e30 - 1.99e31 кг",           // Солнце - 10 Солнц
        "1.99e31 - 1.99e32 кг",           // 10 Солнц - 100 Солнц
        "1.99e30 кг (только Солнце)"      // Красный - только Солнце
    };

    // Применяем цвета и диапазоны масс через HTML
    // Формат: ■ НазваниеЦвета ДиапазонМассы
    ui->labelLegend1->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[0])
            .arg(colorNames[0])
            .arg(massRanges[0])
        );

    ui->labelLegend2->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[2])
            .arg(colorNames[2])
            .arg(massRanges[2])
        );

    ui->labelLegend3->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[3])
            .arg(colorNames[3])
            .arg(massRanges[3])
        );

    ui->labelLegend4->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[4])
            .arg(colorNames[4])
            .arg(massRanges[4])
        );

    ui->labelLegend5->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[6])
            .arg(colorNames[6])
            .arg(massRanges[6])
        );

    ui->labelLegend6->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[7])
            .arg(colorNames[7])
            .arg(massRanges[7])
        );

    ui->labelLegend7->setText(
        QString("<span style='color:%1; font-size:14px;'>■</span> <b>%2</b> %3")
            .arg(legendColors[9])
            .arg(colorNames[9])
            .arg(massRanges[9])
        );

    // Обновляем информационную панель сразу при запуске
    updateInfoPanel();
    updateTopStarsList();
    updateLeftPanel();

    // Соединяем изменения ползунков
    connect(ui->horMinDIst, &QSlider::valueChanged, this, &MainWindow::on_horMinDIst_valueChanged);
    connect(ui->horDistConnect, &QSlider::valueChanged, this, &MainWindow::on_horDistConnect_valueChanged);
    connect(ui->spinBox_2, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() {
        on_horMinDIst_valueChanged(ui->horMinDIst->value());
    });
    connect(ui->spinBox_3, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() {
        on_horDistConnect_valueChanged(ui->horDistConnect->value());
    });

    // Соединяем изменение количества звезд в топ-листе
    connect(ui->spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::on_topStarsCountChanged);

    // Соединяем изменение процента тяжелых звезд
    connect(ui->spinBorder, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int value) {
                setBorderMassC(value);
                if (ui->statusbar) {
                    ui->statusbar->showMessage(QString("Установлено %1% тяжелых звезд").arg(value), 2000);
                }
            });
}

MainWindow::~MainWindow(){
    delete ui;
    if (galactika) {
        delete galactika;
    }
}

void MainWindow::updateInfoPanel() {
    // Обновляем информацию в постоянной панели
    ui->labelMassInfo->setText(QString("Масса системы: %1 кг").arg(galactika->generalMass(), 0, 'e', 2));
    ui->labelImpulseInfo->setText(QString("Импульс: %1 кг·м/с").arg(galactika->getModuleImpulse(), 0, 'e', 2));

    // Вычисляем модуль момента импульса
    double momentModule = sqrt(galactika->ImpulseMoment[0]*galactika->ImpulseMoment[0] +
                               galactika->ImpulseMoment[1]*galactika->ImpulseMoment[1]);
    ui->labelMomentInfo->setText(QString("Момент импульса: %1 кг·м²/с").arg(momentModule, 0, 'e', 2));

    ui->labelEnergyInfo->setText(QString("Общая энергия: %1 Дж").arg(galactika->getTotalEenegry(), 0, 'e', 2));

    // Обновляем заголовок легенды с текущим процентом тяжелых звезд
    ui->legendGroupBox->setTitle(QString("Легенда (цвет по массе)"));
}

void MainWindow::updateTopStarsList() {
    if (topStarsToShow == 0) {
        ui->textEditTopStars->setText("Количество звезд для отображения не выбрано");
        ui->labelTopStars->setText("Топ-звезды: не отображаются");
        return;
    }

    // Обновляем заголовок
    ui->labelTopStars->setText(QString("Топ-%1 звезд:").arg(topStarsToShow));

    // Обновляем список топ-звезд
    std::vector<star*> topStars = galactika->getTopMassiveStars(topStarsToShow);
    QString topStarsText;

    if (topStars.empty()) {
        topStarsText = "Нет звезд для отображения";
    } else {
        for(size_t i = 0; i < topStars.size(); ++i) {
            char buffer[256];
            snprintf(buffer, sizeof(buffer), "Звезда %zu: %.1e кг\n",
                     i + 1, topStars[i]->m);
            topStarsText += QString::fromUtf8(buffer);
        }

        // Если запрошено больше звезд, чем есть в системе
        if (topStars.size() < static_cast<size_t>(topStarsToShow)) {
            topStarsText += QString("\n(в системе всего %1 звезд)").arg(topStars.size());
        }
    }

    ui->textEditTopStars->setText(topStarsText);
}

void MainWindow::updateLeftPanel() {
    // 1. Кол-во звезд
    ui->lineEditStarCount->setText(QString::number(star::starCounter));

    // 2. Масса Солнца
    if (galactika->stars[0]) {
        ui->lineEditSunMass->setText(QString::number(galactika->stars[0]->m, 'e', 2) + " кг");

        // 3. Координаты Солнца
        ui->lineEditSunCoords->setText(
            QString("X:%1 Y:%2 м")
                .arg(galactika->stars[0]->x[0], 0, 'e', 2)
                .arg(galactika->stars[0]->x[1], 0, 'e', 2)
            );
    } else {
        ui->lineEditSunMass->setText("Нет данных");
        ui->lineEditSunCoords->setText("Нет данных");
    }

    // 4. Время
    if(totalYears >= 1) {
        int remainingDays = totalDays - totalYears * 365;
        QString timeText = QString::number(totalYears) + " лет";
        if(remainingDays > 0) {
            timeText += " " + QString::number(remainingDays) + " дней";
        }
        ui->lineEditTime->setText(timeText);
    } else {
        ui->lineEditTime->setText(QString::number(totalDays) + " дней");
    }

    // 5. Шаги вычисления
    ui->lineEditSteps->setText(QString::number(calculationStep));

    // 6. Общая масса
    double totalMass = galactika->generalMass();
    ui->lineEditTotalMass->setText(QString::number(totalMass, 'e', 2) + " кг");

    // 7. Импульс (Px, Py, |P|)
    double impulseX = galactika->totalImpulse[0];
    double impulseY = galactika->totalImpulse[1];
    double impulseModule = galactika->getModuleImpulse();
    ui->lineEditImpulse->setText(
        QString("%1 | %2 | %3")
            .arg(impulseX, 0, 'e', 2)
            .arg(impulseY, 0, 'e', 2)
            .arg(impulseModule, 0, 'e', 2)
        );

    // 8. Момент импульса (Lz)
    double Lz = galactika->ImpulseMoment[0];
    ui->lineEditMoment->setText(QString::number(Lz, 'e', 2) + " кг·м²/с");

    // 9. Потенциальная энергия
    double potEnergy = galactika->getPotEnergy();
    ui->lineEditPotEnergy->setText(QString::number(potEnergy, 'e', 2) + " Дж");

    // 10. Кинетическая энергия
    double kinEnergy = galactika->getKinEnergy();
    ui->lineEditKinEnergy->setText(QString::number(kinEnergy, 'e', 2) + " Дж");

    // 11. Общая энергия
    double totalEnergy = galactika->getTotalEenegry();
    ui->lineEditTotalEnergy->setText(QString::number(totalEnergy, 'e', 2) + " Дж");
}

void MainWindow::on_topStarsCountChanged(int value) {
    topStarsToShow = value;

    // Динамически ограничиваем максимум - не больше чем звезд в системе
    int currentStars = star::starCounter;
    if (value > currentStars && value > 0) {
        ui->spinBox->setMaximum(currentStars);
        ui->spinBox->setValue(currentStars);
        topStarsToShow = currentStars;
    } else if (value == 0) {
        // Если выбрано 0, сбрасываем максимум на 100
        ui->spinBox->setMaximum(100);
    } else {
        // Устанавливаем максимум как максимум из 100 и текущего количества звезд
        ui->spinBox->setMaximum(std::max(100, currentStars));
    }

    updateTopStarsList();
}

void MainWindow::buttonText(){
    if(ui->pushButtonStart->text()==textB[0]){
        ui->pushButtonStart->setText(textB[1]);
        connect(timer, &QTimer::timeout, this, QOverload<>::of(&MainWindow::update));
    }else{
        ui->pushButtonStart->setText(textB[0]);
        disconnect(timer, &QTimer::timeout, this, QOverload<>::of(&MainWindow::update));
    }
    return;
}

const int VISUALIZATION_WIDTH = 850;
const int VISUALIZATION_HEIGHT = 850;
const int VISUALIZATION_OFFSET_X = 160;
const int VISUALIZATION_OFFSET_Y = -70;

double scale = 0.5;

void MainWindow::paintEvent(QPaintEvent *e) {
    if(!simulationRunning && !beginSimulation) return;

    Q_UNUSED(e);
    QPainter painter(this);

    QPen pen(Qt::black, 1, Qt::SolidLine);
    painter.setPen(pen);

    QBrush brush;
    brush.setStyle(Qt::SolidPattern);

    // Вычисляем коэффициент масштабирования
    double coefX = VISUALIZATION_WIDTH / 2 / 1e12 * scale;

    // Вычисляем центр визуализации
    int centerX = VISUALIZATION_OFFSET_X + VISUALIZATION_WIDTH / 2;
    int centerY = VISUALIZATION_OFFSET_Y + VISUALIZATION_HEIGHT / 2;

    // Рисуем звезды
    for(int i = 0; i < galactika->num; ++i){
        if(galactika->stars[i]){
            brush.setColor(galactika->stars[i]->col);
            painter.setBrush(brush);
            int starSize = galactika->stars[i]->getDrawSize();

            // Рисуем звезду с обводкой того же цвета что и звезда
            painter.setPen(QPen(galactika->stars[i]->col, 1));  // ИЗМЕНЕНА ОБВОДКА
            painter.drawEllipse(
                galactika->stars[i]->x[0] * coefX + centerX - starSize/2,
                galactika->stars[i]->x[1] * coefX + centerY - starSize/2,
                starSize, starSize
                );
        }
    }

    // Обновляем симуляцию если она запущена
    if(simulationRunning){
        galactika->move();
        calculationStep++;
        systemTime += dt;

        // Обновляем галактические параметры
        galactika->getTotalImulse();
        galactika->getSystemMoment();
    }

    totalDays = static_cast<int>(systemTime/(3600.0*24.0));
    totalYears = static_cast<int>(systemTime/(3600.0*24.0*365));

    // ОБНОВЛЯЕМ ВСЕ ПОЛЯ В ЛЕВОЙ ПАНЕЛИ
    updateLeftPanel();

    // Обновляем информационную панель и топ-звезды
    updateInfoPanel();
    updateTopStarsList();

    // Динамически обновляем максимум spinBox
    int currentStars = star::starCounter;
    if (topStarsToShow > currentStars && topStarsToShow > 0) {
        ui->spinBox->setMaximum(currentStars);
        ui->spinBox->setValue(std::min(topStarsToShow, currentStars));
        topStarsToShow = std::min(topStarsToShow, currentStars);
    }
}

void MainWindow::createNewGalaxy(){
    setNumStars(ui->spinStarsCount->value());
    setBorderMassC(ui->spinBorder->value());
    setMinDist(newMinDist);
    setDistConnect(newDistConnect);

    star::resetCounter();

    delete galactika;
    galactika = new galaxy;

    // Обновляем параметры галактики
    galactika->getTotalImulse();
    galactika->getSystemMoment();

    update();

    systemTime = 0;
    calculationStep = 0;

    // Обновляем информационную панель и топ-звезды
    updateInfoPanel();
    updateTopStarsList();

    // Показываем информацию о созданной галактике
    if (ui->statusbar) {
        int borderValue = ui->spinBorder->value();
        QString statusMsg = QString("Создана галактика: %1 звезд, %2% тяжелых")
                                .arg(ui->spinStarsCount->value())
                                .arg(borderValue);
        ui->statusbar->showMessage(statusMsg, 3000);
    }
}

void MainWindow::saveSimulationState() {
    QString filename = QDateTime::currentDateTime().toString("'simulation_'yyyy-MM-dd_hh-mm-ss'.txt'");
    galactika->saveToFile(filename.toStdString());
    if (ui->statusbar) {
        ui->statusbar->showMessage("Сохранено: " + filename, 3000);
    }
}

void MainWindow::loadSimulationState() {
    // Диалог выбора файла
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("Выбрать файл симуляции"),
        QDir::currentPath() + "/Output",          // стартовая папка
        tr("Файлы симуляций (*.txt);;Все файлы (*)")
    );                                            //

    if (fileName.isEmpty())
        return; // пользователь нажал Cancel

    delete galactika;
    galactika = new galaxy;

    // QFileDialog вернул полный путь, а твой saveToFile сам добавляет "Output/"
    // поэтому лучше сделать отдельную функцию, которая принимает полный путь:

    std::ifstream file(fileName.toStdString());
    if (!file.is_open()) {
        if (ui->statusbar)
            ui->statusbar->showMessage("Не удалось открыть: " + fileName, 3000);
        return;
    }

    file >> *galactika;
    file.close();

    galactika->getTotalImulse();
    galactika->getSystemMoment();
    update();
    updateInfoPanel();
    updateTopStarsList();

    if (ui->statusbar) {
        ui->statusbar->showMessage("Загружено из: " + fileName, 3000);
    }
}

void MainWindow::on_pushButtonStart_clicked()
{
    simulationRunning = !simulationRunning;
    if(simulationRunning){
        if(!beginSimulation) {
            beginSimulation = true;
        }
        ui->pushButtonStart->setText("Стоп");
        timer->start(16);  // ~60 FPS
        if (ui->statusbar) {
            ui->statusbar->showMessage("Симуляция запущена", 2000);
        }
    } else {
        ui->pushButtonStart->setText("Старт");
        timer->stop();
        if (ui->statusbar) {
            ui->statusbar->showMessage("Симуляция остановлена", 2000);
        }
    }
}

void MainWindow::on_pushButtonReStart_clicked()
{
    createNewGalaxy();
    if (ui->statusbar) {
        ui->statusbar->showMessage("Создана новая галактика", 2000);
    }
}

void MainWindow::on_pushButtonSave_clicked()
{
    saveSimulationState();
}

void MainWindow::on_pushButtonLoad_clicked()
{
    loadSimulationState();
}


void MainWindow::on_pushButtonGalaxyInfo_clicked()
{
    // ничего не делает без него все ломается
}

void MainWindow::on_pushButton_clicked()
{
    // ничего не делает без него все ломается
}

void MainWindow::on_horMinDIst_valueChanged(int value)
{
    double d = static_cast<double>(value) * pow(10, ui->spinBox_2->value());
    ui->lineEdit_12->setText(QString::number(d, 'e', 2) + " м");
    if(d != 0) {
        newMinDist = d;
    } else {
        newMinDist = constminDist;
    }
}

void MainWindow::on_horDistConnect_valueChanged(int value)
{
    double d = static_cast<double>(value) * pow(10, ui->spinBox_3->value());
    ui->lineEdit_13->setText(QString::number(d, 'e', 2) + " м");
    if(d != 0) {
        newDistConnect = d;
    } else {
        newDistConnect = constdistConnect;
    }
}

