/**
 * @file Layer.hpp
 * @author liam
 */

#ifndef RCS_LAYER_HPP
#define RCS_LAYER_HPP

#include <vector>
#include <memory>

namespace rcs {
    class Layer {
    public:
        virtual ~Layer() = default;
        virtual void onRender() = 0;
    };

    class LayerStack {
    public:
        void push(std::unique_ptr<Layer> layer) {
            layers.push_back(std::move(layer));
        }

        void renderAll() const {
            for (auto& layer : layers)
                layer->onRender();
        }

    private:
        std::vector<std::unique_ptr<Layer>> layers;
    };
} // namespace rcs

#endif // RCS_LAYER_HPP
