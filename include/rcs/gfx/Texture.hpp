/**
 * @file Texture.hpp
 * @author liam
 * @date 23/04/2024
 */

#ifndef RCS_TEXTURE_HPP
#define RCS_TEXTURE_HPP

#include <glad/glad.h>

#include "stb-image/stb_image.h"
#include "Utils.hpp"

namespace rcs::gfx {
    class Texture {
    public:
        Texture(const char* path);
        ~Texture();

        void enable() const;
        void disable();

    private:
        unsigned int id{0};
        int width{0};
        int height{0};
        int bitDepth{0};
        const char* path;

        void load();
    };
} // namespace rcs::gfx

#endif // RCS_TEXTURE_HPP
