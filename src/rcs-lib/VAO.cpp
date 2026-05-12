/**
 * @file VAO.cpp
 * @author liam
 * @date 17/05/2024
 */

#include "gfx/VAO.hpp"

namespace rcs::gfx {
    VAO::VAO() {
        glGenVertexArrays(1, &id);
    }

    VAO::~VAO() {
        glDeleteVertexArrays(1, &id);
    }

    void VAO::bind() const {
        glBindVertexArray(id);
    }

    void VAO::unbind() const {
        glBindVertexArray(0);
    }

    void VAO::addAttribute(const VBO& vbo, const unsigned int index, const unsigned int components,
                           const unsigned int stride, const void* offset) {
        vbo.bind();
        glEnableVertexAttribArray(index);
        glVertexAttribPointer(index, components, GL_FLOAT, GL_FALSE, stride, offset);
        vbo.unbind();
    }
} // namespace rcs::gfx
