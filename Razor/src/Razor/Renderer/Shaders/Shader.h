#pragma once

#include "../IRenderer.h"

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

		unsigned int GetUniformLocation(std::string Name);

		void SetInt(std::string Name, int Value);
		void SetMat4Float(std::string Name, Matrix4 Value);

		void SetVec3(std::string Name, Vector3 Value);

		void SetFloat(std::string Name, float Value);

		void SetBool(std::string Name, bool Value);

		bool Serialize(const FilePath& path) const;
		bool Deserialize(const FilePath& path, std::optional<std::string> assetRootPath = std::nullopt);

	private:

		bool Compile(std::optional<std::string> rootPath = std::nullopt);
		std::string _mVertexShaderFile;
		std::string _mFragmentShaderFile;
	};

}