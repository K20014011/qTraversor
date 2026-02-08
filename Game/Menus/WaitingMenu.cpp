#include "WaitingMenu.h"

#include "widget.h"

#include <QApplication>

WaitingMenu::WaitingMenu() : Menu() {
    setup();
}

WaitingMenu::~WaitingMenu() {

}

void WaitingMenu::setup() {
    background = new Panel(0,0, Widget::sceneData.width, Widget::sceneData.height);
    background->setTexture(":/textures/background.png");
    addToGroup(background);
}

void WaitingMenu::resize() {
    background->setItemSize(Widget::sceneData.width, Widget::sceneData.height);
}

void WaitingMenu::changeLanguage() {
    if(Widget::sceneData.language == "ENG")
    {

    }
    else if(Widget::sceneData.language == "FR")
    {

    }
};

