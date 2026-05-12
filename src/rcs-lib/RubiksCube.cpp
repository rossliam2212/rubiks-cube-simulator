/**
 * @file RubiksCube.cpp
 * @author liam
 * @date 17/04/2024
 */

#include "RubiksCube.hpp"

#include <spdlog/spdlog.h>

namespace rcs {
    RubiksCube::RubiksCube() {
        setup();
    }

    static glm::ivec3 rotatePosition(const glm::ivec3& p, const int axis, const float angleDeg) {
        const glm::vec3 axisVec{axis == 0, axis == 1, axis == 2};
        const glm::mat4 r = glm::rotate(glm::mat4{1.f}, glm::radians(angleDeg), axisVec);
        const glm::vec3 result = glm::vec3(r * glm::vec4(glm::vec3{p}, 1.f));
        return {std::lround(result.x), std::lround(result.y), std::lround(result.z)};
    }

    void RubiksCube::enqueueMove(const int axis, const int layer, const float angleDeg) {
        moveQueue.push({axis, layer, angleDeg});
    }

    void RubiksCube::applyMove(const int axis, const int layer, const float angleDeg) {
        const glm::vec3 axisVec{axis == 0, axis == 1, axis == 2};
        const glm::mat4 rot = glm::rotate(glm::mat4{1.f}, glm::radians(angleDeg), axisVec);

        for (auto& c : cubies) {
            auto& t = c.getTransform();
            if (t.position[axis] != layer) continue;
            t.position = rotatePosition(t.position, axis, angleDeg);
            t.orientation = rot * t.orientation;
        }
    }

    void RubiksCube::tickAnimation(const float dt) {
        if (!animating) {
            if (moveQueue.empty()) return;
            activeMove = moveQueue.front();
            moveQueue.pop();
            animAngle = 0.f;
            animating = true;
        }

        const float remaining = activeMove.targetAngle - animAngle;
        // Ease-out: slow down as we approach the end
        const float t = std::abs(animAngle / activeMove.targetAngle);
        const float speed = ANIM_SPEED * (1.f - t * 0.55f);
        const float step = std::copysign(speed * dt, activeMove.targetAngle);

        if (std::abs(remaining) <= std::abs(step)) {
            applyMove(activeMove.axis, activeMove.layer, activeMove.targetAngle);
            animating = false;
            animAngle = 0.f;
        } else {
            animAngle += step;
        }
    }

    void RubiksCube::rotateX(const int layer, const bool clockwise) {
        enqueueMove(0, layer, clockwise ? 90.f : -90.f);
    }

    void RubiksCube::rotateY(const int layer, const bool clockwise) {
        enqueueMove(1, layer, clockwise ? -90.f : 90.f);
    }

    void RubiksCube::rotateZ(const int layer, const bool clockwise) {
        enqueueMove(2, layer, clockwise ? -90.f : 90.f);
    }

    void RubiksCube::render(gfx::Shader* shader, const float dt) {
        tickAnimation(dt);

        glm::mat4 partialRot{1.f};
        if (animating) {
            const glm::vec3 axisVec{activeMove.axis == 0, activeMove.axis == 1, activeMove.axis == 2};
            partialRot = glm::rotate(glm::mat4{1.f}, glm::radians(animAngle), axisVec);
        }

        for (auto& c : cubies) {
            const bool affected = animating &&
                c.getTransform().position[activeMove.axis] == activeMove.layer;
            c.render(shader, affected ? partialRot : glm::mat4{1.f});
        }
    }

    void RubiksCube::setup() {
        spdlog::debug("Constructing cube...");

        cubies.reserve(TOTAL_CUBES);
        const std::vector vertices{getVertices()};
        const std::vector indices{getIndices()};

        for (int z = -1; z <= 1; ++z) {
            for (int y = -1; y <= 1; ++y) {
                for (int x = -1; x <= 1; ++x) {
                    cubies.emplace_back(glm::ivec3{x, y, z}, vertices, indices);
                }
            }
        }
        spdlog::debug("Successfully constructed cube");
    }

