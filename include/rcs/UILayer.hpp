/**
 * @file UILayer.hpp
 * @author liam
 */

#ifndef RCS_UILAYER_HPP
#define RCS_UILAYER_HPP

#include "Layer.hpp"
#include "RubiksCube.hpp"
#include "gfx/Camera.hpp"

#include <glm/glm.hpp>

namespace rcs {
    class UILayer : public Layer {
    public:
        UILayer(RubiksCube* cube, gfx::Camera* camera) : cube{cube}, camera{camera} {}

        void onRender() override;

        /** Must be called each frame before onRender so face markers project correctly. */
        void setProjection(const glm::mat4& proj) { projection = proj; }

    private:
        RubiksCube* cube;
        gfx::Camera* camera;
        glm::mat4 projection{1.f};
    };
} // namespace rcs

#endif // RCS_UILAYER_HPP
