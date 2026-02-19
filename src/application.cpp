#include "application.h"

#include <cassert>
#include <conio.h>

#include "tools/global_settings.h"
#include "tools/keyboard_key.h"

static Application *instance = nullptr;

Application::Application() {
    instance = this;
};

Application::~Application() {
    instance = nullptr;
}

Application &Application::getInstance() {
    assert(instance && "Application instance is not initialized.");
    return *instance;
}

void Application::run() {
    game = std::make_unique<Game>();
    GlobalSettings::turnOnSupportForANSI();
    GlobalSettings::setFontSize();
    GlobalSettings::hideCursor();
    while (running) {
        GlobalSettings::clearScreen();
        game->render();
        globalKeyId = tolower(_getch()); // Get user input
        game->handleInputs();

        for (const std::unique_ptr<Layer> &layer: layerStack) {
            layer->onUpdate(0);
        }

        for (const std::unique_ptr<Layer> &layer: layerStack) {
            layer->onRender();
        }
    }
}

void Application::shutdown() {
    running = false;
}
