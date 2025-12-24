#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QtMath>
#include <algorithm>
#include <QMessageBox>

// f1(x0, x1) = (x0 - 5)^2 (x1 - 4)^2 + (x0 - 5)^2 + (x1 - 4)^2
double f1(const Vec2& v)
{
    double x = v.x, y = v.y;
    double a = (x - 5) * (x - 5);
    double b = (y - 4) * (y - 4);
    return a * b + a + b;
}

// grad1 = (df1/dx0, df1/dx1)
Vec2 grad1(const Vec2& v)
{
    double x = v.x, y = v.y;
    double a = (x - 5) * (x - 5);
    double b = (y - 4) * (y - 4);

    // df/dx0 = 2(x0-5)[(x1-4)^2 + 1]
    double dfdx = 2.0 * (x - 5) * (b + 1.0);
    // df/dx1 = 2(x1-4)[(x0-5)^2 + 1]
    double dfdy = 2.0 * (y - 4) * (a + 1.0);

    return { dfdx, dfdy };
}

// f2(x0, x1) = -1 / ((x0 - 5)^2 (x1 - 4)^2 + 10(x0 - 5)^2 + (x1 - 4)^2 + 1)
double f2(const Vec2& v)
{
    double x = v.x, y = v.y;
    double a = (x - 5) * (x - 5);
    double b = (y - 4) * (y - 4);
    double denom = a * b + 10.0 * a + b + 1.0;
    return -1.0 / denom;
}

// grad2 = (df2/dx0, df2/dx1)
Vec2 grad2(const Vec2& v)
{
    double x = v.x, y = v.y;
    double a = (x - 5) * (x - 5);
    double b = (y - 4) * (y - 4);
    double denom = a * b + 10.0 * a + b + 1.0;

    // d(denom)/dx0 = 2(x0-5)[(x1-4)^2 + 10]
    double ddenom_dx = 2.0 * (x - 5) * (b + 10.0);
    // d(denom)/dx1 = 2(x1-4)[(x0-5)^2 + 1]
    double ddenom_dy = 2.0 * (y - 4) * (a + 1.0);

    // df/dx = +1 / denom^2 * ddenom/dx  (знак меняется из‑за минуса в f2)
    double dfdx = (1.0 / (denom * denom)) * ddenom_dx;
    double dfdy = (1.0 / (denom * denom)) * ddenom_dy;

    return { dfdx, dfdy };
}


double norm2(const Vec2& v)
{
    return v.x*v.x + v.y*v.y;
}

//Золотое сечение для поиска шага
double lineSearch(const Vec2& x, const Vec2& p,
                  double eps1,
                  double (*f)(const Vec2&))
{
    double a = 0.0, b = 1.0;
    const double phi = (sqrt(5.0)-1.0)/2.0;

    double x1 = b - phi*(b-a);
    double x2 = a + phi*(b-a);

    auto fdir = [&](double lambda){
        Vec2 v { x.x + lambda*p.x, x.y + lambda*p.y };
        return f(v);
    };

    double f1 = fdir(x1);
    double f2 = fdir(x2);

    while (fabs(b-a) > eps1) {
        if (f1 < f2) {        // ищем минимум
            b = x2; x2 = x1; f2 = f1;
            x1 = b - phi*(b-a);
            f1 = fdir(x1);
        } else {
            a = x1; x1 = x2; f1 = f2;
            x2 = a + phi*(b-a);
            f2 = fdir(x2);
        }
    }
    return (a+b)/2.0;
}

struct CGResult {
    QVector<Vec2> path;
    int iterations;
};

