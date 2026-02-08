#include "LoadMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

LoadMenu::LoadMenu() : Menu() {
    setup();
}

void LoadMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    firstSaveButton = new Button("Save 1", 0, 0, 200, 200);
    firstSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    firstSaveButton->setCornerRadius(15);

    secondSaveButton = new Button("Save 2", 0, 0, 200, 200);
    secondSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    secondSaveButton->setCornerRadius(15);

    thirdSaveButton = new Button("Save 3", 0, 0, 200, 200);
    thirdSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    thirdSaveButton->setCornerRadius(15);

    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(firstSaveButton, 0, 0);
    addItem(secondSaveButton, 1, 0);
    addItem(thirdSaveButton, 2, 0);
    addItem(backButton, 3, 0);

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    QObject::connect(firstSaveButton, &Button::clicked, []() {
    });

    QObject::connect(secondSaveButton, &Button::clicked, []() {
    });

    QObject::connect(thirdSaveButton, &Button::clicked, []() {
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void LoadMenu::resize()
{
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void LoadMenu::changeLanguage() {
    if(Widget::sceneData.language == "ENG")
    {
        firstSaveButton->setText("Save 1");
        secondSaveButton->setText("Save 2");
        thirdSaveButton->setText("Save 3");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        firstSaveButton->setText("Sauvegarde 1");
        secondSaveButton->setText("Sauvegarde 2");
        thirdSaveButton->setText("Sauvegarde 3");
        backButton->setText("Retour");
    }
};
