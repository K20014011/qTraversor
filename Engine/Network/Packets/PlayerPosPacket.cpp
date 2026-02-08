#include "PlayerPosPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

PlayerPosPacket::PlayerPosPacket(const QString& playerName, const QPointF& position)
    : playerName(playerName), position(position) {}

QByteArray PlayerPosPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << playerName
           << position.x()
           << position.y();

    return data;
}

bool PlayerPosPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 type;
    qreal x, y;

    stream >> type;

    if (type != static_cast<quint8>(getType())) {
        qWarning() << "Erreur : mauvais type de paquet reçu pour PlayerPosPacket. Attendu:"
                   << static_cast<quint8>(getType()) << ", Reçu:" << type;
        return false;
    }

    stream >> playerName >> x >> y;

    position = QPointF(x, y);
    return true;
}
