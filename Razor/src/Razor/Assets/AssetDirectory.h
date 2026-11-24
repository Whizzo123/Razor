#pragma once
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "../Core.h"
#include "../Renderer/Model.h"
#include "../Renderer/Font/Font.h"
#include "../Renderer/Shaders/Shader.h"
#include "AssetKey.h"
#include "AssetWrapper.h"


namespace Razor
{
	class IRenderer;

	class RAZOR_API AssetDirectory
	{
	public:
		AssetDirectory(const FilePath& assetFolder, Ref<IRenderer> renderer);
		~AssetDirectory();

		template<typename T> 
		AssetWrapper<T>* ProcessRequest(AssetKey requestkey)
		{
			if (!requestkey)
			{
				return nullptr;
			}
			if constexpr (std::is_same_v<T, Model>)
			{
				if (_mModelCache.find(requestkey) == _mModelCache.end())
				{
					LoadModel(requestkey.GetKey());
				}
				return &(_mModelCache[requestkey]);
			} 
			else if constexpr (std::is_same_v<T, Font>)
			{
				if(_mFontCache.find(requestkey) == _mFontCache.end())
				{
					LoadFont(requestkey.GetKey());
				}
				return &(_mFontCache[requestkey]);
			}
			else if constexpr (std::is_same_v<T, Shader>)
			{
				if (_mShaderCache.find(requestkey) == _mShaderCache.end())
				{
					LoadShader(requestkey.GetKey());
				}
				return &(_mShaderCache[requestkey]);
			}
			return nullptr;
		}

		std::vector<AssetKey> RequestKeys(const std::string& directoryPath);
		
		std::string GetRootFolder() const { return _mRootFolder; }

		bool SaveModelToProject(const Model& model, const FilePath& path);
		bool SaveShaderToProject(const Shader& shader, const FilePath& path);

	private:

		std::vector<AssetKey> LoadCachedKeys(const std::string& directoryPath);

		std::vector<AssetKey> ProcessDirectory(const std::string& directoryPath);

		void LoadModel(const FilePath& assetPath);
		void LoadFont(const FilePath& assetPath);
		void LoadShader(const FilePath& assetPath);

	private:
		FilePath _mRootFolder;

		std::unordered_map<AssetKey, AssetWrapper<Model>, AssetKeyHash> _mModelCache;
		std::unordered_map<AssetKey, AssetWrapper<Font>, AssetKeyHash> _mFontCache;
		std::unordered_map<AssetKey, AssetWrapper<Shader>, AssetKeyHash> _mShaderCache;
		Ref<IRenderer> _mRenderer;
	};
}

