#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class SettingsMenu : public Menu {
public:
    explicit SettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;

    Button *soundButton;
    Button *displayButton;
    Button *controlButton;
    Button *languageButton;
    Button *backButton;
};

#endif // SETTINGSMENU_H
