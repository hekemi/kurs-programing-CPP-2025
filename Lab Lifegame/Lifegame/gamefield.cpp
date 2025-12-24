#include "gamefield.h"

#include <QPen>
#include <QBrush>
#include <QRandomGenerator>
#include <QFile>
#include <QTextStream>

GameField::GameField(int r, int c, int size, QObject *parent)
    : QGraphicsScene(parent)
    , rows(r)
    , cols(c)
    , cellSize(size)
{
    currentGrid = QVector<QVector<bool>>(rows, QVector<bool>(cols, false));
    nextGrid    = currentGrid;

    setSceneRect(0, 0, cols * cellSize, rows * cellSize);
    recountAlive();
}


GameField::~GameField()
{
}

void GameField::drawBackground(QPainter *painter, const QRectF &)
{
    painter->fillRect(sceneRect(), Qt::white);

    QPen gridPen(Qt::lightGray);
    gridPen.setWidth(1);
    painter->setPen(gridPen);

    for (int x = 0; x <= cols; ++x)
        painter->drawLine(x * cellSize, 0, x * cellSize, rows * cellSize);
    for (int y = 0; y <= rows; ++y)
        painter->drawLine(0, y * cellSize, cols * cellSize, y * cellSize);

    QBrush liveBrush(Qt::black);
    painter->setBrush(liveBrush);
    painter->setPen(Qt::NoPen);

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            if (currentGrid[y][x]) {
                painter->drawRect(x * cellSize + 1,
                                  y * cellSize + 1,
                                  cellSize - 2,
                                  cellSize - 2);
            }
        }
    }
}

void GameField::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QPoint pos = event->scenePos().toPoint();
    int x = pos.x() / cellSize;
    int y = pos.y() / cellSize;

    if (x >= 0 && x < cols && y >= 0 && y < rows) {
        toggleCell(x, y);
        recountAlive();
        update();
    }
}

void GameField::toggleCell(int x, int y)
{
    currentGrid[y][x] = !currentGrid[y][x];
}

int GameField::countNeighbors(int x, int y) const
{
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0)
                continue;

            int nx = (x + dx + cols) % cols;
            int ny = (y + dy + rows) % rows;
            if (currentGrid[ny][nx])
                ++count;
        }
    }
    return count;
}

void GameField::nextGeneration()
{
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            int n = countNeighbors(x, y);
            if (currentGrid[y][x]) {
                nextGrid[y][x] = (n == 2 || n == 3);
            } else {
                nextGrid[y][x] = (n == 3);
            }
        }
    }

    currentGrid = nextGrid;
    ++genCount;
    recountAlive();
    update();
}

void GameField::clear()
{
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < cols; ++x)
            currentGrid[y][x] = false;

    genCount = 0;
    recountAlive();
    update();
}

void GameField::randomFill(double density)
{
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            currentGrid[y][x] =
                (QRandomGenerator::global()->bounded(100) < density * 100.0);
        }
    }
    genCount = 0;
    recountAlive();
    update();
}

void GameField::recountAlive()
{
    int cnt = 0;
    for (int y = 0; y < rows; ++y)
        for (int x = 0; x < cols; ++x)
            if (currentGrid[y][x])
                ++cnt;
    currentAlive = cnt;
}

bool GameField::loadFromFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);

    int r = 0;
    int c = 0;

    // читаем первую строку как текст и парсим
    QString header = in.readLine();
    QTextStream hs(&header);
    hs >> r >> c;
    if (r <= 0 || c <= 0 || hs.status() != QTextStream::Ok)
        return false;

    QVector<QVector<bool>> newGrid(r, QVector<bool>(c, false));

    for (int y = 0; y < r; ++y) {
        if (in.atEnd())
            return false;
        QString line = in.readLine().trimmed();
        if (line.size() < c)
            return false;
        for (int x = 0; x < c; ++x) {
            QChar ch = line.at(x);
            newGrid[y][x] = (ch == '*' || ch == '1' || ch == 'X');
        }
    }

    rows = r;
    cols = c;
    currentGrid = newGrid;
    nextGrid    = currentGrid;

    setSceneRect(0, 0, cols * cellSize, rows * cellSize);

    genCount = 0;
    recountAlive();
    update();
    return true;
}


bool GameField::saveToFile(const QString &fileName) const
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false; // запись текста через QTextStream [web:86][web:95]

    QTextStream out(&file);

    out << rows << ' ' << cols << '\n';
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x)
            out << (currentGrid[y][x] ? '*' : '.');
        out << '\n';
    }
    return true;
}
