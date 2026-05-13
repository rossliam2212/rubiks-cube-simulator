/**
 * @file IBO.hpp
 * @author liam
 * @date 17/05/2024
 */

#ifndef RCS_IBO_HPP
#define RCS_IBO_HPP

#include <glad/glad.h>
#include <vector>

#include "Utils.hpp"

namespace rcs::gfx {
    class IBO {
    public:
        unsigned int id;

        IBO(const std::vector<unsigned int>& indices);
        ~IBO();

        void bind() const;
        void unbind() const;
    };
} // namespace rcs::gfx

#endif // RCS_IBO_HPP
