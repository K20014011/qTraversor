#ifndef MENUMANAGER_H
#define MENUMANAGER_H

#include <QMap>
#include <QString>
#include <QTimer>
#include <QObject>

#include "Menu.h"

class MenuManager : public QObject {
    Q_OBJECT

public:
    explicit MenuManager(QObject *parent = nullptr);
    ~MenuManager();

    void addMenu(const QString &name, Menu *menu);
    void switchMenu(const QString &name);
    void closeMenu();

    void enableOverlay(const QString &name);
    void disableOverlay();

    bool isCurrentMenu(Menu *menu) const;

    void resizeMenus();
    void updateMenus();
    void changeMenuLanguage();

private:
    QMap<QString, Menu*> menus;
    Menu *currentMenu;
    Menu *currentOverlay;

    QTimer updateTimer;
};

#endif // MENUMANAGER_H
