#include "Shader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "../../Utils/Vector3.h"
#include "../../Utils/Matrix4.h"
#include "../../ShaderReader.h"
#include "../../Assets/FilePath.h"
#include "../../IO/YamlWrapper.h"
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
    // TODO we need to move these gl functions inside the Renderer and call them can't have lib specific calls here
    unsigned int Shader::GetUniformLocation(std::string Name)
    {
        return glGetUniformLocation(mId, Name.c_str());
    }

    void Shader::SetInt(std::string Name, int Value)
    {
        unsigned int Loc = GetUniformLocation(Name);
        glUniform1i(Loc, Value);
    }

    void Shader::SetMat4Float(std::string Name, Matrix4 Value)
    {
        unsigned int Loc = GetUniformLocation(Name);
        glUniformMatrix4fv(Loc, 1, false, Value.GetValuePtr());
    }

    void Shader::SetVec3(std::string Name, Vector3 Value)
    {
        unsigned int Loc = GetUniformLocation(Name);
        glUniform3f(Loc, Value.X, Value.Y, Value.Z);
    }

    void Shader::SetFloat(std::string Name, float Value)
    {
        unsigned int Loc = GetUniformLocation(Name);
        glUniform1f(Loc, Value);
    }

    void Shader::SetBool(std::string Name, bool Value)
    {
        unsigned int Loc = GetUniformLocation(Name);
        glUniform1i(Loc, Value);
    }

    bool Shader::Serialize(const FilePath& path) const {
        YamlEmitter* out = Razor::yaml_emitter_new();
        yaml_emitter_begin_map(out);
        yaml_emitter_key(out, "Vertex");
        yaml_emitter_value_string(out, _mVertexShaderFile.c_str());
        yaml_emitter_key(out, "Fragment");
        yaml_emitter_value_string(out, _mFragmentShaderFile.c_str());
        yaml_emitter_end_map(out);
        std::ofstream fOut(static_cast<std::string>(path).c_str());
        fOut << yaml_emitter_cstr(out);
        fOut.close();
        return true;
    }

    bool Shader::Deserialize(const FilePath& path, std::optional<std::string> assetRootPath) {
        YamlNode* data = yaml_load_file(static_cast<std::string>(path).c_str());
        if (!data) 
        {
            RZ_ERROR("Shader::Deserialize -> failed to load shader file at: {0}", static_cast<std::string>(path));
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