// Метод сопряжённых градиентов Флетчера–Ривса для двумерной функции
CGResult fletcherReeves(Vec2 x0,
                        double eps1,
                        double eps2,
                        int maxIt,
                        double (*f)(const Vec2&),
                        Vec2 (*g)(const Vec2&))
{
    CGResult res;
    Vec2 x = x0;
    Vec2 gk = g(x);
    Vec2 p { -gk.x, -gk.y };

    res.path.push_back(x);

    for (int k = 0; k < maxIt; ++k) {
        double lambda = lineSearch(x, p, eps1, f);
        Vec2 xNext { x.x + lambda*p.x, x.y + lambda*p.y };
        Vec2 gNext = g(xNext);

        res.path.push_back(xNext);

        if (sqrt(norm2(gNext)) < eps2) {
            res.iterations = k+1;
            return res;
        }

        double beta = norm2(gNext) / norm2(gk);
        // можно добавить рестарт, обнуляя beta каждые N шагов

        Vec2 pNext { -gNext.x + beta*p.x,
                   -gNext.y + beta*p.y };

        x = xNext;
        gk = gNext;
        p = pNext;
    }
    res.iterations = maxIt;
    return res;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

void MainWindow::plotPath(const QVector<Vec2>& path)
{
    if (path.isEmpty())
        return;

    QVector<double> xs, ys;
    xs.reserve(path.size());
    ys.reserve(path.size());
    for (const Vec2& v : path) {
        xs << v.x;
        ys << v.y;
    }

    QCustomPlot *cp = ui->widget;

    cp->clearGraphs();
    cp->addGraph();
    cp->graph(0)->setData(xs, ys);
    cp->graph(0)->setLineStyle(QCPGraph::lsLine);
    cp->graph(0)->setScatterStyle(QCPScatterStyle::ssDisc);

    auto [minX, maxX] = std::minmax_element(xs.begin(), xs.end());
    auto [minY, maxY] = std::minmax_element(ys.begin(), ys.end());
    double dx = (*maxX - *minX) * 0.1 + 1e-6;
    double dy = (*maxY - *minY) * 0.1 + 1e-6;

    cp->xAxis->setLabel("x0");
    cp->yAxis->setLabel("x1");
    cp->xAxis->setRange(*minX - dx, *maxX + dx);
    cp->yAxis->setRange(*minY - dy, *maxY + dy);

    cp->replot();
}

void MainWindow::on_startButton_clicked()
{
    double eps1 = ui->eps1Edit->text().toDouble();
    double eps2 = ui->eps2Edit->text().toDouble();
    double x0v  = ui->x0Edit->text().toDouble();
    double x1v  = ui->x1Edit->text().toDouble();
    QString fileName = ui->fileNameEdit->text();
    int funcIndex = ui->funcComboBox->currentIndex();
    if (eps1 <= 0 || eps2 <= 0 || fileName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка ввода",
                             "eps1 и eps2 должны быть > 0,\n"
                             "имя файла не должно быть пустым.");
        return;   // не запускаем метод
    }
    qDebug() << "INPUT:"
             << "eps1 =" << eps1
             << "eps2 =" << eps2
             << "x0 ="   << x0v
             << "x1 ="   << x1v
             << "file =" << fileName
             << "funcIndex =" << funcIndex;


    Vec2 x0 { x0v, x1v };

    double (*fptr)(const Vec2&);
    Vec2   (*gptr)(const Vec2&);

    if (funcIndex == 0) {
        fptr = &f1;
        gptr = &grad1;
    } else {
        fptr = &f2;
        gptr = &grad2;
    }

    CGResult res = fletcherReeves(x0, eps1, eps2, 1000, fptr, gptr);

    ui->iterationsLabel->setText(QString::number(res.iterations));
    qDebug() << "Iterations =" << res.iterations;

    // вывод в файл
    QFile f(fileName);
    if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&f);
        for (int i = 0; i < res.path.size(); ++i) {
            const Vec2& v = res.path[i];
            out << i << " " << v.x << " " << v.y << " "
                << fptr(v) << "\n";
        }
    }

    plotPath(res.path);
}



MainWindow::~MainWindow()
{
    delete ui;
}


