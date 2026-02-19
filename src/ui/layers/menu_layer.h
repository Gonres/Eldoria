#ifndef GAMERPG_MENU_LAYER_H
#define GAMERPG_MENU_LAYER_H
#include "../menu.h"
#include "../../layer.h"

class MenuLayer final : public Layer {
public:
    MenuLayer();

    ~MenuLayer() override = default;

    void onUpdate(float fs) override;

    void onRender() override;

private:
    Menu menu;
};

#endif //GAMERPG_MENU_LAYER_H
