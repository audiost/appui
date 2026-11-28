// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <exception>
#include <regex>
#include <appui/validator.h>
#include <appui/utf.h>
#include <appui/system.h>
#include "mix.h"

namespace ui
{

using namespace std;
using int_limits = std::numeric_limits<int64_t>;
using size_t_limits = std::numeric_limits<size_t>;
using dbl_limits = std::numeric_limits<double>;

// int

IntValidator::IntValidator() : m_min(int_limits::min()), m_max(int_limits::max()) {}
IntValidator::IntValidator(int64_t min) : m_min(min), m_max(int_limits::max()) {}
IntValidator::IntValidator(int64_t min, int64_t max) : IntValidator()
{
	if (min < max)
	{
		m_min = min;
		m_max = max;
	}
}

bool IntValidator::filter(char32_t c)
{
    return utf::is_numeric(c) || (m_min < 0 && (char)c == '-');
}

std::string IntValidator::getDefault(int64_t def)
{
    if (!m_default) return std::string();

    if (m_lastValid != NO_VALID)
        return to_string(m_lastValid);

    return to_string(def);
}

ValidationResult IntValidator::validate(const std::string& str)
{
    if (str.empty())
        return ValidationResult(false);

    int64_t val = 0;
    bool ok = true;

    try 
    {
        size_t pos = 0;
        val = std::stoll(str, &pos);
        
        if (str.length() != pos)
            return ValidationResult(false);
    }
    catch (const exception&) {
        ok = false;
    }

    if (ok)
    {
        if (val < m_min)
            return ValidationResult(false, getDefault(m_min));
        else if (val > m_max)
            return ValidationResult(false, getDefault(m_max));
    }
    else
        return ValidationResult(false, getDefault(std::clamp(val, m_min, m_max)));
    
    m_lastValid = val;

    return ok;
}

// double

DoubleValidator::DoubleValidator() : m_min(dbl_limits::lowest()), m_max(dbl_limits::max()) {}
DoubleValidator::DoubleValidator(double min) : m_min(min), m_max(dbl_limits::max()) {}
DoubleValidator::DoubleValidator(double min, double max) : DoubleValidator()
{
    if (min < max)
    {
        m_min = min;
        m_max = max;
    }
}

bool DoubleValidator::filter(char32_t c)
{
    static const char* allowed = ".,+-Ee";
    return utf::is_numeric(c) ||
        (m_min < 0 && (char)c == '-') ||
        std::strchr(allowed, (int)c) != nullptr;
}

std::string DoubleValidator::getDefault(double def)
{
    if (!m_default) return std::string();

    if (m_lastValid != NO_VALID)
        return to_string(m_lastValid);

    return to_string(def);
}

ValidationResult DoubleValidator::validate(const std::string& str)
{
    if (str.empty())
        return ValidationResult(false);

    double val = 0;
    bool ok = true;

    try
    {
        size_t pos = 0;
        val = std::stod(str, &pos);

        if (str.length() != pos)
            return ValidationResult(false);
    }
    catch (const exception&) {
        ok = false;
    }

    if (ok)
    {
        if (val < m_min)
            return ValidationResult(false, getDefault(m_min));
        else if (val > m_max)
            return ValidationResult(false, getDefault(m_max));
    }
    else
        return ValidationResult(false, getDefault(std::clamp(val, m_min, m_max)));

    m_lastValid = val;

    return ok;
}

// string

StringValidator::StringValidator() : m_max(size_t_limits::max()), m_min(1){}
StringValidator::StringValidator(size_t min) : m_max(size_t_limits::max()), m_min(min) {}
StringValidator::StringValidator(size_t min, size_t max) : StringValidator()
{
    assert(min < max);
    if (min > max) std::swap(min, max);
    m_min = min;
    m_max = max;
}

ValidationResult StringValidator::validate(const std::string& str)
{
    if (str.length() < m_min)
        return ValidationResult(false, m_defVal);
    else if (str.length() > m_max)
        return  ValidationResult(false, m_defVal);

    return true;
}

// regex

RegexValidator::RegexValidator(const std::regex& regex) : m_regex(regex) {}
RegexValidator::RegexValidator(std::regex&& regex) : m_regex(std::move(regex)) {}
RegexValidator::RegexValidator(const string& regex) : m_regex(regex) {}
RegexValidator::RegexValidator(const char* regex) : m_regex(regex) {}

ValidationResult RegexValidator::validate(const std::string& str)
{
    return std::regex_match(str, m_regex);
}

}