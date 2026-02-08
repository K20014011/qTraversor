#ifndef INGAMESOUNDSETTINGS_H
#define INGAMESOUNDSETTINGS_H
#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class InGameSoundSettingsMenu : public Menu {
public:
    explicit InGameSoundSettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *backgroundMenu;

    Text *gameSoundText;
    Text *musicText;
    Text *soundEffectText;

    Button *gameSoundButton;
    Button *musicButton;
    Button *soundEffectButton;
    Button *backButton;

    Slider *gameSoundSlider;
    Slider *musicSlider;
    Slider *soundEffectSlider;
};
#endif // INGAMESOUNDSETTINGS_H
