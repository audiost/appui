/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <appui/window.h>
#include <appui/resources.h>

namespace ui
{

/// AppWindow extends Window with application-specific behavior.
/// See the @ref firstapp topic on how to use.
class AppWindow : public Window
{
public:
	/// Creates an application window.
	/// @param resizable Whether the window can be resized.
	AppWindow(bool resizable = true);
	/// Runs the application event loop.
	void run();
	/// Sets a unique application name.
	/// If the AppWindow::title is not set, this method also will set the 
	/// application window title.
	/// @param name Application name.
	void appName(const std::string& name);
	/// Gets the application name.
	/// @return Application name.
	const std::string& appName() const;

	/// Registers a new TrueType font from a file.
	/// The registered font can be referred to by its name in `font()` methods
	/// like Text::font, Button::font, Scheme::textFont.
	/// @param fontName A font name/id, must be unique.
	/// @param filePath Path to the font file.
	/// @return True on success.
	bool registerFont(const std::string& fontName, const std::string& filePath);

	/// Registers a new TrueType font from a resource. 
	/// The registered font can be referred to by its name in methods
	/// like Text::font, Button::font, Scheme::textFont.
	/// @param fontName A font name/id, must be unique.
	/// @param fontRes A binary resource.
	/// @return True on success.
	bool registerFont(const std::string& fontName, const BinRes& fontRes);

	/// Hides the currently displayed popup widget.
	void hidePopup();

	/// Closes the application. This method closes the application if the 
	/// @ref AppWindow::onClosing event returns true.
	void close();

    virtual ~AppWindow();
private:
	using Window::close;
	AppWindow(int width, int height, bool resizable = true);
	AppWindow(AppWindow&) = delete;
    void* operator new   (size_t) = delete;
    void* operator new[](size_t) = delete;
	std::string m_appName;
};

/// Returns a pointer to the application object, or nullptr of the application
/// is not available.
AppWindow* appWindow();

}
