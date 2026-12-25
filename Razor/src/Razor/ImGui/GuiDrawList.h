#pragma once

#include <string>
#include "../Utils/Vector2.h"
#include "../Utils/Vector4.h"

struct ImDrawList;

namespace Razor {
    class GuiDrawList {
        friend class RazorImGui;
    public:
        GuiDrawList();
        void AddRectFilled(Vector2 min, Vector2 max, Vector4 color, float rounding);
        void AddImage(unsigned int id, Vector2 a, Vector2 b);
        void AddText(Vector2 a, Vector4 color, std::string* str);
        int GetVtxBufferSize();
    private:
        ImDrawList* _mDrawList;
    };
}