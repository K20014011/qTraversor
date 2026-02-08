#ifndef MAP_H
#define MAP_H

#include <QGraphicsItem>
#include <QString>

#include "Game/Trap.h"
#include "Game/Decor.h"

struct MapInfo {
    QString filePath;
    QVector<QPixmap> textures;
    QVector<QPixmap> collectable;
    QMap<TrapType, QVector<QPixmap>> trapTextures;
    QMap<DecorType, QVector<QPixmap>> decorTextures;
    bool procedural;
};

class Map : public QGraphicsItem {
public:
    Map(const MapInfo &infos, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    int getCellWidth() { return m_cellWidth; }
    int getCellHeight() { return m_cellHeight; }

    void loadLevel();
    void loadLevel(const QVector<QVector<int>>& tileData,
                   const QVector<QVector<int>>& collisionData,
                   const QVector<TrapInfo>& trapData,
                   const QVector<DecorInfo>& decorData,
                   const QVector<QPoint>& treasureData,
                   const QPoint& bossPosition,
                   const QPoint& playerStart);

    void unloadLevel();

    QPair<bool, bool> canMoveTo(QPointF position);

    bool isKey(const QPoint& position);
    bool isDoor(const QPoint& position);
    bool isDammageTaken(const QPoint& position);

    void updateMap();

    const QVector<QVector<int>>& getTileData() { return m_tileData; }
    const QVector<QVector<int>>& getCollisionData() { return m_collisionData; }
    const QVector<TrapInfo>& getTrapData() { return m_trapData; }
    const QVector<DecorInfo>& getDecorData() { return m_decorData; }
    const QVector<QPoint>& getTreasureData() { return m_treasureData; }
    const QPoint& getBossPosition() { return m_bossPosition; }
    const QPoint& getPlayerStartPosition() { return m_playerStartPosition; }

    const MapInfo& getMapInfos() { return m_mapInfos; }

private:
    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;
    QVector<QVector<int>> m_itemData;

    QVector<TrapInfo> m_trapData;
    QVector<DecorInfo> m_decorData;
    QVector<QPoint> m_treasureData;

    QSet<QPair<QPoint, QPoint>> connectedRooms;

    MapInfo m_mapInfos;

    QPoint m_playerStartPosition;

    int m_rows;
    int m_cols;

    float m_cellWidth;
    float m_cellHeight;

    QPoint m_bossPosition;

    int animCount;
};

#endif // MAP_H
