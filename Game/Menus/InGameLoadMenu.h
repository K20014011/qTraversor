#ifndef INGAMELOADMENU_H
#define INGAMELOADMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"

class InGameLoadMenu : public Menu {

public:
    explicit InGameLoadMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Button *firstSaveButton;
    Button *secondSaveButton;
    Button *thirdSaveButton;

    Button *backButton;
};

#endif // INGAMELOADMENU_H
