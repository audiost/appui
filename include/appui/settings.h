/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <map>
#include <mutex>
#include <filesystem>
#include <appui/color.h>

namespace ui
{

/// Persistent key/value settings storage.
class Settings
{
public:
	/// Creates an empty Settings instance.
	Settings() = default;

	/// Sets a string value.
	/// @param name Setting key.
	/// @param value Setting value.
	void set(const std::string& name, const std::string& value);

	/// Sets a filesystem path value.
	/// @param name Setting key.
	/// @param value Path value.
	void setPath(const std::string& name, const std::filesystem::path& value);

	/// Gets a string value.
	/// @param name Setting key.
	/// @param defValue Value returned if `name` is not present.
	/// @return Stored value, or `defValue` if missing.
	std::string get(const std::string& name, const std::string& defValue);

	/// Gets a filesystem path value.
	/// @param name Setting key.
	/// @return Stored path, or empty path if missing.
	std::filesystem::path getPath(const std::string& name);

	/// Sets a boolean value.
	/// @param name Setting key.
	/// @param value Boolean value.
	void setBool(const std::string& name, bool value);

	/// Gets a boolean value.
	/// @param name Setting key.
	/// @param defValue Value returned if `name` is not present.
	/// @return Stored boolean, or `defValue` if missing.
	bool getBool(const std::string& name, bool defValue);

	/// Sets an integer value.
	/// @param name Setting key.
	/// @param value Integer value.
	void setInt(const std::string& name, int value);

	/// Gets an integer value.
	/// @param name Setting key.
	/// @param defValue Value returned if `name` is not present.
	/// @return Stored integer, or `defValue` if missing.
	int getInt(const std::string& name, int defValue);

	/// Sets a double value.
	/// @param name Setting key.
	/// @param value Double value.
	void setDouble(const std::string& name, double value);

	/// Gets a double value.
	/// @param name Setting key.
	/// @param defValue Value returned if `name` is not present.
	/// @return Stored double, or `defValue` if missing.
	double getDouble(const std::string& name, double defValue);

	/// Sets a color value.
	/// @param name Setting key.
	/// @param color Color value.
	void setColor(const std::string& name, const Color& color);

	/// Gets a color value.
	/// @param name Setting key.
	/// @param defColor Value returned if `name` is not present.
	/// @return Stored color, or `defColor` if missing.
	Color getColor(const std::string& name, const Color& defColor);

	/// Saves settings to a file.
	/// @param filename Output file path.
	/// @return True on success, false otherwise.
	bool save(const std::filesystem::path& filename);

	/// Loads settings from a file.
	/// @param filename Input file path.
	/// @return True on success, false otherwise.
	bool load(const std::filesystem::path& filename);

private:
	Settings(const Settings&) = delete;
	Settings(Settings&&) = delete;
	bool exists(const std::string& name);
	void parseLine(std::string& line);
	std::map<std::string, std::string> m_nv;
	std::mutex m_lock;
};


}