#include "Checkbox.h"

#include <QGraphicsSceneMouseEvent>

Checkbox::Checkbox(qreal x, qreal y, qreal width, qreal height, bool value, QGraphicsItem *parent)
    : QGraphicsRectItem(parent), checked(false) {
    setPos(x, y);
    setRect(0, 0, width, height);

    brush.setColor(Qt::white);
    setBrush(brush);


}

void Checkbox::setTexture(const QString &checkboxTexturePath, const QString &activeCheckboxTexturePath)
{
    checkboxTexture = QPixmap(checkboxTexturePath);
    if (!checkboxTexture.isNull()) {
        checkboxTexture = QPixmap(checkboxTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
        brush.setTexture(checkboxTexture);
    }

    activeCheckboxTexture = QPixmap(activeCheckboxTexturePath);
    if (!activeCheckboxTexture.isNull()) {
        activeCheckboxTexture = QPixmap(activeCheckboxTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
    }
}

void Checkbox::setItemPosition(qreal x, qreal y)
{
    QGraphicsRectItem::setPos(x, y);
}

void Checkbox::setItemSize(qreal width, qreal height)
{
    QRectF rect = this->rect();
    rect.setSize(QSizeF(width, height));
    this->setRect(rect);

    if (!checkboxTexture.isNull()) {
        checkboxTexture = checkboxTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (!activeCheckboxTexture.isNull()) {
        activeCheckboxTexture = activeCheckboxTexture.scaled(this->rect().size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }

    if (checked)
    {
        if (!activeCheckboxTexture.isNull())
        {
            brush.setTexture(activeCheckboxTexture);
        }
    }
    else
    {
        if (!checkboxTexture.isNull())
        {
            brush.setTexture(checkboxTexture);
        }
    }
}

void Checkbox::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(brush);
    painter->drawRect(rect());

    if (checked && activeCheckboxTexture.isNull()) {
        qreal centerX = rect().center().x();
        qreal centerY = rect().center().y();
        painter->setPen(QPen(Qt::black, rect().height() / 2));
        painter->drawPoint(centerX, centerY);
    }

    painter->setPen(Qt::black);
    painter->setFont(QFont("Arial", 14));
}

bool Checkbox::isChecked() const {
    return checked;
}

void Checkbox::setCheckbox(bool value) {
    checked = value;
    if (checked)
    {
        if (!activeCheckboxTexture.isNull())
        {
            brush.setTexture(activeCheckboxTexture);
        }
    }
    else
    {
        if (!checkboxTexture.isNull())
        {
            brush.setTexture(checkboxTexture);
        }
    }
    emit toggled(checked);
    update();
}

void Checkbox::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (rect().contains(event->pos())) {
        setCheckbox(!checked);
    }
}
