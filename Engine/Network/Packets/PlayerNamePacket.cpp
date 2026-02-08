#include "PlayerNamePacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

PlayerNamePacket::PlayerNamePacket(const QString &playerName)
    : m_playerName(playerName) {}

QByteArray PlayerNamePacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);

    stream << static_cast<quint8>(getType())
           << m_playerName;

    return data;
}

bool PlayerNamePacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    quint8 type;
    stream >> type;

    if (type != static_cast<quint8>(getType())) {
        qWarning() << "Erreur : mauvais type de paquet reçu pour PlayerNamePacket. Attendu:"
                   << static_cast<quint8>(getType()) << ", Reçu:" << type;
        return false;
    }

    stream >> m_playerName;

    return true;
}


QString PlayerNamePacket::getPlayerName() const
{
    return m_playerName;
}
