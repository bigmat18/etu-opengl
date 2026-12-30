#pragma once
#include <cstddef>
#include <ios>
#include <regex>
#include <fstream>
#include <string>
#include <filesystem>

#include <glad/glad.h>
#include <etugl/Types.hpp>
#include <core/logging.hpp>
#include <core/common.hpp>
#include <core/error.hpp>
#include <utility>

namespace etugl {

namespace fs = std::filesystem; 

template <GLenum T>
class Shader {
    u32 m_ID = 0;
    fs::path m_Path;

    Shader() = default;

public:
    static core::Result<Shader<T>> create(const fs::path& path) {
        Shader<T> shader;
        shader.m_Path = path;
        shader.m_ID = glCreateShader(T);
        REQUIRE(shader.m_ID != 0, "glCreateShader: FAILED", -1);

        const std::string shader_code = TRY(shader.read_file(path));
        const std::string post_process_code = TRY(shader.pre_process(shader_code));
        const char* final_code = post_process_code.c_str();

        glShaderSource(shader.m_ID, 1, &final_code, NULL);
        glCompileShader(shader.m_ID);

        REQUIRE(shader.is_valid(), "Shader compilation: FAILED", -1, VAR(shader.m_ID));
        core::logging::info("Shader create: SUCCESS", VAR(shader.m_ID));
        return shader;
    }

    ~Shader() {
        if (m_ID != 0) {
            u32 id = m_ID;
            glDeleteShader(m_ID);
            core::logging::info("Shader destroy: SUCCESS", VAR(id));
        }
    }

    Shader(const Shader& other) = delete;
    Shader& operator=(const Shader& other) = delete;

    Shader(Shader&& other) noexcept { swap(other); }
    Shader& operator=(Shader&& other) noexcept { swap(other); return *this; }

    void swap(Shader& other) noexcept {
        using std::swap;
        swap(m_ID, other.m_ID);
        swap(m_Path, other.m_Path);
    }

    friend void swap(Shader& first, Shader& second) noexcept { first.swap(second); }


    bool is_valid() const {
        if (!m_ID) {
            core::logging::warn("Shader invalid", VAR(m_ID));
            return false;
        }

        GLint compiled = 0;
        glGetShaderiv(m_ID, GL_COMPILE_STATUS, &compiled);
        const char* status_str = (compiled ? "SUCCESS" : "FAILED");
        core::logging::info("Compile status of shader", VAR(m_ID), VAR(status_str));

        GLint logLength = 0;
        glGetShaderiv(m_ID, GL_INFO_LOG_LENGTH, &logLength);

        if (logLength > 1) {
          std::string log;
          log.resize(static_cast<size_t>(logLength));
          GLsizei written = 0;
          glGetShaderInfoLog(m_ID, logLength, &written, log.data());
          if (written > 0)
                log.resize(static_cast<size_t>(written));

            if (compiled == GL_TRUE)
                core::logging::warn("Shader compiled but has warnings", VAR(m_ID), VAR(log));
            else
                core::logging::error("Shader failed to compile", VAR(m_ID), VAR(log));
        }

        return compiled == GL_TRUE;
    }

    [[nodiscard]] inline u32 get_ID() const noexcept { return m_ID; }

private:
    core::Result<std::string> read_file(const fs::path& path) const {
        std::ifstream file(path, std::ios::binary);
        std::string str = path.string();
        REQUIRE(file.is_open(), "Shader: cannot open file", -1, VAR(m_ID), VAR(str));

        std::string out;
        file.seekg(0, std::ios::end);
        const auto file_size = file.tellg();
        out.resize(static_cast<size_t>(file_size));
        file.seekg(0, std::ios::beg);

        if (!out.empty())
            file.read(&out[0], static_cast<std::streamsize>(out.size()));
        
        return out;
    }

    core::Result<std::string> pre_process(const std::string& code) const {
        std::string result;
        result.reserve(code.size());

        const std::regex re(R"(#include\s*<([^>\r\n]+)>)");

        u32 prev = 0;
        for (std::sregex_iterator it(code.begin(), code.end(), re), end; it != end; ++it) {
            const std::smatch& m = *it;

            const u32 start = static_cast<u32>(m.position());
            const u32 len = static_cast<u32>(m.length());
            const std::string header = m[1].str();

            result.append(code, prev, start - prev);

            fs::path header_path = m_Path.parent_path()/header;
            const std::string include_code = TRY(read_file(header_path));
            const std::string post_process_code = TRY(pre_process(include_code));

            result.append(post_process_code);

            prev = start + len;
        }
        result.append(code, prev, std::string::npos);
        return result;
    }
};


using VertexShader      = Shader<GL_VERTEX_SHADER>;
using FragmentShader    = Shader<GL_FRAGMENT_SHADER>;

}
