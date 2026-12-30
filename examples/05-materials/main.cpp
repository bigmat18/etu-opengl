#include <etugl/Camera.hpp>
#include <etugl/Model.hpp>
#include <etugl/Buffers.hpp>
#include <etugl/Program.hpp>
#include <etugl/Types.hpp>
#include <etugl/VertexArray.hpp>
#include <etugl/VertexLayout.hpp>
#include <etugl/Window.hpp>
#include <filesystem>

 
int main (int argc, char *argv[]) { 
    const fs::path path = fs::path(std::string(argv[argc-1])).parent_path();
 
    // Window creation with OpenGL context
    etugl::Window window = UNWRAP(etugl::WinPerspective::create());
    etugl::Camera& camera = window.camera();

    etugl::Model mesh = UNWRAP(etugl::Model::create(path/"assets/cyborg/cyborg.obj")); 

    mesh.bind(); 

    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_CULL_FACE);  

    // Create program with VertexShader + FragmentShader
    etugl::Program program = UNWRAP(etugl::Program::create(path/"vs.glsl", path/"fs.glsl"));

    // Renderer loop 
    while (!window.is_closed()) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
        window.update();

        program.bind();    

        etugl::mat4f model = etugl::mat4f::identity();
        etugl::vec3f position = camera.position();
        etugl::mat4f view = camera.view();
        etugl::mat4f projection = camera.projection();
           
        program.set_mat4f("u_Model", model);
        program.set_vec3f("u_ViewPos", position);
        program.set_mat4f("u_View", view);
        program.set_mat4f("u_Projection", projection);
        mesh.draw(program);

        window.swap();
        glfwPollEvents();
    }

    return 0;
}
