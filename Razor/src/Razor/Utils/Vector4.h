#pragma once

namespace Razor {
    
    class Vector4
	{
	public:
		Vector4();
		Vector4(float x, float y, float z, float w);
		float X;
		float Y;
		float Z;
		float W;
		Vector4 operator/(const float rhs);
		void operator/=(const float rhs);
		void Normalise();
		float* Get();
		unsigned int Pack();

	private:
		float _mElements[4];
	};
}