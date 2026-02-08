#ifndef CREATEPARTYMENU_H
#define CREATEPARTYMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/TextInput.h"

class CreatePartyMenu : public Menu {

public:
    explicit CreatePartyMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;

    Button *startButton;

    Text *mapText;
    MultiChoiceButton *mapMultiChoiceButton;

    Text *difficultyText;
    MultiChoiceButton *difficultyChoiceButton;

    TextInput *playerName;
    Text *connectedPlayerCount;

    Button *backButton;

};

#endif // CREATEPARTYMENU_H
