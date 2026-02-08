#ifndef INGAMECONTROLSETTINGSMENU_H
#define INGAMECONTROLSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class InGameControlSettingsMenu : public Menu {
public:
    explicit InGameControlSettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Text *upButton;
    Text *downButton;
    Text *leftButton;
    Text *rightButton;

    Button *upButtonValue;
    Button *downButtonValue;
    Button *leftButtonValue;
    Button *rightButtonValue;

    Button *backButton;
};

#endif // INGAMECONTROLSETTINGSMENU_H
