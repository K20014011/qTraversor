#include "DisplaySettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

DisplaySettingsMenu::DisplaySettingsMenu() : Menu() {
    setup();
}

void DisplaySettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    background->setCornerRadius(0);

    fullscreenText = new Text("Fullscreen", 0, 0, 20);

    fullscreenCheckbox = new Checkbox(0, 0, 200, 200);
    fullscreenCheckbox->setTexture(":/textures/checkbox_blue.png", ":/textures/checkbox_blue_crossed.png");
    fullscreenCheckbox->setCheckbox(Widget::sceneData.settings->value("application/fullscreen", false).toBool());

    resolutionText = new Text("Resolution", 0, 0, 20);

    QStringList resolutionOptions = { "720x480", "1280x720", "1920x1080", "2560x1440" };
    resolutionChoiceButton = new MultiChoiceButton(0, 0, 200, 200, resolutionOptions);
    resolutionChoiceButton->setTexture(":/textures/button.png", ":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");
    resolutionChoiceButton->setOption(Widget::sceneData.settings->value("application/resolution", "720x480").toString());

    applyButton = new Button("Apply", 0, 0 , 200, 200);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    applyButton->setCornerRadius(15);

    backButton = new Button("Back", 0, 0, 200, 200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(fullscreenText,0,0);
    addItem(fullscreenCheckbox,0,1, 0.2, 0.2, true);
    addItem(resolutionText,1,0);
    addItem(resolutionChoiceButton,1,1, 1, 0.6);
    addItem(applyButton,2,0);
    addItem(backButton,2,1);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::setResolution(fullscreenCheckbox->isChecked(), resolutionChoiceButton->getCurrentOption());
    });
}

void DisplaySettingsMenu::resize() {
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void DisplaySettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {
        fullscreenText->setText("Fullscreen");
        resolutionText->setText("Resolution");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        fullscreenText->setText("Plein écran");
        resolutionText->setText("Résolution");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
