#include "ProjectExplorer.h"
#include <filesystem>
#include "Utils/IO/FileUtils.h"

#ifdef RZ_PLATFORM_WINDOWS
#include <direct.h>
#define getcwd _getcwd
#elif defined(RZ_PLATFORM_LINUX)
#include <unistd.h>
#include <sys/stat.h>
#endif
#ifdef RZ_PLATFORM_WINDOWS
#include "Utils/Windows/CDialogEventHandler.h"
HRESULT CDialogEventHandler_CreateInstance(REFIID riid, void** ppv)
{
	*ppv = NULL;
	CDialogEventHandler* pDialogEventHandler = new (std::nothrow) CDialogEventHandler();
	HRESULT hr = pDialogEventHandler ? S_OK : E_OUTOFMEMORY;
	if (SUCCEEDED(hr))
	{
		hr = pDialogEventHandler->QueryInterface(riid, ppv);
		pDialogEventHandler->Release();
	}
	return hr;
}
#endif

namespace EdgeEditor
{
	/*
	* 
	*/
	void ProjectExplorer::Render()
	{
		bool bIsOpen;
		Razor::RazorImGui::Begin("Project Explorer", &bIsOpen, Razor::RazorGuiWindowFlags::MenuBar);
		Razor::RazorImGui::SetWindowSize(Razor::Vector2(200.0f, 200.0f));
		if (Razor::RazorImGui::BeginTable("FileTable", 4))
		{
			if (_mSearchStack.empty())
			{
				Razor::RazorImGui::EndTable();
				Razor::RazorImGui::End();
				return;
			}
			
			for (const Razor::FilePath& entry : _mFiles)
			{
				Razor::RazorImGui::TableNextColumn();
				DrawFileGui(entry);
			}
			Razor::RazorImGui::EndTable();
		}
		if (Razor::RazorImGui::Button("Import", Razor::Vector2(100.0f, 50.0f)))
		{
			_mMeshImporter.Open();
		}
		_mMeshImporter.Draw();
		if (Razor::RazorImGui::Button("Back", Razor::Vector2(100.0f, 50.0f)))
		{
			if (_mSearchStack.size() > 1)
			{
				_mSearchStack.pop();
			}
			_mFiles = CollectFilesInDirectory(_mSearchStack.top());
		}
		Razor::RazorImGui::End();
	}

	void ProjectExplorer::DrawFileGui(const Razor::FilePath& entry)
	{
		void* ButtonImage = 0;
		unsigned int texture = entry.IsDir() ? _mFolderTexture : _mFileTexture;
		Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::Button, Razor::Vector4(0.0f, 0.0f, 0.0f, 0.0f));
		Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::ButtonHovered, Razor::Vector4(1.0f, 1.0f, 1.0f, 0.10f));
		Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::ButtonActive, Razor::Vector4(1.0f, 1.0f, 1.0f, 0.20f));
		if (Razor::RazorImGui::ImageButton(entry.ToString(), (void*)(intptr_t)texture, Razor::Vector2(100.0f, 100.0f)))
		{
			if (!entry.IsDir())
			{
				//_mSelectedAssetPath = entry.mName;
			}
			else
			{
				_mSearchStack.push(entry);
				_mFiles = CollectFilesInDirectory(_mSearchStack.top());
				Razor::RazorImGui::RemoveColorProperties(3);
				return;
			}
		}
		Razor::RazorImGui::RemoveColorProperties(3);
		Razor::FilePath path = entry.RemoveFromPath(Razor::FilePath(_mSearchStack.top()));
		Razor::RazorImGui::Text(static_cast<std::string>(path).c_str());
	}

	

	bool ProjectExplorer::SaveModelToProject(const std::string& Name)
	{
		//Razor::Model Model = Razor::Engine::Get().ProcessModel(Name.c_str());
		int LastIndexOf = Name.find_last_of('\\');
		std::string FileName = Name.substr(LastIndexOf + 1);
		int FirstIndexOf = FileName.find_first_of('.');
		FileName = FileName.substr(0, FirstIndexOf);
		//Razor::ModelSerializer::Serialize(_mRootPath + "/" + FileName, Razor::CreateRef<Razor::Model>(Model));
		return true;
	}

	void ProjectExplorer::Refresh(const std::string& path)
	{
		_mRootPath = path;
		while (_mSearchStack.size() > 0)
		{
			_mSearchStack.pop();
		}
		_mSearchStack.push(_mRootPath);
		_mFiles = CollectFilesInDirectory(_mSearchStack.top());
	}
}

