#include "Text.h"

Text::Text(const QString &text, qreal x, qreal y, int fontSize, QGraphicsItem *parent)
    : QGraphicsTextItem(text, parent) {
    setDefaultTextColor(Qt::black);
    setFont(QFont("Arial", fontSize));
    setPos(x, y);
}

void Text::setText(const QString &text) {
    setPlainText(text);
}

void Text::setFontSize(int fontSize) {
    QFont font = this->font();
    font.setPointSize(fontSize);
    setFont(font);

    update();
}

void Text::setFontFamily(const QString &fontFamily) {
    QFont font = this->font();
    font.setFamily(fontFamily);
    setFont(font);
}

void Text::setTextColor(const QColor &color) {
    setDefaultTextColor(color);
}

void Text::setBold(bool bold) {
    QFont font = this->font();
    font.setBold(bold);
    setFont(font);
}

void Text::setItemPosition(qreal x, qreal y) {
    QGraphicsTextItem::setPos(x, y);
}

void Text::setItemSize(qreal width, qreal height) {
    setFontSize(width / 12);
}
