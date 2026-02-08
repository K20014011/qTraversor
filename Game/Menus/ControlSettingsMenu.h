#ifndef CONTROLSETTINGSMENU_H
#define CONTROLSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class ControlSettingsMenu : public Menu {
public:
    explicit ControlSettingsMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;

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
#endif // CONTROLSETTINGSMENU_H
