/**
 * @file VBO.cpp
 * @author liam
 * @date 17/05/2024
 */

#include "gfx/VBO.hpp"

namespace rcs::gfx {
    VBO::VBO(const std::vector<Vertex>& vertices) {
        GLCall(glGenBuffers(1, &id));
        GLCall(glBindBuffer(GL_ARRAY_BUFFER, id));
        GLCall(glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW));
    }

    VBO::~VBO() {
        GLCall(glDeleteBuffers(1, &id));
    }

    void VBO::bind() const {
        GLCall(glBindBuffer(GL_ARRAY_BUFFER, id));
    }

    void VBO::unbind() const {
        GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
    }
} // namespace rcs::gfx
