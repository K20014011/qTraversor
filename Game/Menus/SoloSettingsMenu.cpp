#include "SoloSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

SoloSettingsMenu::SoloSettingsMenu() : Menu() {
    setup();
}

void SoloSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    newGameButton = new Button("New Game", 0,0,200,200);
    newGameButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    newGameButton->setCornerRadius(15);

    loadSaveButton = new Button("Load Save", 0,0,200,200);
    loadSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(newGameButton,0,0);
    addItem(loadSaveButton,1,0);
    addItem(backButton,2,0);

    QObject::connect(newGameButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloGameMenu");
    });

    QObject::connect(loadSaveButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("LoadMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void SoloSettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void SoloSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        newGameButton->setText("Create Game");
        loadSaveButton->setText("Load Game");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        newGameButton->setText("Créer une partie");
        loadSaveButton->setText("Charger partie");
        backButton->setText("Retour");
    }
};
