#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include "Engine/Menus/Menu.h"
#include "Engine/Widgets/Panel.h"

#include <QObject>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>

class SplashScreen : public QObject, public Menu {
    Q_OBJECT

public:
    explicit SplashScreen();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private slots:
    void onTimeout();
    void fadeIn();
    void fadeOut();

private:
    Panel *splashScreen;
    QPropertyAnimation *fadeAnimation;
};

#endif // SPLASHSCREEN_H
