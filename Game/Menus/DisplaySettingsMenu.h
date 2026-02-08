#ifndef DISPLAYSETTINGSMENU_H
#define DISPLAYSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Checkbox.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class DisplaySettingsMenu : public Menu {
public:
    explicit DisplaySettingsMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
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
#endif // DISPLAYSETTINGSMENU_H
