#include <etugl/Camera.hpp>
#include <core/logging.hpp>
#include <core/error.hpp>
#include <core/common.hpp>
#include <etugl/Window.hpp>

namespace etugl {

template <typename T>
core::Result<Window<T>> Window<T>::create(const WindowProps props) {
    Window<T> win;
    win.m_Props = props;

    REQUIRE(glfwInit(), "GLFW init: FAILED", -1);
    core::logging::info("GLFW init: SUCCESS");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    win.m_Window = glfwCreateWindow(
        win.m_Props.m_Width, win.m_Props.m_Height,
        win.m_Props.m_Title.c_str(), NULL, NULL);
    REQUIRE(win.m_Window != nullptr, "Window creation: FAILED", -1);

    const void* window = static_cast<const void*>(win.m_Window);
    core::logging::info("Window create: SUCCESS", VAR(window));
    glfwMakeContextCurrent(win.m_Window);

    REQUIRE(gladLoadGL(), "GLAD loading: FAILED", -1);
    core::logging::info("GLAD loading: SUCCESS");

    const char* vendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    const char* renderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    const char* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));

    core::logging::debug("GL Vendor", VAR(vendor));
    core::logging::debug("GL Renderer", VAR(renderer));
    core::logging::debug("GL Version", VAR(version));

    #ifdef __APPLE__
        const char *glslVersion = reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION));
        core::logging::debug("GLSL Version", VAR(glslVersion));
    #endif

    glClearColor(win.m_Props.m_BGColor.rf(), win.m_Props.m_BGColor.gf(), win.m_Props.m_BGColor.bf(), win.m_Props.m_BGColor.af());
    glfwSetWindowUserPointer(win.m_Window, &win);

    core::logging::debug("Window: setup window resize callback", VAR(window));
    glfwSetWindowSizeCallback(win.m_Window, [](GLFWwindow* window, int width, int height) {
        auto* self = static_cast<Window<T>*>(glfwGetWindowUserPointer(window));
        self->m_Props.m_Width = width;
        self->m_Props.m_Height = height;

        if constexpr (HasT) {
            self->m_Camera.width() = width;
            self->m_Camera.height() = height;
        }

        glViewport(0, 0, width, height);
    });

    if constexpr (HasT) {
        glfwSetInputMode(win.m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        core::logging::debug("Window: setup cursor pos callback", VAR(window));
        glfwSetCursorPosCallback(win.m_Window, [](GLFWwindow* window, double pos_x, double pos_y) {
            auto* self = static_cast<Window<T>*>(glfwGetWindowUserPointer(window));
            self->m_Camera.update_front(static_cast<float>(pos_x), static_cast<float>(pos_y));
        });


        if constexpr (std::is_same_v<T, Perspective>) {

            core::logging::debug("Window: setup scroll callback", VAR(window));
            glfwSetScrollCallback(win.m_Window, [](GLFWwindow *window, double offset_x, double offset_y) {
                auto* self = static_cast<Window<T>*>(glfwGetWindowUserPointer(window));
                self->m_Camera.update_fov(offset_y);
            });
        } 
    }

    return win;
}

template <typename T>
Window<T>::~Window() {
    if (m_Window != nullptr) {
        const void* window = static_cast<const void*>(m_Window);
        glfwDestroyWindow(m_Window);
        core::logging::info("Window destroy: SUCCESS", VAR(window));
    }
}

template class Window<void>;
template class Window<Ortographic>;
template class Window<Perspective>;

}
