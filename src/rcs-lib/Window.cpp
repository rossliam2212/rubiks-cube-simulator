/**
 * @file Window.cpp
 * @author liam
 * @date 17/04/2024
 */

#include "gfx/Window.hpp"
#include "imgui/imgui_impl_glfw.h"

#include <spdlog/spdlog.h>

namespace rcs::gfx {
    Window::Window() {
        setup();
        setupKeyBoard();
    }

    Window::~Window() {
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    void Window::update() const {
        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    void Window::clear() {
        glClearColor(0.f, 0.f, 0.f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Window::resetMouseDelta() {
        mouse.changeX = 0.f;
        mouse.changeY = 0.f;
    }

    void Window::updateTitle(const char* newTitle) {
        glfwSetWindowTitle(window, newTitle);
    }

    int Window::getWidth() const {
        return width;
    }

    int Window::getHeight() const {
        return height;
    }

    bool Window::getShouldClose() const {
        return glfwWindowShouldClose(window);
    }

    const KeyBoard& Window::getKeyBoard() const {
        return keyBoard;
    }

    const Mouse& Window::getMouse() const {
        return mouse;
    }

    void Window::setup() {
        if (!glfwInit()) {
            spdlog::error("GLFW initialization failed.");
            glfwTerminate();
            return;
        }
        spdlog::debug("GLFW initialized successfully.");

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

        window = glfwCreateWindow(width, height, title, nullptr, nullptr);
        if (!window) {
            spdlog::error("GLFW window creation failed.");
            glfwTerminate();
            return;
        }
        spdlog::debug("GLFW window created successfully - <w:{}, h:{}>.", width, height);

        glfwMakeContextCurrent(window);

        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
            spdlog::error("GLAD initialization failed.");
            glfwDestroyWindow(window);
            glfwTerminate();
            return;
        }
        spdlog::debug("GLAD initialized successfully.");
        spdlog::debug("Using OpenGL version :: {}", *(glGetString(GL_VERSION)));

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);
        glfwSetCursorPos(window, width / 2.0, height / 2.0);
        glfwSetWindowUserPointer(window, this);

        setCallBacks();
    }

    void Window::setupKeyBoard() {
        for (int i = 0; i < 1024; ++i) {
            keyBoard.keys[i] = false;
        }
    }

    void Window::setCallBacks() const {
        glfwSetWindowSizeCallback(window, windowResize);
        glfwSetKeyCallback(window, handleKeys);
        glfwSetCursorPosCallback(window, handleMouse);
        glfwSetMouseButtonCallback(window, handleMouseButton);
        glfwSetScrollCallback(window, handleScroll);
        glfwSetCharCallback(window, handleChar);
        spdlog::debug("Window callbacks set.");
    }

    void Window::windowResize(GLFWwindow* window, int width, int height) {
        auto* theWindow = static_cast<Window*>(glfwGetWindowUserPointer(window));
        theWindow->bufferWidth = width;
        theWindow->bufferHeight = height;
        glViewport(0, 0, width, height);
    }

    void Window::handleKeys(GLFWwindow* window, int key, int code, int action, int mode) {
        ImGui_ImplGlfw_KeyCallback(window, key, code, action, mode);

        auto* theWindow = static_cast<Window*>(glfwGetWindowUserPointer(window));

        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GL_TRUE);

        if (key >= 0 && key < 1024) {
            if (action == GLFW_PRESS)        theWindow->keyBoard.keys[key] = true;
            else if (action == GLFW_RELEASE) theWindow->keyBoard.keys[key] = false;
        }
    }

    void Window::handleMouse(GLFWwindow* window, double xPos, double yPos) {
        ImGui_ImplGlfw_CursorPosCallback(window, xPos, yPos);

        auto* theWindow = static_cast<Window*>(glfwGetWindowUserPointer(window));

        if (theWindow->mouse.firstMove) {
            theWindow->mouse.lastX = static_cast<float>(xPos);
            theWindow->mouse.lastY = static_cast<float>(yPos);
            theWindow->mouse.firstMove = false;
        }

        theWindow->mouse.changeX = static_cast<float>(xPos) - theWindow->mouse.lastX;
        theWindow->mouse.changeY = theWindow->mouse.lastY - static_cast<float>(yPos);
        theWindow->mouse.lastX = static_cast<float>(xPos);
        theWindow->mouse.lastY = static_cast<float>(yPos);
    }

    void Window::handleMouseButton(GLFWwindow* window, int button, int action, int mods) {
        ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
    }

    void Window::handleScroll(GLFWwindow* window, double xOffset, double yOffset) {
        ImGui_ImplGlfw_ScrollCallback(window, xOffset, yOffset);
    }

    void Window::handleChar(GLFWwindow* window, unsigned int codepoint) {
        ImGui_ImplGlfw_CharCallback(window, codepoint);
    }
} // namespace rcs::gfx
