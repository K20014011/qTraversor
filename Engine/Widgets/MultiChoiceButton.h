#ifndef MULTICHOICEBUTTON_H
#define MULTICHOICEBUTTON_H

#include <QGraphicsItem>
#include <QObject>
#include <QBrush>
#include <QPainter>

#include "Item.h"

class MultiChoiceButton : public QObject, public QGraphicsItem, public Item {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    MultiChoiceButton(qreal x, qreal y, qreal width, qreal height, const QStringList &options, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setTexture(const QString &middleTexturePath, const QString &leftButtonTexturePath, const QString &rightButtonTexturePath);

    void setItemPosition(qreal x, qreal y) override;
    void setItemSize(qreal width, qreal height) override;

    const QString& getCurrentOption();

    void setOption(QString option);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void optionChanged(const QString &option);

private:
    void previousOption();
    void nextOption();
    int getButtonClicked(const QPointF &pos) const;

    QRectF leftButtonRect;
    QRectF rightButtonRect;
    QRectF textRect;
    QStringList options;
    int currentIndex;

    QPixmap middleTexture;
    QPixmap leftButtonTexture;
    QPixmap rightButtonTexture;

    QBrush middleRectBrush;
    QBrush leftRectBrush;
    QBrush rightRectBrush;
};

#endif // MULTICHOICEBUTTON_H
