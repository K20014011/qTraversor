#include "MainMenu.h"

#include "widget.h"

#include <QApplication>

MainMenu::MainMenu() : Menu(20) {
    setup();
}

MainMenu::~MainMenu() {

}

void MainMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    settingsButton = new Button("", 0, 0, 60, 60);
    settingsButton->setTexture(":/textures/gear.png", ":/textures/gear.png", "");

    playSoloButton = new Button(QObject::tr("Solo"), 0, 0, 200, 200);
    playSoloButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    playSoloButton->setCornerRadius(15);

    playMultiButton = new Button("Multiplayer", 0, 0, 200, 200);
    playMultiButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    playMultiButton->setCornerRadius(15);

    tutoButton = new Button("Tuto", 0, 0, 200, 200);
    tutoButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    tutoButton->setCornerRadius(15);

    exitButton = new Button("Quit", 0, 0, 200, 200);
    exitButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    exitButton->setCornerRadius(15);

    addToGroup(background);
    addToGroup(settingsButton);

    addItem(playSoloButton, 0, 0);
    addItem(playMultiButton, 1, 0);
    addItem(tutoButton, 2, 0);
    addItem(exitButton, 3, 0);

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    QObject::connect(playSoloButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });

    QObject::connect(playMultiButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MultiSettingsMenu");
    });

    QObject::connect(settingsButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(tutoButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("TutoMenu");
    });

    QObject::connect(exitButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        QApplication::quit();
    });
}

void MainMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);

    settingsButton->setItemSize(Widget::sceneData.width/20, Widget::sceneData.width/20);
}

void MainMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        playSoloButton->setText("Solo");
        playMultiButton->setText("Multiplayer");
        tutoButton->setText("Tutorial");
        exitButton->setText("Quit");
    }
    else if(Widget::sceneData.language == "FR")
    {
        playSoloButton->setText("Solo");
        playMultiButton->setText("Multijoueur");
        tutoButton->setText("Tutoriel");
        exitButton->setText("Quitter");
    }
};
