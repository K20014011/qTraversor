#include "NetworkManager.h"

#include "Packets/PlayerNamePacket.h"
#include "Packets/StartGamePacket.h"
#include "Packets/PlayerPosPacket.h"
#include "Packets/MapDataPacket.h"
#include "Packets/WaitToServerStartPacket.h"
#include "Packets/PlayerDisconnectedPacket.h"
#include "Packets/PickKeyPacket.h"

#include "widget.h"

#include <QDebug>

NetworkManager::NetworkManager(QObject *parent) : QObject(parent), m_role(Client), m_state(WaitingPlayers), m_server(nullptr), m_socket(nullptr) {
}

NetworkManager::~NetworkManager() {
    if (m_role == Server && m_server) {
        m_server->close();
        delete m_server;
    }

    if (m_socket) {
        m_socket->close();
        delete m_socket;
    }

    for (QTcpSocket *client : m_playerNames.values()) {
        client->close();
        client->deleteLater();
    }
    m_playerNames.clear();
    m_usedNames.clear();
}

void NetworkManager::startServer(quint16 port) {
    if (m_role == Server) {
        m_server = new QTcpServer(this);
        if (!m_server->listen(QHostAddress::Any, port)) {
            qDebug() << "Unable to start server:" << m_server->errorString();
            return;
        }

        connect(m_server, &QTcpServer::newConnection, this, &NetworkManager::onNewConnection);
        qDebug() << "Server started on port" << port;
    }
}

