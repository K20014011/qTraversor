#ifndef LANGUAGESETTINGSMENU_H
#define LANGUAGESETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class LanguageSettingsMenu : public Menu {
public:
    explicit LanguageSettingsMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;

    Text *languageText;
    MultiChoiceButton *languageMultichoiceButton;

    Button *applyButton;

    Button *backButton;
};
#endif // LANGUAGESETTINGSMENU_H
