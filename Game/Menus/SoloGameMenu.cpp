#include "SoloGameMenu.h"

#include "widget.h"

#include <QApplication>

SoloGameMenu::SoloGameMenu() : Menu() {
    setup();
}


void SoloGameMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    startButton = new Button("Start Game", 0,0,200,200);
    startButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");

    mapText = new Text("Map",0,0,20);

    QStringList mapMultiChoiceOption = { "Map 1", "Map 2", "Procedural" };

    mapMultiChoiceButton = new MultiChoiceButton(0,0,200,200, mapMultiChoiceOption);
    mapMultiChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");

    difficultyText = new Text("Difficulty", 0,0,20);

    QStringList difficultyChoiceOption = { "Normal", "Hard", "Easy" };

    difficultyChoiceButton = new MultiChoiceButton(0,0,200,200, difficultyChoiceOption);
    difficultyChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(mapText,1,0);
    addItem(mapMultiChoiceButton,1,1, 1, 0.6);
    addItem(difficultyText,2,0);
    addItem(difficultyChoiceButton,2,1,1,0.6);
    addItem(startButton,3,0);
    addItem(backButton,3,1);

    QObject::connect(startButton, &Button::clicked, [this]() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->closeMenu();

        Widget::sceneData.game->setPlayerName("local");
        Widget::sceneData.game->loadMap(mapMultiChoiceButton->getCurrentOption());
        Widget::sceneData.game->setPlayers({"local"});
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SoloSettingsMenu");
    });
}

void SoloGameMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void SoloGameMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        startButton->setText("Start");
        mapText->setText("Map");
        difficultyText->setText("Difficulty");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        startButton->setText("Commencer");
        mapText->setText("Carte");
        difficultyText->setText("Difficulté");
        backButton->setText("Retour");
    }
};

