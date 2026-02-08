#ifndef PLAYERPOSPACKET_H
#define PLAYERPOSPACKET_H

#include "Engine/Network/Packet.h"

#include <QPointF>
#include <QString>

class PlayerPosPacket : public Packet
{
public:
    PlayerPosPacket(const QString& playerName = "", const QPointF& position = QPointF(0, 0));

    Type getType() const override { return PlayerPosition; }
    QByteArray serialize() const override;
    bool deserialize(const QByteArray &data) override;

    QString getPlayerName() const { return playerName; }
    QPointF getPosition() const { return position; }

private:
    QString playerName;
    QPointF position;
};

#endif // PLAYERPOSPACKET_H
