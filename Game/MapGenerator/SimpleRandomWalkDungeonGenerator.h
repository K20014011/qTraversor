#ifndef SIMPLERANDOMWALKDUNGEONGENERATOR_H
#define SIMPLERANDOMWALKDUNGEONGENERATOR_H

#include <QSet>
#include <QPoint>
#include <QList>

class SimpleRandomWalkDungeonGenerator {
public:
    SimpleRandomWalkDungeonGenerator();

    QPoint getDirection90From(QPoint direction);

    QSet<QPoint> generateFloorPositions();
    QSet<QPoint> generateWallPositions(QSet<QPoint> floorPositions);
    QSet<QPoint> runRandomWalk(QPoint position);
    QSet<QPoint> createRooms(QSet<QPoint> potentialRoomPositions);
    QSet<QPoint> increaseCorridorSizeByOne(QSet<QPoint> corridor);

    QList<QPoint> findAllDeadEnds(QSet<QPoint> floorPosition);

    QList<QSet<QPoint>> createCorridors(QSet<QPoint>& floorPositions, QSet<QPoint>& potentialRoomPositions);

    void createRoomAtDeadEnd(QList<QPoint> deadEnds, QSet<QPoint>& roomFloors);

private:
    QPoint m_startPosition;

    int m_iterations;
    int m_walkLenght;
    bool m_startRandomlyEachIteration;

    int m_corridorLenght;
    int m_corridorCount;
    float m_roomPercent;
};

#endif // SIMPLERANDOMWALKDUNGEONGENERATOR_H
