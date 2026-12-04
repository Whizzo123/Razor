#include "AssetDirectory.h"
#include "../Engine.h"
#include "../Renderer/Font/FontLoader.h"
#include "FilePath.h"
#include "../Renderer/IRenderer.h"

namespace Razor
{
	AssetDirectory::AssetDirectory(const FilePath& assetFolder, Ref<IRenderer> renderer)
	{
		_mRootFolder = assetFolder;
		_mRenderer = renderer;
	}
	AssetDirectory::~AssetDirectory()
	{
	}
	void AssetDirectory::LoadModel(const FilePath& assetPath)
	{
		FilePath path = FilePath(_mRootFolder) + FilePath(assetPath);
		Ref<Model> model = CreateRef<Model>(path);
		_mRenderer->SetupMesh(model->GetModelMeshData());
		// TODO: this is a hard-code to meshShader change this
		model->SetModelShader(AssetKey("shaders/meshShader.sdr"));
		_mModelCache[assetPath] = AssetWrapper<Model>({ *model });
	}

	void AssetDirectory::LoadFont(const FilePath& assetPath)
	{
		FilePath path = _mRootFolder + assetPath;
		std::string pathStr = static_cast<std::string>(path);
		Font font(Engine::Get().GetFontLoader().LoadFontMap(pathStr));
		_mFontCache[assetPath] = AssetWrapper<Font>({font});
	}

	void AssetDirectory::LoadShader(const FilePath& assetPath)
	{
		FilePath path = _mRootFolder + assetPath;
		Ref<Shader> shader = CreateRef<Shader>();
		shader->Deserialize(path, std::optional<std::string>(_mRootFolder.ToString() + "/"));
		_mShaderCache[assetPath] = AssetWrapper<Shader>({*shader});
	}

	bool AssetDirectory::SaveModelToProject(const Model& model, const FilePath& path)
	{
		model.Serialize(_mRootFolder + path);
		// Probably should have some kind of error handling here what happens if the serialization fails
		return true;
	}

	bool AssetDirectory::SaveShaderToProject(const Shader& shader, const FilePath& path) {
		shader.Serialize(_mRootFolder + path);
		LoadShader(path);
		return true;
	}
}