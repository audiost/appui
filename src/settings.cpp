// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/settings.h>
#include <appui/utf.h>
#include <fstream>
#include <filesystem>
#include "mix.h"

using namespace std;
using namespace std::filesystem;

namespace ui
{

void Settings::set(const std::string& name, const std::string& value)
{
	std::lock_guard<std::mutex> g(m_lock);

	if (!name.empty() && name.find('=') == string::npos)
		m_nv[name] = value;
}

void Settings::setPath(const std::string& name, const std::filesystem::path& value)
{
	set(name, utf::to_utf8(value));
}

std::string Settings::get(const std::string& name, const std::string& defValue)
{
	std::lock_guard<std::mutex> g(m_lock);

	if (!exists(name)) return defValue;

	return m_nv[name];
}

std::filesystem::path Settings::getPath(const std::string& name)
{
	return utf::to_path(get(name, ""));
}

void Settings::setBool(const std::string& name, bool value)
{
	setInt(name, value ? 1 : 0);
}

bool Settings::getBool(const std::string& name, bool defValue)
{
	return (bool)getInt(name, (int)defValue);
}

void Settings::setInt(const std::string& name, int value)
{
	set(name, to_string(value));
}

int Settings::getInt(const std::string& name, int defValue)
{
	std::lock_guard<std::mutex> g(m_lock);
	if (!exists(name)) return defValue;

	auto& str = m_nv[name];
	if (str.empty()) return defValue;

	return std::stoi(str);
}

void Settings::setDouble(const std::string& name, double value)
{
	set(name, to_string(value));
}

double Settings::getDouble(const std::string& name, double defValue)
{
	std::lock_guard<std::mutex> g(m_lock);
	if (!exists(name)) return defValue;

	auto& str = m_nv[name];
	if (str.empty()) return defValue;

	return std::stod(str);
}

void Settings::setColor(const std::string& name, const Color& color) {
	set(name, color.toHex());
}

Color Settings::getColor(const std::string& name, const Color& defColor) {
	std::lock_guard<std::mutex> g(m_lock);
	if (!exists(name)) return defColor;

	auto& str = m_nv[name];
	if (str.empty()) return defColor;

	return Color::fromHex(str);
}

bool Settings::save(const std::filesystem::path& filename)
{
	std::lock_guard<std::mutex> g(m_lock);

	if (filename.empty()) return false;

	path newFile(filename);
	newFile += "_new";

	try
	{
		create_directories(newFile.parent_path());

		ofstream out(newFile, ios::ios_base::trunc);
		if (!out.is_open()) return false;
		
		for (const auto& [key, value] : m_nv)
		{
			out << key << '=' << value << endl;
		}
			
		out.close();

		remove(filename);
		rename(newFile, filename);
	}
	catch (exception&)
	{
		remove(newFile);
		return false;
	}

	return true;
}

bool Settings::load(const std::filesystem::path& filename)
{
	std::lock_guard<std::mutex> g(m_lock);

	try	
	{
        m_nv.clear();
	
		ifstream in(filename);
		if (!in.is_open()) return false;

		string line;

		while (getline(in, line))
			parseLine(line);

		in.close();
	}
	catch (exception&)
	{
		return false;
	}

	return true;
}

void Settings::parseLine(string& line)
{
	size_t pos = line.find('=');
	if (pos != string::npos)
	{
		string name, value;
		name = line.substr(0, pos);
		value = line.substr(pos + 1);
		
		if (!name.empty())
			m_nv[name] = value;
	}
}

bool Settings::exists(const std::string& name)
{
	return m_nv.find(name) != m_nv.end();
}

}
