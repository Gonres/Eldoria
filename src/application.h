#ifndef APPLICATION_H
#define APPLICATION_H

#include <memory>

#include "game.h"
#include "layer.h"

class Application {
public:
    Application();

    Application(const Application &) = delete;

    Application &operator=(const Application &) = delete;

    Application(Application &&) noexcept = delete;

    Application &operator=(Application &&) noexcept = delete;

    ~Application();

    void run();

    void shutdown();

    static Application &getInstance();

    template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
    void pushLayer() {
        layerStack.push_back(std::make_unique<TLayer>());
    }

    template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
    TLayer *getLayer() {
        for (std::unique_ptr<Layer> &layer: layerStack) {
            if (auto casted = dynamic_cast<TLayer *>(layer.get())) {
                return casted;
            }
        }
        return nullptr;
    }

private:
    bool running = true;
    std::unique_ptr<Game> game;
    std::vector<std::unique_ptr<Layer> > layerStack;

    friend class Layer;
};

#endif //APPLICATION_H
