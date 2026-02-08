#include "SoundSettingsMenu.h"

#include "widget.h"

#include <QObject>

#include <QPropertyAnimation>

SoundSettingsMenu::SoundSettingsMenu() : Menu() {
    setup();
}

void SoundSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    gameSoundText = new Text("Game Sound", 0,0,20);

    musicText = new Text("Music", 0,0,20);

    soundEffectText = new Text("Sound Effect", 0,0,20);

    backButton = new Button("Back", 0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    gameSoundSlider = new Slider(0,0,200,200);

    musicSlider = new Slider(0,0,200,200);

    soundEffectSlider = new Slider(0,0,200,200);

    addToGroup(background);

    addItem(gameSoundText,0,0);
    addItem(gameSoundSlider,0,1,0.8,0.4);
    addItem(musicText,1,0);
    addItem(musicSlider,1,1,0.8,0.4);
    addItem(soundEffectText,2,0);
    addItem(soundEffectSlider,2,1,0.8,0.4);
    addItem(backButton,3,0);

    QObject::connect(gameSoundSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Game, value);
    });

    QObject::connect(musicSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Music, value);
    });

    QObject::connect(soundEffectSlider, &Slider::valueChanged, [](float value) {
        Widget::sceneData.soundManager->setCategoryVolume(SoundManager::Effect, value);
    });

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });
}

void SoundSettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void SoundSettingsMenu::changeLanguage() {
    if(Widget::sceneData.language == "ENG")
    {
        gameSoundText->setText("Game Sound");
        musicText->setText("Music");
        soundEffectText->setText("Sound Effect");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        gameSoundText->setText("Son du jeu");
        musicText->setText("Musique");
        soundEffectText->setText("Effet sonore");
        backButton->setText("Retour");
    }
};
