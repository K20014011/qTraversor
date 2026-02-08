#include "Map.h"

#include <QFile>
#include <QRandomGenerator>
#include <QtMath>
#include <QString>
#include <QTimer>
#include <QPainter>

#include "MapGenerator/DungeonProceduralGenerator.h"

#define NEGATIVE QPoint(-1, -1)

Map::Map(const MapInfo &infos, QGraphicsItem *parent) :
    QGraphicsItem(parent),
    m_tileData({{}}),
    m_collisionData({{}}),
    m_itemData({{}}),
    m_treasureData({{}}),
    connectedRooms({}),
    m_mapInfos(infos),
    m_playerStartPosition(QPoint(-1, -1)),
    m_rows(0),
    m_cols(0),
    m_cellWidth(64),
    m_cellHeight(64),
    m_bossPosition(QPoint(-1, -1)),
    animCount(0) {
}

QRectF Map::boundingRect() const {
    return QRectF(0, 0, m_cols * m_cellWidth, m_rows * m_cellHeight);
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::SmoothPixmapTransform, false);

    for (int row = 0; row < m_rows; ++row) {
        for (int col = 0; col < m_cols; ++col) {
            int tileIndex = m_tileData[row][col];
            if (tileIndex >= 0 && tileIndex < m_mapInfos.textures.size()) {
                painter->drawPixmap(int(col * m_cellWidth), int(row * m_cellHeight), m_cellWidth, m_cellHeight, m_mapInfos.textures[tileIndex]);
            }
        }
    }

    for (const TrapInfo& trap : m_trapData) {
        if (trap.x < m_cols && trap.y < m_rows) {
            if (m_mapInfos.trapTextures.contains(trap.type)) {
                if (!m_mapInfos.trapTextures[trap.type].isEmpty()) {
                    const QPixmap& texture = m_mapInfos.trapTextures[trap.type].at(animCount);

                    if (!texture.isNull()) {
                        painter->drawPixmap(int(trap.x * m_cellWidth), int(trap.y * m_cellHeight), m_cellWidth, m_cellHeight, texture);
                    } else {
                        qDebug() << "Erreur: Texture NULL pour le piège de type" << trap.type;
                    }
                } else {
                    qDebug() << "Erreur: Liste de textures vides" << trap.type;
                }
            } else {
                qDebug() << "Erreur: Aucune texture trouvée pour le piège de type" << trap.type;
            }
        } else {
            qDebug() << "Erreur: Position du piège hors des limites de la carte:" << trap.x << trap.y;
        }
    }

    for (const DecorInfo& decor : m_decorData) {
        if (decor.x < m_cols && decor.y < m_rows) {
            if (m_mapInfos.decorTextures.contains(decor.type)) {
                if (!m_mapInfos.decorTextures[decor.type].isEmpty()) {
                    const QPixmap& texture = m_mapInfos.decorTextures[decor.type].at(animCount);

                    if (!texture.isNull()) {
                        painter->drawPixmap(int(decor.x * m_cellWidth), int(decor.y * m_cellHeight), m_cellWidth, m_cellHeight, texture);
                    } else {
                        qDebug() << "Erreur: Texture NULL pour le piège de type" << decor.type;
                    }
                } else {
                    qDebug() << "Erreur: Liste de textures vides" << decor.type;
                }
            } else {
                qDebug() << "Erreur: Aucune texture trouvée pour le piège de type" << decor.type;
            }
        } else {
            qDebug() << "Erreur: Position du piège hors des limites de la carte:" << decor.x << decor.y;
        }
    }

    for (const QPoint& pos : m_treasureData) {
        painter->drawPixmap(int(pos.x() * m_cellWidth), int(pos.y() * m_cellHeight), m_cellWidth, m_cellHeight, m_mapInfos.collectable[0]);
    }

    if (m_bossPosition != NEGATIVE) {
        painter->drawPixmap(int(m_bossPosition.x() * m_cellWidth), int(m_bossPosition.y() * m_cellHeight), m_cellWidth, m_cellHeight, m_mapInfos.collectable[1]);
    }
}

void Map::updateMap() {
    animCount++;

    if (animCount > 1) {
        animCount = 0;
    }

    QGraphicsItem::update();
}

