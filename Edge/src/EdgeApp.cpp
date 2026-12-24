#include <Razor.h>
#include <Razor/EntryPoint.h>
#include <algorithm>
#include "Gui/FileSelectorPopupWindow.h"
#include "Gui/IEditorWindow.h"
#include "ProjectExplorer.h"
#include "Gui/IEditorWindow.h"
#include <Razor/Systems/RSCameraPass.h>
#include "Project/ProjectBuilder.h"
#include "Gui/NewProjectPopupWindow.h"
#include "Gui/EditorLayout.h"



class Edge : public Razor::Application
{
public:
	Edge() {};
	~Edge() {};
	void Run() override;
	
	/**
	* Processes input from the user for the editor as well as calls Engine::ProcessInput()
	*/
	void ProcessInput();
	/**
	* Function to create an ImGui dockspace
	* 
	* @param Title - string to use as title
	*/
	void CreateDockspace(const std::string& Title);
	/**
	* Function to load new project into editor
	*/
	void OnNewProjectSet();

private:
	std::unordered_map<EdgeEditor::EditorWindowName, Razor::Scope<EdgeEditor::IEditorWindow>> _mEditorWindows;
	EdgeEditor::PopupWindow* CurrentPopup = nullptr; /** Holds current popup open */

private:
	Razor::Ref<EdgeEditor::EditorStorage> Storage; /** Container object to hold data to be shared among windows*/
	Razor::Ref<Razor::Scene> _mPlaybackSceneBackup;
	Razor::Scope<EdgeEditor::EditorLayout> _mLayout;
	
};

Razor::Application* Razor::CreateApplication()
{
	return new Edge();
}



void Edge::Run()
{
	
	Razor::Engine& Engine = Razor::Engine::Get();

	Engine.InitSystems();

	Storage = std::make_shared<EdgeEditor::EditorStorage>();
	Storage->OnProjectSet().AddRaw(this, &Edge::OnNewProjectSet);

	_mLayout = Razor::CreateScope<EdgeEditor::EditorLayout>("Edge/config/layout.yaml", Storage);

	Razor::SceneSerializer::Deserialize(Engine.mCurrentScene);
	while (!Engine.ShouldEngineClose())
	{
		ProcessInput();

		Engine.GetGUI().BeginNewFrame();
		CreateDockspace("Edge");
		for (const auto& [name, window] : _mLayout->GetWindows())
		{
			window->Render();
		}

		Engine.mRenderer->PollForEvents();

		Razor::RazorImGui::ShowMetricsWindow();
		Razor::RazorImGui::End();
		if (CurrentPopup)
		{
			CurrentPopup->Open();
			if (CurrentPopup->Draw() == false)
			{
				delete(CurrentPopup);
				CurrentPopup = nullptr;
			}
		}
		Engine.GetGUI().EndFrame(Razor::Engine::Get().GetWindow(), Razor::Engine::Get().mRenderer);
		Engine.mRenderer->SwapBuffer(Razor::Engine::Get().GetWindow());
	}
	Razor::Engine::Get().RuntimeStop();
	Razor::Engine::Get().mRenderer->TerminateRendererAPI();
}

void Edge::ProcessInput()
{
	Razor::Engine::Get().ProcessInput();
	for (const auto& [name, window] : _mLayout->GetWindows())
	{
		window->ProcessInput();
	}
}

