#ifndef LOADMENU_H
#define LOADMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class LoadMenu : public Menu {

public:
    explicit LoadMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;

    Button *firstSaveButton;
    Button *secondSaveButton;
    Button *thirdSaveButton;

    Button *backButton;
};

#endif // LOADMENU_H
