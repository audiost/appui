// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/appwindow.h>

using namespace std;
using namespace std::filesystem;

namespace ui
{

ui::AppWindow* g_app = nullptr;

AppWindow::AppWindow(bool resizable) :  AppWindow(1000, 600, resizable)
{
	center();
}

AppWindow::AppWindow(int width, int height, bool resizable)
{
	if (g_app)
        throw ui_error("The application window is already created.");
	construct(width, height, "", resizable, false);
	background(Theme::current().appWindowBackColor);
	g_app = this;
}

void AppWindow::run()
{
	Window::run();
}

void AppWindow::appName(const std::string& name)
{
	m_appName = name;
	if (title().empty())
		title(m_appName);
}

const std::string& AppWindow::appName() const
{
	return m_appName;
}

void AppWindow::close()
{
	Window::close();
}

AppWindow::~AppWindow()
{
    g_app = nullptr;
}

AppWindow* appWindow()
{
	return g_app;
}

bool AppWindow::registerFont(const std::string& fontName, const std::string& filePath)
{
	return backend()->registerFont(fontName, filePath);
}

bool AppWindow::registerFont(const std::string& fontName, const BinRes& fontRes)
{
	return backend()->registerFont(fontName, fontRes.data(), fontRes.size());
}

void AppWindow::hidePopup()
{
	Window::hidePopup();
}

};
