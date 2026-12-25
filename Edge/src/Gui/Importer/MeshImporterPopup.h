#pragma once

#include "../PopupWindow.h"
#include <Razor.h>

namespace EdgeEditor {

    struct MeshImportSettings
    {
        std::string sourcePath;
        std::string assetName;
        std::string destination = "models";

        float scale = 1.0f;
        int   upAxis = 0; // 0 = Y, 1 = Z

        bool triangulate = true;
        bool joinVertices = true;
        bool smoothNormals = true;
        bool tangents = true;
        bool flipUVs = false;

        bool materials = true;
        bool textures = true;
    };

    using MeshImporterCallbackFunc = std::function<void()>;
    class MeshImporterPopup : public PopupWindow {
    public:
        MeshImporterPopup(MeshImporterCallbackFunc callback);
        bool Draw() override;
    
        void Open() override;
        void Close() override;

    private:
        void Banner(unsigned int iconID);
        void PushTheme();
        void PopTheme();

        MeshImporterCallbackFunc _mCallback;
        bool _mbIsOpen;
        MeshImportSettings _mSettings;
        unsigned int icon;
    };
}