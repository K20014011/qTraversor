#include "Button.h"

#include <QPainter>

Button::Button(const QString &text, qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent)
    : QGraphicsRectItem(0, 0, width, height, parent), buttonText(text), backgroundColor(Qt::blue), hoverColor(Qt::darkBlue), textColor(Qt::black), brush(Qt::blue), cornerRadius(5)
{
    setPos(x, y);

    //setColors(backgroundColor, hoverColor, textColor);
    brush.setColor(backgroundColor);
    setBrush(brush);

    setAcceptHoverEvents(true);
    setAcceptedMouseButtons(Qt::AllButtons);
    setFlag(QGraphicsItem::ItemIsSelectable);
}

void Button::setText(const QString &text) {
    buttonText = text;
}

void Button::setColors(const QColor &bgColor, const QColor &hoverColor, const QColor &textColor) {
    this->backgroundColor = bgColor;
    this->hoverColor = hoverColor;
    this->textColor = textColor;

    brush.setColor(backgroundColor);

    update();
}

void Button::setTexture(const QString &bgTexturePath, const QString &hoverTexturePath, const QString &pressedTexturePath) {
    if (!bgTexturePath.isEmpty()) {
        bgTexture = QPixmap(bgTexturePath).scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!hoverTexturePath.isEmpty()) {
        hoverTexture = QPixmap(hoverTexturePath).scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!pressedTexturePath.isEmpty()) {
        pressedTexture = QPixmap(pressedTexturePath).scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!bgTexture.isNull()) {
        brush.setTexture(bgTexture);
    }

    update();
}

void Button::setCornerRadius(qreal radius) {
    cornerRadius = radius;
    update();
}

void Button::setItemPosition(qreal x, qreal y)
{
    QGraphicsRectItem::setPos(x, y);
}

void Button::setItemSize(qreal width, qreal height)
{
    QRectF rect = this->rect();
    rect.setSize(QSizeF(width, height));
    this->setRect(rect);

    if (!bgTexture.isNull()) {
        bgTexture = bgTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!hoverTexture.isNull()) {
        hoverTexture = hoverTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!pressedTexture.isNull()) {
        pressedTexture = pressedTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!bgTexture.isNull()) {
        brush.setTexture(bgTexture);
    }
}

void Button::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPainterPath path;
    path.addRoundedRect(rect(), cornerRadius, cornerRadius);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(brush);
    painter->setPen(Qt::NoPen);
    painter->drawPath(path);

    QFont font("Times New Roman", rect().width()/12);
    font.setBold(true);

    painter->setPen(QPen(textColor));
    painter->setFont(font);

    QRectF textRect = painter->fontMetrics().boundingRect(buttonText);
    qreal xPos = (rect().width() - textRect.width()) / 2;
    qreal yPos = (rect().height() - textRect.height()) / 2 + textRect.height()/2;

    painter->drawText(xPos, yPos, buttonText);

    //painter->setPen(QPen(Qt::red, 2));
    //painter->drawRect(rect());
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (!pressedTexture.isNull()) {
        brush.setTexture(pressedTexture);
    }
    brush.setColor(hoverColor.darker(120));
    setBrush(brush);
    //QGraphicsRectItem::mousePressEvent(event);
}

void Button::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    if (!bgTexture.isNull()) {
        brush.setTexture(bgTexture);
    }
    brush.setColor(backgroundColor);
    setBrush(brush);
    emit clicked();
    //QGraphicsRectItem::mouseReleaseEvent(event);
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent *event) {
    if (!hoverTexture.isNull()) {
        brush.setTexture(hoverTexture);
    }
    brush.setColor(hoverColor);
    setBrush(brush);
    //QGraphicsRectItem::hoverEnterEvent(event);
}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent *event) {
    if (!bgTexture.isNull()) {
        brush.setTexture(bgTexture);
    }
    brush.setColor(backgroundColor);
    setBrush(brush);
    //QGraphicsRectItem::hoverLeaveEvent(event);
}
