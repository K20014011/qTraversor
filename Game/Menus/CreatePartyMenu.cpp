#include "CreatePartyMenu.h"

#include "widget.h"

#include "Engine/Network/Packets/StartGamePacket.h"
#include "Engine/Network/Packets/MapDataPacket.h"

#include <QApplication>

CreatePartyMenu::CreatePartyMenu() : Menu() {
    setup();
}


void CreatePartyMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    startButton = new Button("Start Game",0, 0, 200, 200);
    startButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");

    mapText = new Text("Map", 0, 0,20);

    QStringList mapMultiChoiceOption = { "Map 1", "Map 2", "Procedural" };

    mapMultiChoiceButton = new MultiChoiceButton(0, 0, 200, 200, mapMultiChoiceOption);
    mapMultiChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");

    difficultyText = new Text("Difficulty", 0, 0, 20);

    QStringList difficultyChoiceOption = { "Normal", "Hard", "Easy" };

    difficultyChoiceButton = new MultiChoiceButton(0, 0, 200, 200, difficultyChoiceOption);
    difficultyChoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");

    playerName = new TextInput(0, 0, 200, 200, "Player name");
    playerName->setCornerRadius(15);

    connectedPlayerCount = new Text("0/4", 0, 0, 20);

    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(mapText,1,0);
    addItem(mapMultiChoiceButton,1,1,1,0.6);
    addItem(difficultyText,2,0);
    addItem(difficultyChoiceButton,2,1,1,0.6);
    addItem(playerName,3,0);
    addItem(connectedPlayerCount,3,1);
    addItem(startButton,4,0);
    addItem(backButton,4,1);

    QObject::connect(playerName, &TextInput::textChanged, [](const QString &text) {
        Widget::sceneData.game->setPlayerName(text);
    });

    QObject::connect(startButton, &Button::clicked, [this]() {
        Widget::sceneData.networkManager->addServerPlayer(playerName->getText());
        Widget::sceneData.menuManager->closeMenu();
        Widget::sceneData.game->loadMap(mapMultiChoiceButton->getCurrentOption());
        Widget::sceneData.game->setPlayers(Widget::sceneData.networkManager->getPlayerNames());

        if (Widget::sceneData.game->getMapInfos(mapMultiChoiceButton->getCurrentOption()).procedural) {
            Map* map = Widget::sceneData.game->getCurrentMap();
            const QVector<TrapInfo>& trapData = map->getTrapData();
            const QVector<DecorInfo>& decorData = map->getDecorData();
            const QVector<QPoint>& treasureData = map->getTreasureData();
            MapDataPacket mapDataPacket(mapMultiChoiceButton->getCurrentOption(),
                                        Widget::sceneData.networkManager->getPlayerNames(),
                                        map->getTileData(),
                                        map->getCollisionData(),
                                        trapData,
                                        decorData,
                                        treasureData,
                                        map->getBossPosition(),
                                        map->getPlayerStartPosition());
            Widget::sceneData.networkManager->sendToAll(mapDataPacket);
        } else {
            StartGamePacket startGamePacker(mapMultiChoiceButton->getCurrentOption(), Widget::sceneData.networkManager->getPlayerNames());
            Widget::sceneData.networkManager->sendToAll(startGamePacker);
        }

        qDebug() << Widget::sceneData.networkManager->getPlayerNames();

    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("MultiSettingsMenu");
    });

    QObject::connect(Widget::sceneData.networkManager, &NetworkManager::playerCountChanged, [this](int playerCount) {
        connectedPlayerCount->setText(QString::number(playerCount) + "/4");
    });
}

void CreatePartyMenu::resize() {

    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);

    /*background->setPanelSize(Widget::sceneData.width, Widget::sceneData.height);

    backgroundMenu->setPanelPos(middle - offset/2, backgroudMenuY);
    backgroundMenu->setPanelSize(widthButton + offset, backgroudMenuHeight);

    startButton->setButtonPos(middle, backgroudMenuY + offset);
    startButton->setButtonSize(widthButton, heightButton);

    mapText->setTextPos(middle, backgroudMenuY + offset * 2 + heightButton);
    mapText->setFontSize(widthButton/16);

    mapMultiChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + heightButton);
    mapMultiChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    difficultyText->setTextPos(middle, backgroudMenuY + offset + 2 * (heightButton + offset) - heightButton/4);
    difficultyText->setFontSize(widthButton/16);

    difficultyChoiceButton->setMultiChoiceButtonPos(middle + widthButton/2, backgroudMenuY + 2 * offset + 2 * heightButton);
    difficultyChoiceButton->setMultiChoiceButtonSize(widthButton * 1/2, heightButton * 1/2);

    int textInputWidth = widthButton/2;
    int textInputHeight = heightButton/2;
    playerName->setTextInputPos(middle, backgroudMenuY + heightButton * 3 + offset * 2);
    playerName->setTextInputSize(textInputWidth, textInputHeight);

    connectedPlayerCount->setTextPos(middle + widthButton/2 + textInputWidth/2, backgroudMenuY + heightButton * 3 + offset * 2);
    connectedPlayerCount->setFontSize(widthButton / 14);

    backButton->setButtonPos(middle, backgroudMenuY + heightButton * 4 + offset * 3);
    backButton->setButtonSize(widthButton, heightButton);*/
}

void CreatePartyMenu::changeLanguage(){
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
