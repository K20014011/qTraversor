#ifndef PLAYERNAMEPACKET_H
#define PLAYERNAMEPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>

class PlayerNamePacket : public Packet
{
public:
    PlayerNamePacket(const QString &playerName = "");

    Type getType() const override { return Packet::Type::PlayerName; }
    QByteArray serialize() const override;
    bool deserialize(const QByteArray &data) override;

    QString getPlayerName() const;

private:
    QString m_playerName;
};

#endif // PLAYERNAMEPACKET_H
