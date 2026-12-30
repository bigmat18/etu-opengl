#include <etugl/Buffers.hpp> 
#include <etugl/Program.hpp>
#include <etugl/Types.hpp>
#include <etugl/VertexArray.hpp>
#include <etugl/VertexLayout.hpp>
#include <etugl/Window.hpp> 
#include <filesystem> 
#include <vector> 
#include <core/logging.hpp>
#include <core/common.hpp>
#ifdef assert
#undef assert
#endif
#include <core/massert.hpp>

#include <core/error.hpp>
#include "format_json.hpp"

#ifdef assert
#undef assert
#endif

static const std::vector<float> vertices = {
    // positions         // texture coords
    1.0f,  1.0f, 0.0f,   1.0f, 1.0f, // top right
    1.0f, -1.0f, 0.0f,   1.0f, 0.0f, // bottom right
    -1.0f, -1.0f, 0.0f,  0.0f, 0.0f, // bottom left
    -1.0f,  1.0f, 0.0f,  0.0f, 1.0f  // top left 
};

static const std::vector<etugl::u32> indices = { 
    0, 1, 3, // first triangle 
    1, 2, 3  // second triangle
}; 

int main(int argc, char** argv) {
    const fs::path path = fs::path(std::string(argv[argc-1])).parent_path();
    std::vector<Primitive> primitives;
    std::vector<int> nodes;
    std::vector<int> parent;
    std::vector<std::vector<int>> children;

    massert(format_json(path/"assets/scene.json", primitives, nodes, parent, children),
            "Error in json import"); 

    etugl::Window window = UNWRAP(etugl::WinPerspective::create({
        .m_Width = 800, 
        .m_Height = 800,
        .m_Title = "06-raymarching", 
        .m_BGColor = bmath::Color(0x1E1E1EFF)
    }));
    etugl::Camera& camera = window.camera();

    etugl::VertexArray vao = UNWRAP(etugl::VertexArray::create(
        vertices, indices, 
        etugl::VertexLayout() 
            .add<etugl::LayoutType::Float3>(0)
            .add<etugl::LayoutType::Float2>(1)
    )); 
 
    vao.bind(); 
    etugl::Program program = UNWRAP(etugl::Program::create(path/"vert.glsl", path/"frag.glsl")); 

    program.bind(); 

    size_t num_primitives = primitives.size(); 
    core::logging::info("Setting up primitives from JSON", VAR(num_primitives));

    for (int i = 0; i < num_primitives; ++i) { 
        const Primitive& primitive = primitives[i]; 
        const etugl::mat4f inverse_matrix = UNWRAP(bmath::inverse(primitive.matrix));

        std::string base_name = "u_Primitives[" + std::to_string(i) + "]";
        program.set_float(base_name + ".type",      primitive.type);
        program.set_vec4f(base_name + ".color",     primitive.color);
        program.set_mat4f(base_name + ".model",     primitive.matrix);
        program.set_mat4f(base_name + ".inv_model", inverse_matrix); 
    } 
    
    // Renderer loop 
    while (!window.is_closed()) { 
        glClear(GL_COLOR_BUFFER_BIT); 
        window.update(); 

        program.bind();
        etugl::mat4f view = camera.view();
        etugl::mat4f projection = camera.projection();
        etugl::vec3f cam_pos = camera.position();

        program.set_vec3f("u_ViewPos", cam_pos); 
        program.set_mat4f("u_View", view);
        program.set_mat4f("u_InvView", UNWRAP(bmath::inverse(view)));
        program.set_mat4f("u_Projection", projection); 

        program.set_vec2f("u_Resolution",
            etugl::vec2f((float)camera.width(), (float)camera.height())
        );

        vao.draw();

        window.swap();
        glfwPollEvents();
    }

    return 0;
}
