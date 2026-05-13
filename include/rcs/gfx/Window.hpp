/**
 * @file Window.hpp
 * @author liam
 * @date 17/04/2024
 */

#ifndef RCS_WINDOW_HPP
#define RCS_WINDOW_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace rcs::gfx {
    struct KeyBoard {
        bool keys[1024];
    };

    struct Mouse {
        float lastX{0.f};
        float lastY{0.f};
        float changeX{0.f};
        float changeY{0.f};
        bool firstMove{true};
    };

    class Window {
    public:
        Window();
        ~Window();

        void update() const;
        void clear();
        void resetMouseDelta();

        void updateTitle(const char* newTitle);

        int getWidth() const;
        int getHeight() const;
        bool getShouldClose() const;
        const KeyBoard& getKeyBoard() const;
        const Mouse& getMouse() const;
        GLFWwindow* getGLFWWindow() const { return window; }

    private:
        GLFWwindow* window{nullptr};
        const char* title{"Rubiks Cube Simulator"};

        int width{1920};
        int height{1080};
        int bufferWidth{0};
        int bufferHeight{0};

        KeyBoard keyBoard;
        Mouse mouse;

        void setup();
        void setupKeyBoard();
        void setCallBacks() const;

        static void windowResize(GLFWwindow* window, int width, int height);
        static void handleKeys(GLFWwindow* window, int key, int code, int action, int mode);
        static void handleMouse(GLFWwindow* window, double xPos, double yPos);
        static void handleMouseButton(GLFWwindow* window, int button, int action, int mods);
        static void handleScroll(GLFWwindow* window, double xOffset, double yOffset);
        static void handleChar(GLFWwindow* window, unsigned int codepoint);
    };
} // namespace rcs::gfx

#endif // RCS_WINDOW_HPP
