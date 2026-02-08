#include "Game.h"

#include "widget.h"
#include "Map.h"

#include "Engine/Inputs/InputManager.h"
#include "Engine/Network/Packets/PlayerPosPacket.h"
#include "Engine/Network/Packets/PickKeyPacket.h"

#include <QDebug>

Game::Game() : m_currentMap(nullptr), m_playerName(""), m_pauseMenu(false), m_playerKeyCount(0), m_keyCount(0), m_lives(3), m_deltaTime(0) {
    const int numCharacters = 4;

    playerSprites.resize(numCharacters);

    for (int i = 0; i < numCharacters; ++i) {
        playerSprites[i][Direction::UP] = {
            QPixmap(QString(":/textures/players/player_%1_up_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_up_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_up_2.png").arg(i))
        };

        playerSprites[i][Direction::DOWN] = {
            QPixmap(QString(":/textures/players/player_%1_down_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_down_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_down_2.png").arg(i))
        };

        playerSprites[i][Direction::RIGHT] = {
            QPixmap(QString(":/textures/players/player_%1_right_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_right_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_right_2.png").arg(i))
        };

        playerSprites[i][Direction::LEFT] = {
            QPixmap(QString(":/textures/players/player_%1_left_0.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_left_1.png").arg(i)),
            QPixmap(QString(":/textures/players/player_%1_left_2.png").arg(i))
        };
    }

    QVector<QPixmap> collectable_textures = {
        QPixmap(":/textures/collectables/key.png"),                 //0
        QPixmap(":/textures/collectables/door.png")                 //1
    };

    QVector<QPixmap> setTextures_1 = {
        QPixmap(":/textures/maps/grass_1.png"),                     //0

        QPixmap(":/textures/maps/grass_top_1.png"),                 //1
        QPixmap(":/textures/maps/grass_right_1.png"),               //2
        QPixmap(":/textures/maps/grass_bottom_1.png"),              //3
        QPixmap(":/textures/maps/grass_right_bottom_1.png"),        //4
        QPixmap(":/textures/maps/grass_right_top_1.png"),           //5
        QPixmap(":/textures/maps/grass_left_top_1.png"),            //6
        QPixmap(":/textures/maps/grass_left_bottom_1.png"),         //7
        QPixmap(":/textures/maps/grass_left.png"),                  //8

        QPixmap(":/textures/maps/dirt.png"),                        //9

        QPixmap(":/textures/maps/grass_left_bottom_corner.png"),    //10
        QPixmap(":/textures/maps/grass_right_bottom_corner.png"),   //11
        QPixmap(":/textures/maps/grass_right_top_corner.png"),      //12
        QPixmap(":/textures/maps/grass_left_top_corner.png"),       //13

        QPixmap(":/textures/maps/water_top.png"),                   //14
        QPixmap(":/textures/maps/water_right.png"),                 //15
        QPixmap(":/textures/maps/water_bottom.png"),                //16
        QPixmap(":/textures/maps/water_right_bottom.png"),          //17
        QPixmap(":/textures/maps/water_right_top.png"),             //18
        QPixmap(":/textures/maps/water_left_top.png"),              //19
        QPixmap(":/textures/maps/water_left_bottom.png"),           //20
        QPixmap(":/textures/maps/water_left.png"),                  //21

        QPixmap(":/textures/maps/water.png")                        //22
    };

    QVector<QPixmap> setTextures_2 = {
        QPixmap(":/textures/maps/grass_2_full_1.png"),              //0

        QPixmap(":/textures/maps/grass_2_top.png"),                 //1
        QPixmap(":/textures/maps/grass_2_right.png"),               //2
        QPixmap(":/textures/maps/grass_2_bottom.png"),              //3
        QPixmap(":/textures/maps/grass_2_right_bottom.png"),        //4
        QPixmap(":/textures/maps/grass_2_right_top.png"),           //5
        QPixmap(":/textures/maps/grass_2_left_top.png"),            //6
        QPixmap(":/textures/maps/grass_2_left_bottom.png"),         //7
        QPixmap(":/textures/maps/grass_2_left.png"),                //8

        QPixmap(":/textures/maps/grass_2_full_2.png")               //9
    };

    QVector<QPixmap> rogue_like_textures = {
        QPixmap(":/textures/maps/brick.png"),                       //0
        QPixmap(":/textures/maps/black.png"),                       //1

        QPixmap(":/textures/maps/dungeon_ground.png"),              //2
        QPixmap(":/textures/maps/dungeon_top.png"),                 //3
        QPixmap(":/textures/maps/dungeon_bottom.png"),              //4
        QPixmap(":/textures/maps/dungeon_left.png"),                //5
        QPixmap(":/textures/maps/dungeon_right.png"),               //6
        QPixmap(":/textures/maps/dungeon_bottom_left.png"),         //7
        QPixmap(":/textures/maps/dungeon_bottom_right.png"),        //8
        QPixmap(":/textures/maps/dungeon_top_left.png"),            //9
        QPixmap(":/textures/maps/dungeon_top_right.png"),           //10
        QPixmap(":/textures/maps/grass_1.png"),                     //11
        QPixmap(":/textures/maps/dirt.png")                         //12
    };

    QMap<TrapType, QVector<QPixmap>> trap_textures = {
        {
            TrapType::TRAP_1,
            {
                QPixmap(":/textures/traps/trap_0_0.png"),
                QPixmap(":/textures/traps/trap_0_1.png")
            }
        },
        {
            TrapType::TRAP_2,
            {
                QPixmap(":/textures/traps/trap_1_0.png"),
                QPixmap(":/textures/traps/trap_1_1.png")
            }
        },
        {
            TrapType::TRAP_3,
            {
                QPixmap(":/textures/traps/trap_2_0.png"),
                QPixmap(":/textures/traps/trap_2_1.png")
            }
        },
        {
            TrapType::TRAP_4,
            {
                QPixmap(":/textures/traps/trap_3_0.png"),
                QPixmap(":/textures/traps/trap_3_1.png")
            }
        }
    };

    QMap<DecorType, QVector<QPixmap>> decor_textures = {
        {
            DecorType::JAR_1,
            {
                QPixmap(":/textures/decors/jar_0_0.png"),
                QPixmap(":/textures/decors/jar_0_1.png")
            }
        },
        {
            DecorType::JAR_2,
            {
                QPixmap(":/textures/decors/jar_1_0.png"),
                QPixmap(":/textures/decors/jar_1_1.png")
            }
        },
        {
            DecorType::JAR_3,
            {
                QPixmap(":/textures/decors/jar_2_0.png"),
                QPixmap(":/textures/decors/jar_2_1.png")
            }
        },
        {
            DecorType::JAR_4,
            {
                QPixmap(":/textures/decors/jar_3_0.png"),
                QPixmap(":/textures/decors/jar_3_1.png")
            }
        },
        {
            DecorType::SKULL_1,
            {
                QPixmap(":/textures/decors/skull_0_0.png"),
                QPixmap(":/textures/decors/skull_0_1.png")
            }
        },
        {
            DecorType::SKULL_2,
            {
                QPixmap(":/textures/decors/skull_1_0.png"),
                QPixmap(":/textures/decors/skull_1_1.png")
            }
        },
        {
            DecorType::SKULL_3,
            {
                QPixmap(":/textures/decors/skull_2_0.png"),
                QPixmap(":/textures/decors/skull_2_1.png")
            }
        },
        {
            DecorType::SKULL_4,
            {
                QPixmap(":/textures/decors/skull_3_0.png"),
                QPixmap(":/textures/decors/skull_3_1.png")
            }
        },
        {
            DecorType::SKULL_5,
            {
                QPixmap(":/textures/decors/skull_4_0.png"),
                QPixmap(":/textures/decors/skull_4_1.png")
            }
        },
        {
            DecorType::SKULL_6,
            {
                QPixmap(":/textures/decors/skull_5_0.png"),
                QPixmap(":/textures/decors/skull_5_1.png")
            }
        },
        {
            DecorType::BONE_1,
            {
                QPixmap(":/textures/decors/bone_0_0.png"),
                QPixmap(":/textures/decors/bone_0_1.png")
            }
        },
        {
            DecorType::BONE_2,
            {
                QPixmap(":/textures/decors/bone_1_0.png"),
                QPixmap(":/textures/decors/bone_1_1.png")
            }
        },
        {
            DecorType::BONE_3,
            {
                QPixmap(":/textures/decors/bone_2_0.png"),
                QPixmap(":/textures/decors/bone_2_1.png")
            }
        },
        {
            DecorType::BONE_4,
            {
                QPixmap(":/textures/decors/bone_3_0.png"),
                QPixmap(":/textures/decors/bone_3_1.png")
            }
        },
        {
            DecorType::BONE_5,
            {
                QPixmap(":/textures/decors/bone_4_0.png"),
                QPixmap(":/textures/decors/bone_4_1.png")
            }
        },
        {
            DecorType::BONE_6,
            {
                QPixmap(":/textures/decors/bone_5_0.png"),
                QPixmap(":/textures/decors/bone_5_1.png")
            }
        },
        {
            DecorType::CANDLE_1,
            {
                QPixmap(":/textures/decors/candle_0_0.png"),
                QPixmap(":/textures/decors/candle_0_1.png")
            }
        },
        {
            DecorType::CANDLE_2,
            {
                QPixmap(":/textures/decors/candle_1_0.png"),
                QPixmap(":/textures/decors/candle_1_1.png")
            }
        },
        {
            DecorType::CANDLE_3,
            {
                QPixmap(":/textures/decors/candle_2_0.png"),
                QPixmap(":/textures/decors/candle_2_1.png")
            }
        },
        {
            DecorType::CANDLE_4,
            {
                QPixmap(":/textures/decors/candle_3_0.png"),
                QPixmap(":/textures/decors/candle_3_1.png")
            }
        }
    };

    m_maps.insert("Map 1", { ":/levels/level1.txt", setTextures_1, collectable_textures, trap_textures, decor_textures, false});
    m_maps.insert("Map 2", { ":/levels/level2.txt", setTextures_2, collectable_textures, trap_textures, decor_textures, false});
    m_maps.insert("Procedural", { "", rogue_like_textures, collectable_textures, trap_textures, decor_textures, true});

    m_miniMap = new MiniMap();

    Widget::sceneData.scene->addItem(m_miniMap);

    connect(&m_updateTimer, &QTimer::timeout, this, &Game::update);
    m_updateTimer.start(16);

    connect(&m_updateMapTimer, &QTimer::timeout, this, &Game::updateMap);
    m_updateMapTimer.start(1000);

    m_timer.start();
}

