#include "GuiDrawList.h"

#include <imgui.h>

inline ImVec2 ToImVec2(const Razor::Vector2& Vec)
{
	return ImVec2(Vec.X, Vec.Y);
}

inline ImVec4 ToImVec4(const Razor::Vector4& Vec)
{
	return ImVec4(Vec.X, Vec.Y, Vec.Z, Vec.W);
}

namespace Razor {
    GuiDrawList::GuiDrawList() {
        _mDrawList = ImGui::GetWindowDrawList();
    }

    void GuiDrawList::AddRectFilled(Vector2 min, Vector2 max, Vector4 color, float rounding) {
        _mDrawList->AddRectFilled(ToImVec2(min), ToImVec2(max), color.Pack(), rounding);
    }
    void GuiDrawList::AddImage(unsigned int id, Vector2 a, Vector2 b) {
        _mDrawList->AddImage(id, ToImVec2(a), ToImVec2(b));
    }
    void GuiDrawList::AddText(Vector2 a, Vector4 color, std::string* str) {
        _mDrawList->AddText(ToImVec2(a), color.Pack(), str->c_str());
    }

    int GuiDrawList::GetVtxBufferSize() {
        return _mDrawList->VtxBuffer.Size;
    }
}