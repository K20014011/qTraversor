#include "PauseMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

PauseMenu::PauseMenu() : Menu() {
    setup();
}

void PauseMenu::setup() {
    saveButton = new Button("Save", 0, 0, 200, 200);
    saveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    saveButton->setCornerRadius(15);

    loadSaveButton = new Button("Load Save", 0, 0, 200, 200);
    loadSaveButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    loadSaveButton->setCornerRadius(15);

    settingsButton = new Button("Settings", 0, 0, 200, 200);
    settingsButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    settingsButton->setCornerRadius(15);

    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    mainMenuButton = new Button("Main Menu", 0, 0, 200, 200);
    mainMenuButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    mainMenuButton->setCornerRadius(15);

    addItem(saveButton, 0, 0);
    addItem(loadSaveButton, 1, 0);
    addItem(settingsButton, 2, 0);
    addItem(backButton, 3, 0);
    addItem(mainMenuButton, 4, 0);

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    QObject::connect(saveButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSaveMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.game->closePauseMenu();
    });

    QObject::connect(loadSaveButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameLoadMenu");
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("InGameSettingsMenu");
    });

    QObject::connect(mainMenuButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.game->unloadMap();
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void PauseMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);
}

void PauseMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        saveButton->setText("Save");
        loadSaveButton->setText("Load");
        settingsButton->setText("Settings");
        backButton->setText("Back");
        mainMenuButton->setText("Main Menu");
    }
    else if(Widget::sceneData.language == "FR")
    {
        saveButton->setText("Sauvegarder");
        loadSaveButton->setText("Charger");
        settingsButton->setText("Paramètre");
        backButton->setText("Retour");
        mainMenuButton->setText("Menu Principale");
    }
};
