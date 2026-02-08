#ifndef TEXT_H
#define TEXT_H

#include <QGraphicsTextItem>
#include <QFont>

#include "Item.h"

class Text : public QGraphicsTextItem, public Item {
public:
    Text(const QString &text, qreal x, qreal y, int fontSize, QGraphicsItem *parent = nullptr);

    void setText(const QString &text);
    void setFontSize(int fontSize);
    void setFontFamily(const QString &fontFamily);
    void setTextColor(const QColor &color);
    void setBold(bool bold);
    void setTextPos(int x, int y);

    void setItemPosition(qreal x, qreal y) override;
    void setItemSize(qreal width, qreal height) override;
};

#endif // TEXT_H
