/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <cassert>
#include <filesystem>
#include <thread>
#include <chrono>
#include <vector>
using namespace std;

// DEBUG
#define ASSERT assert
#define ASSERT_INDEX(__index, __max) assert((__index) >=0 && __index < (__max));
#define VRF_ARG(__expr) if (!(__expr)) { assert(false); return; }
#define VRF_ARG_(__expr,__ret) if (!(__expr)) { assert(false); return __ret; }
#define VRF_INDEX(__index, __max) ASSERT_INDEX(__index, __max); \
        if (!(__index >= 0 && __index < __max)) \
            throw std::out_of_range("Invalid index parameter.");

#ifdef DEBUG
void debugOut(string_view t);
template<typename... Args> void TRACE(Args...args)
{
	std::basic_stringstream<char> message;
	((message << std::boolalpha << args << " "), ...) << endl;
	debugOut(message.str());
}
void debugBreak(bool breakIfTrue);
#else
#define TRACE(...) (void)0
#define debugBreak(__param) (void)0
#define debugOut(__param) (void)0
#endif

// C unique ptr with a dispose function

template <typename T, void (*disposeFunc)(T*)>
class cptr
{
	T* m_ptr;
public:
	cptr() : m_ptr(nullptr) {}
	cptr(T* ptr) { ASSERT(ptr); m_ptr = ptr; }
	~cptr() { dispose(); }
	T* operator=(T* ptr) { ASSERT(ptr); dispose(); m_ptr = ptr; return ptr; }
	operator T* () { return m_ptr; }
	cptr(const cptr&) = delete;
	cptr& operator=(const cptr&) = delete;
	void dispose() { if (m_ptr) disposeFunc(m_ptr); m_ptr = nullptr; }
};

inline void sleep(int millis) { this_thread::sleep_for(chrono::milliseconds(millis)); }

// VECTOR

template <typename T>
void vremove(std::vector<T>& vec, std::size_t pos)
{
	vec.erase(vec.begin() + pos);
}

template <typename T>
void vclear(std::vector<T>& vec)
{
	vec.clear();
	vec.reserve(0);
}

template <typename T>
void vinsert(std::vector<T>& vec, std::size_t pos, const T& item)
{
	vec.insert(vec.begin() + pos, item);
}

template <typename T>
bool vfind(std::vector<T>& vec, const T& item)
{
	return find(vec.begin(), vec.end(), item) == vec.end();
}

// STRING
std::string replaceAll(std::string&& str, const std::string& from,
	const std::string& to);
void ltrim(std::string& str);
void rtrim(std::string& str);
void trim(std::string& str);

// FILES
bool isHiddenFile(const std::filesystem::path& filePath);
std::vector<std::filesystem::path> getAvailableVolumes();


