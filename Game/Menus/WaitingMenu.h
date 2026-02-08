#ifndef WAITINGMENU_H
#define WAITINGMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Panel.h"

class WaitingMenu : public Menu {

public:
    explicit WaitingMenu();
    virtual ~WaitingMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
};

#endif // WAITINGMENU_H
