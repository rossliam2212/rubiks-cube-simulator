/**
 * @file RubiksCube.hpp
 * @author liam
 * @date 17/04/2024
 */

#ifndef RCS_RUBIKSCUBE_HPP
#define RCS_RUBIKSCUBE_HPP

#include <queue>

#include "Cube.hpp"

namespace rcs {
    class RubiksCube {
    public:
        RubiksCube();
        ~RubiksCube() = default;

        /** Enqueue a 90° rotation of the given X-axis layer. layer: -1, 0, or 1. */
        void rotateX(int layer, bool clockwise = true);

        /** Enqueue a 90° rotation of the given Y-axis layer. layer: -1, 0, or 1. */
        void rotateY(int layer, bool clockwise = true);

        /** Enqueue a 90° rotation of the given Z-axis layer. layer: -1, 0, or 1. */
        void rotateZ(int layer, bool clockwise = true);

        /** Advance animations and render all cubies. */
        void render(gfx::Shader* shader, float dt);

    private:
        static constexpr int CUBE_SIZE = 3;
        static constexpr int TOTAL_CUBES = CUBE_SIZE * CUBE_SIZE * CUBE_SIZE;
        static constexpr float ANIM_SPEED = 270.f; // degrees per second

        struct Move {
            int axis;
            int layer;
            float targetAngle;
        };

        std::vector<Cube> cubies;
        std::queue<Move> moveQueue;
        Move activeMove{};
        float animAngle{0.f};
        bool animating{false};

        void setup();

        /** Push a move onto the queue. */
        void enqueueMove(int axis, int layer, float angleDeg);

        /** Instantly apply a move to all affected cubies (used at animation end). */
        void applyMove(int axis, int layer, float angleDeg);

        /** Advance the current animation by dt seconds, snapping when complete. */
        void tickAnimation(float dt);

        static std::vector<gfx::Vertex> getVertices();
        static std::vector<unsigned int> getIndices();
    };
} // namespace rcs

#endif // RCS_RUBIKSCUBE_HPP
