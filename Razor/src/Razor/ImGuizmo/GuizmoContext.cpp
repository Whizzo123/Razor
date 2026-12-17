#include "GuizmoContext.h"
#include "imgui.h"
#include "ImGuizmo.h"


namespace Razor {
    void GuizmoContext::BeginFrame() {
        ImGuizmo::BeginFrame();
    }

    void GuizmoContext::SetDrawContext(const Vector2& viewportPosition, const Vector2& viewportSize) {
        ImGuizmo::SetDrawlist();


        ImGuizmo::SetRect(
            viewportPosition.X,
            viewportPosition.Y,
            viewportSize.X,
            viewportSize.Y
        );
    }
}