#ifndef SOLOGAMEMENU_H
#define SOLOGAMEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"
#include "Engine/Widgets/Text.h"

class SoloGameMenu : public Menu {

public:
    explicit SoloGameMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
    Panel *backgroundMenu;

    // Button *settingsButton;

    Button *startButton;

    Text *mapText;
    MultiChoiceButton *mapMultiChoiceButton;

    Text *difficultyText;
    MultiChoiceButton *difficultyChoiceButton;

    Button *backButton;

};

#endif // MAINMENU_H
