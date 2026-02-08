#ifndef INGAMESETTINGSMENU_H
#define INGAMESETTINGSMENU_H

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

#include "Engine/Menus/Menu.h"
#include "Engine/Widgets/Button.h"

class InGameSettingsMenu : public Menu {
public:
    explicit InGameSettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Button *soundButton;
    Button *displayButton;
    Button *controlButton;
    Button *languageButton;
    Button *backButton;
};
#endif // INGAMESETTINGSMENU_H
