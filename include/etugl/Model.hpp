#pragma once

#include <etugl/Program.hpp>
#include <etugl/Texture.hpp>
#include <etugl/VertexArray.hpp>
#include <etugl/VertexLayout.hpp>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include <etugl/Types.hpp>
#include <core/logging.hpp>
#include <core/common.hpp>
#include <core/error.hpp>

#include <tiny_obj_loader.h>

namespace etugl {

namespace fs = std::filesystem;

struct Material {
    static constexpr std::string_view AMBIENT       = "u_Ambient";
    static constexpr std::string_view DIFFUSE       = "u_Diffuse";
    static constexpr std::string_view SPECULAR      = "u_Specular";
    static constexpr std::string_view TRANSMITTANCE = "u_Transmittance";
    static constexpr std::string_view EMISSION      = "u_Emission";

    static constexpr std::string_view IOR           = "u_Ior";
    static constexpr std::string_view SHININESS     = "u_Shininess";
    static constexpr std::string_view DISSOLVE      = "u_Dissolve";
    static constexpr std::string_view ILLUM         = "u_Illum";

    static constexpr std::string_view DIFF_TEX      = "u_TexDiff";
    static constexpr std::string_view SPEC_TEX      = "u_TexSpec";
    static constexpr std::string_view NORM_TEX      = "u_TexNorm";
    static constexpr std::string_view AMBIENT_TEX   = "u_TexAmbient";
    static constexpr std::string_view ROUGHNESS_TEX = "u_TexRoughness";
    static constexpr std::string_view EMISSIVE_TEX  = "u_TexEmissive";

    struct Slots {
      static constexpr int Diffuse      = 0;
      static constexpr int Specular     = 1;
      static constexpr int Normal       = 2;
      static constexpr int Ambient      = 3;
      static constexpr int Roughness    = 4;
      static constexpr int Emissive     = 5;
    };

    std::string name = "unnamed_material";

    vec3f ambient{};
    vec3f diffuse{};
    vec3f specular{};
    vec3f transmittance{};
    vec3f emission{}; 

    float ior = 1.0f;       
    float shininess = 0.0f; 
    float dissolve = 1.0f; 
    int   illum = 2; 

    std::optional<Texture2D> diffuse_tex;
    std::optional<Texture2D> normal_tex;
    std::optional<Texture2D> specular_tex;
    std::optional<Texture2D> ambient_tex;
    std::optional<Texture2D> roughness_tex;
    std::optional<Texture2D> emissive_tex;

    inline void bind(const Program& program) const {
        program.set_vec3f(std::string(AMBIENT), ambient);
        program.set_vec3f(std::string(DIFFUSE), diffuse);
        program.set_vec3f(std::string(SPECULAR), specular);
        program.set_vec3f(std::string(TRANSMITTANCE), transmittance);
        program.set_vec3f(std::string(EMISSION), emission);

        program.set_float(std::string(IOR), ior);
        program.set_float(std::string(SHININESS), shininess);
        program.set_float(std::string(DISSOLVE), dissolve);
        program.set_float(std::string(ILLUM), illum);

        if (diffuse_tex) {
          program.set_int(std::string(DIFF_TEX), Slots::Diffuse);
          diffuse_tex->bind(Slots::Diffuse);
        }

        if (specular_tex) {
          program.set_int(std::string(SPEC_TEX), Slots::Specular);
          specular_tex->bind(Slots::Specular);
        }

        if (normal_tex) {
          program.set_int(std::string(NORM_TEX), Slots::Normal);
          normal_tex->bind(Slots::Normal);
        }

        if (ambient_tex) {
          program.set_int(std::string(AMBIENT_TEX), Slots::Ambient);
          ambient_tex->bind(Slots::Ambient);
        }

        if (roughness_tex) {
          program.set_int(std::string(ROUGHNESS_TEX), Slots::Roughness);
          roughness_tex->bind(Slots::Roughness);
        }

        if (emissive_tex) {
          program.set_int(std::string(EMISSIVE_TEX), Slots::Emissive);
          emissive_tex->bind(Slots::Emissive);
        }
    }
};


class Mesh {
    std::string m_Label = "unnamed_mesh";
    size_t m_MaterialIdx = -1;
    VertexArray m_VAO;

