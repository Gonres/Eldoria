#include "layer.h"

#include "application.h"

void Layer::queueTransition(std::unique_ptr<Layer> toLayer) const {
    std::vector<std::unique_ptr<Layer> > &layerStack = Application::getInstance().layerStack;
    for (std::unique_ptr<Layer> &layer: layerStack) {
        if (layer.get() == this) {
            layer = std::move(toLayer);
            return;
        }
    }
}
