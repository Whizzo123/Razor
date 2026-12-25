#pragma once

#include <memory>
#include <optional>
#include "../Core.h"
#include "../Utils/Vector2.h"
#include "../Utils/Vector4.h"
#include "../IO/RazorIO.h"

typedef int ImGuiWindowFlags;
typedef int ImGuiDockNodeFlags;
typedef int ImGuiTreeNodeFlags;
typedef int ImGuiInputTextFlags;
typedef int ImGuiTextFlags;
typedef int ImGuiTableFlags;
typedef int ImGuiPopupFlags;

typedef unsigned int ImGuiID;

struct ImGuiViewport;

namespace Razor
{

	class IRenderer;
	class Window;
	class IWindowProvider;
	class GuiDrawList;

	enum RazorGuiWindowFlags
	{
		None = 0,
		NoTitleBar = 1 << 0,   // Disable title-bar
		NoResize = 1 << 1,   // Disable user resizing with the lower-right grip
		NoMove = 1 << 2,   // Disable user moving the window
		NoScrollbar = 1 << 3,   // Disable scrollbars (window can still scroll with mouse or programmatically)
		NoScrollWithMouse = 1 << 4,   // Disable user vertically scrolling with mouse wheel. On child window, mouse wheel will be forwarded to the parent unless NoScrollbar is also set.
		NoCollapse = 1 << 5,   // Disable user collapsing window by double-clicking on it. Also referred to as Window Menu Button (e.g. within a docking node).
		AlwaysAutoResize = 1 << 6,   // Resize every window to its content every frame
		NoBackground = 1 << 7,   // Disable drawing background color (WindowBg, etc.) and outside border. Similar as using SetNextWindowBgAlpha(0.0f).
		NoSavedSettings = 1 << 8,   // Never load/save settings in .ini file
		NoMouseInputs = 1 << 9,   // Disable catching mouse, hovering test with pass through.
		MenuBar = 1 << 10,  // Has a menu-bar
		HorizontalScrollbar = 1 << 11,  // Allow horizontal scrollbar to appear (off by default). You may use SetNextWindowContentSize(ImVec2(width,0.0f)); prior to calling Begin() to specify width. Read code in imgui_demo in the "Horizontal Scrolling" section.
		NoFocusOnAppearing = 1 << 12,  // Disable taking focus when transitioning from hidden to visible state
		NoBringToFrontOnFocus = 1 << 13,  // Disable bringing window to front when taking focus (e.g. clicking on it or programmatically giving it focus)
		AlwaysVerticalScrollbar = 1 << 14,  // Always show vertical scrollbar (even if ContentSize.y < Size.y)
		AlwaysHorizontalScrollbar = 1 << 15,  // Always show horizontal scrollbar (even if ContentSize.x < Size.x)
		AlwaysUseWindowPadding = 1 << 16,  // Ensure child windows without border uses style.WindowPadding (ignored by default for non-bordered child windows, because more convenient)
		NoNavInputs = 1 << 18,  // No gamepad/keyboard navigation within the window
		NoNavFocus = 1 << 19,  // No focusing toward this window with gamepad/keyboard navigation (e.g. skipped by CTRL+TAB)
		UnsavedDocument = 1 << 20,  // Display a dot next to the title. When used in a tab/docking context, tab is selected when clicking the X + closure is not assumed (will wait for user to stop submitting the tab). Otherwise closure is assumed when pressing the X, so if you keep submitting the tab may reappear at end of tab bar.
		NoDocking = 1 << 21,  // Disable docking of this window

		NoNav = NoNavInputs | NoNavFocus,
		NoDecoration = NoTitleBar | NoResize | NoScrollbar | NoCollapse,
		NoInputs = NoMouseInputs | NoNavInputs | NoNavFocus,

		NavFlattened = 1 << 23,  // [BETA] On child window: allow gamepad/keyboard navigation to cross over parent border to this child or between sibling child windows.
		ChildWindow = 1 << 24,  // Don't use! For internal use by BeginChild()
		Tooltip = 1 << 25,  // Don't use! For internal use by BeginTooltip()
		Popup = 1 << 26,  // Don't use! For internal use by BeginPopup()
		Modal = 1 << 27,  // Don't use! For internal use by BeginPopupModal()
		ChildMenu = 1 << 28,  // Don't use! For internal use by BeginMenu()
		DockNodeHost = 1 << 29,  // Don't use! For internal use by Begin()/NewFrame()
	};

