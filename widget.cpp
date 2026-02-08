#include "widget.h"
#include "ui_widget.h"

#include <QTranslator>
#include <QLocale>
#include <QFile>
#include <QObject>

#include "Engine/Inputs/InputManager.h"

#include "Game/Menus/MainMenu.h"
#include "Game/Menus/SettingsMenu.h"
#include "Game/Menus/SoundSettingsMenu.h"
#include "Game/Menus/DisplaySettingsMenu.h"
#include "Game/Menus/LanguageSettingsMenu.h"
#include "Game/Menus/ControlSettingsMenu.h"
#include "Game/Menus/SoloSettingsMenu.h"
#include "Game/Menus/SoloGameMenu.h"
#include "Game/Menus/MultiSettingsMenu.h"
#include "Game/Menus/PauseMenu.h"
#include "Game/Menus/SaveMenu.h"
#include "Game/Menus/LoadMenu.h"
#include "Game/Menus/CreatePartyMenu.h"
#include "Game/Menus/JoinPartyMenu.h"
#include "Game/Menus/WaitingMenu.h"
#include "Game/Menus/InGameSettingsMenu.h"
#include "Game/Menus/InGameSoundSettingsMenu.h"
#include "Game/Menus/InGameDisplaySettingsMenu.h"
#include "Game/Menus/InGameSaveMenu.h"
#include "Game/Menus/InGameLoadMenu.h"
#include "Game/Menus/InGameControlSettingsMenu.h"
#include "Game/Menus/InGameLanguageSettingsMenu.h"
#include "Game/Menus/TutoMenu.h"

#include "Engine/Menus/SplashScreen.h"

Widget::SceneData Widget::sceneData;

