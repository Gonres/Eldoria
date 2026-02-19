#include "menu_layer.h"

MenuLayer::MenuLayer() : menu(Menu()) {
}

void MenuLayer::onUpdate(float fs) {
    menu.handleMenuInput();
}

void MenuLayer::onRender() {
}
