/**
 * @file UILayer.cpp
 * @author liam
 */

#include "UILayer.hpp"
#include "imgui/imgui.h"

#include <glm/gtc/matrix_transform.hpp>

namespace rcs {

/** Projects a world-space point into ImGui screen coordinates.
 *  Returns false if the point is behind the camera. */
static bool worldToScreen(const glm::vec3& world, const glm::mat4& vp,
                          const ImVec2& displaySize, ImVec2& out) {
    const glm::vec4 clip = vp * glm::vec4(world, 1.f);
    if (clip.w <= 0.f) return false;
    const glm::vec3 ndc = glm::vec3(clip) / clip.w;
    out = {
        (ndc.x * 0.5f + 0.5f) * displaySize.x,
        (1.f - (ndc.y * 0.5f + 0.5f)) * displaySize.y
    };
    return true;
}

void UILayer::onRender() {
    const ImGuiIO& io = ImGui::GetIO();
    const bool shiftHeld = io.KeyShift;

    // --- Face markers overlay ---
    static bool showMarkers = true;

    if (showMarkers) {
        struct FaceLabel {
            const char* name;
            glm::vec3 centre;
            ImU32 col;
        };

        static const FaceLabel faces[] = {
            { "FRONT", { 0.f,  0.f,  1.8f}, IM_COL32(80,  200, 80,  220) },
            { "BACK",  { 0.f,  0.f, -1.8f}, IM_COL32(60,  120, 255, 220) },
            { "RIGHT", { 1.8f, 0.f,  0.f},  IM_COL32(220, 60,  60,  220) },
            { "LEFT",  {-1.8f, 0.f,  0.f},  IM_COL32(255, 140, 0,   220) },
            { "UP",    { 0.f,  1.8f, 0.f},  IM_COL32(240, 240, 240, 220) },
            { "DOWN",  { 0.f, -1.8f, 0.f},  IM_COL32(240, 220, 40,  220) },
        };

        const glm::mat4 vp = projection * camera->getViewMatrix();
        ImDrawList* dl = ImGui::GetBackgroundDrawList();
        constexpr float pad = 6.f;

        for (const auto& f : faces) {
            ImVec2 pos;
            if (!worldToScreen(f.centre, vp, io.DisplaySize, pos)) continue;
            if (pos.x < 0 || pos.x > io.DisplaySize.x ||
                pos.y < 0 || pos.y > io.DisplaySize.y) continue;

            const ImVec2 textSize = ImGui::CalcTextSize(f.name);
            const ImVec2 bgMin = { pos.x - textSize.x * 0.5f - pad, pos.y - textSize.y * 0.5f - pad };
            const ImVec2 bgMax = { pos.x + textSize.x * 0.5f + pad, pos.y + textSize.y * 0.5f + pad };
            dl->AddRectFilled(bgMin, bgMax, IM_COL32(0, 0, 0, 160), 4.f);
            dl->AddRect(bgMin, bgMax, f.col, 4.f, 0, 1.5f);
            dl->AddText({ pos.x - textSize.x * 0.5f, pos.y - textSize.y * 0.5f }, f.col, f.name);
        }
    }

    // --- Controls bar (pinned to bottom) ---
    ImGui::SetNextWindowPos({0.f, io.DisplaySize.y}, ImGuiCond_Always, {0.f, 1.f});
    ImGui::SetNextWindowSize({io.DisplaySize.x, 0.f}, ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.88f);
    ImGui::Begin("Controls", nullptr,
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::SetWindowFontScale(1.4f);

    constexpr float btnW = 90.f;
    constexpr float btnH = 50.f;
    const float spacing = ImGui::GetStyle().ItemSpacing.x;

    // Move buttons — one per face, CW by default, CCW when Shift is held
    struct Move {
        const char* label;
        ImVec4 color;
        ImVec4 colorHover;
        std::function<void(bool)> fn;
    };

    // Colours match the face sticker colours defined in RubiksCube.cpp
    // Hover is a lightened version of the base colour
    const Move moves[] = {
        { "FRONT", {0.18f, 0.70f, 0.18f, 1.f}, {0.30f, 0.85f, 0.30f, 1.f}, [&](bool cw) { cube->rotateZ( 1, cw); } },
        { "BACK",  {0.00f, 0.00f, 1.00f, 1.f}, {0.20f, 0.20f, 1.00f, 1.f}, [&](bool cw) { cube->rotateZ(-1, cw); } },
        { "RIGHT", {0.90f, 0.10f, 0.10f, 1.f}, {1.00f, 0.25f, 0.25f, 1.f}, [&](bool cw) { cube->rotateX( 1, cw); } },
        { "LEFT",  {1.00f, 0.50f, 0.00f, 1.f}, {1.00f, 0.65f, 0.20f, 1.f}, [&](bool cw) { cube->rotateX(-1, cw); } },
        { "UP",    {0.85f, 0.85f, 0.85f, 1.f}, {1.00f, 1.00f, 1.00f, 1.f}, [&](bool cw) { cube->rotateY( 1, cw); } },
        { "DOWN",  {0.80f, 0.80f, 0.00f, 1.f}, {0.95f, 0.95f, 0.15f, 1.f}, [&](bool cw) { cube->rotateY(-1, cw); } },
    };

    constexpr int moveCount = 6;
    const float totalMoveW = moveCount * btnW + (moveCount - 1) * spacing;
    ImGui::SetCursorPosX((io.DisplaySize.x - totalMoveW) * 0.5f);

    for (int i = 0; i < moveCount; ++i) {
        if (i > 0) ImGui::SameLine();
        ImGui::PushID(i);
        ImGui::BeginGroup();
        const float labelW = ImGui::CalcTextSize(moves[i].label).x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (btnW - labelW) * 0.5f);
        ImGui::TextUnformatted(moves[i].label);
        ImGui::PushStyleColor(ImGuiCol_Button,        moves[i].color);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, moves[i].colorHover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  moves[i].color);
        if (ImGui::Button(shiftHeld ? "CCW" : "CW", {btnW, btnH}))
            moves[i].fn(!shiftHeld);
        ImGui::PopStyleColor(3);
        ImGui::EndGroup();
        ImGui::PopID();
    }

    ImGui::Spacing();

    // Reset view + face marker toggle, centred on the same row
    constexpr float resetW = 120.f;
    const float checkW = ImGui::CalcTextSize("Face Markers").x + ImGui::GetFrameHeight() + spacing;
    const float rowW = resetW + spacing * 3.f + checkW;
    ImGui::SetCursorPosX((io.DisplaySize.x - rowW) * 0.5f);
    if (ImGui::Button("Reset View", {resetW, 0.f})) camera->resetView();
    ImGui::SameLine(0.f, spacing * 3.f);
    ImGui::Checkbox("Face Markers", &showMarkers);

    ImGui::Spacing();

    constexpr const char* hint = "WASD: orbit  |  Space + Mouse: look  |  Hold Shift for CCW";
    ImGui::SetCursorPosX((io.DisplaySize.x - ImGui::CalcTextSize(hint).x) * 0.5f);
    ImGui::TextDisabled("%s", hint);

    ImGui::End();
}

} // namespace rcs
