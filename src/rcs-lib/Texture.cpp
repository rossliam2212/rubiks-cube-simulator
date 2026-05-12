/**
 * @file Texture.cpp
 * @author liam
 * @date 23/04/2024
 */

#include "gfx/Texture.hpp"

#include <spdlog/spdlog.h>

namespace rcs::gfx {

Texture::Texture(const char* path)
    : path{path} {
    load();
}

Texture::~Texture() {
    GLCall(glDeleteTextures(1, &id));
}

void Texture::enable() const {
    GLCall(glActiveTexture(GL_TEXTURE0));
    GLCall(glBindTexture(GL_TEXTURE_2D, id));
}

void Texture::disable() {
    GLCall(glBindTexture(GL_TEXTURE_2D, 0));
}

void Texture::load() {
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &width, &height, &bitDepth, 0);

    if (!data) {
        spdlog::error("Failed to load texture from - '{}'", path);
        stbi_image_free(data);
        return;
    }

    GLCall(glGenTextures(1, &id));
    GLCall(glBindTexture(GL_TEXTURE_2D, id));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
    GLCall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE));
    GLCall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
    GLCall(glGenerateMipmap(GL_TEXTURE_2D));
    GLCall(glBindTexture(GL_TEXTURE_2D, 0));

    spdlog::debug("Successfully loaded texture from - '{}'", path);
    stbi_image_free(data);
}

} // namespace rcs::gfx