Game::~Game() {

}

void Game::closePauseMenu() {
    m_pauseMenu = false;
    Widget::sceneData.menuManager->closeMenu();
}

void Game::update() {
    qint64 elapsed = m_timer.elapsed();
    m_deltaTime = elapsed / 1000.0f;
    m_timer.restart();

    if (InputManager::instance().isKeyPressed(Qt::Key_Escape)) {
        m_pauseMenu = true;
        Widget::sceneData.menuManager->switchMenu("PauseMenu");
    }

    if (m_currentMap && !m_pauseMenu) {
        m_currentMap->update();

        if (m_currentPlayer) {
            int moveX = 0;
            int moveY = 0;

            if (m_currentMap->isDammageTaken(m_currentPlayer->getPosition().toPoint())) {
                m_miniMap->loseLife();
                m_lives--;

                if (m_lives <= 0) {
                    unloadMap();
                    Widget::sceneData.menuManager->switchMenu("MainMenu");
                }

                Widget::sceneData.soundManager->playSound("failing");
                m_currentPlayer->setPosition(m_currentMap->getPlayerStartPosition());
                centerCameraOnPlayer();
            }

            if (InputManager::instance().isKeyPressed(Qt::Key_Z)) moveY = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_Q)) moveX = -1;
            if (InputManager::instance().isKeyPressed(Qt::Key_S)) moveY = 1;
            if (InputManager::instance().isKeyPressed(Qt::Key_D)) moveX = 1;

            if (moveX != 0 || moveY != 0) {
                QPointF direction(moveX, moveY);
                double magnitude = std::sqrt(direction.x() * direction.x() + direction.y() * direction.y());

                if (magnitude > 0) {
                    direction /= magnitude;
                } else {
                    direction = QPointF(0, 0);
                }

                QPointF newPos = m_currentPlayer->getPosition();
                QPointF deltaMove = direction * 10.0 * m_deltaTime;

                QPair<bool, bool> moved = m_currentMap->canMoveTo(newPos + deltaMove);

                if (moved.first && moved.second) {
                    newPos += deltaMove;
                } else if (moved.first) {
                    newPos.setX(newPos.x() + deltaMove.x());
                } else if (moved.second) {
                    newPos.setY(newPos.y() + deltaMove.y());
                }

                if (moved.first || moved.second) {
                    m_currentPlayer->setPosition(newPos);
                    Widget::sceneData.soundManager->playSound("walking");
                    centerCameraOnPlayer();

                    pickKey(m_currentPlayer->getPosition().toPoint());

                    if (Widget::sceneData.networkManager->getState() == NetworkManager::InGame) {
                        PickKeyPacket pickKeyPacket(m_currentPlayer->getPosition().toPoint());
                        if (Widget::sceneData.networkManager->getRole() == NetworkManager::Server) {
                            Widget::sceneData.networkManager->sendToAll(pickKeyPacket);
                        } else if (Widget::sceneData.networkManager->getRole() == NetworkManager::Client) {
                            Widget::sceneData.networkManager->sendPacketToServer(pickKeyPacket);
                        }
                    }

                    if (m_currentMap->isDoor(m_currentPlayer->getPosition().toPoint())) {
                        if (m_playerKeyCount == m_keyCount) {
                            unloadMap();
                            Widget::sceneData.soundManager->playSound("winning");
                            Widget::sceneData.menuManager->switchMenu("MainMenu");
                        }
                    }

                    Widget::sceneData.menuManager->resizeMenus();

                    if (m_miniMap) {
                        m_miniMap->updateMiniMap(m_currentPlayer->getPosition().toPoint());
                    }

                    if (Widget::sceneData.networkManager->getState() == NetworkManager::InGame) {
                        PlayerPosPacket playerPosPacket(m_playerName, m_currentPlayer->getPosition());
                        if (Widget::sceneData.networkManager->getRole() == NetworkManager::Server) {
                            Widget::sceneData.networkManager->sendToAll(playerPosPacket);
                        } else if (Widget::sceneData.networkManager->getRole() == NetworkManager::Client) {
                            Widget::sceneData.networkManager->sendPacketToServer(playerPosPacket);
                        }
                    }
                }
            }
        }
    }
}

