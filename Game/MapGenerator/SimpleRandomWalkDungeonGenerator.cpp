#include "SimpleRandomWalkDungeonGenerator.h"

#include "ProceduralGenerationAlgorithms.h"

#include <QRandomGenerator>
#include <QDebug>

#include <random>

SimpleRandomWalkDungeonGenerator::SimpleRandomWalkDungeonGenerator() :
    m_startPosition(QPoint(0, 0)),
    m_iterations(30),
    m_walkLenght(30),
    m_startRandomlyEachIteration(false),

    m_corridorLenght(30),
    m_corridorCount(10),
    m_roomPercent(0.8f) {

}

QSet<QPoint> SimpleRandomWalkDungeonGenerator::generateFloorPositions() {
    /*QPoint currentPosition = m_startPosition;
    QSet<QPoint> floorPositions;
    for (int i = 0; i < m_iterations; i++) {
        QSet<QPoint> path = ProceduralGenerationAlgorithms::simpleRandomWalk(currentPosition, m_walkLenght);
        floorPositions.unite(path);
        if (m_startRandomlyEachIteration) {
            currentPosition = QList<QPoint>(floorPositions.begin(), floorPositions.end()).at(QRandomGenerator::global()->bounded(0, floorPositions.size()));
        }
    }*/

    QSet<QPoint> floorPositions;
    QSet<QPoint> potentialRoomPositions;

    QList<QSet<QPoint>> corridors = createCorridors(floorPositions, potentialRoomPositions);

    QSet<QPoint> roomPositions = createRooms(potentialRoomPositions);

    QList<QPoint> deadEnds = findAllDeadEnds(floorPositions);

    createRoomAtDeadEnd(deadEnds, roomPositions);

    floorPositions.unite(roomPositions);

    for (int i = 0; i < corridors.size(); i++) {
        corridors[i] = increaseCorridorSizeByOne(corridors.at(i));
        floorPositions.unite(corridors.at(i));
    }

    return floorPositions;
}

QSet<QPoint> SimpleRandomWalkDungeonGenerator::runRandomWalk(QPoint position) {
    QPoint currentPosition = position;
    QSet<QPoint> floorPositions;
    for (int i = 0; i < m_iterations; i++) {
        QSet<QPoint> path = ProceduralGenerationAlgorithms::simpleRandomWalk(currentPosition, m_walkLenght);
        floorPositions.unite(path);
        if (m_startRandomlyEachIteration) {
            currentPosition = QList<QPoint>(floorPositions.begin(), floorPositions.end()).at(QRandomGenerator::global()->bounded(0, floorPositions.size()));
        }
    }

    return floorPositions;
}

QSet<QPoint> SimpleRandomWalkDungeonGenerator::generateWallPositions(QSet<QPoint> floorPositions) {
    QList<QPoint> directionList = Direction2D::cardinalDirectionList;
    QSet<QPoint> wallPositions;
    for (const QPoint &position : floorPositions) {
        for (const QPoint &direction : directionList) {
            QPoint neighbourPosition = position + direction;
            if (floorPositions.contains(neighbourPosition) == false) {
                wallPositions.insert(neighbourPosition);
            }
        }
    }
    return wallPositions;
}

QList<QSet<QPoint>> SimpleRandomWalkDungeonGenerator::createCorridors(QSet<QPoint>& floorPositions, QSet<QPoint>& potentialRoomPositions) {
    QPoint currentPosition = m_startPosition;
    potentialRoomPositions.insert(currentPosition);
    QList<QSet<QPoint>> corridors;
    for (int i = 0; i < m_corridorCount; i++) {
        QSet<QPoint> corridor = ProceduralGenerationAlgorithms::randomWalkCorridor(currentPosition, m_corridorLenght);
        corridors.append(corridor);
        //currentPosition = QList<QPoint>(corridor.begin(), corridor.end()).at(corridor.count() - 1);
        currentPosition = corridor.values().at(corridor.count() - 1);
        potentialRoomPositions.insert(currentPosition);
        floorPositions.unite(corridor);
    }
    return corridors;
}

QSet<QPoint> SimpleRandomWalkDungeonGenerator::createRooms(QSet<QPoint> potentialRoomPositions) {
    QSet<QPoint> roomPositions;
    int roomToCreateCount = std::round(potentialRoomPositions.count() * m_roomPercent);

    QList<QPoint> shufflePositions = potentialRoomPositions.values();

    QList<QPoint> roomToCreate;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shufflePositions.begin(), shufflePositions.end(), g);

    for (int i = 0; i < roomToCreateCount && i < shufflePositions.size(); i++) {
        roomToCreate.append(shufflePositions.at(i));
    }

    for (const QPoint roomPosition : roomToCreate) {
        QSet<QPoint> roomFloor = runRandomWalk(roomPosition);
        roomPositions.unite(roomFloor);
    }

    return roomPositions;
}

QList<QPoint> SimpleRandomWalkDungeonGenerator::findAllDeadEnds(QSet<QPoint> floorPosition) {
    QList<QPoint> deadEnds;
    for (const QPoint& position : floorPosition) {
        int neighbour = 0;
        for (const QPoint& direction : Direction2D::cardinalDirectionList) {
            if (floorPosition.contains(position + direction)) {
                neighbour++;
            }
        }
        if (neighbour == 1) {
            deadEnds.append(position);
        }
    }
    return deadEnds;
}

void SimpleRandomWalkDungeonGenerator::createRoomAtDeadEnd(QList<QPoint> deadEnds, QSet<QPoint>& roomFloors) {
    for (const QPoint& position : deadEnds) {
        if (roomFloors.contains(position) == false) {
            QSet<QPoint> room = runRandomWalk(position);
            roomFloors.unite(room);
        }
    }
}

QSet<QPoint> SimpleRandomWalkDungeonGenerator::increaseCorridorSizeByOne(QSet<QPoint> corridor) {
    QSet<QPoint> newCorridor;
    QPoint previewDirection = QPoint(0, 0);
    for (int i = 1; i < corridor.count(); i++) {
        QPoint directionFromCell = corridor.values().at(i) - corridor.values().at(i - 1);
        if (previewDirection != QPoint(0, 0) && directionFromCell != previewDirection) {
            for (int x = -1; x < 2; x++) {
                for (int y = -1; y < 2; y++) {
                    newCorridor.insert(corridor.values().at(i - 1) + QPoint(x, y));
                }
            }
            previewDirection = directionFromCell;
        } else {
            QPoint newCorridorTileOffset = getDirection90From(directionFromCell);
            newCorridor.insert(corridor.values().at(i - 1));
            newCorridor.insert(corridor.values().at(i - 1) + newCorridorTileOffset);
        }
    }
    return newCorridor;
}

QPoint SimpleRandomWalkDungeonGenerator::getDirection90From(QPoint direction) {
    if (direction == QPoint(0, 1)) {
        return QPoint(1, 0);
    }
    if (direction == QPoint(1, 0)) {
        return QPoint(0, -1);
    }
    if (direction == QPoint(0, -1)) {
        return QPoint(-1, 0);
    }
    if (direction == QPoint(-1, 0)) {
        return QPoint(0, 1);
    }
    return QPoint(0, 0);
}
