/**
 * @file Utils.hpp
 * @author liam
 * @date 16/04/2024
 */

#ifndef RCS_UTILS_HPP
#define RCS_UTILS_HPP

#include <glad/glad.h>
#include <fstream>
#include <string>

#if defined(_MSC_VER)
    #define RCS_DEBUG_BREAK() __debugbreak()
#elif defined(__has_builtin) && __has_builtin(__builtin_debugtrap)
    #define RCS_DEBUG_BREAK() __builtin_debugtrap()
#else
    #include <csignal>
    #define RCS_DEBUG_BREAK() std::raise(SIGTRAP)
#endif

#ifndef __FILE_NAME__
    #define __FILE_NAME__ __FILE__
#endif

#define ASSERT(x) if (!(x)) RCS_DEBUG_BREAK()
#define GLCall(x) GLClearError();                           \
    x;                                                      \
    ASSERT(GLLogCall(__FILE_NAME__, #x, __LINE__))

void GLClearError();
bool GLLogCall(const char* filename, const char* func, int line);

namespace rcs::utils {
    std::string readFile(const char* filepath);
} // namespace rcs::utils

#endif // RCS_UTILS_HPP
