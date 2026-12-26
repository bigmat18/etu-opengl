#pragma once

#include <cstdint>
#include <filesystem>
#include <bmath/matrix.hpp>
#include <bmath/vector.hpp>

namespace fs = std::filesystem;

namespace etugl {
    using u8    = uint8_t; 
    using u16   = uint16_t;
    using u32   = uint32_t;
    using u64   = uint64_t;

    using i8    = int8_t; 
    using i16   = int16_t;
    using i32   = int32_t;
    using i64   = int64_t;

    using vec1f = bmath::Vec1f;
    using vec2f = bmath::Vec2f;
    using vec3f = bmath::Vec3f;
    using vec4f = bmath::Vec4f;

    using vec1i = bmath::Vec1i;
    using vec2i = bmath::Vec2i;
    using vec3i = bmath::Vec3i;
    using vec4i = bmath::Vec4i;

    using vec1u = bmath::Vector<u32, 1>;
    using vec2u = bmath::Vector<u32, 2>;
    using vec3u = bmath::Vector<u32, 3>;
    using vec4u = bmath::Vector<u32, 4>;

    using mat2f = bmath::Mat2f;
    using mat3f = bmath::Mat3f;
    using mat4f = bmath::Mat4f;

    using c16 = char16_t;
    using c32 = char32_t;
}
