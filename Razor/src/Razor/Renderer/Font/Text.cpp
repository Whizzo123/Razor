#include "Text.h"
#include "../../Engine.h"
#include "../IRenderer.h"

namespace Razor
{
    Text::Text(AssetKey shader, const std::string& text) :
        mScale(1.0f), mColor({1.0f, 1.0f, 1.0f}), mShader(shader), _mText(text)
    {
        Engine::Get().GetRenderer()->CreateText(*this);
    }

    Text::~Text()
    {

    }
}