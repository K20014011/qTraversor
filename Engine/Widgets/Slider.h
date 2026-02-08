#ifndef SLIDER_H
#define SLIDER_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QBrush>

#include "Item.h"

class Slider : public QObject, public QGraphicsRectItem, public Item {
    Q_OBJECT

public:
    Slider(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr);

    void setCornerRadius(qreal radius);

    qreal getValue() const;

    void setItemPosition(qreal x, qreal y) override;
    void setItemSize(qreal width, qreal height) override;

    void updateBounds();

signals:
    void valueChanged(qreal newValue);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    qreal handleX;
    qreal cornerRadius;
    qreal minX, maxX;
    qreal value;

    void updateHandlePosition();
};

#endif // SLIDER_H
