#pragma once

#include "Gui/IEditorWindow.h"
#include "Gui/Importer/MeshImporterPopup.h"
#include "Gui/Layout/EditorWindowRegistry.h"
#include "Razor.h"
#include "EditorStorage.h"
#include <stack>

namespace EdgeEditor
{


	class ProjectExplorer : public IEditorWindow
	{
	public:
		ProjectExplorer() : _mMeshImporter([](){})
		{
			
		}
		ProjectExplorer(Razor::Ref<EditorStorage> Storage) : Storage(Storage), _mRootPath(""), _mMeshImporter([](){})
		{
			_mFolderTexture = Razor::TextureReader::CreateTexture("folder.png");
			_mFileTexture = Razor::TextureReader::CreateTexture("file.png");
		}

		virtual ~ProjectExplorer() override = default;
		static constexpr EditorWindowName NAME = EditorWindowName::PROJECTEXPLORER;
		EditorWindowName GetName() override { return NAME; }
		void Render() override;
		void Refresh(const std::string& path);
	private:
		void DrawFileGui(const Razor::FilePath& FileName);
		void OpenFile();
		bool SaveModelToProject(const std::string& Name);
	private:
		Razor::Ref<EditorStorage> Storage;
		std::stack<std::string> _mSearchStack;
		std::string _mRootPath;
		std::vector<Razor::FilePath> _mFiles;
		unsigned int _mFolderTexture;
		unsigned int _mFileTexture;
		MeshImporterPopup _mMeshImporter;
	};
}

