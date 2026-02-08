#include "SplashScreen.h"

#include "widget.h"

#include <QTimer>

SplashScreen::SplashScreen() : Menu() {
    setup();
}

void SplashScreen::setup()
{
    QString splashScreenPath = Widget::sceneData.settings->value("splashscreen/path", ":/textures/splash_screen.png").toString();

    splashScreen = new Panel(0, 0, Widget::sceneData.width, Widget::sceneData.height);
    splashScreen->setTexture(splashScreenPath);

    addToGroup(splashScreen);

    fadeAnimation = new QPropertyAnimation(splashScreen, "customOpacity");
    fadeAnimation->setDuration(4000);

    fadeIn();
}

void SplashScreen::fadeIn() {
    fadeAnimation->stop();
    fadeAnimation->setStartValue(0.0);
    fadeAnimation->setEndValue(1.0);
    fadeAnimation->start();

    QTimer::singleShot(4000, this, &SplashScreen::fadeOut);
}

void SplashScreen::fadeOut() {
    fadeAnimation->stop();
    fadeAnimation->setStartValue(1.0);
    fadeAnimation->setEndValue(0.0);
    fadeAnimation->start();

    connect(fadeAnimation, &QPropertyAnimation::finished, this, &SplashScreen::onTimeout);
}

void SplashScreen::onTimeout()
{
    Widget::sceneData.menuManager->switchMenu("MainMenu");
}

void SplashScreen::resize()
{
    splashScreen->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void SplashScreen::changeLanguage(){};
