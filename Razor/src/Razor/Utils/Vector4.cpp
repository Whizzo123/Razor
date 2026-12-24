#include "Vector4.h"

namespace Razor {

    Vector4::Vector4() : X(0.0f), Y(0.0f), Z(0.0f), W(0.0f) {}

    Vector4::Vector4(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}

    Vector4 Vector4::operator/(const float rhs)
    {
        Vector4 ret = {this->X, this->Y, this->Z, this->W};
        ret.X /= rhs;
        ret.Y /= rhs;
        ret.Z /= rhs;
        ret.W /= rhs;
        return ret;
    }
    void Vector4::operator/=(const float rhs)
    {
        this->X /= rhs;
        this->Y /= rhs;
        this->Z /= rhs;
        this->W /= rhs;
    }

    float* Vector4::Get() {
        _mElements[0] = X;
        _mElements[1] = Y;
        _mElements[2] = Z;
        _mElements[3] = W;
        return &_mElements[0];
    }
}