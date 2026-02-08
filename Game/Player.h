#ifndef PLAYER_H
#define PLAYER_H

#include <QPixmap>
#include <QGraphicsRectItem>
#include <QKeyEvent>

#include <QObject>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include <QTimer>
#include <QSet>
#include <QMap>
#include <QVector>
#include <QPointF>

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Player : public QObject, public QGraphicsRectItem {
    Q_OBJECT

public:
    explicit Player(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    QPointF getPosition();

    void setPlayerTextures(const QMap<Direction, QVector<QPixmap>>& textures);
    void setPosition(QPointF position);

    qreal getWidth() { return m_width; }
    qreal getHeight() { return m_height; }

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal m_width;
    qreal m_height;

    Direction direction;

    float m_speed;

    qreal animeFrame;
    QMap<Direction, QVector<QPixmap>> sprites;
};

#endif // PLAYER_H
