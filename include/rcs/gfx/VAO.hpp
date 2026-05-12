/**
 * @file VAO.hpp
 * @author liam
 * @date 17/05/2024
 */

#ifndef RCS_VAO_HPP
#define RCS_VAO_HPP

#include "VBO.hpp"

namespace rcs::gfx {
    class VAO {
    public:
        unsigned int id;

        VAO();
        ~VAO();

        void bind() const;
        void unbind() const;
        void addAttribute(const VBO& vbo, unsigned int index, unsigned int components,
                          unsigned int stride, const void* offset);
    };
} // namespace rcs::gfx

#endif // RCS_VAO_HPP
