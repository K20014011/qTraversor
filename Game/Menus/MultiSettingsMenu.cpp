#include "MultiSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

MultiSettingsMenu::MultiSettingsMenu() : Menu() {
    setup();
}

void MultiSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    createPartyButton = new Button("Create Party", 0,0,200,200);
    createPartyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    createPartyButton->setCornerRadius(15);

    joinPartyButton = new Button("Join Party", 0,0,200,200);
    joinPartyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    joinPartyButton->setCornerRadius(15);

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(createPartyButton,0,0);
    addItem(joinPartyButton,1,0);
    addItem(backButton,2,0);

    QObject::connect(createPartyButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.networkManager->setRole(NetworkManager::Server);
        Widget::sceneData.networkManager->startServer(12345);

        Widget::sceneData.menuManager->switchMenu("CreatePartyMenu");
    });

    QObject::connect(joinPartyButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("JoinPartyMenu");
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MainMenu");
    });
}

void MultiSettingsMenu::resize()
{
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void MultiSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        createPartyButton->setText("Create Party");
        joinPartyButton->setText("Join Party");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        createPartyButton->setText("Créer partie");
        joinPartyButton->setText("Rejoindre partie");
        backButton->setText("Retour");
    }
};
