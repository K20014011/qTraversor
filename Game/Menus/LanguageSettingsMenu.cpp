#include "LanguageSettingsMenu.h"

#include "widget.h"

#include <QObject>
#include <QPropertyAnimation>

LanguageSettingsMenu::LanguageSettingsMenu() : Menu() {
    setup();
}

void LanguageSettingsMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");

    languageText = new Text("Langage", 0,0,20);

    QStringList languageChoiceOption = { "ENG","FR" };

    languageMultichoiceButton = new MultiChoiceButton( 0,0,200,200, languageChoiceOption);
    languageMultichoiceButton->setTexture(":/textures/button.png",":/textures/checkbox_blue_left.png", ":/textures/checkbox_blue_right.png");

    applyButton = new Button("Apply",  0,0,200,200);
    applyButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    applyButton->setCornerRadius(15);

    backButton = new Button("Back",  0,0,200,200);
    backButton->setTexture(":/textures/button.png", ":/textures/broken_button.png", ":/textures/broken_button_pressed.png");
    backButton->setCornerRadius(15);

    addToGroup(background);

    addItem(languageText,0,0);
    addItem(languageMultichoiceButton,0,1,1,0.6);
    addItem(applyButton,1,0);
    addItem(backButton,1,1);

    QObject::connect(backButton, &Button::clicked, []() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.menuManager->switchMenu("SettingsMenu");
    });

    QObject::connect(applyButton, &Button::clicked, [this]() {
        Widget::sceneData.soundManager->playSound("rclick");
        Widget::sceneData.language = languageMultichoiceButton->getCurrentOption();
        Widget::sceneData.menuManager->changeMenuLanguage();
    });
}

void LanguageSettingsMenu::resize()
{
    applyLayout(Widget::sceneData.width, Widget::sceneData.height);

    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void LanguageSettingsMenu::changeLanguage(){
    if(Widget::sceneData.language == "ENG")
    {   
        languageText->setText("Langage");
        applyButton->setText("Apply");
        backButton->setText("Back");
    }
    else if(Widget::sceneData.language == "FR")
    {
        languageText->setText("Langage");
        applyButton->setText("Appliquer");
        backButton->setText("Retour");
    }
}
