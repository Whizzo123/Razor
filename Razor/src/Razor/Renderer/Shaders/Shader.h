#pragma once

#include "../../Utils/Matrix4.h"

#include <optional>
#include <vector>
#include <memory>
#include <unordered_map>

namespace Razor
{
	class FilePath;

	class Shader
	{
	public:
		Shader();
		Shader(const std::string& vertexShader, const std::string& fragmentShader);
		virtual ~Shader() {};

		unsigned int mId;

		void SetInt(std::string name, int value);
		void SetMat4Float(std::string name, Matrix4 value);
		void SetVec3(std::string name, Vector3 value);
		void SetFloat(std::string name, float value);
		void SetBool(std::string name, bool value);

		bool Serialize(const FilePath& path) const;
		bool Deserialize(const FilePath& path, std::optional<std::string> assetRootPath = std::nullopt);

	private:

		bool Compile(std::optional<std::string> rootPath = std::nullopt);
		std::string _mVertexShaderFile;
		std::string _mFragmentShaderFile;
	};

}