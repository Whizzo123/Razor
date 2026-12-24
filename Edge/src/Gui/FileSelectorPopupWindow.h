#pragma once
#include "PopupWindow.h"
#include "Razor.h"
#include <stack>
#include <vector>

namespace EdgeEditor {

    enum class EFILESELECTORMODE {
        FILE,
        FOLDER
    };

    using CallbackFunc = std::function<void(Razor::FilePath path)>;
    class FileSelectorPopupWindow : public PopupWindow {
    public:
        FileSelectorPopupWindow(CallbackFunc callback, EFILESELECTORMODE mode, const Razor::FilePath& startDirectory, bool bIsLockedToStartDirectory, const std::vector<std::string>& extensions);
        bool Draw() override;
    
        void Open() override;
        void Close() override;
    private:
        void CallbackAndClose();

        std::vector<Razor::FilePath> GrabFiles(const Razor::FilePath& path);
        void DrawFileGui(const Razor::FilePath& file);
        void SetSelection(const std::string& selectedElementName, const Razor::FilePath& selectedPath);
        void OnFileClick(const std::string& elementName, const Razor::FilePath& path);
        bool MatchesExtension(const std::string& extension);

        bool _mbIsOpen;
        std::stack<Razor::FilePath> _mSearchStack;
        std::string _mSelectedButtonLabel;
        Razor::FilePath _mSelectedFilePath;
        CallbackFunc _mCallback;
        EFILESELECTORMODE _mMode;
        std::vector<std::string> _mExtensions;
        std::vector<Razor::FilePath> _mFiles;

        const std::string _mEmptyString = "";
    };
}