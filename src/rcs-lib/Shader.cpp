/**
 * @file Shader.cpp
 * @date 16/04/2024
 */

#include "gfx/Shader.hpp"

#include <spdlog/spdlog.h>

namespace rcs::gfx {

Shader::Shader(const char* vertex, const char* fragment)
    : vertex{vertex},
      fragment{fragment} {
    compile();
}

Shader::~Shader() {
    disable();
    GLCall(glDeleteProgram(id));
}

void Shader::enable() const {
    GLCall(glUseProgram(id));
}

void Shader::disable() const {
    GLCall(glUseProgram(0));
}

void Shader::setUniformMat4f(const char* name, const glm::mat4& matrix) {
    GLCall(glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix)));
}

void Shader::setUniform4f(const char* name, float f0, float f1, float f2, float f3) {
    GLCall(glUniform4f(getUniformLocation(name), f0, f1, f2, f3));
}

void Shader::setUniform3f(const char* name, float f0, float f1, float f2) {
    GLCall(glUniform3f(getUniformLocation(name), f0, f1, f2));
}

void Shader::setUniform1f(const char* name, float f0) {
    GLCall(glUniform1f(getUniformLocation(name), f0));
}

int Shader::getUniformLocation(const char* name) {
    const int location = glGetUniformLocation(id, name);
    return location;
}

void Shader::compile() {
    id = glCreateProgram();
    if (!id) {
        spdlog::error("Error creating shader program.");
        return;
    }
    spdlog::debug("Successfully created shader program.");

    const std::string vertexSrc = rcs::utils::readFile(vertex);
    const std::string fragmentSrc = rcs::utils::readFile(fragment);

    if (vertexSrc.empty()) {
        spdlog::error("Error reading vertex shader - '{}'", vertex);
        spdlog::error("Shader Code:\n {}", vertexSrc);
    }
    spdlog::debug("Successfully read vertex shader from - '{}'", vertex);

    if (fragmentSrc.empty()) {
        spdlog::error("Error reading fragment shader - '{}'", fragment);
        spdlog::error("Shader Code:\n {}", fragmentSrc);
    }
    spdlog::debug("Successfully read fragment shader from - '{}'", fragment);

    create(vertexSrc.c_str(), GL_VERTEX_SHADER);
    create(fragmentSrc.c_str(), GL_FRAGMENT_SHADER);

    int result = 0;
    char log[1024]{};

    GLCall(glLinkProgram(id));
    GLCall(glGetProgramiv(id, GL_LINK_STATUS, &result));
    if (!result) {
        GLCall(glGetProgramInfoLog(id, sizeof(log), nullptr, log));
        spdlog::error("Error linking program :: {}", log);
        return;
    }
    spdlog::debug("Successfully linked shader program.");

    GLCall(glValidateProgram(id));
}

void Shader::create(const char* code, const unsigned int type) const {
    const char* name = type == GL_VERTEX_SHADER ? "vertex" : "fragment";
    const unsigned int theShader = glCreateShader(type);

    if (!theShader) {
        spdlog::error("Error creating {} shader.", name);
        return;
    }

    const char* theCode[1] = { code };
    int codeLength[1] = { static_cast<int>(std::strlen(code)) };

    GLCall(glShaderSource(theShader, 1, theCode, codeLength));
    GLCall(glCompileShader(theShader));

    int result = 0;
    char log[1024]{};

    GLCall(glGetShaderiv(theShader, GL_COMPILE_STATUS, &result));
    if (!result) {
        GLCall(glGetShaderInfoLog(theShader, sizeof(log), nullptr, log));
        spdlog::error("Error compiling {} shader :: {}", name, log);
        GLCall(glDetachShader(id, theShader));
        GLCall(glDeleteShader(theShader));
        return;
    }
    spdlog::debug("Successfully compiled {} shader.", name);

    GLCall(glAttachShader(id, theShader));
}

} // namespace rcs::gfx
