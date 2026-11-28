/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <memory>
#include <regex>
#include <limits>

namespace ui
{

/// Represents the outcome of validating an input, optionally carrying a default value.
/// Use `success()` to check whether validation succeeded.
/// Use `hasDefaultValue()` and `defaultValue()` to access the optional default value.
struct ValidationResult
{
	/// Returns whether validation succeeded.
	bool succeeded() const { return m_success; }

	/// Returns true if a non-empty default value is present.
	bool hasDefaultValue() const { return !m_defaultValue.empty(); }

	/// Returns the default value.
	const std::string& defaultValue() const { return m_defaultValue; }

	/// Converts the result to bool (true when validation succeeded).
	operator bool() const { return m_success; }

	/// Constructs a result with only success/failure.
	/// @param success True if validation succeeded; otherwise false.
	ValidationResult(bool success) : m_success(success) {}

	/// Constructs a result with success/failure and a default value.
	/// @param success True if validation succeeded; otherwise false.
	/// @param defaultValue Default value to carry when validation requires it.
	ValidationResult(bool success, const std::string& defaultValue) :
		m_success(success), m_defaultValue(defaultValue) {}
private:
	bool m_success = false;
	std::string m_defaultValue;
};

/// Base class for input validation/filtering.
/// Subclasses can override filter() and validate() to implement specific
/// validation logic and use error() to expose the most recent error message.
class Validator
{
public:
	virtual ~Validator() = default;

	/// Filter a single Unicode code point.
	/// Override to accept/reject characters.
	/// @param c Unicode code point to filter.
	/// @return true if the character is allowed; otherwise false.
	virtual bool filter(char32_t c) { return true; }

	/// Validates a string.
	/// Override to perform validation on the provided string.
	/// @param str Input string to validate.
	/// @return A ValidationResult indicating success/failure (and details).
	virtual ValidationResult validate(const std::string& str) { return true; }

	/// Get the latest validation error message.
	virtual const std::string& error() { return errorMessage; }
protected:
	std::string errorMessage;
};

/// Integer validator supporting optional bounds and an optional default value on failure.
class IntValidator : public Validator
{
public:
	/// Constructs an unbounded integer validator.
	IntValidator();
	/// Constructs a validator requiring value >= min.
	IntValidator(int64_t min);
	/// Constructs a validator requiring min <= value <= max.
	IntValidator(int64_t min, int64_t max);
	/// Filters a Unicode code point for integer input.
	bool filter(char32_t c) override;
	/// Validates that the input string represents an integer (within configured bounds).
	ValidationResult validate(const std::string& str) override;
	/// Sets the error message used on validation failure.
	IntValidator& error(const std::string& error) { errorMessage = error; return *this; }
	/// Enables/disables default-value behavior on validation failure.
	IntValidator& enableDefault(bool enable) { m_default = enable; return *this; }
	operator const std::shared_ptr<Validator>() { return std::make_shared<IntValidator>(*this); }
private:
    using Validator::error;
	const int64_t NO_VALID = std::numeric_limits<int64_t>::min();
	int64_t m_min, m_max, m_lastValid = NO_VALID;
	bool m_default = true;
	std::string getDefault(int64_t def);
};

/// Floating-point validator supporting optional bounds and an optional default value on failure.
class DoubleValidator : public Validator
{
public:
	/// Constructs an unbounded double validator.
	DoubleValidator();
	/// Constructs a validator requiring value >= min.
	DoubleValidator(double min);
	/// Constructs a validator requiring min <= value <= max.
	DoubleValidator(double min, double max);
	/// Filters a Unicode code point for double input.
	bool filter(char32_t c) override;
	/// Validates that the input string represents a double (within configured bounds).
	ValidationResult validate(const std::string& str) override;
	/// Sets the error message used on validation failure.
	DoubleValidator& error(const std::string& error) { errorMessage = error; return *this; }
	/// Enables/disables default-value behavior on validation failure.
	DoubleValidator& enableDefault(bool enable) { m_default = enable; return *this; }
	operator const std::shared_ptr<Validator>() { return std::make_shared<DoubleValidator>(*this); }
private:
    using Validator::error;
	const double NO_VALID = std::numeric_limits<double>::quiet_NaN();
	double m_min, m_max, m_lastValid = NO_VALID;
	bool m_default = true;
	std::string getDefault(double def);
};

/// String validator supporting optional length bounds and an optional default value on failure.
class StringValidator : public Validator
{
public:
	/// Constructs a validator that requires at least 1 character.
	StringValidator();
	/// Constructs a validator requiring string length <= max.
	StringValidator(size_t max);
	/// Constructs a validator requiring min <= string length <= max.
	StringValidator(size_t min, size_t max);
	/// Validates that the input string length matches the configured bounds.
	ValidationResult validate(const std::string& str) override;
	/// Sets the error message used on validation failure.
	StringValidator& error(const std::string& error) { errorMessage = error; return *this; }
	/// Sets the default value used on validation failure.
	StringValidator& defaultValue(const std::string& defVal) { m_defVal = defVal; return *this; }
	operator const std::shared_ptr<Validator>() { return std::make_shared<StringValidator>(*this); }
private:
    using Validator::error;
	size_t m_max, m_min;
	std::string m_defVal;
};

/// Regex validator that validates an input string using a configured regular expression.
class RegexValidator : public Validator
{
public:
	/// Constructs a validator from an existing regex.
	RegexValidator(const std::regex& regex);
	/// Constructs a validator by moving an existing regex.
	RegexValidator(std::regex&& regex);
	/// Constructs a validator from a regex string.
	RegexValidator(const std::string& regex);
	/// Constructs a validator from a null-terminated C string regex.
	RegexValidator(const char* regex);
	/// Validates that the input string matches the configured regular expression.
	ValidationResult validate(const std::string& str) override;
	/// Sets the error message used on validation failure.
	RegexValidator& error(const std::string& error) { errorMessage = error; return *this; }
	operator const std::shared_ptr<Validator>() { return std::make_shared<RegexValidator>(*this); }
private:
    using Validator::error;
	std::regex m_regex;
};

}
