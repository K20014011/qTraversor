#ifndef PAUSEMENU_H
#define PAUSEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"

class PauseMenu : public Menu {
public:
    explicit PauseMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Button *saveButton;
    Button *loadSaveButton;
    Button *settingsButton;
    Button *backButton;
    Button *mainMenuButton;
};

#endif // PAUSEMENU_H