void Game::pickKey(const QPoint& position) {
    if (m_currentMap->isKey(position)) {
        m_miniMap->loadMap(m_currentMap->getCollisionData(), m_currentMap->getTreasureData(), m_currentMap->getBossPosition());
        m_playerKeyCount++;
        Widget::sceneData.soundManager->playSound("collect");
        m_miniMap->collectKey();
    }
}

void Game::updateMap() {
    if (m_currentMap) {
        m_currentMap->updateMap();
    }
}

void Game::setPlayers(const QVector<QString>& names) {
    for (int i = 0; i < names.size(); i++) {
        m_players[names[i]] = new Player(m_currentMap->getPlayerStartPosition().x(), m_currentMap->getPlayerStartPosition().y(), m_currentMap->getCellWidth(), m_currentMap->getCellHeight());
        m_players[names[i]]->setPlayerTextures(playerSprites[i]);
        Widget::sceneData.scene->addItem(m_players[names[i]]);

        if (names[i] == m_playerName) {
            m_currentPlayer = m_players[names[i]];
            centerCameraOnPlayer();
            m_miniMap->updateMiniMap(m_currentMap->getPlayerStartPosition());
        }
    }

    Widget::sceneData.menuManager->resizeMenus();
}

void Game::setPlayerName(const QString& playerName) {
    m_playerName = playerName;
}

