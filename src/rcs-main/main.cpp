#include "gfx/Window.hpp"
#include "gfx/Shader.hpp"
#include "gfx/Camera.hpp"
#include "Cube.hpp"
#include "RubiksCube.hpp"
#include "Layer.hpp"
#include "UILayer.hpp"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include <spdlog/spdlog.h>

int main() {
    spdlog::set_level(spdlog::level::debug);

    rcs::gfx::Window window;
    rcs::gfx::Camera camera{glm::vec3{6.f, 2.f, 4.f}, glm::vec3{0.f, 1.f, 0.f}, 45.f, 22.f};
    rcs::gfx::Shader shader{"resources/shaders/defaultVertex.glsl", "resources/shaders/defaultFragment.glsl"};
    rcs::RubiksCube cube;

    // ImGui setup
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window.getGLFWWindow(), false);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Build layer stack and keep a typed pointer to UILayer for projection updates
    auto uiLayerOwned = std::make_unique<rcs::UILayer>(&cube, &camera);
    rcs::UILayer* uiLayer = uiLayerOwned.get();
    rcs::LayerStack layerStack;
    layerStack.push(std::move(uiLayerOwned));

    const glm::mat4 projection = glm::perspective(
        45.f,
        static_cast<float>(window.getWidth()) / static_cast<float>(window.getHeight()),
        0.1f, 100.f);

    shader.enable();
    shader.setUniformMat4f("projection", projection);
    shader.setUniformMat4f("view", camera.getViewMatrix());
    uiLayer->setProjection(projection);

    float deltaTime = 0.f;
    float lastTime = 0.f;

    double previousTime = 0.0;
    unsigned int frameCount = 0;

    while (!window.getShouldClose()) {
        const float now = static_cast<float>(glfwGetTime());
        deltaTime = now - lastTime;
        lastTime = now;

        // Update FPS counter in window title at ~30 Hz
        const double currentTime = glfwGetTime();
        ++frameCount;
        if (currentTime - previousTime >= 1.0 / 30.0) {
            const double fps = (1.0 / (currentTime - previousTime)) * frameCount;
            const double ms = ((currentTime - previousTime) / frameCount) * 1000.0;
            window.updateTitle(("Rubik's Cube Simulator :: " +
                std::to_string(fps) + "fps | " + std::to_string(ms) + "ms").c_str());
            previousTime = currentTime;
            frameCount = 0;
        }

        // Route input — skip camera input when ImGui is consuming it
        const ImGuiIO& io = ImGui::GetIO();
        camera.keyControl(window.getKeyBoard().keys, deltaTime);
        if (!io.WantCaptureMouse) {
            const bool spaceHeld = window.getKeyBoard().keys[GLFW_KEY_SPACE];
            camera.mouseControl(window.getMouse().changeX, window.getMouse().changeY, spaceHeld);
        }
        window.resetMouseDelta();
        shader.setUniformMat4f("view", camera.getViewMatrix());

        window.clear();
        cube.render(&shader, deltaTime);

        // ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        layerStack.renderAll();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        window.update();
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    shader.disable();
    return 0;
}
