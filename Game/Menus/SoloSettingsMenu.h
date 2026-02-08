#ifndef SOLOSETTINGSMENU_H
#define SOLOSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class SoloSettingsMenu : public Menu {
public:
    explicit SoloSettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
    Panel *backgroundMenu;

    Button *newGameButton;
    Button *loadSaveButton;

    Button *backButton;
};
#endif // SOLOSETTINGSMENU_H
