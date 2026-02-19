#ifndef GAMERPG_LAYER_H
#define GAMERPG_LAYER_H
#include <memory>

class Layer {
public:
    virtual ~Layer() = default;

    virtual void onUpdate(float fs) = 0;

    virtual void onRender() = 0;

    template<std::derived_from<Layer> T, typename... Args>
    void TransitionTo(Args &&... args) {
        queueTransition(std::make_unique<T>(std::forward<Args>(args)...));
    }

private:
    void queueTransition(std::unique_ptr<Layer> toLayer) const;
};

#endif //GAMERPG_LAYER_H
