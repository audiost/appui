// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <filesystem>
#include <cstdlib>
#include <appui/appwindow.h>
#include <appui/system.h>
#include <appui/utf.h>
#include <appui/resources.h>
#include <appui/translation.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "mix.h"

using namespace ui;
using namespace std;
using namespace std::filesystem;

namespace ui
{

void setClipboard(const string& text)
{
	Window* win = static_cast<Window*>(appWindow());
	if (win)
	{
		ASSERT(win->m_backend);
		win->m_backend->setClipboard(text);
	}
}

string getClipboard()
{
	Window* win = static_cast<Window*>(appWindow());
	if (win)
	{
		ASSERT(win->m_backend);
		return win->m_backend->getClipboard();
	}
	return string();
}

std::filesystem::path homeDirectory()
{
#ifdef _WIN32
	const wchar_t* home = _wgetenv(L"USERPROFILE");
	if (home != nullptr && exists(home)) return path(home);

	home = _wgetenv(L"HOME");
	if (home != nullptr && exists(home)) return path(home);

	home = _wgetenv(L"HOMEDRIVE");
	const wchar_t* homepath = _wgetenv(L"HOMEPATH");
	if (home != nullptr && homepath != nullptr)
	{
		path p(home);
		p.append(homepath);
		if (exists(p)) return p;
	}

	return path("c:\\");
#else
	const char* home = getenv("HOME");
    if (home != nullptr && exists(home)) return path(home);

	return path("/");
#endif
}

std::filesystem::path appSettingsDirectory()
{
#ifdef _WIN32
	const wchar_t* appdata = _wgetenv(L"APPDATA");

	if (appdata != nullptr && exists(appdata))
		return path(appdata);
#elif __APPLE__

	const char* appdata = getenv("HOME");

    if (appdata != nullptr && exists(appdata))
		return path(appdata).append("/Library/Application Support/");
#else
	const char* appdata = getenv("HOME");

    if (appdata != nullptr && exists(appdata))
		return path(appdata).append(".config");
#endif
    return path("/");
}

void traceMsg(std::string_view message)
{
	debugOut(message.data());
}

SystemId systemId()
{
#ifdef _WIN32
	return SystemId::Windows;
#elif __APPLE__
	return SystemId::MacOS;
#else
	return Linux;
#endif
}

int Globals::g_mouseDoubleClickTime = 400;
std::function <string(StringId id)> Globals::g_onGetString;
bool Globals::g_debugBorderBox = false;

void Globals::doubleClickTimeout(int ms)
{
	if (ms >= minDoubleClickTimeout())
		g_mouseDoubleClickTime = ms;
}

int Globals::doubleClickTimeout()
{
	return g_mouseDoubleClickTime;
}

string Globals::getString(StringId id)
{
	if (g_onGetString) {
        string str = g_onGetString(id);
        if (!str.empty()) return str;
	}

    return globalGetString(id);
}
	

}

