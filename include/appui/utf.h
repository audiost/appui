/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <filesystem>

/// Provides conversion, collation and comparison functions for UTF-8, and a 
/// set of functions for char32_t.
namespace utf
{

/// Returns whether the given string is valid UTF-8.
/// @param str Input string to validate.
/// @return True if `str` is valid UTF-8, otherwise false.
bool is_utf8(std::string_view str);

/// Returns whether the given string is valid UTF-16.
/// @param str Input UTF-16 string to validate.
/// @return True if `str` is valid UTF-16, otherwise false.
bool is_utf16(std::u16string_view str);

/// Returns whether the given string is valid UTF-32.
/// @param str Input UTF-32 string to validate.
/// @return True if `str` is valid UTF-32, otherwise false.
bool is_utf32(std::u32string_view str);

/// Converts a UTF-16 string to UTF-8.
/// @param str Input UTF-16 string.
/// @return Converted UTF-8 string.
std::string to_utf8(std::u16string_view str);

/// Converts a UTF-32 string to UTF-8.
/// @param str Input UTF-32 string.
/// @return Converted UTF-8 string.
std::string to_utf8(std::u32string_view str);

/// Converts a wide string to UTF-8.
/// @param str Input wide string.
/// @return Converted UTF-8 string.
std::string to_utf8(std::wstring_view str);

/// Converts a wide string to UTF-8.
/// @param str Input wide string.
/// @return Converted UTF-8 string.
std::string to_utf8(const std::wstring& str);

/// Returns the input unchanged (overload-patch for filesystem::path handling under Linux, macOS).
/// @param utf8 UTF-8 input string.
/// @return The input string unchanged.
inline std::string to_utf8(const std::string& utf8) { return utf8; }

/// Converts a UTF-8 string to UTF-16.
/// @param utf8 Input UTF-8 string.
/// @return Converted UTF-16 string.
std::u16string to_u16string(std::string_view utf8);

/// Converts a UTF-8 string to UTF-32.
/// @param utf8 Input UTF-8 string.
/// @return Converted UTF-32 string.
std::u32string to_u32string(std::string_view utf8);

/// Converts a UTF-8 string to a wide string.
/// @param utf8 Input UTF-8 string.
/// @return Converted wide string.
std::wstring to_wstring(std::string_view utf8);

/// Converts a UTF-8 string to a filesystem path.
/// @param utf8 Input UTF-8 string.
/// @return Filesystem path represented by `utf8`.
std::filesystem::path to_path(std::string_view utf8);


/// Converts a UTF-8 string to upper case.
/// @param utf8 Input UTF-8 string.
/// @return Uppercased UTF-8 string.
std::string to_upper(std::string_view utf8);

/// Converts a UTF-8 string to lower case.
/// @param utf8 Input UTF-8 string.
/// @return Lowercased UTF-8 string.
std::string to_lower(std::string_view utf8);

/// Converts a UTF-16 string to upper case.
/// @param str Input UTF-16 string.
/// @return Uppercased UTF-16 string.
std::u16string to_upper(std::u16string_view str);

/// Converts a UTF-16 string to lower case.
/// @param str Input UTF-16 string.
/// @return Lowercased UTF-16 string.
std::u16string to_lower(std::u16string_view str);

/// Converts a UTF-32 string to upper case.
/// @param str Input UTF-32 string.
/// @return Uppercased UTF-32 string.
std::u32string to_upper(std::u32string_view str);

/// Converts a UTF-32 string to lower case.
/// @param str Input UTF-32 string.
/// @return Lowercased UTF-32 string.
std::u32string to_lower(std::u32string_view str);

/// Search result for string operations.
struct FindResult
{
private:
    const bool res;
public:
	FindResult() : res(false), pos(0), endPos(0) {}
	FindResult(bool res, size_t pos, size_t endPos) : res(res), pos(pos), endPos(endPos) {}

	/// Returns true if a match was found.
	/// @return True if a match was found, otherwise false.
	operator bool() const { return res; }

	/// Match start position.
	const size_t pos;

	/// Match end position.
	const size_t endPos;

