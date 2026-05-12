/**
 * @file Mesh.hpp
 * @author liam
 * @date 16/04/2024
 */

#ifndef RCS_MESH_HPP
#define RCS_MESH_HPP

#include <vector>

#include "VAO.hpp"
#include "VBO.hpp"
#include "IBO.hpp"
#include "Shader.hpp"

namespace rcs::gfx {
    class Mesh {
    public:
        Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
        ~Mesh() = default;

        void render();

    private:
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        VAO vao;
        VBO vbo;
        IBO ibo;

        void setup();
    };
} // namespace rcs::gfx

#endif // RCS_MESH_HPP
