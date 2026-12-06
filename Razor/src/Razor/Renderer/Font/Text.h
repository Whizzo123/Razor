#pragma once

#include <string>
#include "../../Utils/Vector2.h"
#include "../../Utils/Vector3.h"
#include "../Shaders/Shader.h"
#include "../../Assets/AssetKey.h"
#include "../../Core.h"
#include <map>
namespace Razor
{
    class RAZOR_API Text
    {
    public:
        Text(AssetKey shader, const std::string& text);
        ~Text();

        const std::string& GetText() { return _mText; }
        void SetText(const std::string& text) { _mText = text; }

        unsigned int mVao;
        unsigned int mVbo;
        Vector2 mPosition;
        float mScale;
        Vector3 mColor;
        AssetKey mShader;
        AssetKey mFontKey;
    private:
        std::string _mText;
    };
}