	inline RazorGuiWindowFlags operator|(RazorGuiWindowFlags a, RazorGuiWindowFlags b)
	{
		return static_cast<RazorGuiWindowFlags>(static_cast<int>(a) | static_cast<int>(b));
	}

	inline RazorGuiWindowFlags& operator|=(RazorGuiWindowFlags& a, RazorGuiWindowFlags b)
	{
		a = a | b;
		return a;
	}

	enum RazorImGuiMouseButton_
	{
		MouseButton_Left = 0,
		MouseButton_Right = 1,
		MouseButton_Middle = 2,
		MouseButton_COUNT = 5
	};

	enum class UIColorProperty
	{
		Text,
		TextDisabled,
		WindowBg,              // Background of normal windows
		ChildBg,               // Background of child windows
		PopupBg,               // Background of popups, menus, tooltips windows
		Border,
		BorderShadow,
		FrameBg,               // Background of checkbox, radio button, plot, slider, text input
		FrameBgHovered,
		FrameBgActive,
		TitleBg,               // Title bar
		TitleBgActive,         // Title bar when focused
		TitleBgCollapsed,      // Title bar when collapsed
		MenuBarBg,
		ScrollbarBg,
		ScrollbarGrab,
		ScrollbarGrabHovered,
		ScrollbarGrabActive,
		CheckMark,             // Checkbox tick and RadioButton circle
		CheckboxSelectedBg,    // Checkbox background when Selected, otherwise use FrameBg
		SliderGrab,
		SliderGrabActive,
		Button,
		ButtonHovered,
		ButtonActive,
		Header,                // Header* colors are used for CollapsingHeader, TreeNode, Selectable, MenuItem
		HeaderHovered,
		HeaderActive,
		Separator,
		SeparatorHovered,
		SeparatorActive,
		ResizeGrip,            // Resize grip in lower-right and lower-left corners of windows.
		ResizeGripHovered,
		ResizeGripActive,
		InputTextCursor,       // InputText cursor/caret
		TabHovered,            // Tab background, when hovered
		Tab,                   // Tab background, when tab-bar is focused & tab is unselected
		TabSelected,           // Tab background, when tab-bar is focused & tab is selected
		TabSelectedOverline,   // Tab horizontal overline, when tab-bar is focused & tab is selected
		TabDimmed,             // Tab background, when tab-bar is unfocused & tab is unselected
		TabDimmedSelected,     // Tab background, when tab-bar is unfocused & tab is selected
		TabDimmedSelectedOverline,//..horizontal overline, when tab-bar is unfocused & tab is selected
		DockingPreview,        // Preview overlay color when about to docking something
		DockingEmptyBg,        // Background color for empty node (e.g. CentralNode with no window docked into it)
		PlotLines,
		PlotLinesHovered,
		PlotHistogram,
		PlotHistogramHovered,
		TableHeaderBg,         // Table header background
		TableBorderStrong,     // Table outer and header borders (prefer using Alpha=1.0 here)
		TableBorderLight,      // Table inner borders (prefer using Alpha=1.0 here)
		TableRowBg,            // Table row background (even rows)
		TableRowBgAlt,         // Table row background (odd rows)
		TextLink,              // Hyperlink color
		TextSelectedBg,        // Selected text inside an InputText
		TreeLines,             // Tree node hierarchy outlines when using ImGuiTreeNodeFlags_DrawLines
		DragDropTarget,        // Rectangle border highlighting a drop target
		DragDropTargetBg,      // Rectangle background highlighting a drop target
		UnsavedMarker,         // Unsaved Document marker (in window title and tabs)
		NavCursor,             // Color of keyboard/gamepad navigation cursor/rectangle, when visible
		NavWindowingHighlight, // Highlight window when using Ctrl+Tab
		NavWindowingDimBg,     // Darken/colorize entire screen behind the Ctrl+Tab window list, when active
		ModalWindowDimBg,      // Darken/colorize entire screen behind a modal window, when one is active
		COUNT
	};

