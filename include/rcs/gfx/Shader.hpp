/**
 * @file Shader.hpp
 * @author liam
 * @date 16/04/2024
 */

#ifndef RCS_SHADER_HPP
#define RCS_SHADER_HPP

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Utils.hpp"

namespace rcs::gfx {
    class Shader {
    public:
        Shader(const char* vertex, const char* fragment);
        ~Shader();

        void enable() const;
        void disable() const;

        void setUniformMat4f(const char* name, const glm::mat4& matrix);
        void setUniform4f(const char* name, float f0, float f1, float f2, float f3);
        void setUniform3f(const char* name, float f0, float f1, float f2);
        void setUniform1f(const char* name, float f0);

    private:
        unsigned int id;

        const char* vertex;
        const char* fragment;

        int getUniformLocation(const char* name);
        void compile();
        void create(const char* code, unsigned int type) const;
    };
} // namespace rcs::gfx

#endif // RCS_SHADER_HPP
