#ifndef STATSDIALOG_H
#define STATSDIALOG_H

#include <QDialog>
#include <QVector>
#include <QPair>

class QTableWidget;

class StatsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StatsDialog(const QVector<QPair<int,int>> &stats,
                         QWidget *parent = nullptr);

private:
    QTableWidget *table;
};

#endif // STATSDIALOG_H
