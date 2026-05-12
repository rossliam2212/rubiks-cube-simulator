/**
 * @file Camera.cpp
 * @author liam
 * @date 19/04/2024
 */

#include "gfx/Camera.hpp"

namespace rcs::gfx {
    Camera::Camera(const glm::vec3& position, const glm::vec3& worldUp, const float yaw, const float pitch)
        : worldUp{worldUp},
          yaw{yaw},
          pitch{pitch},
          radius{glm::length(position)},
          initYaw{yaw},
          initPitch{pitch},
          initRadius{glm::length(position)} {}

    glm::vec3 Camera::calcPosition() const {
        return target + glm::vec3{
            radius * std::cos(glm::radians(pitch)) * std::cos(glm::radians(yaw)),
            radius * std::sin(glm::radians(pitch)),
            radius * std::cos(glm::radians(pitch)) * std::sin(glm::radians(yaw))
        };
    }

    void Camera::clampPitch() {
        pitch = glm::clamp(pitch, -89.f, 89.f);
    }

    void Camera::keyControl(const bool* keys, const float dt) {
        const float speed = orbitSpeed * dt;

        if (keys[GLFW_KEY_A]) {
            yaw -= speed;
        }
        if (keys[GLFW_KEY_D]) {
            yaw += speed;
        }
        if (keys[GLFW_KEY_W]) {
            pitch += speed;
        }
        if (keys[GLFW_KEY_S]) {
            pitch -= speed;
        }

        clampPitch();
    }

    void Camera::mouseControl(const float xChange, const float yChange, const bool spaceHeld) {
        if (!spaceHeld) {
            return;
        }

        yaw += xChange * turnSpeed;
        pitch += yChange * turnSpeed;
        clampPitch();
    }

    glm::mat4 Camera::getViewMatrix() const {
        const glm::vec3 pos = calcPosition();

        // Near the vertical poles worldUp becomes parallel to the view direction,
        // causing lookAt to break. Derive a stable up vector from yaw instead.
        glm::vec3 u;
        if (std::abs(pitch) > 88.f) {
            const float sign = pitch > 0.f ? -1.f : 1.f;
            u = glm::vec3{
                sign * std::cos(glm::radians(yaw)),
                0.f,
                sign * std::sin(glm::radians(yaw))
            };
        } else {
            u = worldUp;
        }

        return glm::lookAt(pos, target, u);
    }

    void Camera::resetView() {
        yaw = initYaw;
        pitch = initPitch;
        radius = initRadius;
    }

    void Camera::setView(const glm::vec3& pos, const float yaw, const float pitch) {
        this->yaw = yaw;
        this->pitch = pitch;
        this->radius = glm::length(pos - target);
    }
} // namespace rcs::gfx