void Game::setPlayerPos(const QString& playerName, QPointF position) {
    if (!m_players.contains(playerName)) {
        qWarning() << "Player not found:" << playerName;
        return;
    }

    if (playerName != m_playerName) {
        if (m_players[playerName]) {
            m_players[playerName]->setPosition(position);
        }
    }
}

void Game::loadMap(const QString& name) {
    closePauseMenu();
    m_currentMap = new Map(m_maps[name]);
    m_currentMap->loadLevel();

    m_keyCount = m_currentMap->getTreasureData().size();

    Widget::sceneData.scene->addItem(m_currentMap);

    m_miniMap->loadMap(m_currentMap->getCollisionData(), m_currentMap->getTreasureData(), m_currentMap->getBossPosition());
    m_miniMap->loadHUD(m_lives, m_keyCount);

    Widget::sceneData.scene->setSceneRect(m_currentMap->boundingRect());
}

void Game::loadMap (const QString& name,
                    const QVector<QVector<int>>& tileData,
                    const QVector<QVector<int>>& collisionData,
                    const QVector<TrapInfo>& trapData,
                    const QVector<DecorInfo>& decorData,
                    const QVector<QPoint>& treasureData,
                    const QPoint& bossPosition,
                    const QPoint& playerStart) {
    closePauseMenu();
    m_currentMap = new Map(m_maps[name]);
    m_currentMap->loadLevel(tileData, collisionData, trapData, decorData, treasureData, bossPosition, playerStart);

    m_keyCount = m_currentMap->getTreasureData().size();

    Widget::sceneData.scene->addItem(m_currentMap);

    m_miniMap->loadMap(m_currentMap->getCollisionData(), m_currentMap->getTreasureData(), m_currentMap->getBossPosition());
    m_miniMap->loadHUD(m_lives, m_keyCount);

    Widget::sceneData.scene->setSceneRect(QRect(0, 0, m_currentMap->boundingRect().x(), m_currentMap->boundingRect().y()));
}

void Game::removePlayer(const QString& name) {
    Player* player = m_players.take(name);
    if (player) {
        Widget::sceneData.scene->removeItem(player);
    }
    m_players.remove(name);
}

void Game::unloadMap() {
    if (m_currentMap) {
        Widget::sceneData.scene->removeItem(m_currentMap);
        m_currentMap->unloadLevel();
    }

    m_miniMap->unloadMap();
    m_miniMap->unloadHUD();

    for (const QString& name : m_players.keys()) {
        Widget::sceneData.scene->removeItem(m_players[name]);
    }

    m_players.clear();

    Widget::sceneData.networkManager->resetNetwork();

    Widget::sceneData.scene->setSceneRect(QRect(0, 0, Widget::sceneData.width, Widget::sceneData.height));
    Widget::sceneData.view->centerOn(0, 0);
    Widget::sceneData.menuManager->resizeMenus();
}

void Game::centerCameraOnPlayer() {
    if (m_currentMap) {
        if (m_currentPlayer) {
            Widget::sceneData.view->centerOn(m_currentPlayer);
        }
    }
}