	enum class UIStyleProperty
	{
		Alpha,                    // float     Alpha
		DisabledAlpha,            // float     DisabledAlpha
		WindowPadding,            // ImVec2    WindowPadding
		WindowRounding,           // float     WindowRounding
		WindowBorderSize,         // float     WindowBorderSize
		WindowMinSize,            // ImVec2    WindowMinSize
		WindowTitleAlign,         // ImVec2    WindowTitleAlign
		ChildRounding,            // float     ChildRounding
		ChildBorderSize,          // float     ChildBorderSize
		PopupRounding,            // float     PopupRounding
		PopupBorderSize,          // float     PopupBorderSize
		FramePadding,             // ImVec2    FramePadding
		FrameRounding,            // float     FrameRounding
		FrameBorderSize,          // float     FrameBorderSize
		ItemSpacing,              // ImVec2    ItemSpacing
		ItemInnerSpacing,         // ImVec2    ItemInnerSpacing
		IndentSpacing,            // float     IndentSpacing
		CellPadding,              // ImVec2    CellPadding
		ScrollbarSize,            // float     ScrollbarSize
		ScrollbarRounding,        // float     ScrollbarRounding
		ScrollbarPadding,         // float     ScrollbarPadding
		GrabMinSize,              // float     GrabMinSize
		GrabRounding,             // float     GrabRounding
		ImageRounding,            // float     ImageRounding
		ImageBorderSize,          // float     ImageBorderSize
		TabRounding,              // float     TabRounding
		TabBorderSize,            // float     TabBorderSize
		TabMinWidthBase,          // float     TabMinWidthBase
		TabMinWidthShrink,        // float     TabMinWidthShrink
		TabBarBorderSize,         // float     TabBarBorderSize
		TabBarOverlineSize,       // float     TabBarOverlineSize
		TableAngledHeadersAngle,  // float     TableAngledHeadersAngle
		TableAngledHeadersTextAlign,// ImVec2  TableAngledHeadersTextAlign
		TreeLinesSize,            // float     TreeLinesSize
		TreeLinesRounding,        // float     TreeLinesRounding
		MenuItemRounding,         // float     MenuItemRounding
		SelectableRounding,       // float     SelectableRounding
		DragDropTargetRounding,   // float     DragDropTargetRounding
		ButtonTextAlign,          // ImVec2    ButtonTextAlign
		SelectableTextAlign,      // ImVec2    SelectableTextAlign
		SeparatorSize,            // float     SeparatorSize
		SeparatorTextBorderSize,  // float     SeparatorTextBorderSize
		SeparatorTextAlign,       // ImVec2    SeparatorTextAlign
		SeparatorTextPadding,     // ImVec2    SeparatorTextPadding
		DockingSeparatorSize,     // float     DockingSeparatorSize
		COUNT
	};

	enum class UICondition
	{
		None          = 0,        // No condition (always set the variable), same as _Always
		Always        = 1 << 0,   // No condition (always set the variable), same as _None
		Once          = 1 << 1,   // Set the variable once per runtime session (only the first call will succeed)
		FirstUseEver  = 1 << 2,   // Set the variable if the object/window has no persistently saved data (no entry in .ini file)
		Appearing     = 1 << 3,   // Set the variable if the object/window is appearing after being hidden/inactive (or the first time)
	};

	// TODO API-CHANGE create seperate ImGUI opengl and dx11 api as shouldn't be having a Razor generic class containing a platform specific operation
	class RAZOR_API RazorImGui
	{

	public:
		RazorImGui() {}
		~RazorImGui() {}
		void Setup(const std::shared_ptr<IWindowProvider>& WindowProvider);
		void BeginNewFrame();
		void EndFrame(const Window& RenderWindow, Ref<IRenderer> Renderer);

