#include "NewProjectPopupWindow.h"
#include "../Project/ProjectCreator.h"
#include "../EditorStorage.h"
#include "FileSelectorPopupWindow.h"
#include <filesystem>

namespace EdgeEditor
{
	static constexpr const char* POPUP_NAME = "New Project Window";

	NewProjectPopupWindow::NewProjectPopupWindow(Razor::Ref<EditorStorage> storage)
		: _mStorage(storage) {
		Razor::FilePath startPath = Razor::FilePath(std::filesystem::current_path());
		std::vector<std::string> ext;
		_mFileSelector = Razor::CreateScope<FileSelectorPopupWindow>([this](Razor::FilePath path) { location = path; }, EFILESELECTORMODE::FOLDER, startPath, false, ext);
	}

	bool NewProjectPopupWindow::Draw()
	{
		if (!bIsOpen)
		{
			Open();
		}

		if (Razor::RazorImGui::BeginPopupModal(POPUP_NAME, nullptr))
		{

			Razor::RazorImGui::Text(static_cast<std::string>(location).c_str());
			Razor::RazorImGui::SameLine();
			if (Razor::RazorImGui::Button("Select folder")) {
				_mFileSelector->Open();
			}

			_mFileSelector->Draw();
			std::string name = "";
			Razor::RazorImGui::InputText("Project Name", &name);
			if (Razor::RazorImGui::Button("Create"))
			{
				Razor::FilePath projectPath = location + Razor::FilePath(name);
				if(ProjectCreator::Create(projectPath)) {
					_mStorage->SetProjectPath(projectPath + Razor::FilePath(name));
				}
				Close();
			}
			Razor::RazorImGui::SameLine();
			if (Razor::RazorImGui::Button("Cancel"))
			{ 
				Close();
			}
			Razor::RazorImGui::EndPopup();
		}
		return bIsOpen;
	}
	void NewProjectPopupWindow::Open()
	{
		bIsOpen = true;
		Razor::RazorImGui::OpenPopup(POPUP_NAME);
	}
	void NewProjectPopupWindow::Close()
	{
		bIsOpen = false;
		Razor::RazorImGui::CloseCurrentPopup();
	}
}