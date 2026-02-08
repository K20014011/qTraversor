#ifndef MAPINFOSPACKET_H
#define MAPINFOSPACKET_H

#include <QVector>
#include <QPoint>

#include "Game/Trap.h"
#include "Game/Decor.h"

#include "Engine/Network/Packet.h"

class MapDataPacket : public Packet
{
public:
    MapDataPacket();
    MapDataPacket(const QString& name,
                  const QVector<QString>& playerNames,
                  const QVector<QVector<int>>& tileData,
                  const QVector<QVector<int>>& collisionData,
                  const QVector<TrapInfo>& trapData,
                  const QVector<DecorInfo>& decorData,
                  const QVector<QPoint>& treasureData,
                  const QPoint& bossPosition,
                  const QPoint& playerStart);

    Type getType() const override { return Packet::Type::MapData; }
    QByteArray serialize() const override;
    bool deserialize(const QByteArray &data) override;

    const qreal& getCols() { return m_cols; }
    const qreal& getRows() { return m_rows; }

    const QVector<QVector<int>>& getTileData() const { return m_tileData; }
    const QVector<QVector<int>>& getCollisionData() const { return m_collisionData; }

    const QVector<TrapInfo>& getTrapData() const { return m_trapData; }
    const QVector<DecorInfo>& getDecorData() const { return m_decorData; }
    const QVector<QPoint>& getTreasureData() const { return m_treasureData; }

    QPoint getBossPosition() const { return m_bossPosition; }
    QPoint getPlayerStart() const { return m_playerStart; }

    const QString& getMapName() { return m_name; }
    const QVector<QString>& getPlayerNames() { return m_playerNames; }

private:
    QString m_name;
    QVector<QString> m_playerNames;

    QVector<QVector<int>> m_tileData;
    QVector<QVector<int>> m_collisionData;

    QVector<TrapInfo> m_trapData;
    QVector<DecorInfo> m_decorData;
    QVector<QPoint> m_treasureData;

    QPoint m_bossPosition;
    QPoint m_playerStart;

    qreal m_cols;
    qreal m_rows;
};

#endif // MAPINFOSPACKET_H
