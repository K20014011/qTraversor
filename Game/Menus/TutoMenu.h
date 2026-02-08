#ifndef TUTOMENU_H
#define TUTOMENU_H

#include "Engine/Menus/Menu.h"

#include "Engine/Widgets/Panel.h"
#include "Engine/Widgets/Button.h"

class TutoMenu : public Menu {
public:
    explicit TutoMenu();

    void setup() override;
    void resize() override;
    void changeLanguage() override;

private:
    Panel *background;
    Button *backButton;
};

#endif // TUTOMENU_H
