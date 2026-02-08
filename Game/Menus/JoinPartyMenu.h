#ifndef JOINPARTYMENU_H
#define JOINPARTYMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/TextInput.h"

class JoinPartyMenu : public Menu {

public:
    explicit JoinPartyMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
    Panel *backgroundMenu;

    TextInput *playerName;
    TextInput *ipAdress;
    Button *joinButton;

    Button *backButton;

};

#endif // JOINPARTYMENU_H
