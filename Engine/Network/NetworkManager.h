#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QHostAddress>
#include <QMap>
#include <QSet>

#include "Packet.h"

class NetworkManager : public QObject
{
    Q_OBJECT

public:
    enum Role { Server, Client };
    enum State { WaitingPlayers, WaitServerToStart, InGame };

    explicit NetworkManager(QObject *parent = nullptr);
    ~NetworkManager();

    void startServer(quint16 port);
    void joinServer(const QString &host, quint16 port, const QString &playerName);
    void setRole(Role role);
    void sendToAll(const Packet &packet);
    void sendToClient(QTcpSocket *client, const Packet &packet);
    void sendPacketToServer(const Packet &packet);

    void addServerPlayer(const QString &playerName);

    void resetNetwork();

    const QVector<QString> getPlayerNames() { return m_playerNames.keys(); }

    const State& getState() { return m_state; }
    const Role& getRole() { return m_role; }

signals:
    void playerConnected(QTcpSocket *client, const QString &name);
    void playerDisconnected(QTcpSocket *client);
    void dataReceived(QTcpSocket *client, const QByteArray &data);

    void stateChanged(State state);
    void playerCountChanged(int playerCount);

private slots:
    void onNewConnection();
    void onDataReceived();
    void onDisconnected();

private:
    Role m_role;
    State m_state;
    QTcpServer *m_server;
    QTcpSocket *m_socket;
    QMap<QString, QTcpSocket*> m_playerNames;
    QSet<QString> m_usedNames;
};

#endif // NETWORKMANAGER_H
