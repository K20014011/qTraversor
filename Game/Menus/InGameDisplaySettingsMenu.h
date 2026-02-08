#ifndef INGAMEDISPLAYSETTINGSMENU_H
#define INGAMEDISPLAYSETTINGSMENU_H


#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class InGameDisplaySettingsMenu : public Menu {
public:
    explicit InGameDisplaySettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Text *fullscreenText;
    Checkbox *fullscreenCheckbox;

    Text *resolutionText;
    MultiChoiceButton *resolutionChoiceButton;

    //Text *borderScreenButton;
    //Text *choiceColorButton;

    Button *applyButton;

    Button *backButton;
};

#endif // INGAMEDISPLAYSETTINGSMENU_H
