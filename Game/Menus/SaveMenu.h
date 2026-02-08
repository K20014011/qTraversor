#ifndef SAVEMENU_H
#define SAVEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class SaveMenu : public Menu {

public:
    explicit SaveMenu();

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

#endif // SAVEMENU_H
