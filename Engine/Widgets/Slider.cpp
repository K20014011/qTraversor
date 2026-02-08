#include "Slider.h"

#include <QGraphicsSceneMouseEvent>
#include <QPen>
#include <QPainter>

Slider::Slider(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(x, y, width, height, parent),
    handleX(x + width / 2),
    cornerRadius(5),
    value(0.5)
{
    setRect(x, y, width, height);
    updateBounds();
}

void Slider::updateBounds() {
    minX = rect().x();
    maxX = rect().x() + rect().width() - rect().height();
}

void Slider::setCornerRadius(qreal radius) {
    cornerRadius = radius;
    update();
}

qreal Slider::getValue() const {
    return value;
}

void Slider::setItemPosition(qreal x, qreal y) {
    setRect(x, y, rect().width(), rect().height());
    updateBounds();
}

void Slider::setItemSize(qreal width, qreal height) {
    QRectF rect = this->rect();
    rect.setSize(QSizeF(width, height));
    this->setRect(rect);
    updateBounds();
}

void Slider::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    qreal handleSize = rect().height();
    qreal mouseX = mapFromScene(event->scenePos()).x();

    handleX = qBound(minX, mouseX - handleSize / 2, maxX);
    value = (handleX - minX) / (maxX - minX);

    emit valueChanged(value);
    update();
}

void Slider::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    qreal handleSize = rect().height();
    qreal mouseX = mapFromScene(event->scenePos()).x();

    handleX = qBound(minX, mouseX - handleSize / 2, maxX);
    value = (handleX - minX) / (maxX - minX);

    emit valueChanged(value);
    update();
}

void Slider::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    QPainterPath barPath;
    barPath.addRoundedRect(rect(), cornerRadius, cornerRadius);
    painter->setBrush(Qt::gray);
    painter->setPen(Qt::NoPen);
    painter->drawPath(barPath);

    qreal handleSizeY = rect().height();
    qreal handleSizeX = value * rect().width();

    QRectF handleRect(rect().x(), rect().y(), handleSizeX, handleSizeY);

    QPainterPath handlePath;
    handlePath.addRoundedRect(handleRect, cornerRadius, cornerRadius);
    painter->setBrush(Qt::white);
    painter->setPen(QPen(Qt::black, 1));
    painter->drawPath(handlePath);
}
