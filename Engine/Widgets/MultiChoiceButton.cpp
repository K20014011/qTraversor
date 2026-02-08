#include "MultiChoiceButton.h"

#include <QGraphicsSceneMouseEvent>
#include <QPen>

MultiChoiceButton::MultiChoiceButton(qreal x, qreal y, qreal width, qreal height, const QStringList &options, QGraphicsItem *parent) : QGraphicsItem(parent), options(options), currentIndex(0)
{
    setPos(x, y);

    qreal buttonWidth = width * 0.2;
    qreal textWidth = width * 0.6;

    leftButtonRect = QRectF(0, 0, buttonWidth, height);
    textRect = QRectF(0 + buttonWidth, 0, textWidth, height);
    rightButtonRect = QRectF(0 + buttonWidth + textWidth, 0, buttonWidth, height);

    middleRectBrush.setColor(Qt::white);
    leftRectBrush.setColor(Qt::lightGray);
    rightRectBrush.setColor(Qt::lightGray);
}

QRectF MultiChoiceButton::boundingRect() const {
    return QRectF(leftButtonRect.x(), leftButtonRect.y(), leftButtonRect.width() + textRect.width() + rightButtonRect.width(), leftButtonRect.height());
}

void MultiChoiceButton::setTexture(const QString &middleTexturePath, const QString &leftButtonTexturePath, const QString &rightButtonTexturePath) {
    middleTexture = QPixmap(middleTexturePath);
    if (!middleTexture.isNull()) {
        middleTexture = middleTexture.scaled(textRect.size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        middleRectBrush.setTexture(middleTexture);
    }

    leftButtonTexture = QPixmap(leftButtonTexturePath);
    if (!leftButtonTexture.isNull()) {
        leftButtonTexture = leftButtonTexture.scaled(leftButtonRect.size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        leftRectBrush.setTexture(leftButtonTexture);
    }

    rightButtonTexture = QPixmap(rightButtonTexturePath);
    if (!rightButtonTexture.isNull()) {
        rightButtonTexture = rightButtonTexture.scaled(rightButtonRect.size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        rightRectBrush.setTexture(rightButtonTexture);
    }
}

void MultiChoiceButton::setOption(QString option) {
    if (options.isEmpty()) return;

    if (options.contains(option)) {
        currentIndex = options.indexOf(option);
        emit optionChanged(options[currentIndex]);
    }
}

void MultiChoiceButton::setItemPosition(qreal x, qreal y)
{
    QGraphicsItem::setPos(x, y);
}

void MultiChoiceButton::setItemSize(qreal width, qreal height)
{
    qreal buttonWidth = width * 0.2;
    qreal textWidth = width * 0.6;

    leftButtonRect = QRectF(0, 0, buttonWidth, height);
    textRect = QRectF(0 + buttonWidth, 0, textWidth, height);
    rightButtonRect = QRectF(0 + buttonWidth + textWidth, 0, buttonWidth, height);

    if (!leftButtonTexture.isNull()) {
        leftButtonTexture = leftButtonTexture.scaled(leftButtonRect.size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        leftRectBrush.setTexture(leftButtonTexture);
    }

    if (!rightButtonTexture.isNull()) {
        rightButtonTexture = rightButtonTexture.scaled(rightButtonRect.size().toSize(), Qt::IgnoreAspectRatio, Qt::FastTransformation);
        rightRectBrush.setTexture(rightButtonTexture);
    }
}

void MultiChoiceButton::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    //painter->setRenderHint(QPainter::NonCosmeticBrushPatterns);
    //QPen pen(Qt::black, 2);
    //painter->setPen(pen);

    painter->setPen(Qt::NoPen);

    painter->setBrush(leftRectBrush);
    painter->drawRect(leftButtonRect);
    //painter->setPen(Qt::black);
    if (leftButtonTexture.isNull())
    {
        painter->drawText(leftButtonRect, Qt::AlignCenter, "<");
    }

    //painter->setBrush(middleRectBrush);
    //painter->drawRect(textRect);
    //painter->setPen(Qt::black);
    //painter->drawText(textRect, Qt::AlignCenter, options.isEmpty() ? "N/A" : options[currentIndex]);

    if (!middleTexture.isNull()) {
        QRect textureRect = textRect.toRect();
        painter->drawPixmap(textureRect, middleTexture);
    }

    QFont font("Times New Roman", textRect.size().width()/8);
    font.setBold(true);

    painter->setFont(font);
    painter->setPen(Qt::black);
    painter->drawText(textRect, Qt::AlignCenter, options.isEmpty() ? "N/A" : options[currentIndex]);

    painter->setPen(Qt::NoPen);

    painter->setBrush(rightRectBrush);
    painter->drawRect(rightButtonRect);
    //painter->setPen(Qt::black);
    if (rightButtonTexture.isNull())
    {
        painter->drawText(rightButtonRect, Qt::AlignCenter, ">");
    }
}

void MultiChoiceButton::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    int clickedButton = getButtonClicked(event->pos());
    if (clickedButton == -1) return;

    if (clickedButton == 0) {
        previousOption();
    } else if (clickedButton == 1) {
        nextOption();
    }

    update();
}

void MultiChoiceButton::previousOption() {
    if (options.isEmpty()) return;

    currentIndex = (currentIndex - 1 + options.size()) % options.size();
    emit optionChanged(options[currentIndex]);
}

void MultiChoiceButton::nextOption() {
    if (options.isEmpty()) return;

    currentIndex = (currentIndex + 1) % options.size();
    emit optionChanged(options[currentIndex]);
}

int MultiChoiceButton::getButtonClicked(const QPointF &pos) const {
    if (leftButtonRect.contains(pos)) {
        return 0;
    }
    if (rightButtonRect.contains(pos)) {
        return 1;
    }
    return -1;
}

const QString& MultiChoiceButton::getCurrentOption()
{
    return options[currentIndex];
}
