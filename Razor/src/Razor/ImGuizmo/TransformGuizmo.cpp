#include "TransformGuizmo.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "ImGuizmo.h"

namespace Razor
{
    TransformGuizmo::TransformGuizmo() {}

    void TransformGuizmo::Draw(Matrix4 view, Matrix4 projection, OPERATION operation, MODE mode, Matrix4& transform) {

        ImGuizmo::Manipulate(
            view.GetValuePtr(),
            projection.GetValuePtr(),
            static_cast<ImGuizmo::OPERATION>(operation),
            static_cast<ImGuizmo::MODE>(mode),
            transform.GetValuePtr()
        );

    }

    bool TransformGuizmo::IsUsed() {
        return ImGuizmo::IsUsing();
    }

    bool TransformGuizmo::IsHovered() {
        return ImGuizmo::IsOver();
    }
}