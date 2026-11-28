/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <functional>
#include <appui/widget.h>
#include <appui/theme.h>
#include <appui/binding.h>
#include <appui/icons.h>

namespace ui
{

/// Text renderer that applies a style and draws text labels with configurable alignment, font, size, and color.
class TextDrawer
{
public:
	/// Creates a TextDrawer with default settings.
	TextDrawer();

	/// Applies a text style configuration.
	/// @param style Text style to apply.
	void applyStyle(const TextStyle& style);

	/// Computes the label size for the provided text (may update TextInfo).
	/// @param info Text measurement/output info (updated by this call).
	/// @param text Text whose size should be computed.
	/// @return Computed label size.
	Size labelSize(TextInfo& info, const std::string& text);

	/// Draws a text label at position p.
	/// @param g Graphics context used for rendering.
	/// @param p Label position.
	/// @param text Text to draw.
	void drawLabel(Graphics& g, const Point& p, const std::string& text);

	/// Sets horizontal/vertical alignment.
	/// @param hAlign Horizontal alignment.
	/// @param vAlign Vertical alignment.
	TextDrawer& align(HAlign hAlign, VAlign vAlign);

	/// Sets the font name.
	/// @param fontName Font family/name.
	TextDrawer& font(const std::string& fontName) { m_font = fontName; return *this; }

	/// Sets the font size.
	/// @param size Font size.
	TextDrawer& fontSize(float size) { m_fontSize = size; return *this; }

	/// Returns the current font size.
	float fontSize() { return m_fontSize; }

	/// Sets the text color.
	/// @param color Text color.
	TextDrawer& textColor(Color color) { m_textColor = color; return *this; }

	/// Returns the current text color.
	Color textColor() { return m_textColor; }
private:
	void setFont(TextInfo& g);
	std::string m_font = Font::Regular;
	float m_fontSize = 16;
	Color m_textColor = Color::Black;
	HAlign m_hAlign = HAlign::Left;
	VAlign m_vAlign = VAlign::Top;
};

/// Base interface for values that can be formatted.
class TextValue {
public:
	/// Formats the value into a string with an optional decimal precision.
	/// @param decimalPlaces Number of decimal places; -1 for default formatting.
	/// @return Formatted value string.
	virtual std::string string(int decimalPlaces = -1) = 0;

	/// Returns the bound data value.
	/// The caller must know the type of the value.
	virtual std::any bound() = 0;
};

/// UI text widget that supports styling, alignment, formatting.
/// @copydetails text
class Text : public CustomWidget<Text, Widget>,
	public Bindable<Text, std::string>, public TextValue
{
	using super = CustomWidget<Text, Widget>;
public:
	/// Creates a themed Text widget.
	Text(themed = themed::yes);

	/// Creates a Text widget initialized with a icon.
	/// @param icon Icon to display.
	Text(const Icon& icon);

	/// Creates a Text widget initialized with icon and style.
	/// @param icon Icon to display.
	/// @param style Text style.
	Text(const Icon& icon, const TextStyle& style);

	/// Creates a Text widget initialized with a numeric value.
	/// @param value Initial value.
	template <typename T> requires std::is_arithmetic_v<std::decay_t<T>>
	Text(T value) : Text(std::to_string(value)) {}

	/// Creates a Text widget initialized with text.
	/// @param text Initial text.
	Text(const std::string& text);

	/// Creates a Text widget initialized from a style.
	/// @param style Text style.
	Text(const TextStyle& style);

	/// Creates a Text widget initialized with text and style.
	/// @param text Initial text.
	/// @param style Text style.
	Text(const std::string& text, const TextStyle& style);

	/// Sets the widget text.
	/// @param text New text.
	Text& text(const std::string& text);

	/// Sets the widget text to a numeric value.
	/// @param value A numeric value.
	template <typename T> requires std::is_arithmetic_v<std::decay_t<T>>
	Text& text(T value) { text(std::to_string(value)); return *this;  }

	/// Gets the widget text.
	std::string text();

	/// Sets the font name.
	/// @param fontName Font name.
	Text& font(const std::string& fontName);

	/// Sets the font size.
	/// @param size Font size.
	Text& fontSize(float size);

	/// Gets the current font size.
	float fontSize() { return m_fontSize; }

	/// Sets the text color.
	/// @param color Text color.
	Text& textColor(Color color);

	/// Gets the current text color.
	Color textColor() { return m_fontColor; }

	/// Sets left alignment.
	Text& textAlignLeft();

	/// Sets center alignment.
	Text& textAlignCenter();

	/// Sets right alignment.
	Text& textAlignRight();

	/// Sets top alignment.
	Text& textAlignTop();

	/// Sets vertical center alignment.
	Text& textAlignVCenter();

	/// Sets bottom alignment.
	Text& textAlignBottom();

	/// Enables/disables single-line rendering.
	/// @param isSingleLine true for single-line; false for wrapping.
	Text& singleLine(bool isSingleLine);

	/// Sets a formatter function for formatting values.
	/// @param formatFunc Formatter function.
	Text& format(std::function<std::string(TextValue& value)> formatFunc);

	/// Clears the widget text.
	void clear();

	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;

	UIWIDGET(Text)
protected:
	virtual void renderSingleLine(ui::Graphics& g, const Size& contentSize, 
		const Point& pos, const std::string& text);
	std::string font() const { return m_font; }
	float fontSize() const { return m_fontSize; }
	Color textColor() const { return m_fontColor; }
	void onInit() override;
	void onBoundValueChange() override;
private:
	void applyStyle(const TextStyle& style);
	void setTextHAlign(HAlign align);
	void setTextVAlign(VAlign align);
	std::string getFormatted();
	std::string string(int decimalPlaces = -1) override;
	std::any bound() override;
	std::string m_font;
	float m_fontSize = 16;
	Color m_fontColor = Color::Black;
	HAlign m_textHAlign = HAlign::Left;
	VAlign m_textVAlign = VAlign::Top;
	bool m_singleLine = false;
	std::function<std::string(TextValue& value)> m_formatFunc;
};

/// Text widget specialized as a single line label.
class Label : public Text
{
public:
	/// Creates a themed Label.
	Label(themed = themed::yes);

	/// Creates a label initialized with text.
	/// @param text Initial text.
	Label(const std::string& text);

	/// Creates a label widget initialized with a icon.
	/// @param icon Icon to display.
	Label(const Icon& icon);

	/// Creates a label initialized from a style.
	/// @param style Text style.
	Label(const TextStyle& style);

	/// Creates a label initialized with text and style.
	/// @param text Initial text.
	/// @param style Text style.
	Label(const std::string& text, const TextStyle& style);

	/// Creates a label widget initialized with a icon.
	/// @param icon Icon to display.
	/// @param style Text style.
	Label(const Icon& icon, const TextStyle& style);

	/// Creates a Text widget initialized with a numeric value.
	/// @param value Initial value.
	template <typename T> requires std::is_arithmetic_v<std::decay_t<T>>
	Label(T value) : Text(value) { singleLine(true); }

	UIWIDGET(Label)
};


}
