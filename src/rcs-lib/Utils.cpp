/**
 * @file Utils.cpp
 * @author liam
 * @date 16/04/2024
 */

#include "Utils.hpp"

#include <spdlog/spdlog.h>

void GLClearError() {
    while (glGetError() != GL_NO_ERROR);
}

bool GLLogCall(const char* filename, const char* func, int line) {
    while (GLenum error = glGetError()) {
        spdlog::error("GLCall error :: code: {}, file: {}@{}, func: '{}'", error, filename, line, func);
        return false;
    }
    return true;
}

namespace rcs::utils {
    std::string readFile(const char* filepath) {
        std::ifstream file{filepath, std::ios::in};
        if (!file.is_open()) {
            spdlog::error("Error reading '{}'. File does not exist.", filepath);
            return "";
        }
        return { std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{} };
    }
} // namespace rcs::utils
