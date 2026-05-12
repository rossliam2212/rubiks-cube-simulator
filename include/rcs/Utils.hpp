/**
 * @file Utils.hpp
 * @author liam
 * @date 16/04/2024
 */

#ifndef RCS_UTILS_HPP
#define RCS_UTILS_HPP

#include <GL/glew.h>
#include <fstream>
#include <string>

#define ASSERT(x) if ((!x)) __builtin_debugtrap()
#define GLCall(x) GLClearError();                           \
    x;                                                      \
    ASSERT(GLLogCall(__FILE_NAME__, #x, __LINE__))          \

void GLClearError();
bool GLLogCall(const char* filename, const char* func, int line);

namespace rcs::utils {
    std::string readFile(const char* filepath);
} // namespace rcs::utils

#endif // RCS_UTILS_HPP
