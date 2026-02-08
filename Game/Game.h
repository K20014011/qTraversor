#ifndef GAME_H
#define GAME_H

#include <QMap>
#include <QString>
#include <QSet>
#include <QTimer>
#include <QObject>
#include <QElapsedTimer>

#include "Map.h"
#include "Player.h"
#include "MiniMap.h"
#include "HUD.h"

class Game : public QObject {
    Q_OBJECT

public:
    explicit Game();
    ~Game();

    void loadMap(const QString& name);
    void loadMap(const QString& name,
                 const QVector<QVector<int>>& tileData,
                 const QVector<QVector<int>>& collisionData,
                 const QVector<TrapInfo>& trapData,
                 const QVector<DecorInfo>& decorData,
                 const QVector<QPoint>& treasureData,
                 const QPoint& bossPosition,
                 const QPoint& playerStart);
    void unloadMap();

    void setPlayerName(const QString& playerName);
    const QString& getPlayerName() { return m_playerName; }

    void setPlayers(const QVector<QString>& names);
    void setPlayerPos(const QString& playerName, QPointF position);

    void update();
    void updateMap();

    void removePlayer(const QString& name);

    void pickKey(const QPoint& position);

    Map* getCurrentMap() { return m_currentMap; }
    const MapInfo& getMapInfos(const QString& name) { return m_maps[name]; }

    void closePauseMenu();

private:
    void centerCameraOnPlayer();

    QMap<QString, MapInfo> m_maps;

    Map* m_currentMap;
    MiniMap* m_miniMap;
    HUD* m_hud;

    QString m_playerName;

    Player* m_currentPlayer;
    QMap<QString, Player*> m_players;

    bool m_pauseMenu;

    int m_playerKeyCount;
    int m_keyCount;
    int m_lives;

    float m_deltaTime;

    QTimer m_updateTimer;
    QTimer m_updateMapTimer;

    QElapsedTimer m_timer;

    QVector<QMap<Direction, QVector<QPixmap>>> playerSprites;
};

#endif // GAME_H
