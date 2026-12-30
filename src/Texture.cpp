#include <etugl/Texture.hpp>
#include <filesystem>
#include <core/logging.hpp>
#include <core/error.hpp>
#include <core/common.hpp>

namespace etugl {
   
template <GLenum T>
core::Result<Texture<T>> Texture<T>::create(const fs::path& path, const Params params, const bool flip) {
    Texture<T> tex;
    tex.m_IsFlipped = flip;

    int channels = 0, width = 0, height = 0;
    stbi_set_flip_vertically_on_load(flip);
    stbi_uc* buffer = stbi_load(path.c_str(), &width, &height, &channels, 0);
    stbi_set_flip_vertically_on_load(false);

    const std::string path_str = path.string();
    REQUIRE(buffer != nullptr, "Failed to load image", -1, VAR(path_str));

    tex.m_Height = height;
    tex.m_Width = width;

    GLenum format = 0;
    if (channels == 1)       format = GL_RED;
    else if (channels == 3)  format = GL_RGB;
    else if (channels == 4)  format = GL_RGBA;
    else {
        stbi_image_free(buffer);
        ERROR("Unsupported image channel count", -1, VAR(path_str), VAR(channels));
    }

    glGenTextures(1, &tex.m_ID);
    if (tex.m_ID == 0) {
        stbi_image_free(buffer);
        ERROR("glGenTextures: FAILED", -1, VAR(path_str));
    }

    glBindTexture(T, tex.m_ID);

    for (const auto& [pname, pval] : params)
        glTexParameteri(T, pname, pval);

    glTexImage2D(T, 0, format, tex.m_Width, tex.m_Height, 0, format, GL_UNSIGNED_BYTE, buffer);
    glBindTexture(T, 0);
    stbi_image_free(buffer);
    core::logging::info("Texture create: SUCCESS", VAR(tex.m_ID));
    return tex;
}

template <GLenum T>
Texture<T>::~Texture() {
    if (m_ID != 0) {
        core::logging::info("Texture destroy: SUCCESS", VAR(m_ID));
        glDeleteTextures(1, &m_ID);
    }
}

template class Texture<GL_TEXTURE_2D>;

}