void Map::loadLevel() {
    if (m_mapInfos.procedural) {
        DungeonProceduralGenerator dungeonProceduralGenerator;
        dungeonProceduralGenerator.generateDungeon();

        m_tileData = dungeonProceduralGenerator.getTileData();
        m_collisionData = dungeonProceduralGenerator.getCollisionData();

        m_playerStartPosition = dungeonProceduralGenerator.getStartPosition();
        m_bossPosition = dungeonProceduralGenerator.getBossPosition();
        m_treasureData = dungeonProceduralGenerator.getTreasureData();

        m_trapData = dungeonProceduralGenerator.getTrapData();
        m_decorData = dungeonProceduralGenerator.getDecorData();

        if (!m_tileData.isEmpty() && !m_tileData[0].isEmpty()) {
            m_rows = m_tileData.size() - 1;
            m_cols = m_tileData[0].size() - 1;
        } else {
            qWarning() << "Tile data is empty, unable to set rows and cols";
        }
    } else {
        QFile file(m_mapInfos.filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning() << "Impossible d'ouvrir le fichier:" << m_mapInfos.filePath;
            return;
        }

        QTextStream in(&file);

        QString line;
        QStringList lineSplited;
        QString id;
        int col_count;

        m_tileData.clear();
        m_collisionData.clear();
        m_trapData.clear();
        m_decorData.clear();
        m_treasureData.clear();

        while (!in.atEnd()) {
            line = in.readLine().trimmed();

            if (line.isEmpty()) {
                continue;
            }

            lineSplited = line.split(" ");

            id = lineSplited.at(0);
            col_count = lineSplited.at(1).toInt();

            if (id == "-tiles") {
                m_tileData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString tilesLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &tile : tilesLine.split(',')) {
                        row.append(tile.trimmed().toInt());
                    }
                    m_tileData.append(row);
                }
            } else if (id == "-collision") {
                m_collisionData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString collisionsLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &cell : collisionsLine.split(',')) {
                        row.append(cell.trimmed().toInt());
                    }
                    m_collisionData.append(row);
                }
            } else if (id == "-items") {
                m_itemData.clear();
                for (int i = 0; i < col_count; i++) {
                    QString itemsLine = in.readLine().trimmed();
                    QVector<int> row;
                    for (const QString &cell : itemsLine.split(',')) {
                        row.append(cell.trimmed().toInt());
                    }
                    m_itemData.append(row);
                }
            } else if (id == "-spawn") {
                qreal x = lineSplited[1].toInt();
                qreal y = lineSplited[2].toInt();
                m_playerStartPosition = QPoint(x, y);
            } else if (id == "-boss") {
                qreal x = lineSplited[1].toInt();
                qreal y = lineSplited[2].toInt();
                m_bossPosition = QPoint(x, y);
            } else if (id == "-treasure") {
                qreal x = lineSplited[1].toInt();
                qreal y = lineSplited[2].toInt();
                m_treasureData.append(QPoint(x, y));
            }
        }

        file.close();

        m_rows = m_tileData.size();
        m_cols = m_tileData[0].size();
    }
}

void Map::loadLevel(const QVector<QVector<int>>& tileData,
                    const QVector<QVector<int>>& collisionData,
                    const QVector<TrapInfo>& trapData,
                    const QVector<DecorInfo>& decorData,
                    const QVector<QPoint>& treasureData,
                    const QPoint& bossPosition,
                    const QPoint& playerStart) {
    m_tileData.clear();
    m_tileData = tileData;

    m_collisionData.clear();
    m_collisionData = collisionData;

    m_trapData.clear();
    m_trapData = trapData;

    m_decorData.clear();
    m_decorData = decorData;

    m_treasureData.clear();
    m_treasureData = treasureData;

    m_rows = m_tileData.size();
    m_cols = m_tileData[0].size();

    m_bossPosition = bossPosition;

    m_playerStartPosition = playerStart;
}

void Map::unloadLevel() {
    m_tileData.clear();
    m_collisionData.clear();
    m_trapData.clear();
    m_decorData.clear();
    m_treasureData.clear();

    m_rows = 0;
    m_cols = 0;

    m_bossPosition = QPoint(-1, -1);

    m_playerStartPosition = QPoint(-1, -1);
}

QPair<bool, bool> Map::canMoveTo(QPointF position) {
    float playerLeft = position.x() * m_cellWidth + 5;
    float playerRight = position.x() * m_cellWidth + m_cellWidth - 5;
    float playerTop = position.y() * m_cellHeight + 5;
    float playerBottom = position.y() * m_cellHeight + m_cellHeight - 5;

    bool canMoveHorizontally = true;
    bool canMoveVertically = true;

    for (int y = 0; y < m_rows; ++y) {
        for (int x = 0; x < m_cols; ++x) {
            if (m_collisionData[y][x] == 1) {
                float tileLeft = x * m_cellWidth;
                float tileRight = tileLeft + m_cellWidth;
                float tileTop = y * m_cellHeight;
                float tileBottom = tileTop + m_cellHeight;

                if (playerRight > tileLeft && playerLeft < tileRight &&
                    playerBottom > tileTop && playerTop < tileBottom) {
                    canMoveHorizontally = false;
                }

                if (playerBottom > tileTop && playerTop < tileBottom &&
                    playerRight > tileLeft && playerLeft < tileRight) {
                    canMoveVertically = false;
                }
            }
        }
    }

    return QPair<bool, bool>(canMoveHorizontally, canMoveVertically);
}

bool Map::isKey(const QPoint& position) {
    if (m_treasureData.contains(position)) {
        m_treasureData.removeOne(position);
        return true;
    }

    return false;
}

bool Map::isDoor(const QPoint& position) {
    return m_bossPosition == position;
}

bool Map::isDammageTaken(const QPoint& position) {
    if (animCount == 0) {
        for (TrapInfo trap : m_trapData) {
            if (trap.x == position.x() && trap.y == position.y()) {
                return true;
            }
        }
    }
    return false;
}
