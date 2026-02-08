#ifndef PICKKEYPACKET_H
#define PICKKEYPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>
#include <QPoint>

class PickKeyPacket : public Packet
{
public:
    PickKeyPacket(const QPoint& position = QPoint(0, 0)) : m_position(position) {}

    Type getType() const override { return Packet::Type::PickKey; }

    const QPoint& getPosition() { return m_position; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType());
        stream << m_position;

        return data;
    }

    bool deserialize(const QByteArray &data) override {
        QDataStream stream(data);
        quint8 type;
        stream >> type;
        stream >> m_position;

        if (type != static_cast<quint8>(getType())) {
            qWarning() << "Erreur : mauvais type de paquet reçu pour PickKeyPacket. Attendu:"
                       << static_cast<quint8>(getType()) << ", Reçu:" << type;
            return false;
        }

        return true;
    }

private:
    QPoint m_position;
};

#endif // PICKKEYPACKET_H
