#include "GuizmoContext.h"
#include "imgui.h"
#include "ImGuizmo.h"

namespace Razor {
    void GuizmoContext::BeginFrame(const Vector2& viewportPosition, const Vector2& viewportSize) {
        ImGuizmo::BeginFrame();
        ImGuizmo::SetDrawlist(ImGui::GetForegroundDrawList());

        ImGuizmo::SetRect(
            viewportPosition.X,
            viewportPosition.Y,
            viewportSize.X,
            viewportSize.Y
        );
    }
}