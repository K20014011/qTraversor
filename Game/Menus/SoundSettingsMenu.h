#ifndef SOUNDSETTINGSMENU_H
#define SOUNDSETTINGSMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Button.h"
#include "Engine/Widgets/Slider.h"
#include "Engine/Widgets/Text.h"
#include "Engine/Widgets/Panel.h"

class SoundSettingsMenu : public Menu {
public:
    explicit SoundSettingsMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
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
#endif // SOUNDSETTINGSMENU_H
