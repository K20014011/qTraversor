#include "MenuManager.h"

#include "../../widget.h"

MenuManager::MenuManager(QObject *parent) : currentMenu(nullptr), currentOverlay(nullptr) {
    connect(&updateTimer, &QTimer::timeout, this, &MenuManager::updateMenus);
    updateTimer.start(32);
}

MenuManager::~MenuManager() {
    qDeleteAll(menus);
    menus.clear();
}

bool MenuManager::isCurrentMenu(Menu *menu) const {
    return menu == currentMenu;
}

void MenuManager::addMenu(const QString &name, Menu *menu) {
    menus[name] = menu;
}

void MenuManager::switchMenu(const QString &name) {
    if (menus.contains(name)) {
        if (currentMenu) {
            Widget::sceneData.scene->removeItem(currentMenu);
        }

        /*if (Widget::sceneData.game) {
            Map* map = Widget::sceneData.game->getCurrentMap();
            if (map) {
                map->update();
            }
        }*/

        currentMenu = menus[name];
        Widget::sceneData.scene->addItem(currentMenu);
    }
}

void MenuManager::closeMenu() {
    if (currentMenu) {
        Widget::sceneData.scene->removeItem(currentMenu);
    }
}

void MenuManager::enableOverlay(const QString &name) {
    if (menus.contains(name)) {
        if (currentOverlay) {
            Widget::sceneData.scene->removeItem(currentOverlay);
        }

        /*if (Widget::sceneData.game) {
            Map* map = Widget::sceneData.game->getCurrentMap();
            if (map) {
                map->update();
            }
        }*/

        currentOverlay = menus[name];
        Widget::sceneData.scene->addItem(currentOverlay);
    }
}

void MenuManager::disableOverlay() {
    if (currentOverlay) {
        Widget::sceneData.scene->removeItem(currentOverlay);
    }
}

void MenuManager::resizeMenus()
{
    for (auto it = menus.begin(); it != menus.end(); ++it) {
        if (!it.value()) {
            qWarning() << "Menu invalide (nullptr) détecté pour:" << it.key();
            continue;
        }

        it.value()->resize();
    }
}

void MenuManager::updateMenus() {
    for (auto it = menus.begin(); it != menus.end(); ++it) {
        if (!it.value()) {
            qWarning() << "Menu invalide (nullptr) détecté pour:" << it.key();
            continue;
        }
        it.value()->update();
    }
}

void MenuManager::changeMenuLanguage(){
    for (auto it = menus.begin(); it != menus.end(); ++it) {
        if (!it.value()) {
            qWarning() << "Menu invalide (nullptr) détecté pour:" << it.key();
            continue;
        }
        it.value()->changeLanguage();
    }
}
