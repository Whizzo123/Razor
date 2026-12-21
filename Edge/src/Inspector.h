#pragma once

#include "Gui/FileSelectorPopupWindow.h"
#include "Gui/IEditorWindow.h"
#include "Razor.h"

namespace EdgeEditor
{
	struct EditorStorage;
	class FileSelectorPopupWindow;

	class Inspector : public IEditorWindow
	{
	public:
		static constexpr EditorWindowName NAME = EditorWindowName::INSPECTOR;
		Inspector();
		Inspector(Razor::Ref<EditorStorage> Storage);
		virtual ~Inspector() override = default;
		
		EditorWindowName GetName() override { return NAME; }
		void Render() override;

	private:
		void CreateEntity();
		void CreateWidgetForProperty(const std::string& PropertyName, const std::string& PropertyValue);

	private:
		Razor::Ref<EditorStorage> Storage;
		Razor::Ref<FileSelectorPopupWindow> _mAssetPickerPopup = nullptr;
	};
}

