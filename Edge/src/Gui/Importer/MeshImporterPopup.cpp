#include "MeshImporterPopup.h"


namespace EdgeEditor {

    static constexpr const char* POPUP_NAME = "Mesh Importer";

    MeshImporterPopup::MeshImporterPopup(MeshImporterCallbackFunc callback) : _mCallback(callback), _mbIsOpen(false) {
        icon = Razor::TextureReader::CreateTexture("mesh_white.png");
    }

    void MeshImporterPopup::Open() {
        if (_mbIsOpen) {
            return;
        }
        _mbIsOpen = true;
        Razor::RazorImGui::OpenPopup(POPUP_NAME);
    }

    void MeshImporterPopup::Close() {
        if (!_mbIsOpen) {
            return;
        }
        _mbIsOpen = false;
        Razor::RazorImGui::CloseCurrentPopup();
    }

    bool MeshImporterPopup::Draw() {
        const char* title = "Import Mesh";
        if (!_mbIsOpen) // open here so the ID stack matches BeginPopupModal
        {
            return _mbIsOpen;
        }

        Razor::RazorImGui::SetNextWindowPos(Razor::RazorImGui::GetMainViewportCenter(), Razor::UICondition::Appearing, Razor::Vector2(0.5f, 0.5f));
        Razor::RazorImGui::SetNextWindowSize(Razor::Vector2(520, 0));
        PushTheme();
        if (!Razor::RazorImGui::BeginPopupModal(POPUP_NAME, nullptr, Razor::RazorGuiWindowFlags::NoSavedSettings | Razor::RazorGuiWindowFlags::NoTitleBar))
        {
            PopTheme();
            return false;
        }
        Banner(icon);

        MeshImportSettings& s = _mSettings;

        Razor::RazorImGui::Separator("Asset");
        //ImGui::TextWrapped("Source: %s", s.sourcePath.c_str()); File Selector
        Razor::RazorImGui::InputText("Name", &s.assetName);
        //ImGui::InputText("Destination", &s.destination); File Selector

        Razor::RazorImGui::Separator("Transform");
        /*ImGui::DragFloat("Scale", &s.scale, 0.01f, 0.001f, 1000.0f, "%.3f",
                         ImGuiSliderFlags_AlwaysClamp); */
        /*ImGui::Combo("Source up axis", &s.upAxis, "Y up\0Z up\0");*/

        Razor::RazorImGui::Separator("Geometry");
        Razor::RazorImGui::CheckBox("Triangulate", &s.triangulate);
        Razor::RazorImGui::CheckBox("Join identical vertices", &s.joinVertices);
        Razor::RazorImGui::CheckBox("Generate smooth normals if missing", &s.smoothNormals);
        Razor::RazorImGui::CheckBox("Calculate tangents", &s.tangents);
        Razor::RazorImGui::CheckBox("Flip UVs", &s.flipUVs); 

        Razor::RazorImGui::Separator("Materials");
        Razor::RazorImGui::CheckBox("Import materials", &s.materials);
        //ImGui::BeginDisabled(!s.materials);
        Razor::RazorImGui::CheckBox("Import textures", &s.textures);
        //ImGui::EndDisabled();

        Razor::RazorImGui::Separator();
        //ImGui::BeginDisabled(s.assetName.empty());
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::Button, Razor::Vector4(0.94, 0.38f, 0.24f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::ButtonHovered, Razor::Vector4(1.0f, 0.51f, 0.29f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::ButtonActive, Razor::Vector4(0.84f, 0.31f, 0.18f, 1.0f));
        const bool pressed = Razor::RazorImGui::Button("Import", Razor::Vector2(120, 0));
        Razor::RazorImGui::RemoveColorProperties(3);
        if (pressed)
        {
            //out = s;
            //out.textures = s.materials && s.textures;
            Close();
        }
        //ImGui::EndDisabled();

        Razor::RazorImGui::SameLine();
        if (Razor::RazorImGui::Button("Cancel", Razor::Vector2(120, 0)) /* || ImGui::IsKeyPressed(ImGuiKey_Escape) */) {
            Close();
        }

        Razor::RazorImGui::EndPopup();
        PopTheme();
        return _mbIsOpen;
    }

    void MeshImporterPopup::PushTheme()
    {
        Razor::RazorImGui::SetStyleProperty(Razor::UIStyleProperty::WindowRounding, 16.0f);
        Razor::RazorImGui::SetStyleProperty(Razor::UIStyleProperty::FrameRounding, 8.0f);
        Razor::RazorImGui::SetStyleProperty(Razor::UIStyleProperty::WindowPadding, Razor::Vector2(18, 18));
        Razor::RazorImGui::SetStyleProperty(Razor::UIStyleProperty::FramePadding, Razor::Vector2(10, 6));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::PopupBg, Razor::Vector4(0.15f, 0.15f, 0.15f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::FrameBg, Razor::Vector4(0.23f, 0.20f, 0.19f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::FrameBgHovered, Razor::Vector4(0.30f, 0.25f, 0.23f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::FrameBgActive, Razor::Vector4(0.37f, 0.28f, 0.24f, 1.0f));
        Razor::RazorImGui::SetColorProperty(Razor::UIColorProperty::CheckMark, Razor::Vector4(1.0f, 0.71f, 0.34f, 1.0f));
    }

    void MeshImporterPopup::PopTheme()
    {
        Razor::RazorImGui::RemoveColorProperties(5);
        Razor::RazorImGui::RemoveStyleProperties(4);
    }

    void MeshImporterPopup::Banner(unsigned int iconID)
    {
        Razor::GuiDrawList drawList;
        const Razor::Vector2 min = Razor::RazorImGui::GetCursorScreenPos();
        const Razor::Vector2 max(min.X + Razor::RazorImGui::GetContentRegionAvail().X, min.Y + 72);

        const int first = drawList.GetVtxBufferSize();
        drawList.AddRectFilled(min, max, Razor::Vector4(255, 255, 255, 255), 16.0f);
        Razor::RazorImGui::ShadeVertsLinearColorGradientKeepAlpha(&drawList, first, drawList.GetVtxBufferSize(), min, max, Razor::Vector4(255, 180, 87, 255), Razor::Vector4(240, 96, 60, 255));

        // centre the icon and title as one group
        std::string text = "Import Mesh";
        const Razor::Vector2 textSize = Razor::RazorImGui::CalcTextSize(&text);
        const float iconWidth = iconID ? 53.0f : 0.0f; // allows for the PNG's empty margin
        float x = min.X + (max.X - min.X - iconWidth - textSize.X) * 0.5f;
        if (icon)

        {
            drawList.AddImage(iconID, Razor::Vector2(x, min.Y + 4), Razor::Vector2(x + 64, min.Y + 68));
            x += iconWidth;
        }
        drawList.AddText(Razor::Vector2(x, min.Y + (72 - textSize.Y) * 0.5f), Razor::Vector4(255, 255, 255, 255), &text);
        Razor::RazorImGui::Dummy(Razor::Vector2(0, 72));
    }

}