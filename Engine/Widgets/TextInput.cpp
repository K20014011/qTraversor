#include "TextInput.h"

#include <QPen>
#include <QFont>

#include <QPainter>
#include <QGraphicsSceneMouseEvent>

TextInput::TextInput(qreal x, qreal y, qreal width, qreal height, const QString& placeholderText, QGraphicsItem *parent)
    : QGraphicsRectItem(0, 0, width, height, parent), isActive(false), brush(Qt::white), placeholderText(placeholderText) {
    setPos(x, y);

    setFlag(QGraphicsItem::ItemIsFocusable);

    setBrush(brush);
    setPen(QPen(Qt::black, 2));

    textItem = new QGraphicsTextItem(this);
    textItem->setDefaultTextColor(Qt::black);
    textItem->setFont(QFont("Arial", 14));
    textItem->setPos(rect().x() + 5, rect().y() + 5);

    updateTextPosition();
}

void TextInput::setItemPosition(qreal x, qreal y)
{
    QGraphicsRectItem::setPos(x, y);

    updateTextPosition();
}

void TextInput::setItemSize(qreal width, qreal height)
{
    QRectF rect = this->rect();
    rect.setSize(QSizeF(width, height));
    this->setRect(rect);

    updateTextPosition();
}

void TextInput::updateTextPosition() {
    QFontMetricsF metrics(textItem->font());

    qreal textHeight = metrics.height();
    qreal yOffset = (rect().height() - textHeight) / 2;

    textItem->setPos(rect().x() + 5, rect().y() + yOffset);
}

void TextInput::keyPressEvent(QKeyEvent *event) {
    if (!isActive) return;

    QString text = textItem->toPlainText();

    if (event->key() == Qt::Key_Backspace) {
        text.chop(1);
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        isActive = false;
        clearFocus();
    } else {
        if (text.size() < 22) {
            text += event->text();
        }
    }

    textItem->setPlainText(text);
    updateTextPosition();
    emit textChanged(text);

    update();
}

void TextInput::setCornerRadius(qreal radius) {
    cornerRadius = radius;
    update();
}

void TextInput::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    QPainterPath path;
    path.addRoundedRect(rect(), cornerRadius, cornerRadius);

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(brush);
    painter->setPen(QPen(Qt::black, 2));
    painter->drawPath(path);

    if (textItem->toPlainText().isEmpty()) {
        painter->setPen(QColor(Qt::black).lighter(60));
        painter->setFont(textItem->font());
        painter->drawText(rect().adjusted(5, 0, -5, 0), Qt::AlignVCenter, placeholderText);
    }
}

void TextInput::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    isActive = true;
    setFocus();
    QGraphicsRectItem::mousePressEvent(event);
}

QString TextInput::getText() const {
    return textItem->toPlainText();
}

void TextInput::setText(const QString &text) {
    textItem->setPlainText(text);
    updateTextPosition();
    emit textChanged(text);
    update();
}
