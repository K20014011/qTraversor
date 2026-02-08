#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QTimer>

#include <QGraphicsRectItem>
#include <QPixmap>

#include <QLabel>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QSettings>
#include <QMap>

#include "Engine/Menus/MenuManager.h"
#include "Engine/Sounds/SoundManager.h"
#include "Engine/Network/NetworkManager.h"
#include "Engine/EOS/EOSManager.h"

#include "Game/Game.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:

    struct SceneData
    {
        QGraphicsScene *scene;
        QGraphicsView *view;
        MenuManager *menuManager;
        SoundManager *soundManager;
        QSettings *settings;
        NetworkManager *networkManager;

        unsigned int width;
        unsigned int height;

        QMap<QString, QPair<int, int>> resolutions;

        Widget *widget;

        Game *game;

        QString language;

        EOSManager* eosManager;
    };
    static SceneData sceneData;

public:
    Widget(unsigned int width, unsigned int height, QWidget *parent = nullptr);
    ~Widget();

    static void setResolution(bool fullscreen, const QString &resolution);

    void resizeEvent(QResizeEvent* event) override {
        QWidget::resizeEvent(event);

        int newWidth = event->size().width();
        int newHeight = event->size().height();
        sceneData.view->setGeometry(0, 0, newWidth, newHeight);
        sceneData.scene->setSceneRect(0, 0, newWidth, newHeight);
    }

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H
