#ifndef STARTGAMEPACKET_H
#define STARTGAMEPACKET_H

#include "Engine/Network/Packet.h"

#include <QString>
#include <QDataStream>
#include <QIODevice>
#include <QDebug>

class StartGamePacket : public Packet
{
public:
    StartGamePacket(const QString& name = "", const QVector<QString>& playerNames = {})
        : m_name(name), m_playerNames(playerNames) {}

    Type getType() const override { return Packet::Type::StartGame; }

    QByteArray serialize() const override {
        QByteArray data;
        QDataStream stream(&data, QIODevice::WriteOnly);

        stream << static_cast<quint8>(getType())
               << m_name
               << m_playerNames.size();

        for (const auto& name : m_playerNames) {
            stream << name;
        }

        qDebug() << "StartGamePacket serialized: "
                 << getType() << " - "
                 << m_name << " - "
                 << m_playerNames.size() << " - "
                 << m_playerNames;

        return data;
    }

    bool deserialize(const QByteArray &data) override {
        QDataStream stream(data);

        quint8 type;
        stream >> type;

        if (type != static_cast<quint8>(getType())) {
            qWarning() << "Erreur : mauvais type de paquet reçu pour StartGamePacket. Attendu:"
                       << static_cast<quint8>(getType()) << ", Reçu:" << type;
            return false;
        }

        stream >> m_name;
        qsizetype count;
        stream >> count;

        if (count > stream.device()->size()) {
            qWarning() << "Erreur : nombre de joueurs invalide (" << count << ")";
            return false;
        }

        m_playerNames.clear();
        for (qsizetype i = 0; i < count; ++i) {
            QString name;
            stream >> name;

            if (stream.status() != QDataStream::Ok) {
                qWarning() << "Erreur lors de la lecture du nom du joueur à l'index" << i;
                return false;
            }

            m_playerNames.append(name);
        }

        qDebug() << "StartGamePacket deserialized: "
                 << type << " - "
                 << m_name << " - "
                 << count << " - "
                 << m_playerNames;

        return true;
    }

    const QString& getMapName() const { return m_name; }
    const QVector<QString>& getPlayerNames() const { return m_playerNames; }

private:
    QString m_name;
    QVector<QString> m_playerNames;
};

#endif // STARTGAMEPACKET_H
