/**
 * @file Camera.hpp
 * @author liam
 * @date 19/04/2024
 */

#ifndef RCS_CAMERA_HPP
#define RCS_CAMERA_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace rcs::gfx {
    class Camera {
    public:
        Camera(const glm::vec3& position, const glm::vec3& worldUp, float yaw, float pitch);
        ~Camera() = default;

        /** Orbit the camera using WASD keys. */
        void keyControl(const bool* keys, float dt);

        /** Orbit the camera using mouse delta. Only active while spaceHeld is true. */
        void mouseControl(float xChange, float yChange, bool spaceHeld);

        /** Snap back to the initial position, yaw, and pitch. */
        void resetView();

        /** Set the camera position by deriving radius from pos and applying yaw/pitch. */
        void setView(const glm::vec3& pos, float yaw, float pitch);

        /** Returns the view matrix for the current orbit position. */
        glm::mat4 getViewMatrix() const;

    private:
        glm::vec3 target{0.f, 0.f, 0.f}; // always orbiting the cube centre
        glm::vec3 worldUp;

        float yaw;
        float pitch;
        float radius; // distance from target

        const float initYaw;
        const float initPitch;
        const float initRadius;

        float orbitSpeed{60.f}; // degrees per second (keyboard)
        float turnSpeed{0.15f}; // mouse sensitivity

        /** Computes the world-space camera position from yaw, pitch, and radius. */
        glm::vec3 calcPosition() const;

        /** Clamps pitch to ±89° to avoid gimbal lock. */
        void clampPitch();
    };
} // namespace rcs::gfx

#endif // RCS_CAMERA_HPP
