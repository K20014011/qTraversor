#include "InGameControlSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

InGameControlSettingsMenu::InGameControlSettingsMenu() : Menu() {
    setup();
}

void InGameControlSettingsMenu::setup() {
    upButton = new Text("Up", 0, 0, 20);

    upButtonValue = new Button("Z", 0, 0, 200, 200);
    upButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    upButtonValue->setCornerRadius(15);

    downButton = new Text("Down", 0, 0, 200);

    downButtonValue = new Button("S", 0, 0, 200, 200 );
    downButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    downButtonValue->setCornerRadius(15);

    leftButton = new Text("Left", 0, 0, 20);

    leftButtonValue = new Button("Q", 0, 0, 200, 200);
    leftButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    leftButtonValue->setCornerRadius(15);

    rightButton = new Text("Right", 0, 0, 20);

    rightButtonValue = new Button("D", 0, 0, 200, 200);
    rightButtonValue->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    rightButtonValue->setCornerRadius(15);

    backButton = new Button("Retour", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addItem(upButton, 0, 0);
    addItem(upButtonValue, 0, 1);
    addItem(downButton, 1, 0);
    addItem(downButtonValue, 1, 1);
    addItem(leftButton, 2, 0);
    addItem(leftButtonValue, 2, 1);
    addItem(leftButton, 3, 0);
    addItem(rightButtonValue, 3, 1);
    addItem(backButton, 4, 0);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });
}

void InGameControlSettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);
}

void InGameControlSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        upButton->setText("Up");
        downButton->setText("Down");
        leftButton->setText("Left");
        rightButton->setText("Right");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        upButton->setText("Haut");
        downButton->setText("Bas");
        leftButton->setText("Gauche");
        rightButton->setText("Droite");
        backButton->setText("Retour");
    }
}
