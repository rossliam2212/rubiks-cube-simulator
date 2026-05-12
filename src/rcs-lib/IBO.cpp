/**
 * @file IBO.cpp
 * @author liam
 * @date 17/05/2024
 */

#include "gfx/IBO.hpp"

namespace rcs::gfx {
    IBO::IBO(const std::vector<unsigned int>& indices) {
        GLCall(glGenBuffers(1, &id));
        GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id));
        GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW));
    }

    IBO::~IBO() {
        GLCall(glDeleteBuffers(1, &id));
    }

    void IBO::bind() const {
        GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id));
    }

    void IBO::unbind() const {
        GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
    }
} // namespace rcs::gfx