void NetworkManager::joinServer(const QString &host, quint16 port, const QString &playerName) {
    if (m_role == Client) {
        m_socket = new QTcpSocket(this);
        connect(m_socket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(m_socket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        m_socket->connectToHost(host, port);

        if (m_socket->waitForConnected()) {
            qDebug() << "Connected to server" << host << "on port" << port;

            PlayerNamePacket namePacket(playerName);
            m_socket->write(namePacket.serialize());
        } else {
            qDebug() << "Failed to connect to server:" << m_socket->errorString();
        }
    }
}

void NetworkManager::setRole(Role role) {
    m_role = role;
}

void NetworkManager::onNewConnection() {
    if (m_role == Server && m_server) {
        QTcpSocket *clientSocket = m_server->nextPendingConnection();

        connect(clientSocket, &QTcpSocket::readyRead, this, &NetworkManager::onDataReceived);
        connect(clientSocket, &QTcpSocket::disconnected, this, &NetworkManager::onDisconnected);

        qDebug() << "New connection, waiting for player name...";
    }
}

void NetworkManager::onDataReceived() {
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (!senderSocket) return;

    QByteArray data = senderSocket->readAll();
    QDataStream stream(data);

    quint8 packetType;
    stream >> packetType;

    if (packetType == Packet::Type::PlayerName) {
        PlayerNamePacket namePacket;
        namePacket.deserialize(data);

        QString playerName = namePacket.getPlayerName();

        if (m_usedNames.contains(playerName)) {
            qDebug() << "Rejected duplicate name:" << playerName;
            senderSocket->disconnectFromHost();
            return;
        }

        m_playerNames[playerName] = senderSocket;
        m_usedNames.insert(playerName);

        qDebug() << "Player connected with name:" << playerName;
        emit playerConnected(senderSocket, playerName);

        emit playerCountChanged(m_playerNames.size());

        WaitToServerStartPacket waitToServerStartPacket;
        sendToClient(senderSocket, waitToServerStartPacket);
    } else if (packetType == Packet::Type::WaitToServerStart) {
        WaitToServerStartPacket waitToServerStartPacket;
        waitToServerStartPacket.deserialize(data);

        m_state = WaitServerToStart;
        emit stateChanged(m_state);

        Widget::sceneData.menuManager->switchMenu("WaitingMenu");
    } else if (packetType == Packet::Type::StartGame) {
        StartGamePacket startGamePacket;
        startGamePacket.deserialize(data);

        m_state = InGame;

        Widget::sceneData.game->loadMap(startGamePacket.getMapName());
        Widget::sceneData.game->setPlayers(startGamePacket.getPlayerNames());
    } else if (packetType == Packet::Type::MapData) {
        MapDataPacket mapDataPacket;

        if (!mapDataPacket.deserialize(data)) {
            qWarning() << "Map initialization error";
        }

        m_state = InGame;

        Widget::sceneData.game->loadMap(mapDataPacket.getMapName(), mapDataPacket.getTileData(), mapDataPacket.getCollisionData(), mapDataPacket.getTrapData(), mapDataPacket.getDecorData(), mapDataPacket.getTreasureData(), mapDataPacket.getBossPosition(), mapDataPacket.getPlayerStart());
        Widget::sceneData.game->setPlayers(mapDataPacket.getPlayerNames());
    } else if (packetType == Packet::Type::PlayerPosition) {
        PlayerPosPacket playerPosPacket;
        playerPosPacket.deserialize(data);

        Widget::sceneData.game->setPlayerPos(playerPosPacket.getPlayerName(), playerPosPacket.getPosition());

        if (m_role == Server) {
            sendToAll(playerPosPacket);
        }
    } else if (packetType == Packet::Type::PlayerDisconnected) {
        PlayerDisconnectedPacket playerDisconnectedPacket;
        playerDisconnectedPacket.deserialize(data);

        QString playerName = playerDisconnectedPacket.getName();
        m_usedNames.remove(playerName);
        m_playerNames.remove(playerName);

        Widget::sceneData.game->removePlayer(playerName);
    } else if (packetType == Packet::Type::PickKey) {
        PickKeyPacket pickKeyPacket;
        pickKeyPacket.deserialize(data);

        Widget::sceneData.game->pickKey(pickKeyPacket.getPosition());

        if (m_role == Server) {
            sendToAll(pickKeyPacket);
        }
    } else {
        qDebug() << "Invalid packet received, type:" << packetType;
    }

    emit dataReceived(senderSocket, data);
}

void NetworkManager::addServerPlayer(const QString &playerName)
{
    if (m_role != Server) {
        qDebug() << "Impossible d'ajouter un joueur serveur : ce n'est pas un serveur.";
        return;
    }

    if (m_usedNames.contains(playerName)) {
        qDebug() << "Le nom du joueur serveur est déjà utilisé :" << playerName;
        return;
    }

    m_playerNames[playerName] = nullptr;
    m_usedNames.insert(playerName);

    qDebug() << "Serveur ajouté en tant que joueur avec le nom :" << playerName;

    m_state = InGame;

    emit playerConnected(nullptr, playerName);
    emit playerCountChanged(m_playerNames.size());
    emit stateChanged(m_state);
}


void NetworkManager::onDisconnected() {
    QTcpSocket *senderSocket = qobject_cast<QTcpSocket *>(sender());
    if (!senderSocket) return;

    QString playerName = m_playerNames.key(senderSocket);
    m_usedNames.remove(playerName);
    m_playerNames.remove(playerName);

    senderSocket->deleteLater();

    qDebug() << "Player" << playerName << "disconnected";

    Widget::sceneData.game->removePlayer(playerName);

    emit playerDisconnected(senderSocket);
    emit playerCountChanged(m_playerNames.size());

    sendToAll(PlayerDisconnectedPacket(playerName));
}

void NetworkManager::sendToAll(const Packet &packet) {
    QByteArray data = packet.serialize();
    for (QTcpSocket *client : m_playerNames.values()) {
        if (client && client->state() == QAbstractSocket::ConnectedState) {
            client->write(data);
            client->flush();
        }
    }
}

void NetworkManager::sendPacketToServer(const Packet &packet) {
    if (m_role != Client || !m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        qDebug() << "Impossible d'envoyer un paquet : non connecté au serveur.";
        return;
    }

    QByteArray data = packet.serialize();
    m_socket->write(data);
    m_socket->flush();
}

void NetworkManager::sendToClient(QTcpSocket *client, const Packet &packet) {
    if (client && client->state() == QAbstractSocket::ConnectedState) {
        QByteArray data = packet.serialize();
        client->write(data);
        client->flush();
    }
}

void NetworkManager::resetNetwork() {
    qDebug() << "Resetting network...";

    if (m_role == Server) {
        if (m_server) {
            for (QTcpSocket *client : m_playerNames.values()) {
                if (client) {
                    client->disconnectFromHost();
                    client->deleteLater();
                }
            }
            m_playerNames.clear();
            m_usedNames.clear();

            m_server->close();
            delete m_server;
            m_server = nullptr;
        }
    } else if (m_role == Client) {
        if (m_socket) {
            m_socket->disconnectFromHost();
            m_socket->deleteLater();
            m_socket = nullptr;
        }
    }

    m_role = Client;
    m_state = WaitingPlayers;

    qDebug() << "Network reset complete.";
}

