#ifndef INGAMESAVEMENU_H
#define INGAMESAVEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class InGameSaveMenu : public Menu {

public:
    explicit InGameSaveMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
    Panel *backgroundMenu;

    Button *firstSaveButton;
    Button *secondSaveButton;
    Button *thirdSaveButton;

    Button *backButton;
};

#endif // INGAMESAVEMENU_H
