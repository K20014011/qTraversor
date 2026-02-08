#include "JoinPartyMenu.h"

#include "widget.h"

#include "Engine/Network/NetworkManager.h"

#include <QApplication>

JoinPartyMenu::JoinPartyMenu() : Menu() {
    setup();
}


void JoinPartyMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    playerName = new TextInput(0,0,200,200, "Player name");
    playerName->setCornerRadius(15);

    ipAdress = new TextInput(0,0,200,200, "IP Adress");
    ipAdress->setCornerRadius(15);

    joinButton = new Button("Join",  0,0,200,200);
    joinButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    joinButton->setCornerRadius(15);

    backButton = new Button("Back",  0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(playerName,0,0);
    addItem(ipAdress,0,1);
    addItem(joinButton,1,0);
    addItem(backButton,1,1);

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    QObject::connect(playerName, &TextInput::textChanged, [](const QString &text) {
        Widget::sceneData.game->setPlayerName(text);
    });

    QObject::connect(joinButton, &Button::clicked, [this]() {
        Widget::sceneData.networkManager->setRole(NetworkManager::Client);
        Widget::sceneData.networkManager->joinServer(ipAdress->getText(), 12345, playerName->getText());
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MultiSettingsMenu");
    });
}

void JoinPartyMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void JoinPartyMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        playerName->setText("Player Name");
        joinButton->setText("Join");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        playerName->setText("Nom joueur");
        joinButton->setText("Rejoindre");
        backButton->setText("Retour");
    }
};
