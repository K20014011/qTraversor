#include "MapDataPacket.h"

#include <QDataStream>
#include <QIODevice>
#include <QDebug>

MapDataPacket::MapDataPacket() :
    m_name(""),
    m_playerNames({}),
    m_tileData({{}}),
    m_collisionData({{}}),
    m_trapData({}),
    m_decorData({}),
    m_treasureData({}),
    m_bossPosition(QPoint(0, 0)),
    m_playerStart(QPoint(0, 0)),
    m_cols(m_tileData.size()),
    m_rows(m_tileData[0].size())
{}

MapDataPacket::MapDataPacket(
    const QString& name,
    const QVector<QString>& playerNames,
    const QVector<QVector<int>>& tileData,
    const QVector<QVector<int>>& collisionData,
    const QVector<TrapInfo>& trapData,
    const QVector<DecorInfo>& decorData,
    const QVector<QPoint>& treasureData,
    const QPoint& bossPosition,
    const QPoint& playerStart) :

    m_name(name),
    m_playerNames(playerNames),
    m_tileData(tileData),
    m_collisionData(collisionData),
    m_trapData(trapData),
    m_decorData(decorData),
    m_treasureData(treasureData),
    m_bossPosition(bossPosition),
    m_playerStart(playerStart),
    m_cols(tileData.size()),
    m_rows(tileData[0].size())
{}

QByteArray MapDataPacket::serialize() const {
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    stream.setByteOrder(QDataStream::LittleEndian);

    stream << static_cast<quint8>(getType())
           << m_name;

    if (m_playerNames.size() < 0) {
        qWarning() << "Erreur : Nombre de joueurs négatif détecté !";
        return QByteArray();
    }

    stream << m_playerNames.size();
    for (const QString& playerName : std::as_const(m_playerNames)) {
        stream << playerName;
    }

    if (m_cols <= 0 || m_rows <= 0) {
        qWarning() << "Erreur : Dimensions invalides lors de la sérialisation. Cols:" << m_cols << " Rows:" << m_rows;
        return QByteArray();
    }

    stream << m_cols << m_rows;

    for (int j = 0; j < m_rows; ++j) {
        for (int i = 0; i < m_cols; ++i) {
            stream << m_tileData[j][i];
        }
    }

    for (int j = 0; j < m_rows; ++j) {
        for (int i = 0; i < m_cols; ++i) {
            stream << m_collisionData[j][i];
        }
    }

    qDebug() << m_cols << " - " << m_rows;

    stream << m_bossPosition.x() << m_bossPosition.y();
    stream << m_playerStart.x() << m_playerStart.y();

    if (m_trapData.size() < 0) {
        qWarning() << "Erreur : Nombre de pièges négatif détecté !";
        return QByteArray();
    }

    stream << m_trapData.size();
    for (const TrapInfo& trap : std::as_const(m_trapData)) {
        stream << trap.x << trap.y << trap.type;
    }

    if (m_decorData.size() < 0) {
        qWarning() << "Erreur : Nombre de décors négatif détecté !";
        return QByteArray();
    }

    stream << m_decorData.size();
    for (const DecorInfo& decor : std::as_const(m_decorData)) {
        stream << decor.x << decor.y << decor.type;
    }

    if (m_treasureData.size() < 0) {
        qWarning() << "Erreur : Nombre de trésors négatif détecté !";
        return QByteArray();
    }

    stream << m_treasureData.size();
    for (const QPoint& position : std::as_const(m_treasureData)) {
        stream << position.x() << position.y();
    }

    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur : Problème rencontré lors de la sérialisation.";
        return QByteArray();
    }

    return data;
}


bool MapDataPacket::deserialize(const QByteArray &data) {
    QDataStream stream(data);
    stream.setByteOrder(QDataStream::LittleEndian);
    quint8 type;

    if (data.size() < sizeof(type)) {
        qWarning() << "Erreur : paquet trop petit pour contenir un type valide.";
        return false;
    }

    stream >> type;

    if (type != static_cast<quint8>(getType())) {
        qWarning() << "Erreur : mauvais type de paquet reçu pour MapDataPacket. Attendu:"
                   << static_cast<quint8>(getType()) << ", Reçu:" << type;
        return false;
    }

    stream >> m_name;

    qsizetype count;
    stream >> count;

    if (count < 0) {
        qWarning() << "Erreur : Nombre négatif de joueurs détecté !";
        return false;
    }

    m_playerNames.clear();
    m_playerNames.reserve(count);
    for (qsizetype i = 0; i < count; ++i) {
        QString playerName;
        stream >> playerName;
        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des noms des joueurs.";
            return false;
        }
        m_playerNames.append(playerName);
    }

    qDebug() << m_playerNames;

    stream >> m_cols >> m_rows;

    if (m_cols <= 0 || m_rows <= 0) {
        qWarning() << "Erreur : Dimensions invalides (" << m_cols << "x" << m_rows << ")";
        return false;
    }

    m_tileData.clear();
    m_collisionData.clear();

    for (int i = 0; i < m_cols; ++i) {
        QVector<int> row;
        for (int j = 0; j < m_rows; ++j) {
            int value;
            stream >> value;
            row.append(value);
        }
        m_tileData.append(row);
    }

    for (int i = 0; i < m_cols; ++i) {
        QVector<int> row;
        for (int j = 0; j < m_rows; ++j) {
            int value;
            stream >> value;
            row.append(value);
        }
        m_collisionData.append(row);
    }

    qDebug() << m_cols << " - " << m_rows;

    int bossX, bossY;
    stream >> bossX >> bossY;
    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur lors de la lecture de la position du boss.";
        return false;
    }
    m_bossPosition = QPoint(bossX, bossY);

    int playerStartX, playerStartY;
    stream >> playerStartX >> playerStartY;
    if (stream.status() != QDataStream::Ok) {
        qWarning() << "Erreur lors de la lecture de la position de départ du joueur.";
        return false;
    }
    m_playerStart = QPoint(playerStartX, playerStartY);

    qsizetype trapCount = 0;
    stream >> trapCount;

    if (trapCount < 0) {
        qWarning() << "Erreur : Nombre négatif de pièges détecté !";
        return false;
    }

    m_trapData.clear();
    m_trapData.reserve(trapCount);
    for (qsizetype i = 0; i < trapCount; i++) {
        int x, y;
        TrapType type;
        stream >> x >> y >> type;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des pièges.";
            return false;
        }

        m_trapData.append({x, y, type});
    }

    qsizetype decorCount = 0;
    stream >> decorCount;

    if (decorCount < 0) {
        qWarning() << "Erreur : Nombre négatif de décors détecté !";
        return false;
    }

    m_decorData.clear();
    m_decorData.reserve(decorCount);
    for (qsizetype i = 0; i < decorCount; i++) {
        int x, y;
        DecorType type;
        stream >> x >> y >> type;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des décors.";
            return false;
        }

        m_decorData.append({x, y, type});
    }

    qsizetype treasureCount = 0;
    stream >> treasureCount;

    if (treasureCount < 0) {
        qWarning() << "Erreur : Nombre négatif de trésors détecté !";
        return false;
    }

    m_treasureData.clear();
    m_treasureData.reserve(treasureCount);
    for (qsizetype i = 0; i < treasureCount; i++) {
        int x, y;
        stream >> x >> y;

        if (stream.status() != QDataStream::Ok) {
            qWarning() << "Erreur lors de la lecture des trésors.";
            return false;
        }

        m_treasureData.append(QPoint(x, y));
    }

    return true;
}
