#pragma once

#include "../Utils/Vector2.h"


namespace Razor {
    class GuizmoContext {
    public:
        void BeginFrame();
        void SetDrawContext(const Vector2& viewportPosition, const Vector2& viewportSize);
    };
}