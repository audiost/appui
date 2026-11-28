// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/theme.h>

namespace ui
{

Scheme::Scheme() {
	windowColor = Color(245, 245, 245);
	dialogColor = Color(245, 245, 245);
	popupColor = Color(245, 245, 245);
	tooltipColor = Color(255, 255, 224);
	accentColor = Color(47, 132, 247);
	accentForeColor = Color(255, 255, 255);
	accentBackColor = Color(216);
	menuBackColor = Color(232, 232, 232);
	scrollerColor = Color(208, 209, 213);
	scrollerBackColor = Color(232, 232, 232);
	shadowColor = Color(169, 169, 169, 178);
	shadowSize = 8;
	textColor = Color(0, 0, 0);
	fontSize = 16;
	backColor = Color(255, 255, 255);
	cursorColor = Color(0, 0, 0);
	selectedColor = Color(192, 218, 252);
	selectedAltColor = Color(220, 220, 220);
	hoveredColor = Color(227, 238, 253);
	focusedColor = Color(47, 132, 247);
	disabledColor = Color(239, 239, 239);
	disabledOpacity = 0.6f;
	errorColor = Color(255, 182, 193);
	linkColor = Color(0, 0, 255);
	borderColor = Color(202, 202, 202);
	borderWidth = 1;
	cornerRadius = 4;
	margin = 4;
	padding = 4;
	font = Font::Regular;
}

Scheme g_scheme;
Scheme& g_currentScheme = g_scheme;
Scheme& CS = g_scheme;

Scheme& Scheme::current() { return g_currentScheme; }
void Scheme::setCurrent(Scheme& scheme) { 
	g_currentScheme = scheme; 
	CS = g_currentScheme;
}

Theme g_theme;
Theme& g_currentTheme = g_theme;

Theme& Theme::current() { return g_currentTheme; }
void Theme::setCurrent(Theme& theme) { g_currentTheme = theme; }
void Theme::reload()
{
	g_theme = Theme(); 
	setCurrent(g_theme);
}

Theme::Theme()
{
	appWindowBackColor = CS.windowColor;

	Callout.background = CS.tooltipColor;
	Callout.borderBrush = CS.borderColor;
	Callout.borderWidth = CS.borderWidth;
	Callout.cornerRadius = CS.cornerRadius;
	Callout.constraints.minWidth(10);

	CircularProgress.textColor = CS.textColor;

	ColorBox.margin = CS.margin;
	ColorBox.width = 30;
	ColorBox.height = 20;
	ColorBox.borderWidth = 1;
	ColorBox.borderBrush = CS.borderColor;
	ColorBox.cornerRadius = CS.cornerRadius;

	ColorChooser.borderWidth = 1;
	ColorChooser.background = CS.popupColor;
	ColorChooser.borderBrush = CS.borderColor;
	ColorChooser.cornerRadius = CS.cornerRadius;

	FileDialog.constraints.maxWidth(400);
	FileDialog.constraints.maxHeight(400);

	MessageBox.constraints.minWidth(200);
	MessageBox.constraints.maxWidth(350);

	Popup.background = CS.popupColor;
	Popup.borderWidth = 1;
	Popup.borderBrush = CS.borderColor.withBrightness(0.8f);
	Popup.cornerRadius = CS.cornerRadius;
	Popup.shadowColor = CS.shadowColor;
	Popup.shadowSize = CS.shadowSize;

	RadioBox.margin = 1;
	RadioBox.cornerRadius = CS.cornerRadius;

	Notification.background = CS.tooltipColor;
	Notification.font = CS.font;
	Notification.fontSize = CS.fontSize + 2;
	Notification.borderWidth = CS.borderWidth;
	Notification.borderBrush = CS.borderColor;
	Notification.cornerRadius = CS.cornerRadius;
	Notification.margin = CS.margin;
	Notification.shadowColor = CS.shadowColor;
	Notification.shadowSize = CS.shadowSize;
}





}
