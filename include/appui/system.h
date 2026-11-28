/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <filesystem>
#include <appui/settings.h>

namespace ui
{

/// Mouse cursor types.
enum class Cursor : unsigned char
{
	/// Default arrow cursor.
	Arrow,
	/// Text caret (I-beam) cursor.
	IBeam,
	/// Crosshair cursor.
	Crosshair,
	/// Hand cursor.
	Hand,
	/// Horizontal resize cursor.
	HResize,
	/// Vertical resize cursor.
	VResize
};

/// Identifiers of operaing systems.
enum SystemId {
	Windows,
	Linux,
	MacOS
};

/// Handle that represents a registered time interval.
struct IntervalHandle
{
	/// Creates an empty handle.
	IntervalHandle() = default;

	/// Creates a handle for the given interval id.
	/// @param id Interval identifier.
	IntervalHandle(size_t id);

	/// Deleted copy constructor (handles are unique).
	IntervalHandle(const IntervalHandle&) = delete;

	/// Moves the handle from another instance.
	/// @param other Source handle.
	IntervalHandle(IntervalHandle&& other) noexcept;

	/// Move-assigns from another instance.
	/// @param other Source handle.
	/// @return Reference to this handle.
	IntervalHandle& operator =(IntervalHandle&& other) noexcept;

	/// Releases/clears the currently held interval (if any).
	void clear();

	/// Destroys the handle and releases any owned interval.
	~IntervalHandle();

private:
	/// Stored interval identifier (0 means "no interval").
	size_t id = 0;
};

/// Identifiers for text strings used by the library.
enum class StringId
{
	Ok,
	Cancel,
	Cancelling,
	Yes,
	No,
	Retry,
	Continue,
	Open,
	OpenFile,
	Save,
	SaveFileAs,
	OverwriteFile,
	FileNotFound,
	PathNotFound,
	SelectDirectory,
	Select,
	Copy,
	Paste
};

/// Global configuration and callbacks.
struct Globals
{
	/// Sets the double-click timeout in milliseconds.
	/// @param ms Double-click timeout (ms).
	static void doubleClickTimeout(int ms);

	/// Returns the current double-click timeout (ms).
	/// @return Timeout in milliseconds.
	static int doubleClickTimeout();

	/// Returns the minimum supported double-click timeout (ms).
	/// @return Minimum timeout in milliseconds.
	static int minDoubleClickTimeout() { return 100; }

	/// Retrieves a localized string by id.
	/// @param id String identifier.
	/// @return Resolved string.
	static std::string getString(StringId id);

	/// Installs a callback used to resolve string resources.
	/// @param func Callback invoked as `func(id)` to return the string.
	static void onGetString(std::function<std::string(StringId id)> func)
	{
		g_onGetString = func;
	}
private:
	static bool g_debugBorderBox;
	static int g_mouseDoubleClickTime;
	static std::function <std::string(StringId id)> g_onGetString;
};

/// Sets the system clipboard contents.
/// @param text Text to place into the clipboard.
void setClipboard(const std::string& text);

/// Gets the system clipboard contents.
/// @return Clipboard text (UTF-8 encoded).
std::string getClipboard();

/// Returns the current user's home directory.
/// @return Path to the home directory.
std::filesystem::path homeDirectory();

/// Returns the application settings directory for the current user.
/// @return Path to the apps settings directory.
std::filesystem::path appSettingsDirectory();

/// Outputs a message. This function uses OutputDebugString under Windows, and
/// std::cerr under other operating systems.
/// @remarks The function outputs messages under both debug and release builds.
/// @param message A string.
void traceMsg(std::string_view message);

/// Outputs a message. This function uses OutputDebugString under Windows, and
/// std::cerr under other operating systems.
/// @remarks The function outputs messages under both debug and release builds.
/// @param ...args Strings and numbers.
template<typename... Args> void trace(Args...args)
{
	std::basic_stringstream<char> message;
	((message << args << " "), ...) << std::endl;
	traceMsg(message.str());
}

/// Identifies the current operating system. 
SystemId systemId();

}
