#include <etugl/Texture.hpp>
#include <etugl/Buffers.hpp>
#include <etugl/Program.hpp>
#include <etugl/Types.hpp>
#include <etugl/VertexArray.hpp>
#include <etugl/VertexLayout.hpp>

#include <etugl/Window.hpp>
#include <filesystem>
#include <vector>

static const std::vector<float> vertices = {
    // positions          // colors           // texture coords
    0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f, // top right
    0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f, // bottom left
    -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f  // top left 
};

static const std::vector<etugl::u32> indices = {
    0, 1, 3, // first triangle
    1, 2, 3  // second triangle
};

int main (int argc, char *argv[]) { 
    const fs::path path = fs::path(std::string(argv[argc-1])).parent_path();

    // Window creation with OpenGL context
    etugl::Window window = UNWRAP(etugl::WinNoCamera::create());

    // Create vao with VBO + EBO + Layout
    etugl::VertexArray vao = UNWRAP(etugl::VertexArray::create(
        vertices, indices, 
        etugl::VertexLayout()
            .add<etugl::LayoutType::Float3>(0)
            .add<etugl::LayoutType::Float3>(1)
            .add<etugl::LayoutType::Float2>(2)
    ));

    // Create program with VertexShader + FragmentShader
    etugl::Program program = UNWRAP(etugl::Program::create(path/"vs.glsl", path/"fs.glsl"));

    // Load and create texture
    etugl::Texture2D texture = UNWRAP(etugl::Texture2D::create(
        path/"assets/awesomeface.png",
       {{GL_TEXTURE_MIN_FILTER, GL_LINEAR},
        {GL_TEXTURE_MAG_FILTER, GL_LINEAR}}
    ));
   
    // Tell openglfor each sampler to which texture unit it belogs to
    program.bind();
    program.set_int("u_Texture", 0);

    // Renderer loop
    while (!window.is_closed()) {
        glClear(GL_COLOR_BUFFER_BIT);

        texture.bind();
        program.bind();
        vao.draw();

        window.swap();
        glfwPollEvents();
    }

    return 0;
}