		// ImGui API functions
		static void ShowMetricsWindow(bool* pOpen = nullptr);
		static void Begin(char const* Name, bool* pOpen = nullptr, ImGuiWindowFlags Flags = 0);
		static void End();
		static void SetNextWindowPos(Vector2 Pos, UICondition cond = UICondition::None, Vector2 pivot = Vector2(0, 0));
		static void SetNextWindowSize(Vector2 Size, UICondition cond = UICondition::None);
		static void SetNextWindowViewport(ImGuiID Id);
		static Vector2 GetContentRegionAvail();
		static unsigned int GetID(const char * Title);
		static void Image(void* Texture, Vector2 const& ViewportSize, Vector2 const& UV0, Vector2 const& UV1, Vector4 const& TintColor = Vector4(1, 1, 1, 1), Vector4 const& BorderColor = Vector4(0, 0, 0, 0));
		static bool BeginMainMenuBar();
		static void EndMainMenuBar();
		static bool BeginMenuBar();
		static void EndMenuBar();
		static bool BeginMenu(const char* Name, bool Enabled = true);
		static void EndMenu();
		static bool MenuItem(const char* Name, const char* Shortcut = nullptr, bool Selected = false, bool Enabled = true);
		static unsigned int DockSpace(unsigned int ID, Vector2 Pos, ImGuiDockNodeFlags Flags = 0);
		static Vector2 GetItemRectMin();
		static unsigned int GetMainViewport();
		static bool InputFloat(const char* Label, float* Value, float Step = 0.0f, float StepFast = 0.0f, const char* Format = "%.3f", ImGuiInputTextFlags Flags = 0);
		static bool CollapsingHeader(const char* Label, ImGuiTreeNodeFlags Flags = 0);
		static void SameLine(float OffsetFromStartX = 0.0f, float Spacing = -1.0f);
		static bool Button(const std::string& Label, const Vector2& Size = Vector2(0, 0));
		static bool BeginPopupModal(const char* Name, bool* pOpen = nullptr, ImGuiWindowFlags Flags = 0);
		static void EndPopup();
		static void OpenPopup(const char* Name, ImGuiPopupFlags Flags = 0);
		static void CloseCurrentPopup();
		static void Text(const char* Text, ImGuiTextFlags Flags = 0);
		static bool TreeNode(const char* Label, Vector2 Padding = Vector2(0, 0), bool bDefaultOpen = false);
		static void TreePop();
		static bool BeginPopup(const char* Name, ImGuiWindowFlags Flags = 0);
		static bool BeginTable(const char* Name, int Columns, ImGuiTableFlags Flags = 0, const Vector2& OuterSize = Vector2(0, 0), int RowBgColor = -1);
		static void EndTable();
		static bool TableNextColumn();
		static bool ImageButton(std::string name, void* TextureID, const Vector2& Size = Vector2(0, 0), const Vector2& UV0 = Vector2(0, 1), const Vector2& UV1 = Vector2(1, 0), [[maybe_unused]]int Framepadding = -1, const Vector4& BgColor = Vector4(0, 0, 0, 0), const Vector4& TintColor = Vector4(1, 1, 1, 1));
		static Vector2 GetViewportPos(unsigned int Id);
		static Vector2 GetViewportSize(unsigned int Id);
		static void SetWindowSize(const Vector2& Size);
		static bool Combo(const char* label, const char** data, int dataLength, int* selectedIdx);
		static bool InputText(const char* label, std::string* str);
		static bool InputInt(const std::string& label, Ref<int> val);
		static bool CheckBox(const char* label, bool* value);
		static bool IsWindowHovered();
		static bool ColorPicker(const std::string& label, Ref<float[]> color);
		static bool IsMouseClicked(RazorImGuiMouseButton_ button);
		static bool IsAnyItemHovered();
		static void SetColorProperty(UIColorProperty property, Vector4 color);
		static void SetStyleProperty(UIStyleProperty property, float val);
		static void SetStyleProperty(UIStyleProperty property, Vector2 val);
		static void RemoveColorProperties(int count);
		static void RemoveStyleProperties(int count);
		static Vector2 GetMainViewportCenter();
		static void Separator(std::optional<std::string> text = std::nullopt);
		static Vector2 GetCursorScreenPos();
		static Vector2 CalcTextSize(std::string* str);
		static void ShadeVertsLinearColorGradientKeepAlpha(GuiDrawList* drawList, int vertStartIdx, int vertEndIdx, Vector2 gradientP0, Vector2 gradientP1, Vector4 color0, Vector4 color1);
		static void Dummy(Vector2 size);
		
	private:
		static ImGuiViewport& GetViewport(unsigned int ID);
		float m_Time = 0.0f;
	};

}

