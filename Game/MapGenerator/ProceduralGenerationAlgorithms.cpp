#include "ProceduralGenerationAlgorithms.h"

#include <QRandomGenerator>
#include <QQueue>
#include <QDebug>

QSet<QPoint> ProceduralGenerationAlgorithms::simpleRandomWalk(QPoint startPosition, int walkLength) {
    QSet<QPoint> path;

    if (walkLength <= 0) {
        qWarning() << "walkLength should be greater than 0. Returning empty path.";
        return path;
    }

    path.insert(startPosition);
    QPoint previousPosition = startPosition;

    for (int i = 0; i < walkLength; i++) {
        QPoint newPosition = previousPosition + Direction2D::getRandomCardinalDirection();

        path.insert(newPosition);
        previousPosition = newPosition;
    }

    return path;
}


QSet<QPoint> ProceduralGenerationAlgorithms::randomWalkCorridor(QPoint startPosition, int corridorLenght) {
    QSet<QPoint> corridor;
    QPoint direction = Direction2D::getRandomCardinalDirection();
    QPoint currentPosition = startPosition;
    corridor.insert(currentPosition);
    for (int i = 0; i < corridorLenght; i++) {
        currentPosition += direction;
        corridor.insert(currentPosition);
    }
    return corridor;
}

QList<BoundsInt> ProceduralGenerationAlgorithms::binarySpacePartitioning(BoundsInt spaceToSplit, int minWidth, int minHeight) {
    QQueue<BoundsInt> roomsQueue;
    QList<BoundsInt> roomsList;
    roomsQueue.enqueue(spaceToSplit);
    while(roomsQueue.count() > 0) {
        BoundsInt room = roomsQueue.dequeue();
        if (room.height() >= minHeight && room.width() >= minWidth) {
            if (QRandomGenerator::global()->bounded(0, 100) < 50) {
                if (room.height() >= minHeight * 2) {
                    splitHorizontally(minHeight, roomsQueue, room);
                } else if (room.width() >= minWidth * 2) {
                    splitVertically(minWidth, roomsQueue, room);
                } else if (room.width() >= minWidth && room.height() >= minHeight) {
                    roomsList.append(room);
                }
            } else {
                if (room.width() >= minWidth * 2) {
                    splitVertically(minWidth, roomsQueue, room);
                } else if (room.height() >= minHeight * 2) {
                    splitHorizontally(minHeight, roomsQueue, room);
                } else if (room.width() >= minWidth && room.height() >= minHeight) {
                    roomsList.append(room);
                }
            }
        }
    }
    return roomsList;
}

void ProceduralGenerationAlgorithms::splitVertically(int minWidth, QQueue<BoundsInt>& roomsQueue, BoundsInt room) {
    int xSplit = QRandomGenerator::global()->bounded(1, room.width());
    BoundsInt room1 = BoundsInt(room.xMin, room.yMin, room.xMin + xSplit, room.height());
    BoundsInt room2 = BoundsInt(room.xMin + xSplit, room.yMin, room.width() - xSplit, room.height());
    roomsQueue.enqueue(room1);
    roomsQueue.enqueue(room2);
}

void ProceduralGenerationAlgorithms::splitHorizontally(int minHeight, QQueue<BoundsInt>& roomsQueue, BoundsInt room) {
    int ySplit = QRandomGenerator::global()->bounded(1, room.height());
    BoundsInt room1 = BoundsInt(room.xMin, room.yMin, room.width(), room.yMin + ySplit);
    BoundsInt room2 = BoundsInt(room.xMin, room.yMin + ySplit, room.width(), room.height() - ySplit);
    roomsQueue.enqueue(room1);
    roomsQueue.enqueue(room2);
}

QList<QPoint> Direction2D::cardinalDirectionList = {
    QPoint(0, 1),
    QPoint(1, 0),
    QPoint(0, -1),
    QPoint(-1, 0)
};

QList<QPoint> Direction2D::diagonalDirectionList = {
    QPoint(1, 1),
    QPoint(1, -1),
    QPoint(-1, -1),
    QPoint(-1, 1)
};

QList<QPoint> Direction2D::eightDirectionList = {
    QPoint(0, 1),
    QPoint(1, 1),
    QPoint(1, 0),
    QPoint(1, -1),
    QPoint(0, -1),
    QPoint(-1, -1),
    QPoint(-1, 0),
    QPoint(-1, 1)
};

QPoint Direction2D::getRandomCardinalDirection() {
    return Direction2D::cardinalDirectionList[QRandomGenerator::global()->bounded(0, Direction2D::cardinalDirectionList.size())];
}
