#ifndef PLAYERDISCONNECTEDPACKET_H
#define PLAYERDISCONNECTEDPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>

class PlayerDisconnectedPacket : public Packet
{
public:
    PlayerDisconnectedPacket(const QString& name = "") : m_name(name) {}

    Type getType() const override { return Packet::Type::PlayerDisconnected; }

    const QString& getName() { return m_name; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType());
        stream << m_name;

        return data;
    }

    bool deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 type;
        stream >> type;
        stream >> m_name;

        if (type != static_cast<quint8>(getType())) {
            qWarning() << "Erreur : mauvais type de paquet reçu pour PlayerDisconnectedPacket. Attendu:"
                       << static_cast<quint8>(getType()) << ", Reçu:" << type;
            return false;
        }

        return true;
    }

private:
    QString m_name;
};

#endif // PLAYERDISCONNECTEDPACKET_H
