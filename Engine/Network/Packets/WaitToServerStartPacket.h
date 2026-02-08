#ifndef WAITTOSERVERSTARTPACKET_H
#define WAITTOSERVERSTARTPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>

class WaitToServerStartPacket : public Packet
{
public:
    WaitToServerStartPacket() {}

    Type getType() const override { return Packet::Type::WaitToServerStart; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType());

        return data;
    }

    bool deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 type;
        stream >> type;

        if (type != static_cast<quint8>(getType())) {
            qWarning() << "Erreur : mauvais type de paquet reçu pour WaitToServerStartPacket. Attendu:"
                       << static_cast<quint8>(getType()) << ", Reçu:" << type;
            return false;
        }

        return true;
    }
};

#endif // WAITTOSERVERSTARTPACKET_H
