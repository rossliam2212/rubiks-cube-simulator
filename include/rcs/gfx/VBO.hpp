/**
 * @file VBO.hpp
 * @author liam
 * @date 17/05/2024
 */

#ifndef RCS_VBO_HPP
#define RCS_VBO_HPP

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

#include "Utils.hpp"

namespace rcs::gfx {

    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec3 color;
    };

    class VBO {
    public:
        unsigned int id;

        VBO(const std::vector<Vertex>& vertices);
        ~VBO();

        void bind() const;
        void unbind() const;
    };

} // namespace rcs::gfx

#endif // RCS_VBO_HPP
