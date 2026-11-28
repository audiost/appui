// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <iostream>
#include <cstdlib>
#include <string>
#include <algorithm>
#include <cctype>
#ifdef _WIN32
#include <windows.h>
#endif
#include <sys/stat.h>
#ifdef __APPLE__
#include <unistd.h>
#endif
#include "mix.h"

using namespace std::filesystem;
using namespace std;

#ifdef DEBUG

void debugOut(string_view t)
{
#ifdef _WIN32
	OutputDebugStringA(t.data());
#else
	std::cerr << t;
#endif	
}

void debugBreak(bool breakIfTrue)
{   
#if defined(_MSC_VER)
    if (breakIfTrue) __debugbreak();
#elif defined(__clang__) || defined(__GNUC__)
    if (breakIfTrue) __builtin_trap();
#else
    if (breakIfTrue) std::abort()
#endif
}

#endif

std::string replaceAll(std::string&& str, const std::string& from, const std::string& to)
{
    if (from.empty()) return str;

	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.size(), to);
        start_pos += to.size();
	}
	return str;
}

void ltrim(std::string& str)
{
	str.erase(str.begin(), std::find_if_not(str.begin(), str.end(), [](char ch) {
		return std::isspace((unsigned char)ch);
		}));
}

void rtrim(std::string& str)
{
	str.erase(std::find_if_not(str.rbegin(), str.rend(), [](char ch) {
		return std::isspace((unsigned char)ch);
		}).base(), str.end());
}

void trim(std::string& str)
{
	ltrim(str);
	rtrim(str);
}


////////////////////////////////////////////////////////////////////////////////////
// PLATFORMS
////////////////////////////////////////////////////////////////////////////////////
static bool isDotHiddenFile(const path& filePath)
{
	return (exists(filePath) && filePath.filename().string()[0] == '.');
}

///////////////////////////////////////////////////////////////////////////////////
#ifdef _WIN32

bool isHiddenFile(const path& filePath)
{

	wstring ws = filePath.wstring();
	DWORD attributes = GetFileAttributesW(ws.c_str());
	return (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_HIDDEN));
}

////////////////////////////////////////////////////////////////////////////////////
#elif defined(__APPLE__)

bool isHiddenFile(const path& source)
{
	if (isDotHiddenFile(source))
		return true;

	struct stat fileStat;

	// use stat to get file attributes
	if (stat(source.string().c_str(), &fileStat) != 0)
		return false; // error occurred, treat as not hidden

	return (fileStat.st_flags & UF_HIDDEN) != 0;
}

///////////////////////////////////////////////////////////////////////////////////
#else // LINUX

bool isHiddenFile(const path& source)
{
    return exists(source) && source.filename().native().starts_with(std::filesystem::path::value_type('.'));
}

#endif

vector<path> getAvailableVolumes() 
{
    std::vector<path> volumes;

#ifdef _WIN32
    // Windows-specific code to get available volumes
    DWORD drives = GetLogicalDrives();
    for (char drive = 'A'; drive <= 'Z'; ++drive) {
        if (drives & (1 << (drive - 'A'))) {
            std::string drivePath = std::string(1, drive) + ":\\";
            volumes.push_back(drivePath);
        }
    }

#elif __APPLE__
    // macOS-specific code to get available volumes
    for (const auto& entry : std::filesystem::directory_iterator("/Volumes")) {
        volumes.push_back(entry.path());
    }

#elif __linux__
    // Linux-specific code to get available volumes
    for (const auto& entry : std::filesystem::directory_iterator("/mnt")) {
        volumes.push_back(entry.path());
    }
    for (const auto& entry : std::filesystem::directory_iterator("/media")) {
        volumes.push_back(entry.path());
    }
#endif

    return volumes;
}