void Edge::CreateDockspace(const std::string& Title)
{
	bool bIsOpen;
	bool bIsDockspaceOpen;
	Razor::RazorGuiWindowFlags window_flags = Razor::RazorGuiWindowFlags::MenuBar | Razor::RazorGuiWindowFlags::NoDocking;
	unsigned int viewportId = Razor::RazorImGui::GetMainViewport();
	Razor::RazorImGui::SetNextWindowPos(Razor::RazorImGui::GetViewportPos(viewportId));
	Razor::RazorImGui::SetNextWindowSize(Razor::RazorImGui::GetViewportSize(viewportId));
	Razor::RazorImGui::SetNextWindowViewport(viewportId);
	window_flags |= Razor::RazorGuiWindowFlags::NoTitleBar | Razor::RazorGuiWindowFlags::NoCollapse | Razor::RazorGuiWindowFlags::NoResize | Razor::RazorGuiWindowFlags::NoMove;
	window_flags |= Razor::RazorGuiWindowFlags::NoBringToFrontOnFocus | Razor::RazorGuiWindowFlags::NoNavFocus;
	Razor::RazorImGui::Begin(Title.c_str(), &bIsDockspaceOpen, window_flags);
	if (Razor::RazorImGui::BeginMainMenuBar())
	{
		if (Razor::RazorImGui::BeginMenu("File"))
		{
			if (Razor::RazorImGui::MenuItem("Create Project"))
			{
				CurrentPopup = new EdgeEditor::NewProjectPopupWindow(Storage);
			}
			if (Razor::RazorImGui::MenuItem("Open Project"))
			{
				Razor::FilePath startPath = Razor::FilePath(std::filesystem::current_path());
				std::vector<std::string> ext = {".proj"};
				CurrentPopup = new EdgeEditor::FileSelectorPopupWindow(
					[this](Razor::FilePath path) {
						Razor::FilePath projPath = path.ClearExtension();
						Storage->SetProjectPath(projPath.ToString());
					},
					EdgeEditor::EFILESELECTORMODE::FILE,
					startPath,
					false,
					ext);
			}
			if (Razor::RazorImGui::MenuItem("Save Project"))
			{
				Razor::Engine::Get().SaveProject();
			}
			if (Razor::RazorImGui::MenuItem("Build Project"))
			{
				Razor::FilePath projectFilePath(Storage->GetProjectPath());
				std::optional<Razor::FilePath> projectDirPath = projectFilePath.GetParent();
				if (!projectDirPath) {
					RZ_ERROR("Failed to get project directory to build project");
				}

				if (!EdgeEditor::ProjectBuilder::BuildProject(projectDirPath.value())) {
					RZ_ERROR("Failed to build project");
				}
			}
			Razor::RazorImGui::EndMenu();
		}
		if (Razor::RazorImGui::BeginMenu("Run"))
		{
			if (Razor::RazorImGui::MenuItem("Play"))
			{
				if (!Razor::Engine::Get().IsRuntimeRunning())
				{
					Razor::Engine& engine = Razor::Engine::Get();
					_mPlaybackSceneBackup = engine.mCurrentScene->Clone();
					engine.RuntimeStart();
				}
			}
			if (Razor::RazorImGui::MenuItem("Stop"))
			{
				Razor::Engine& engine = Razor::Engine::Get();
				engine.RuntimeStop();
				if (_mPlaybackSceneBackup)
					*engine.mCurrentScene = std::move(*_mPlaybackSceneBackup);
				_mPlaybackSceneBackup = nullptr;
			}
			Razor::RazorImGui::EndMenu();
		}
		Razor::RazorImGui::EndMainMenuBar();
	}
	Razor::RazorImGui::DockSpace(Razor::RazorImGui::GetID(Title.c_str()), Razor::Vector2(0.0f, 0.0f), 0);
}

void Edge::OnNewProjectSet()
{
	Razor::Engine& Engine = Razor::Engine::Get();
	Razor::FilePath projectFilePath(Storage->GetProjectPath());

	std::optional<Razor::FilePath> projectDirPath = projectFilePath.GetParent();

	if (!EdgeEditor::ProjectBuilder::BuildProject(projectDirPath.value())) {
		RZ_ERROR("Failed to build project on load");
	}

	if (Engine.LoadProject(projectFilePath))
	{
		if (_mLayout->Contains(EdgeEditor::EditorWindowName::PROJECTEXPLORER))
		{
			EdgeEditor::IEditorWindow* window = _mLayout->GetWindow(EdgeEditor::EditorWindowName::PROJECTEXPLORER);
			EdgeEditor::ProjectExplorer* explorer = dynamic_cast<EdgeEditor::ProjectExplorer*>(window);
			explorer->Refresh(Engine.GetAssetDirectory()->GetRootFolder());
		}
	}
}