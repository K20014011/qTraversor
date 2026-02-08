#ifndef PROCEDURALGENERATIONALGORITHMS_H
#define PROCEDURALGENERATIONALGORITHMS_H

#include <QSet>
#include <QPoint>
#include <QList>
#include <QRect>

struct BoundsInt {
    int xMin, yMin;
    int xMax, yMax;

    BoundsInt(int xMin, int yMin, int xMax, int yMax)
        : xMin(xMin), yMin(yMin), xMax(xMax), yMax(yMax) {}

    int width() const { return xMax - xMin; }

    int height() const { return yMax - yMin; }

    bool contains(int x, int y) const {
        return (x >= xMin && x < xMax && y >= yMin && y < yMax);
    }
};

class ProceduralGenerationAlgorithms
{
public:
    static QSet<QPoint> simpleRandomWalk(QPoint startPosition, int walkLenght);
    static QSet<QPoint> randomWalkCorridor(QPoint startPosition, int corridorLenght);

    static QList<BoundsInt> binarySpacePartitioning(BoundsInt spaceToSplit, int minWidth, int minHeight);

    static void splitHorizontally(int minHeight, QQueue<BoundsInt>& roomsQueue, BoundsInt room);
    static void splitVertically(int minWidth, QQueue<BoundsInt>& roomsQueue, BoundsInt room);
};

class Direction2D
{
public:
    static QList<QPoint> cardinalDirectionList;
    static QList<QPoint> diagonalDirectionList;
    static QList<QPoint> eightDirectionList;
    static QPoint getRandomCardinalDirection();
};

#endif // PROCEDURALGENERATIONALGORITHMS_H
