#include "SettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SettingsMenu::SettingsMenu() : Menu() {
    setup();
}

void SettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    soundButton = new Button("Sound",0,0,200,200);
    soundButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    soundButton->setCornerRadius(15);

    displayButton = new Button("Display",0,0,200,200);
    displayButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    displayButton->setCornerRadius(15);

    languageButton = new Button("Language",0,0,200,200);
    languageButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    languageButton->setCornerRadius(15);

    controlButton = new Button("Control",0,0,200,200);
    controlButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    controlButton->setCornerRadius(15);

    backButton = new Button("Back",0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(soundButton,0,0);
    addItem(displayButton,1,0);
    addItem(languageButton,2,0);
    addItem(controlButton,3,0);
    addItem(backButton,4,0);

    QObject::connect(soundButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoundSettingsMenu");
    });

    QObject::connect(displayButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("DisplaySettingsMenu");
    });

    QObject::connect(languageButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("LanguageSettingsMenu");
    });

    QObject::connect(controlButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("ControlSettingsMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void SettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void SettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        soundButton->setText("Sound");
        displayButton->setText("Display");
        languageButton->setText("Language");
        controlButton->setText("Control");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        soundButton->setText("Son");
        displayButton->setText("Affichage");
        languageButton->setText("Langue");
        controlButton->setText("Contrôle");
        backButton->setText("Retour");
    }
};
