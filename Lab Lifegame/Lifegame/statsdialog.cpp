#include "statsdialog.h"

#include <QTableWidget>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTableWidgetItem>

StatsDialog::StatsDialog(const QVector<QPair<int,int>> &stats,
                         QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Статистика поколений");
    resize(400, 300);

    table = new QTableWidget(this);
    table->setColumnCount(2);
    table->setHorizontalHeaderLabels(QStringList() << "Поколение"
                                                   << "Живых клеток");

    table->setRowCount(stats.size());
    for (int i = 0; i < stats.size(); ++i) {
        table->setItem(i, 0,
                       new QTableWidgetItem(QString::number(stats[i].first)));
        table->setItem(i, 1,
                       new QTableWidgetItem(QString::number(stats[i].second)));
    }

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch); // авто-растяжение колонок

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table);
    setLayout(layout);
}
