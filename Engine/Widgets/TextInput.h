#ifndef TEXTINPUT_H
#define TEXTINPUT_H

#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QObject>
#include <QBrush>

#include "Item.h"

class TextInput : public QObject, public QGraphicsRectItem, public Item
{
    Q_OBJECT

public:
    TextInput(qreal x, qreal y, qreal width, qreal height, const QString& placeholderText = "....", QGraphicsItem *parent = nullptr);

    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

    QString getText() const;
    void setText(const QString &text);

    void setCornerRadius(qreal radius);

    void setItemPosition(qreal x, qreal y) override;
    void setItemSize(qreal width, qreal height) override;

signals:
    void textChanged(const QString &text);

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    void updateTextPosition();

private:
    QGraphicsTextItem *textItem;
    bool isActive;

    QBrush brush;

    QString placeholderText;

    qreal cornerRadius;
};

#endif // TEXTINPUT_H
