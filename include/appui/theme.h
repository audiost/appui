/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/color.h>
#include <appui/icons.h>
#include <appui/geometry.h>
#include <appui/graphics.h>
#include <appui/binding.h>

namespace ui
{

/// Specifies whether a widget style is obtained from the current theme.
enum class themed { yes, no };

/// The Scheme class is a collection of @ref scheme "common colors and sizes" 
/// that are used by widget style classes.
struct Scheme : public ChangeNotifier
{
	/// Background color for windows.
	Color windowColor;
	/// Background color for dialogs.
	Color dialogColor;
	/// Background color for popups (like ColorChooser).
	Color popupColor;
	/// Background color for tooltips.
	Color tooltipColor;
	/// Accented (or brand) color (track color in Slider, Switch, Knob; Dialog title bar).
	/// @see ref selectedColor
	Color accentColor;
	/// Accented foreground color (text color).
	Color accentForeColor;
	/// Accented background color (track background color in Slider, Switch, Knob).
	Color accentBackColor;
	/// Menu background color.
	Color menuBackColor;
	/// Scroller foreground color.
	Color scrollerColor;
	/// Scroller background color.
	Color scrollerBackColor;
	/// Shadow color.
	Color shadowColor;
	/// Shadow size.
	float shadowSize;
	/// Default text color.
	Color textColor;
	/// Font size.
	float fontSize;
	/// Widget background color.
	Color backColor;
	/// Cursor color.
	Color cursorColor;
	/// Selected item color in lists, menu, text edit etc.
	Color selectedColor;
	/// Alternate selected color when a widget is not focused.
	Color selectedAltColor;
	/// Hovered widget color.
	Color hoveredColor;
	/// Focused widget color.
	Color focusedColor;
	/// Disabled widget color.
	Color disabledColor;
	/// Disabled color opacity.
	float disabledOpacity;
	/// Error color for text edit widgets.
	Color errorColor;
	/// Link color for text buttons etc.
	Color linkColor;
	/// Border color.
	Color borderColor;
	/// Border width.
	float borderWidth;
	/// Corner radius.
	float cornerRadius;
	/// Margin size.
	float margin;
	/// Padding size.
	float padding;
	/// Text font name/id from Fonts or user font.
	std::string font;

