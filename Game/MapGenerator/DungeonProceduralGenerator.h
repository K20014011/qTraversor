#ifndef DUNGEONPROCEDURALGENERATOR_H
#define DUNGEONPROCEDURALGENERATOR_H

#include <QSet>
#include <QPoint>
#include <QList>
#include <QVector>
#include <QRect>
#include <QPixmap>

#include "Game/Trap.h"
#include "Game/Decor.h"

struct BSPNode {
    QRect room;
    BSPNode* left = nullptr;
    BSPNode* right = nullptr;
};

class DungeonProceduralGenerator {
public:
    DungeonProceduralGenerator();

    void generateDungeon();

    const QVector<QVector<int>>& getTileData();
    const QVector<QVector<int>>& getCollisionData();
    const QVector<QVector<int>>& getItemData();

    const QVector<TrapInfo>& getTrapData();
    const QVector<DecorInfo>& getDecorData();
    const QVector<QPoint>& getTreasureData();

    const QPoint& getStartPosition();
    const QPoint& getBossPosition();

private:
    void splitBSP(BSPNode* node, int minSize, QVector<BSPNode*>& leaves);

    QSet<QPoint> createRoomsRandomly(QVector<QRect> rooms);
    QSet<QPoint> connectRooms(const QVector<QPoint>& roomCenters);
    QPoint findClosestPointTo(QPoint roomCenter, const QVector<QPoint>& roomCenters);
    QPair<QPair<QList<QPoint>, QList<QString>>, QPair<QList<QPoint>, QList<QString>>> generateWalls(QSet<QPoint> floorPositions);
    QSet<QPoint> runRandomWalk(QPoint position);
    QPair<QList<QPoint>, QList<QString>> createBasicWall(QSet<QPoint> basicWallPosition, QSet<QPoint> floorPositions);
    QPair<QList<QPoint>, QList<QString>> createCornerWall(QSet<QPoint> cornerWallPosition, QSet<QPoint> floorPositions);
    QSet<QPoint> findWallsInDirection(QSet<QPoint> floorPositions, QList<QPoint> directionList);
    bool isPointValid(const QPoint& point) const;
    QSet<QPoint> createCorridor(QPoint first, QPoint second);
    QVector<TrapInfo> generateTraps(const QSet<QPoint>& floorPositions, qreal spawnProbability);
    QVector<DecorInfo> generateDecors(const QSet<QPoint>& floorPositions, qreal spawnProbability);

    TrapType getRandomTrapType();
    DecorType getRandomDecorType();

private:
    QPoint m_startPosition;

    int m_minRoomSize;
    int m_maxRoomSize;
    int m_minDungeonSize;
    int m_maxDungeonSize;
    int m_offset;
    int m_iterations;
    int m_walkLength;
    bool m_randomWalkRooms;
    bool m_startRandomlyEachIteration;

    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;
    QVector<QVector<int>> m_itemData;

    QVector<TrapInfo> m_trapData;
    QVector<DecorInfo> m_decorData;
    QVector<QPoint> m_treasureData;

    QPoint m_playerStartPosition;
    QPoint m_bossPosition;
};

#endif // DUNGEONPROCEDURALGENERATOR_H
