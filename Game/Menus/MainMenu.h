#ifndef MAINMENU_H
#define MAINMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class MainMenu : public Menu {

public:
    explicit MainMenu();
    virtual ~MainMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Button *settingsButton;

    Button *playSoloButton;
    Button *playMultiButton;
    Button *tutoButton;
    Button *exitButton;

    Panel *background;

    MultiChoiceButton* choice;
};

#endif // MAINMENU_H
