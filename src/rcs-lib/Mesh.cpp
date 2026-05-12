/**
 * @file Mesh.cpp
 * @author liam
 * @date 16/04/2024
 */

#include "gfx/Mesh.hpp"

namespace rcs::gfx {
    // Vertex attribute layout locations (must match defaultVertex.glsl)
    static constexpr unsigned int ATTR_POSITION = 0;
    static constexpr unsigned int ATTR_NORMAL = 1;
    static constexpr unsigned int ATTR_COLOR = 2;

    Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices)
        : vertices{vertices},
          indices{indices},
          vbo{vertices},
          ibo{indices} {
        setup();
    }

    void Mesh::render() {
        vao.bind();
        ibo.bind();

        GLCall(glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, nullptr));

        ibo.unbind();
        vao.unbind();
    }

    void Mesh::setup() {
        vao.bind();

        vao.addAttribute(vbo, ATTR_POSITION, 3, sizeof(Vertex), (const void*)0);
        vao.addAttribute(vbo, ATTR_NORMAL,   3, sizeof(Vertex), (const void*)offsetof(Vertex, normal));
        vao.addAttribute(vbo, ATTR_COLOR,    3, sizeof(Vertex), (const void*)offsetof(Vertex, color));

        vao.unbind();
        vbo.unbind();
        ibo.unbind();
    }
} // namespace rcs::gfx