	/// Creates a Scheme with default values.
	Scheme();
	/// Returns the currently active Scheme.
	static Scheme& current();
	/// Sets the currently active Scheme.
	static void setCurrent(Scheme& scheme);
};

/// Returns the current scheme.
extern Scheme& CS;

/// Divider styling parameters.
struct DividerStyle
{
	/// Divider thickness in pixels.
	float thickness = 1;
	/// Divider color.
	Color color = CS.borderColor;
	/// Spacing around the divider.
	float margin = CS.margin;
};
/// Default widget style parameters.
struct Style
{
	Dim width;                       ///< Widget width (unspecified).
	Dim height;                      ///< Widget height (unspecified).
	Padding padding;                 ///< Content padding.
	Margin margin;                  ///< Outer margin.
	Constraints constraints;         ///< Size constraints.
	Brush borderBrush;              ///< Border brush.
	Brush background;               ///< Background brush.
	float borderWidth = 0;          ///< Border width.
	CornerRadius cornerRadius;     ///< Border corner radius.
	Color shadowColor = CS.shadowColor;     ///< Shadow color.
	float shadowSize = 0;           ///< Shadow size.
	Point shadowOffset;             ///< Shadow offset.
	HAlign horizontalAlign = HAlign::Left; ///< Horizontal alignment.
	VAlign verticalAlign = VAlign::Center; ///< Vertical alignment.
};

/// Text styling parameters.
struct TextStyle : public Style
{
	float fontSize = CS.fontSize;          ///< Text font size.
	Color textColor = CS.textColor;        ///< Text color.
	std::string font = CS.font;       ///< Text font name.
	TextStyle()
	{
		padding = CS.margin;
	}
};

/// Table column styling parameters (extends default widget style).
struct TableColumnStyle : public Style
{
	float fontSize = CS.fontSize;                ///< Column text font size.
	Color textColor = CS.textColor;             ///< Column text color.
	std::string font = CS.font;             ///< Column font name.
	Color dividerColor = CS.borderColor;       ///< Column divider color.
	float dividerWidth = 1;                    ///< Column divider width.
	Brush hoveredBrush = CS.hoveredColor;      ///< Brush used when hovered.
	TableColumnStyle()
	{
		background = CS.backColor;
	}
};

/// Button styling parameters (extends text style).
struct ButtonStyle : public TextStyle
{
	Brush hoveredBrush = CS.hoveredColor;   ///< Brush used when the button is hovered.
	Brush pressedBrush = CS.selectedColor;  ///< Brush used when the button is pressed.
	ButtonStyle()
	{
		background = CS.backColor;
		margin = CS.margin;
		borderWidth = CS.borderWidth;
		borderBrush = CS.borderColor;
		padding = {CS.padding * 2, CS.padding };
		cornerRadius = CS.cornerRadius > 0 ? CS.cornerRadius + 2 : 0;
	}
};

/// Toggle button styling parameters.
struct ToggleButtonStyle : public ButtonStyle
{
	ToggleButtonStyle()
	{
		borderWidth = 0;
		background = Brush();
		margin = { CS.margin / 2.f, CS.margin };
		padding = { CS.padding, CS.padding };
	}
};

/// Text button style without border and background color.
struct TextButtonStyle : public ButtonStyle
{
	TextButtonStyle()
	{
        textColor = CS.linkColor;
		borderWidth = 0;
		background = Brush();
	}
};

/// Outlined button style without background color.
struct OutlinedButtonStyle : public ButtonStyle
{
	OutlinedButtonStyle()
	{
		background = Brush();
		borderWidth = 1;
	}
};

/// A button style without background color and border.
struct ToolButtonStyle : public ButtonStyle
{
	ToolButtonStyle()
	{
		background = Brush();
		borderWidth = 0;
		margin = { CS.margin / 2.f, CS.margin };
		padding = { CS.padding, CS.padding };
	}
};

/// Checkbox styling parameters.
struct CheckBoxStyle : public ButtonStyle
{
	CheckBoxStyle()
	{
		margin = CS.margin;
		padding = 1;
		borderWidth = CS.borderWidth;
		borderBrush = CS.borderColor;
		cornerRadius = CS.cornerRadius;
	}
};

/// RadioBox styling parameters.
struct RadioStyle : public CheckBoxStyle
{
	RadioStyle()
	{
		margin = CS.margin;
		padding = 0;
		borderWidth = CS.borderWidth;
		borderBrush = CS.borderColor;
		cornerRadius = CS.cornerRadius;
	}
};

/// Slider styling parameters.
struct SliderStyle : public Style
{
	Brush trackBrush = CS.accentBackColor;     ///< Slider track brush.
	Brush trackFillBrush = CS.accentColor;    ///< Filled portion brush.
	float trackWidth = 3;                      ///< Track thickness.
	Size thumbSize = { 22, 10 };              ///< Thumb size.
	float thumbCornerRadius = CS.cornerRadius;///< Thumb corner radius.
	Brush thumbBrush = CS.accentColor;          ///< Thumb fill brush.
	float thumbBorderWidth = 1;  ///< Thumb border width.
	Brush thumbBorderBrush = CS.accentColor;  ///< Thumb border brush.
	Brush hoveredBrush = CS.hoveredColor;    ///< Brush used when hovered.
	SliderStyle()
	{
		margin = CS.margin;    
		cornerRadius = CS.cornerRadius;
	}
};

/// Progress styling parameters.
struct ProgressStyle : public TextStyle
{
	Brush foreground = CS.accentColor;   ///< Foreground/filled brush.
	float circleWidth = 5;              ///< Progress circle/arc width.
	ProgressStyle()
	{
		padding = 0;
		margin = CS.margin;
		textColor = CS.accentForeColor;
		fontSize = CS.fontSize;
		background = CS.accentBackColor;
		cornerRadius = CS.cornerRadius;
	}
};

/// Scroller styling parameters.
struct ScrollerStyle : public Style
{
	float thumbCornerRadius = CS.cornerRadius -
		(CS.cornerRadius <= 6.f ? 1.f : 2.f);	///< Thumb corner radius.
	Brush thumbBrush = CS.scrollerColor;        ///< Thumb brush.
	float minThumbSize = 10;                    ///< Minimum thumb size.
	ScrollerStyle()
	{
		padding = 2;
		background = CS.scrollerBackColor;
	}
};

/// List styling parameters.
struct ListStyle : public Style
{
	Brush selectedBrush = CS.selectedColor;          ///< Selected item brush/color.
	Brush selectedAltBrush = CS.selectedAltColor;   ///< Alternate selected item brush/color.
	Brush hoveredBrush = CS.hoveredColor;           ///< Hovered item brush/color.
	Color dividerColor = CS.borderColor.withOpacity(0.7f);          ///< Item divider color.
	float dividerWidth = 0;                           ///< Item divider width.
	Color headerDividerColor = CS.borderColor.withOpacity(0.7f);    ///< Header divider color.
	float headerDividerWidth = CS.borderWidth;       ///< Header divider width.
	ListStyle() {
		margin = CS.margin;
		background = CS.backColor;
		cornerRadius = CS.cornerRadius;
		borderWidth = CS.borderWidth;
		borderBrush = CS.borderColor;
	}
};

/// Table styling parameters.
struct TableStyle : public ListStyle
{
	Color columnDividerColor = CS.borderColor; ///< Column divider color.
	float columnDividerWidth = 1;             ///< Column divider width.
	bool showColumnDivider = true;            ///< Whether to show column dividers.
};

/// File list styling parameters.
struct FileListStyle : public ListStyle
{
	TextStyle label;                          ///< Label text style.
	Color folderIconColor;                   ///< Folder icon color.
	Color fileIconColor;                     ///< File icon color.
	Icon folderIcon = Icons::Folder;        ///< Folder icon glyph.
	Icon fileIcon = Icons::FileOutline;            ///< File icon glyph.