Widget::Widget(unsigned int width, unsigned int height, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget) {
    ui->setupUi(this);

    InputManager::instance();

    sceneData.widget = this;

    sceneData.width = width;
    sceneData.height = height;

    sceneData.eosManager = new EOSManager();
    sceneData.eosManager->initialize();

    /*QObject::connect(&sceneData.eosManager, &EOSManager::sessionCreated, [](bool success) {
        qDebug() << "Session creation status:" << success;
    });*/

    sceneData.eosManager->createSession("MyGameSession");

    sceneData.scene = new QGraphicsScene(this);
    sceneData.scene->setSceneRect(0, 0, sceneData.width, sceneData.height);

    sceneData.view = new QGraphicsView(sceneData.scene, this);
    sceneData.view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sceneData.view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sceneData.view->setTransformationAnchor(QGraphicsView::NoAnchor);
    sceneData.view->setResizeAnchor(QGraphicsView::NoAnchor);
    sceneData.view->setDragMode(QGraphicsView::NoDrag);

    QString configPath = "settings.conf";
    sceneData.settings = new QSettings(configPath, QSettings::IniFormat);

    if (!QFile::exists(configPath)) {
        qDebug() << "Fichier de configuration non trouvé, création...";
        sceneData.settings->setValue("splashscreen/path", ":/textures/splash_screen.png");
        sceneData.settings->setValue("application/fullscreen", false);
        sceneData.settings->setValue("application/resolution", "720x480");
        sceneData.settings->sync();
    }

    sceneData.resolutions.insert("720x480", qMakePair(720, 480));
    sceneData.resolutions.insert("1280x720", qMakePair(1280, 720));
    sceneData.resolutions.insert("1920x1080", qMakePair(1920, 1080));
    sceneData.resolutions.insert("2560x1440", qMakePair(2560, 1440));

    sceneData.networkManager = new NetworkManager(this);

    sceneData.soundManager = new SoundManager();

    sceneData.soundManager->addSound("rclick", ":/sounds/rclick.wav", SoundManager::Effect);

    sceneData.soundManager->addSound("winning", ":/sounds/winning.wav", SoundManager::Game);
    sceneData.soundManager->addSound("failing", ":/sounds/failing.wav", SoundManager::Game);
    sceneData.soundManager->addSound("walking", ":/sounds/walking.wav", SoundManager::Game);
    sceneData.soundManager->addSound("collect", ":/sounds/collect.wav", SoundManager::Game);

    sceneData.soundManager->startBackgroundMusic("background", ":/sounds/background.wav");


    sceneData.menuManager = new MenuManager();

    sceneData.menuManager->addMenu("SplashScreen", new SplashScreen());
    sceneData.menuManager->addMenu("MainMenu", new MainMenu());
    sceneData.menuManager->addMenu("SettingsMenu", new SettingsMenu());
    sceneData.menuManager->addMenu("SoundSettingsMenu", new SoundSettingsMenu());
    sceneData.menuManager->addMenu("DisplaySettingsMenu", new DisplaySettingsMenu());
    sceneData.menuManager->addMenu("LanguageSettingsMenu", new LanguageSettingsMenu());
    sceneData.menuManager->addMenu("ControlSettingsMenu", new ControlSettingsMenu());
    sceneData.menuManager->addMenu("SoloSettingsMenu", new SoloSettingsMenu());
    sceneData.menuManager->addMenu("SoloGameMenu", new SoloGameMenu());
    sceneData.menuManager->addMenu("MultiSettingsMenu", new MultiSettingsMenu());
    sceneData.menuManager->addMenu("PauseMenu", new PauseMenu());
    sceneData.menuManager->addMenu("SaveMenu", new SaveMenu());
    sceneData.menuManager->addMenu("LoadMenu", new LoadMenu());
    sceneData.menuManager->addMenu("CreatePartyMenu", new CreatePartyMenu());
    sceneData.menuManager->addMenu("JoinPartyMenu", new JoinPartyMenu());
    sceneData.menuManager->addMenu("WaitingMenu", new WaitingMenu());
    sceneData.menuManager->addMenu("InGameSettingsMenu", new InGameSettingsMenu());
    sceneData.menuManager->addMenu("InGameSoundSettingsMenu", new InGameSoundSettingsMenu());
    sceneData.menuManager->addMenu("InGameDisplaySettingsMenu", new InGameDisplaySettingsMenu());
    sceneData.menuManager->addMenu("InGameSaveMenu", new InGameSaveMenu());
    sceneData.menuManager->addMenu("InGameLoadMenu", new InGameLoadMenu());
    sceneData.menuManager->addMenu("InGameControlSettingsMenu", new InGameControlSettingsMenu());
    sceneData.menuManager->addMenu("InGameLanguageSettingsMenu", new InGameLanguageSettingsMenu());
    sceneData.menuManager->addMenu("TutoMenu", new TutoMenu());

    sceneData.menuManager->switchMenu("SplashScreen");
    //sceneData.menuManager->switchMenu("MainMenu");

    setResolution(Widget::sceneData.settings->value("application/fullscreen", false).toBool(), Widget::sceneData.settings->value("application/resolution", "720x480").toString());

    sceneData.game = new Game();

    sceneData.language = "ENG";

    sceneData.view->resize(this->size());
    sceneData.view->show();

    show();
}

void Widget::setResolution(bool fullscreen, const QString &resolution) {
    if (fullscreen) {
        sceneData.widget->showFullScreen();
    } else {
        sceneData.widget->showNormal();
    }
    sceneData.settings->setValue("application/fullscreen", fullscreen);

    if (!sceneData.resolutions.contains(resolution)) {
        qWarning() << "Résolution non reconnue:" << resolution;
        return;
    }

    QPair<int, int> newSize = sceneData.resolutions[resolution];

    sceneData.widget->setFixedSize(newSize.first, newSize.second);
    sceneData.width = newSize.first;
    sceneData.height = newSize.second;

    sceneData.settings->setValue("application/resolution", resolution);

    sceneData.menuManager->resizeMenus();
}


Widget::~Widget()
{
    delete ui;
}
