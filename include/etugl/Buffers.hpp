#pragma once

#include <cstdint>
#include <core/error.hpp>
#include <utility>
#include <vector>
#include <string_view>
#include <glad/glad.h>

#include <etugl/VertexLayout.hpp>
#include <etugl/Types.hpp>
#include <core/logging.hpp>
#include <core/common.hpp>

namespace etugl {

template <GLenum type, typename T>
class Buffer {
    static constexpr std::string_view name = 
        (type == GL_ARRAY_BUFFER ? "VertexBuffer" : "IndexBuffer"); 
    u32 m_ID = 0;

    Buffer() = default;

public:

    static core::Result<Buffer<type, T>> create(const std::vector<T>& data) {
        u32 id = 0;
        glGenBuffers(1, &id);
        REQUIRE(id != 0, "glGenBuffers: FAILED", -1, VAR(name));

        auto buffer = Buffer();
        buffer.m_ID = id;

        if (data.empty())
            core::logging::warn("Buffer created with empty data", VAR(name), VAR(buffer.m_ID));

        glBindBuffer(type, buffer.m_ID);
        glBufferData(type, data.size() * sizeof(T), 
                     data.data(), GL_STATIC_DRAW);

        REQUIRE(glGetError() == GL_NO_ERROR, "Buffer creation: FAILED", -1, VAR(name), VAR(buffer.m_ID));

        glBindBuffer(type, 0);
        core::logging::info("Buffer create: SUCCESS", VAR(name), VAR(buffer.m_ID)); 
        return buffer;
    }

    Buffer(const Buffer& other) = delete;

    Buffer& operator=(const Buffer& other) = delete;

    Buffer(Buffer&& other) noexcept { swap(other); }

    Buffer& operator= (Buffer&& other) noexcept { swap(other);return *this; }

    void swap(Buffer& other) {
        using std::swap;
        swap(m_ID, other.m_ID);
    }

    friend void swap(Buffer& first, Buffer& second) { first.swap(second); }

    ~Buffer() {
        if (m_ID != 0) {
            u32 id = m_ID;
            glDeleteBuffers(1, &m_ID);
            core::logging::info("Buffer destroy: SUCCESS", VAR(name), VAR(id));
        }
    }

    inline void bind() const { glBindBuffer(type, m_ID); };

    inline void unbind() const { glBindBuffer(type, 0); };
};

using VertexBuffer = Buffer<GL_ARRAY_BUFFER, float>;
using IndexBuffer = Buffer<GL_ELEMENT_ARRAY_BUFFER, u32>;

}
