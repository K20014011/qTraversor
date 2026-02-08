#ifndef INGAMELANGUAGEMENU_H
#define INGAMELANGUAGEMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/MultiChoiceButton.h"

class InGameLanguageSettingsMenu : public Menu {
public:
    explicit InGameLanguageSettingsMenu();
    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:

    Text *languageText;
    MultiChoiceButton *languageMultiChoice;

    Button *applyButton;

    Button *backButton;
};

#endif // INGAMELANGUAGEMENU_H