	/// Returns the match length.
	/// @return `endPos - pos`.
	size_t count() const { return endPos - pos; }

};

/// Case-insensitive compare for UTF-8 strings.
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return Negative/zero/positive depending on ordering (like strcmp).
int compare_nocase(std::string_view a, std::string_view b);

/// Case-insensitive collation compare for UTF-8 strings.
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return Negative/zero/positive depending on ordering (like strcmp).
int collate_nocase(std::string_view a, std::string_view b);

/// Compare for UTF-8 strings.
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return Negative/zero/positive depending on ordering (like strcmp).
int compare(std::string_view a, std::string_view b);

/// Collation compare for UTF-8 strings.
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return Negative/zero/positive depending on ordering (like strcmp).
int collate(std::string_view a, std::string_view b);

/// Equality check (case-sensitive).
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return True if `a` and `b` compare equal, otherwise false.
inline bool equal(std::string_view a, std::string_view b)
{
	return compare(a, b) == 0;
}

/// Case-insensitive equality check.
/// @param a First UTF-8 string.
/// @param b Second UTF-8 string.
/// @return True if `a` and `b` compare equal ignoring case, otherwise false.
inline bool equal_nocase(std::string_view a, std::string_view b)
{
	return compare_nocase(a, b) == 0;
}

/// Finds the first occurrence of `what` in `str` (case-sensitive).
/// @param str Input UTF-8 string to search in.
/// @param what UTF-8 substring to find.
/// @return Result containing match positions if found.
utf::FindResult find(std::string_view str, std::string_view what);

/// Finds the first occurrence of `what` in `str` (case-insensitive).
/// @param str Input UTF-8 string to search in.
/// @param what UTF-8 substring to find.
/// @return Result containing match positions if found.
utf::FindResult find_nocase(std::string_view str, std::string_view what);

/// Returns whether `str` starts with `what` (case-sensitive).
/// @param str Input UTF-8 string.
/// @param what Prefix to test.
/// @return True if `str` starts with `what`, otherwise false.
bool starts_with(std::string_view str, std::string_view what);

/// Returns whether `str` starts with `what` (case-insensitive).
/// @param str Input UTF-8 string.
/// @param what Prefix to test.
/// @return True if `str` starts with `what` ignoring case, otherwise false.
bool starts_with_nocase(std::string_view str, std::string_view what);

/// Returns whether `str` ends with `what` (case-sensitive).
/// @param str Input UTF-8 string.
/// @param what Suffix to test.
/// @return True if `str` ends with `what`, otherwise false.
bool ends_with(std::string_view str, std::string_view what);

/// Returns whether `str` ends with `what` (case-insensitive).
/// @param str Input UTF-8 string.
/// @param what Suffix to test.
/// @return True if `str` ends with `what` ignoring case, otherwise false.
bool ends_with_nocase(std::string_view str, std::string_view what);

/// Returns whether the code point is valid.
/// @param c Input UTF-32 code point.
/// @return True if `c` is a valid code point, otherwise false.
bool is_valid(char32_t c);

/// Returns whether the code point is alphabetic.
/// @param c Input UTF-32 code point.
/// @return True if `c` is alphabetic, otherwise false.
bool is_alpha(char32_t c);

/// Returns whether the code point is numeric.
/// @param c Input UTF-32 code point.
/// @return True if `c` is numeric, otherwise false.
bool is_numeric(char32_t c);

/// Returns whether the code point is alphanumeric.
/// @param c Input UTF-32 code point.
/// @return True if `c` is alphanumeric, otherwise false.
bool is_alphanumeric(char32_t c);

/// Returns whether the code point is whitespace.
/// @param c Input UTF-32 code point.
/// @return True if `c` is whitespace, otherwise false.
bool is_whitespace(char32_t c);

/// Returns whether the code point is lowercase.
/// @param c Input UTF-32 code point.
/// @return True if `c` is lowercase, otherwise false.
bool is_lower(char32_t c);

/// Returns whether the code point is uppercase.
/// @param c Input UTF-32 code point.
/// @return True if `c` is uppercase, otherwise false.
bool is_upper(char32_t c);

/// Converts the code point to lowercase.
/// @param c Input UTF-32 code point.
/// @return Lowercased code point.
char32_t to_lower(char32_t c);

/// Converts the code point to uppercase.
/// @param c Input UTF-32 code point.
/// @return Uppercased code point.
char32_t to_upper(char32_t c);

}

