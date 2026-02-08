#ifndef PACKET_H
#define PACKET_H

#include <QByteArray>
#include <QDataStream>

class Packet
{
public:
    enum Type {
        PlayerPosition = 1,
        PlayerName,
        WaitToServerStart,
        StartGame,
        MapData,
        PlayerDisconnected,
        PickKey
    };

    virtual ~Packet() = default;

    virtual Type getType() const = 0;
    virtual QByteArray serialize() const = 0;
    virtual bool deserialize(const QByteArray &data) = 0;
};

#endif // PACKET_H