    Mesh(std::string label, VertexArray&& vao, size_t material_id) :
        m_Label(std::move(label)), m_MaterialIdx(material_id), m_VAO(std::move(vao)) {}

public: 

    static core::Result<Mesh> create(const std::string& label, 
                                     const std::vector<float>& vertices, 
                                     const std::vector<u32>& indices,
                                     const size_t material_id = -1)
    {
        auto vao = TRY(VertexArray::create(
            vertices, indices,
            VertexLayout()
             .add<LayoutType::Float3>(0) // Position
             .add<LayoutType::Float3>(1) // Normal
             .add<LayoutType::Float4>(2) // Tangent
             .add<LayoutType::Float2>(3) // UV
        ));
        return Mesh(label, std::move(vao), material_id);
    }

    Mesh(const Mesh& other) = delete;

    Mesh& operator=(const Mesh& other) = delete;

    Mesh(Mesh&& other) noexcept = default;

    Mesh& operator=(Mesh&& other) noexcept = default;

    void swap(Mesh& other) {
        using std::swap;
        swap(m_Label, other.m_Label);
        swap(m_VAO, other.m_VAO);
        swap(m_MaterialIdx, other.m_MaterialIdx);
    }

    friend void swap(Mesh& first, Mesh& second) { first.swap(second); }

    inline void bind() const noexcept { m_VAO.bind(); }

    inline void draw() const noexcept { m_VAO.draw(); }

    [[nodiscard]] inline size_t material_idx() const { return m_MaterialIdx; }
};

class Model {
    fs::path m_Path;
    bool m_HasMapsFilped = true;
    std::vector<Mesh> m_Meshes;
    std::vector<Material> m_Materials;

    Model() = default;
    
public:

    static core::Result<Model> create(const fs::path& path, const bool flip_maps = true);

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;
    Model(Model&&) noexcept = default;
    Model& operator=(Model&&) noexcept = default;

    inline void draw(const Program& program) const {
        for (const auto& mesh : m_Meshes) {
            size_t mat_idx = mesh.material_idx();
            if (mat_idx != -1) m_Materials[mat_idx].bind(program);
            mesh.draw();
        }
    }

    inline void bind() const {
        for (const auto& mesh : m_Meshes) mesh.bind();
    }

private:
    core::Result<void> load_materials(const std::vector<tinyobj::material_t>& materials);

    core::Result<void> load_shapes(const std::vector<tinyobj::shape_t>& shapes,
                                   const tinyobj::attrib_t& attrib);

    inline vec3f fetch_position(const tinyobj::attrib_t& attrib, int idx) {
        if (idx < 0) return vec3f(0.0f);
        int o = 3 * idx;
        return vec3f(attrib.vertices[o + 0],
                     attrib.vertices[o + 1],
                     attrib.vertices[o + 2]);
    }

    inline vec3f fetch_normal(const tinyobj::attrib_t& attrib, int idx) { 
        if (idx < 0) return vec3f(0.0f);
        int o = 3 * idx;
        return vec3f(attrib.normals[o + 0],
                     attrib.normals[o + 1],
                     attrib.normals[o + 2]);
    }

    inline vec2f fetch_uv(const tinyobj::attrib_t& attrib, int idx) {
        if (idx < 0) return vec2f(0.0f);
        int o = 2 * idx;
        return vec2f(attrib.texcoords[o + 0],
                     attrib.texcoords[o + 1]);
    }

    inline void compute_TB(const vec3f& P0, const vec3f& P1, const vec3f& P2,
                           const vec2f& UV0, const vec2f& UV1, const vec2f& UV2,
                           vec3f& T, vec3f& B) 
    {
        vec3f E1 = P1 - P0; 
        vec3f E2 = P2 - P0;
        vec2f dUV1 = UV1 - UV0;
        vec2f dUV2 = UV2 - UV0;

        float det = dUV1.x() * dUV2.y() - dUV1.y() * dUV2.x();
        if (std::fabs(det) < 1e-12f) {
            T = vec3f(0.0f);
            B = vec3f(0.0f);
            return;
        }

        float r = 1.0f / det;
        T = (E1 * dUV2.y() - E2 * dUV1.y()) * r;
        B = (E2 * dUV1.x() - E1 * dUV2.x()) * r;
    }
};

}
