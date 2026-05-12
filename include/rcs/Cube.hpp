/**
 * @file Cube.hpp
 * @author liam
 * @date 17/04/2024
 */

#ifndef RCS_CUBE_HPP
#define RCS_CUBE_HPP

#include "gfx/Mesh.hpp"

namespace rcs {
    struct Transform {
        glm::ivec3 position;
        glm::mat4 orientation{1.f};
        glm::vec3 scale{1.f, 1.f, 1.f};
    };

    class Cube {
    public:
        Cube(const glm::ivec3& position, const std::vector<gfx::Vertex>& vertices,
             const std::vector<unsigned int>& indices);
        ~Cube() = default;

        /** Render this cubie. extraRot is applied before translation for in-progress animations. */
        void render(gfx::Shader* shader, const glm::mat4& extraRot = glm::mat4{1.f});

        Transform& getTransform();

    private:
        Transform transform;
        glm::mat4 model{1.f};
        gfx::Mesh mesh;
    };
} // namespace rcs

#endif // RCS_CUBE_HPP
