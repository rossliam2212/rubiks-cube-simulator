/**
 * @file Cube.cpp
 * @author liam
 * @date 17/04/2024
 */

#include "Cube.hpp"

namespace rcs {
    Cube::Cube(const glm::ivec3& position, const std::vector<gfx::Vertex>& vertices,
               const std::vector<unsigned int>& indices)
        : mesh{vertices, indices} {
        transform.position = position;
    }

    void Cube::render(gfx::Shader* shader, const glm::mat4& extraRot) {
        // extraRot applied before translation so cubies rotate around world origin
        model = extraRot * glm::translate(glm::mat4{1.f}, glm::vec3{transform.position});
        model = model * transform.orientation;
        model = glm::scale(model, transform.scale);
        shader->setUniformMat4f("model", model);
        mesh.render();
    }

    Transform& Cube::getTransform() {
        return transform;
    }
} // namespace rcs
