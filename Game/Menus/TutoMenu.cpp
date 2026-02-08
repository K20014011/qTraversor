#include "TutoMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

TutoMenu::TutoMenu() : Menu() {
    setup();
}

void TutoMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);

    background->setTexture(":/Tuto/tuto_eng_ENG.png");
    addToGroup(background);

    backButton = new Button("", 10, 10, 50, 50);
    backButton->setTexture(":/textures/checkbox_blue_crossed.png", ":/textures/checkbox_blue_crossed.png", ":/textures/checkbox_blue_crossed.png");
    backButton->setCornerRadius(15);
    addToGroup(backButton);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void TutoMenu::resize() {
    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void TutoMenu::changeLanguage() {
    if(Widget::sceneData.language == "ENG")
    {
        background->setTexture(":/Tuto/tuto_eng_ENG.png");
    }
    else if(Widget::sceneData.language == "FR")
    {
        background->setTexture(":/Tuto/tuto_fr_FR.png");
    }
};
