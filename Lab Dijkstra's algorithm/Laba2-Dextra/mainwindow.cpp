#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->btnLoad, &QPushButton::clicked,
            this, &MainWindow::onLoadGraph);
    connect(ui->btnRun, &QPushButton::clicked,
            this, &MainWindow::onRunDijkstra);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::onLoadGraph() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open graph");
    if (fileName.isEmpty()) return;
    if (!graph.loadFromFile(fileName)) {
        QMessageBox::warning(this, "Error", "Cannot open file");
        return;
    }
    ui->spinSource->setMaximum(graph.vertexCount() - 1);
    QMessageBox::information(this, "OK", "Graph loaded");
}

void MainWindow::onRunDijkstra() {
    if (graph.vertexCount() == 0) {
        QMessageBox::warning(this, "Error", "Graph not loaded");
        return;
    }
    int s = ui->spinSource->value();
    std::vector<int> parent;
    auto dist = graph.dijkstra(s, parent);

    ui->textOutput->clear();
    for (int v = 0; v < graph.vertexCount(); ++v) {
        ui->textOutput->append(QString("dist[%1] = %2")
                               .arg(v).arg(dist[v] < 100000000 ? dist[v] : -1));
    }
}
