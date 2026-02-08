#ifndef ITEM_H
#define ITEM_H

#include <QRect>

class Item
{
public:
    virtual ~Item() = default;

    virtual void setItemPosition(qreal x, qreal y) = 0;
    virtual void setItemSize(qreal width, qreal height) = 0;
};

#endif // ITEM_H
