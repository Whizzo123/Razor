#include "Shader.h"

#include "../../Utils/Vector3.h"
#include "../../Utils/Matrix4.h"
#include "../../ShaderReader.h"
#include "../../Assets/FilePath.h"
#include "../../IO/YamlWrapper.h"
#include "../../Engine.h"
#include "../IRenderer.h"
#include "../../Log.h"
#include <string>

namespace Razor
{
    Shader::Shader()
        : mId(0) {
    }
    Shader::Shader(const std::string& vertexShader, const std::string& fragmentShader)
        : _mVertexShaderFile(vertexShader), _mFragmentShaderFile(fragmentShader)
    {
        if (!Compile()) {
            RZ_CORE_ERROR("Shader::Shader -> Failed to compile shader program");
        }
    }

    void Shader::SetInt(std::string name, int value)
    {
        Engine::Get().GetRenderer()->SetInt(mId, name, value);
    }

    void Shader::SetMat4Float(std::string name, Matrix4 value)
    {
        Engine::Get().GetRenderer()->SetMat4Float(mId, name, value);
    }

    void Shader::SetVec3(std::string name, Vector3 value)
    {
        Engine::Get().GetRenderer()->SetVec3(mId, name, value);
    }

    void Shader::SetFloat(std::string name, float value)
    {
        Engine::Get().GetRenderer()->SetFloat(mId, name, value);
    }

    void Shader::SetBool(std::string name, bool value)
    {
        Engine::Get().GetRenderer()->SetBool(mId, name, value);
    }

    bool Shader::Serialize(const FilePath& path) const {
        YamlEmitter* out = Razor::yaml_emitter_new();
        yaml_emitter_begin_map(out);
        yaml_emitter_key(out, "Vertex");
        yaml_emitter_value_string(out, _mVertexShaderFile.c_str());
        yaml_emitter_key(out, "Fragment");
        yaml_emitter_value_string(out, _mFragmentShaderFile.c_str());
        yaml_emitter_end_map(out);
        std::ofstream fOut(path.ToString().c_str());
        fOut << yaml_emitter_cstr(out);
        fOut.close();
        return true;
    }

    bool Shader::Deserialize(const FilePath& path, std::optional<std::string> assetRootPath) {
        YamlNode* data = yaml_load_file(path.ToString().c_str());
        if (!data) 
        {
            RZ_ERROR("Shader::Deserialize -> failed to load shader file at: {0}", path.ToString());
            return false;
        }

        if (YamlNode* vertex = yaml_get_child(data, "Vertex")) {
            _mVertexShaderFile = yaml_as_string(vertex);
        }
        if (YamlNode* fragment = yaml_get_child(data, "Fragment")) {
            _mFragmentShaderFile = yaml_as_string(fragment);
        }
        return Compile(assetRootPath);
    } 

    bool Shader::Compile(std::optional<std::string> rootPath) {
        Scope<unsigned int> program = ShaderReader::CreateShaderProgram(rootPath.value_or("") + _mVertexShaderFile, rootPath.value_or("") + _mFragmentShaderFile);

        if (!program) {
			mId = 0;
			RZ_CORE_ERROR("Shader::Compile -> Failed to create shader program will default to shader in slot 0");
			return false;
		}
		mId = *program;
        return true;
    }

}