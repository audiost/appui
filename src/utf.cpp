// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/utf.h>
#include "uni_algo.h"

namespace fs = std::filesystem;

namespace utf
{

bool is_utf8(std::string_view str) { return una::is_valid_utf8(str); }
bool is_utf16(std::u16string_view str) { return una::is_valid_utf16(str); }
bool is_utf32(std::u32string_view str) { return una::is_valid_utf32(str); }

std::string to_utf8(std::u16string_view str) { return una::utf16to8(str); }
std::string to_utf8(std::u32string_view str) { return una::utf32to8(str); }
#if WCHAR_MAX >= 0x7FFF && WCHAR_MAX <= 0xFFFF
std::string to_utf8(std::wstring_view str) {  return una::utf16to8(str); }
std::string to_utf8(const std::wstring& str) { return una::utf16to8(str); }
#endif

std::u16string to_u16string(std::string_view str) { return una::utf8to16<char, char16_t>(str); }
std::u32string to_u32string(std::string_view str) { return una::utf8to32<char, char32_t>(str); }
#if WCHAR_MAX >= 0x7FFF && WCHAR_MAX <= 0xFFFF
std::wstring to_wstring(std::string_view str) { return una::utf8to16(str); }
#endif
std::filesystem::path to_path(std::string_view utf8)
{
#ifdef _WIN32
    return std::filesystem::path(to_wstring(utf8));
#else
    return std::filesystem::path(utf8);
#endif
}

std::string to_upper(std::string_view str)
{
    return una::cases::to_uppercase_utf8(str);
}

std::string to_lower(std::string_view str)
{
    return una::cases::to_lowercase_utf8(str);
}

std::u16string to_upper(std::u16string_view str)
{
    return una::cases::to_uppercase_utf16(str);
}

std::u16string to_lower(std::u16string_view str)
{
    return una::cases::to_lowercase_utf16(str);
}

std::u32string to_upper(std::u32string_view str)
{
    if (str.empty()) return std::u32string();
    std::u32string res;
    res.reserve(str.length());
    for (auto& c : str)
        res.push_back(to_upper(c));
    return res;
}

std::u32string to_lower(std::u32string_view str)
{
    if (str.empty()) return std::u32string();
    std::u32string res;
    res.reserve(str.length());
    for (auto& c : str)
        res.push_back(to_lower(c));
    return res;
}

int compare_nocase(std::string_view str1, std::string_view str2)
{
    return una::caseless::compare_utf8(str1, str2);
}

int collate_nocase(std::string_view str1, std::string_view str2)
{
    return una::caseless::collate_utf8(str1, str2);
}

utf::FindResult find_nocase(std::string_view str, std::string_view what)
{
    una::found ok = una::caseless::find_utf8(str, what);
    if (ok) return utf::FindResult(ok.operator bool(), ok.pos(), ok.end_pos());
    return utf::FindResult();
}

bool starts_with(std::string_view str, std::string_view what)
{
    FindResult ok = find(str, what);
    return (ok && ok.pos == 0);
}

bool starts_with_nocase(std::string_view str, std::string_view what)
{
    utf::FindResult ok = find_nocase(str, what);
    return (ok && ok.pos == 0);
}

bool ends_with(std::string_view str, std::string_view what)
{
    utf::FindResult ok = find(str, what);
    return (ok && (str.length() - what.length()) == ok.pos);
}

bool ends_with_nocase(std::string_view str, std::string_view what)
{
    utf::FindResult ok = find_nocase(str, what);
    return (ok && (str.length() - what.length()) == ok.pos);
}

int compare(std::string_view str1, std::string_view str2)
{
    return una::casesens::compare_utf8(str1, str2);
}

int collate(std::string_view str1, std::string_view str2)
{
    return una::casesens::collate_utf8(str1, str2);
}

utf::FindResult find(std::string_view str, std::string_view what)
{
    una::found ok = una::casesens::find_utf8(str, what);
    if (ok) return utf::FindResult(ok.operator bool(), ok.pos(), ok.end_pos());
    return utf::FindResult();
}

bool is_valid(char32_t c)
{
    return una::codepoint::is_valid(c);
}

bool is_alpha(char32_t c)
{
    return una::codepoint::is_alphabetic(c);
}

bool is_numeric(char32_t c)
{
    return una::codepoint::is_numeric(c);
}

bool is_alphanumeric(char32_t c)
{
    return una::codepoint::is_alphanumeric(c);
}

bool is_whitespace(char32_t c)
{
    return una::codepoint::is_whitespace(c);
}

bool is_lower(char32_t c)
{
    return una::codepoint::is_lowercase(c);
}

bool is_upper(char32_t c)
{
    return una::codepoint::is_uppercase(c);
}

char32_t to_lower(char32_t c)
{
    return una::codepoint::to_simple_lowercase(c);
}

char32_t to_upper(char32_t c)
{
    return una::codepoint::to_simple_uppercase(c);
}


}