    std::vector<gfx::Vertex> RubiksCube::getVertices() {
        std::vector<gfx::Vertex> vertices;

        constexpr glm::vec3 white {1.f,   1.f,   1.f};
        constexpr glm::vec3 yellow {1.f,   1.f,   0.f};
        constexpr glm::vec3 green {0.18f, 0.7f,  0.18f};
        constexpr glm::vec3 blue {0.f,   0.f,   1.f};
        constexpr glm::vec3 orange {1.f,   0.5f,  0.f};
        constexpr glm::vec3 red {0.9f,  0.1f,  0.1f};

        // Sticker is inset from the face edge, sitting just proud of the surface.
        // The black cubie body shows around each sticker as the border.
        constexpr float S = 0.42f;  // sticker half-extent (face is 0.5)
        constexpr float Z = 0.501f; // offset proud of face to avoid z-fighting

        // Front (green)
        vertices.push_back({{-S, -S,  Z}, {0.f, 0.f,  1.f}, green});
        vertices.push_back({{ S, -S,  Z}, {0.f, 0.f,  1.f}, green});
        vertices.push_back({{ S,  S,  Z}, {0.f, 0.f,  1.f}, green});
        vertices.push_back({{-S,  S,  Z}, {0.f, 0.f,  1.f}, green});

        // Back (blue)
        vertices.push_back({{ S, -S, -Z}, {0.f, 0.f, -1.f}, blue});
        vertices.push_back({{-S, -S, -Z}, {0.f, 0.f, -1.f}, blue});
        vertices.push_back({{-S,  S, -Z}, {0.f, 0.f, -1.f}, blue});
        vertices.push_back({{ S,  S, -Z}, {0.f, 0.f, -1.f}, blue});

        // Top (white)
        vertices.push_back({{-S,  Z,  S}, {0.f,  1.f, 0.f}, white});
        vertices.push_back({{ S,  Z,  S}, {0.f,  1.f, 0.f}, white});
        vertices.push_back({{ S,  Z, -S}, {0.f,  1.f, 0.f}, white});
        vertices.push_back({{-S,  Z, -S}, {0.f,  1.f, 0.f}, white});

        // Bottom (yellow)
        vertices.push_back({{-S, -Z, -S}, {0.f, -1.f, 0.f}, yellow});
        vertices.push_back({{ S, -Z, -S}, {0.f, -1.f, 0.f}, yellow});
        vertices.push_back({{ S, -Z,  S}, {0.f, -1.f, 0.f}, yellow});
        vertices.push_back({{-S, -Z,  S}, {0.f, -1.f, 0.f}, yellow});

        // Right (red)
        vertices.push_back({{ Z, -S, -S}, {1.f, 0.f, 0.f}, red});
        vertices.push_back({{ Z, -S,  S}, {1.f, 0.f, 0.f}, red});
        vertices.push_back({{ Z,  S,  S}, {1.f, 0.f, 0.f}, red});
        vertices.push_back({{ Z,  S, -S}, {1.f, 0.f, 0.f}, red});

        // Left (orange)
        vertices.push_back({{-Z, -S,  S}, {-1.f, 0.f, 0.f}, orange});
        vertices.push_back({{-Z, -S, -S}, {-1.f, 0.f, 0.f}, orange});
        vertices.push_back({{-Z,  S, -S}, {-1.f, 0.f, 0.f}, orange});
        vertices.push_back({{-Z,  S,  S}, {-1.f, 0.f, 0.f}, orange});

        // Black body faces (full ±0.5, behind the stickers)
        constexpr glm::vec3 black{0.2f, 0.2f, 0.2f};
        constexpr float F = 0.5f;

        vertices.push_back({{-F, -F,  F}, {0.f, 0.f,  1.f}, black}); // 24 front
        vertices.push_back({{ F, -F,  F}, {0.f, 0.f,  1.f}, black});
        vertices.push_back({{ F,  F,  F}, {0.f, 0.f,  1.f}, black});
        vertices.push_back({{-F,  F,  F}, {0.f, 0.f,  1.f}, black});

        vertices.push_back({{ F, -F, -F}, {0.f, 0.f, -1.f}, black}); // 28 back
        vertices.push_back({{-F, -F, -F}, {0.f, 0.f, -1.f}, black});
        vertices.push_back({{-F,  F, -F}, {0.f, 0.f, -1.f}, black});
        vertices.push_back({{ F,  F, -F}, {0.f, 0.f, -1.f}, black});

        vertices.push_back({{-F,  F,  F}, {0.f,  1.f, 0.f}, black}); // 32 top
        vertices.push_back({{ F,  F,  F}, {0.f,  1.f, 0.f}, black});
        vertices.push_back({{ F,  F, -F}, {0.f,  1.f, 0.f}, black});
        vertices.push_back({{-F,  F, -F}, {0.f,  1.f, 0.f}, black});

        vertices.push_back({{-F, -F, -F}, {0.f, -1.f, 0.f}, black}); // 36 bottom
        vertices.push_back({{ F, -F, -F}, {0.f, -1.f, 0.f}, black});
        vertices.push_back({{ F, -F,  F}, {0.f, -1.f, 0.f}, black});
        vertices.push_back({{-F, -F,  F}, {0.f, -1.f, 0.f}, black});

        vertices.push_back({{ F, -F,  F}, {1.f, 0.f, 0.f}, black}); // 40 right
        vertices.push_back({{ F, -F, -F}, {1.f, 0.f, 0.f}, black});
        vertices.push_back({{ F,  F, -F}, {1.f, 0.f, 0.f}, black});
        vertices.push_back({{ F,  F,  F}, {1.f, 0.f, 0.f}, black});

        vertices.push_back({{-F, -F, -F}, {-1.f, 0.f, 0.f}, black}); // 44 left
        vertices.push_back({{-F, -F,  F}, {-1.f, 0.f, 0.f}, black});
        vertices.push_back({{-F,  F,  F}, {-1.f, 0.f, 0.f}, black});
        vertices.push_back({{-F,  F, -F}, {-1.f, 0.f, 0.f}, black});

        return vertices;
    }

    std::vector<unsigned int> RubiksCube::getIndices() {
        return {
            // Stickers (inset colored quads)
            0,  1,  2,  2,  3,  0,   // front
            4,  5,  6,  6,  7,  4,   // back
            8,  9,  10, 10, 11, 8,   // top
            12, 13, 14, 14, 15, 12,  // bottom
            16, 17, 18, 18, 19, 16,  // right
            20, 21, 22, 22, 23, 20,  // left
            // Black body
            24, 25, 26, 26, 27, 24,  // front
            28, 29, 30, 30, 31, 28,  // back
            32, 33, 34, 34, 35, 32,  // top
            36, 37, 38, 38, 39, 36,  // bottom
            40, 41, 42, 42, 43, 40,  // right
            44, 45, 46, 46, 47, 44,  // left
        };
    }
} // namespace rcs
