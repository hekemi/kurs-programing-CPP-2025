#ifndef GAMEFIELD_H
#define GAMEFIELD_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QVector>

class GameField : public QGraphicsScene
{
    Q_OBJECT

public:
    explicit GameField(int rows, int cols, int cellSize, QObject *parent = nullptr);
    ~GameField();

    void nextGeneration();
    void toggleCell(int x, int y);
    void clear();
    void randomFill(double density = 0.3);

    int generation() const { return genCount; }
    int liveCount() const { return currentAlive; }

    bool loadFromFile(const QString &fileName);
    bool saveToFile(const QString &fileName) const;

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    int countNeighbors(int x, int y) const;
    void recountAlive();

    int rows;
    int cols;
    int cellSize;

    QVector<QVector<bool>> currentGrid;
    QVector<QVector<bool>> nextGrid;

    int genCount = 0;
    int currentAlive = 0;
};

#endif // GAMEFIELD_H
