#include "TransformGuizmo.h"
#include "imgui.h"
#include "ImGuizmo.h"

namespace Razor
{
    TransformGuizmo::TransformGuizmo(Matrix4 view, Matrix4 projection, OPERATION operation, MODE mode)
        : _mView(view), _mProjection(projection), _mCurrentOperation(operation), _mCurrentMode(mode) {}

    void TransformGuizmo::Draw(Matrix4& matrix) {
        ImGuizmo::Manipulate(
            _mView.GetValuePtr(),
            _mProjection.GetValuePtr(),
            static_cast<ImGuizmo::OPERATION>(_mCurrentOperation),
            static_cast<ImGuizmo::MODE>(_mCurrentMode),
            matrix.GetValuePtr()
        );
    }

    bool TransformGuizmo::IsUsed() {
        return ImGuizmo::IsUsing();
    }
}