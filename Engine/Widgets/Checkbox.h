#ifndef CHECKBOX_H
#define CHECKBOX_H

#include <QGraphicsRectItem>
#include <QObject>
#include <QBrush>
#include <QPainter>

#include "Item.h"

class Checkbox : public QObject, public QGraphicsRectItem, public Item {
    Q_OBJECT

public:
    Checkbox(qreal x, qreal y, qreal width, qreal height, bool value = false, QGraphicsItem *parent = nullptr);
    bool isChecked() const;

    void setTexture(const QString &checkboxTexturePath, const QString &activeCheckboxTexturePath);

    void setItemPosition(qreal x, qreal y) override;
    void setItemSize(qreal width, qreal height) override;

    void setCheckbox(bool value);

signals:
    void toggled(bool checked);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    bool checked;

    QBrush brush;

    QPixmap checkboxTexture;
    QPixmap activeCheckboxTexture;
};

#endif // CHECKBOX_H