	FileListStyle()
	{
		label.fontSize = CS.fontSize;        
		folderIconColor = Color::Goldenrod; 
		fileIconColor = Color::Gray;   
	}
};

/// Combo box styling parameters.
struct ComboBoxStyle : public Style
{
	Icon arrowIcon = Icons::ChevronDown; ///< Dropdown arrow icon.
	float arrowSize = CS.fontSize;       ///< Dropdown arrow size.
	Color arrowColor = CS.textColor;     ///< Dropdown arrow color.
	ComboBoxStyle()
	{
		margin = CS.margin;
		borderBrush = CS.borderColor;
		borderWidth = CS.borderWidth;
		cornerRadius = CS.cornerRadius;
		background = CS.backColor;
	}
};

/// Switch styling parameters.
struct SwitchStyle : public Style
{
	Brush hoveredBrush = CS.hoveredColor;       ///< Brush used when hovered.
	Brush onBrush = CS.accentForeColor;        ///< Switch thumb/foreground when ON.
	Brush onBackBrush = CS.accentColor;        ///< Switch background when ON.
	Brush offBrush = CS.accentForeColor;       ///< Switch thumb/foreground when OFF.
	Brush offBackBrush = CS.accentBackColor;   ///< Switch background when OFF.
	float size = 16;                            ///< Switch size.
	SwitchStyle()
	{
		margin = CS.margin;
		padding = 3;
		cornerRadius = 8;
	}
};

/// Knob styling parameters (extends base widget style).
struct KnobStyle : Style
{
	Color trackColor = CS.accentBackColor;      ///< Knob track color.
	Color trackFillColor = CS.accentColor;     ///< Filled track color.
	float trackWidth = 3;                       ///< Track thickness.
	float knobSize = 30;                       ///< Knob diameter/size.
	Brush knobBrush = CS.backColor;           ///< Knob fill brush.
	float knobBorderWidth = 1;				///< Knob border width.
	Color knobBorderColor = CS.accentBackColor;    ///< Knob border color.
	Brush hoveredBrush = CS.hoveredColor;      ///< Brush used when hovered.
	float sensitivity = 1;                     ///< Interaction sensitivity.
	KnobStyle()
	{
		margin = CS.margin;
		cornerRadius = CS.cornerRadius;
	}
};

/// Text edit styling parameters.
struct TextEditStyle : Style
{
	Color cursorColor = CS.cursorColor;    ///< Cursor color.
	float fontSize = CS.fontSize;          ///< Text font size.
	Color textColor = CS.textColor;        ///< Normal text color.
	Color errorColor = CS.errorColor;      ///< Error text color.
	Color selectedColor = CS.selectedColor;///< Selected text color.
	std::string font = CS.font;       ///< Font name.
	TextEditStyle()
	{
		margin = CS.margin;
		borderWidth = CS.borderWidth;
		borderBrush = CS.borderColor;
		padding = CS.padding;
		background = CS.backColor;
		cornerRadius = 2;
	}
};

/// Menu styling parameters.
struct MenuStyle : Style
{
	std::string font = CS.font;          ///< Menu item font name.
	float fontSize = CS.fontSize;                ///< Menu item font size.
	Color textColor = CS.textColor;              ///< Normal text color.
	Color selectedColor = CS.selectedColor;      ///< Selected item text color.
	float separatorWidth = CS.borderWidth;      ///< Separator thickness.
	Color separatorColor = CS.borderColor;      ///< Separator color.
	Style subMenu;                       ///< Sub-menu style.
	Padding itemPadding = Padding(2, 4);       ///< Padding for menu items.
	MenuStyle()
	{
		background = CS.menuBackColor;
		subMenu.background = CS.menuBackColor;
		subMenu.cornerRadius = CS.cornerRadius;
		subMenu.borderWidth = CS.borderWidth;
		subMenu.borderBrush = CS.borderColor;
	}
};

/// Split view styling parameters (extends default widget style).
struct SplitViewStyle : Style
{
	float handleWidth = 6;     ///< Width of the draggable divider/handle.
	float minPaneSize = 10;    ///< Minimum size for each pane.  
};

/// Dialog styling parameters.
struct DialogStyle : public Style
{
	TextStyle title;                           ///< Dialog title style.
	Brush titleBackground = CS.accentColor;   ///< Title background brush.
	ButtonStyle defaultButton;                ///< Default button style.
	DialogStyle()
	{
		horizontalAlign = HAlign::Center;
		verticalAlign = VAlign::Center;
		title.font = Font::Bold;
		title.textColor = CS.accentForeColor;
		borderBrush = CS.borderColor.withBrightness(0.8f);
		borderWidth = CS.borderWidth;
		cornerRadius = CS.cornerRadius;
		shadowSize = CS.shadowSize;
		shadowColor = CS.shadowColor;
		background = CS.dialogColor;
		defaultButton.background = CS.selectedColor;
		defaultButton.constraints.minWidth(60);
	}
};

/// Styles of ProgressDialog.
struct ProgressDialogStyle {
	/// The style of circular progress indicator.
	ProgressStyle linearStyle;
	/// The style of linear progress indicator.
	ProgressStyle circularStyle;
	/// The style of the message widget.
	/// The style of the message widget.
	TextStyle messageStyle;
	/// The padding around the ProgressDialog content.
	Padding padding = CS.padding;
	/// The default maximum width of the dialog.
	Dim maxWidth = 400;
	ProgressDialogStyle() {
		circularStyle.textColor = CS.textColor;
	}
};

/// Styles for the Image widget.
struct ImageStyle : public Style
{
	ImageStyle()
	{
		margin = CS.margin;
	}
};

/// Styles for popup widgets.
struct PopupStyle : public Style {
	PopupStyle() {
		background = CS.popupColor;
		borderWidth = 1;
		borderBrush = CS.borderColor.withBrightness(0.8f);
		cornerRadius = CS.cornerRadius;
		shadowColor = CS.shadowColor;
		shadowSize = CS.shadowSize;
	}
};

/// Styles for context widgets.
struct ContextStyle : public PopupStyle {
};

/// Styles for TabView.
struct TabViewStyle : public Style {
	Color selectedColor = CS.selectedColor; ///< Color of the selected tabs.
	Color hoveredColor = CS.hoveredColor; ///< Color used when hovered over a tabs.
	float dividerWidth = 2;				  ///< The width of the divider between the content area and tabs.
	float dividersWidth = 0.5;	///< The width of the dividers between tabs (for horizontal orientation).
	float fontSize = CS.fontSize;	///< The font size of the tab title.
	std::string font = CS.font;		///< The font style of the tab title.
	Color textColor = CS.textColor;	///< The color of the tab title.
	TabViewStyle() {
	}
};

/// UI theme containing widget styles used by the library.
/// @copydetails theme
struct Theme
{
	/// Creates a Theme instance and initializes its style defaults.
	Theme();
	/// The background color of AppWindow.
	Color appWindowBackColor;
	/// The style of callouts.
	TextStyle	Callout;
	/// The style of Divider.
	DividerStyle Divider;
	/// The style of Text.
	TextStyle Text;
	/// The style of Button.
	ButtonStyle Button;
	/// The style of OutlinedButton.
	OutlinedButtonStyle OutlinedButton;
	/// The style of ToolButton.
	ToolButtonStyle ToolButton;
	/// The style of TextButton.
	TextButtonStyle TextButton;
	/// The style of ToggleButton.
	ToggleButtonStyle ToggleButton;
	/// The style of CheckBox.
	CheckBoxStyle CheckBox;
	/// The style of RadioBox.
	Style RadioBox;
	/// The style of RadioBoxButton.
	RadioStyle RadioBoxButton;
	/// The style of Slider.
	SliderStyle Slider;
	/// The style of Knob.
	KnobStyle Knob;
	/// The style of TextEdit.
	TextEditStyle TextEdit;
	/// The style of Switch.
	SwitchStyle Switch;
	/// The style of Scroller.
	ScrollerStyle Scroller;
	/// The style of list widgets.
	ListStyle List;
	/// The style of ComboBox.
	ComboBoxStyle ComboBox;
	/// The style of Menu.
	MenuStyle	Menu;
	/// The style of Dialog.
	DialogStyle Dialog;
	/// The style of Progress for the linear progress type.
	ProgressStyle LinearProgress;
	/// The style of Progress for the circular progress type.
	ProgressStyle CircularProgress;
	/// The style of Image.
	ImageStyle Image;
	/// The style of FileList.
	FileListStyle FileList;
	/// The style of MessageBox.
	DialogStyle MessageBox;
	/// The style of FileDialog.
	DialogStyle FileDialog;
	/// The style of SplitView.
	SplitViewStyle SplitView;
	/// The style of table views.
	TableStyle Table;
	/// The style of TableColumn.
	TableColumnStyle TableColumn;
	/// The style of ColorBox.
	Style ColorBox;
	/// The style of ColorChooser.
	Style ColorChooser;
	/// The style of popup widgets.
	PopupStyle Popup;
	/// The default style of context widgets, context menus.
	ContextStyle Context;
	/// The style of TabView.
	TabViewStyle TabView;
	/// The style of ProgressDialog.
	ProgressDialogStyle ProgressDialog;
	/// The style of notifications shown by Window::showNotification.
	TextStyle Notification;

	/// Returns the currently active Theme.
	static Theme& current();
	/// Sets the currently active Theme.
	static void setCurrent(Theme& theme);
	/// Reinitializes/reloads theme resources for the current Theme.
	static void reload();
};

}
