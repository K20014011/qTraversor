#include "MiniMap.h"

#include <QPainter>

#include "widget.h"

#define NEGATIVE QPoint(-1, -1)

MiniMap::MiniMap(QGraphicsItem *parent) :
    QGraphicsItem(parent),
    m_collisionData({{}}),
    m_playerPos(QPoint(-1, -1)),
    m_bossPosition(QPoint(-1, -1)),
    m_offset(20),
    m_lives(0),
    m_totalKeys(0),
    m_keysCollected(0),
    m_mapWidth(0),
    m_mapHeight(0),
    m_miniMapSize(240) {
    m_heartTexture = QPixmap(":/textures/collectables/heart.png").scaled(QRectF(0, 0, 40, 40).size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    m_keyTexture = QPixmap(":/textures/collectables/key.png").scaled(QRectF(0, 0, 40, 40).size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);

    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
    float offsetX = topLeft.x() + Widget::sceneData.width - m_miniMapSize - m_offset;
    float offsetY = topLeft.y() + m_offset;
    setPos(offsetX, offsetY);

    setZValue(100);
}

QRectF MiniMap::boundingRect() const {
    return QRectF(0, 0, m_miniMapSize, m_miniMapSize);
}

void MiniMap::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setPen(Qt::NoPen);

    float cellWidth = std::round(static_cast<float>(m_miniMapSize) / static_cast<float>(m_mapWidth + 1));
    float cellHeight = std::round(static_cast<float>(m_miniMapSize) / static_cast<float>(m_mapHeight + 1));

    for (int row = 0; row < m_mapHeight; ++row) {
        for (int col = 0; col < m_mapWidth; ++col) {
            if (m_collisionData[row][col] == 0) {
                painter->setBrush(Qt::gray);
            } else {
                painter->setBrush(Qt::black);
            }
            painter->drawRect(int(col * cellWidth), int(row * cellHeight), cellWidth, cellHeight);
        }
    }

    if (m_playerPos != NEGATIVE) {
        painter->setBrush(Qt::red);
        float playerX = m_playerPos.x() * cellWidth + cellWidth/2;
        float playerY = m_playerPos.y() * cellHeight + cellHeight/2;
        painter->drawEllipse(QPointF(playerX, playerY), cellWidth, cellHeight);
    }

    if (m_bossPosition != NEGATIVE) {
        painter->setBrush(Qt::red);
        float bossX = m_bossPosition.x() * cellWidth + cellWidth/2;
        float bossY = m_bossPosition.y() * cellHeight + cellHeight/2;
        painter->drawEllipse(QPointF(bossX, bossY), cellWidth, cellHeight);
    }

    if (m_treasureData.size() != 0) {
        painter->setBrush(Qt::yellow);
        for (const QPoint& pos : m_treasureData) {
            float treasureX = pos.x() * cellWidth + cellWidth/2;
            float treasureY = pos.y() * cellHeight + cellHeight/2;
            painter->drawEllipse(QPointF(treasureX, treasureY), cellWidth, cellHeight);
        }
    }

    for (int i = 0; i < m_lives; i++) {
        painter->drawPixmap(-60 - i * 40, 10, m_heartTexture);
    }

    for (int i = 0; i < m_keysCollected; i++) {
        painter->drawPixmap(-60 - i * 40, 50, m_keyTexture);
    }
}

void MiniMap::loadMap(const QVector<QVector<int>> &collisionData, QVector<QPoint> treasureData, QPoint bossPosition) {
    m_collisionData = collisionData;
    m_treasureData = treasureData;

    m_mapWidth = m_collisionData.size();
    m_mapHeight = m_collisionData[0].size();

    m_bossPosition = bossPosition;

    update();
}

void MiniMap::unloadMap() {
    m_collisionData.clear();
    m_treasureData.clear();

    m_mapWidth = 0;
    m_mapHeight = 0;

    m_bossPosition = QPoint(-1, -1);

    m_playerPos = QPoint(-1, -1);

    update();
}

void MiniMap::loadHUD(int lives, int totalKeys) {
    m_lives = lives;
    m_totalKeys = totalKeys;
    m_keysCollected = 0;

    update();
}

void MiniMap::unloadHUD() {
    m_lives = 0;
    m_totalKeys = 0;
    m_keysCollected = 0;

    update();
}

void MiniMap::loseLife() {
    if (m_lives > 0) {
        m_lives--;

        update();
    }
}

void MiniMap::collectKey() {
    m_keysCollected++;

    update();
}

void MiniMap::updateMiniMap(QPoint playerPosition) {
    m_playerPos = playerPosition;

    QPointF topLeft = Widget::sceneData.view->mapToScene(Widget::sceneData.view->viewport()->rect().topLeft());
    float offsetX = topLeft.x() + Widget::sceneData.width - m_miniMapSize - m_offset;
    float offsetY = topLeft.y() + m_offset;
    setPos(offsetX, offsetY);

    update();
}
