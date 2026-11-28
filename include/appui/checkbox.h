/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <any>
#include <appui/button.h>
#include <appui/layout.h>
#include <appui/binding.h>

namespace ui
{

/// CheckBox widget with configurable label, and checked state.
/// @copydetails checkbox
class CheckBox : public CustomWidget<CheckBox, Linear>,
	public Bindable<CheckBox, bool>
{
	using super = CustomWidget<CheckBox, Linear>;
public:
	/// Creates a themed CheckBox.
	CheckBox(themed = themed::yes);

	/// Creates a CheckBox with a style.
	/// @param style CheckBox style.
	CheckBox(const CheckBoxStyle& style);

	/// Creates a CheckBox with text.
	/// @param text Label text.
	CheckBox(const std::string& text);

	/// Creates a CheckBox with text and style.
	/// @param text Label text.
	/// @param style CheckBox style.
	CheckBox(const std::string& text, const CheckBoxStyle& style);

	/// Sets the label text.
	/// @param text New label text.
	CheckBox& text(const std::string& text);

	/// Sets the checked state.
	/// @param value true for checked; false for unchecked.
	CheckBox& checked(bool value);

	/// Gets the checked state.
	bool checked();

	/// Sets the font family/name.
	/// @param fontName Font family/name.
	CheckBox& font(const std::string& fontName);

	/// Sets the font size.
	/// @param size Font size.
	CheckBox& fontSize(float size);

	/// Sets the text color.
	/// @param color Text color.
	CheckBox& textColor(Color color);

	/// Sets the brush used while hovered.
	/// @param br Hovered brush.
	CheckBox& hoveredBrush(const Brush& br);

	/// Sets the brush used while pressed.
	/// @param br Pressed brush.
	CheckBox& pressedBrush(const Brush& br);

	/// Sets an event handler invoked when checked state is changed by the user.
	/// @param func An event handler.
	CheckBox& onChange(std::function<void(bool checked)> func);

	/// Specifies whether the button can accept keyboard focus.
	/// @param value If true then the button can accept keyboard focus.
	CheckBox& focusable(bool value);
	std::any tag() { return m_tag; }

	UIWIDGET(CheckBox)
protected:
	virtual void render(Graphics& g) override;
	virtual void onInit() override;
	void onKeyDown(KeyEvent& e) override;
	void renewCheckSymbol();
	void onBoundValueChange() override;
	bool isFocusable(FocusReason reason) const override;
private:
	CheckBox(const std::string& text, const CheckBoxStyle& style, const std::any& value);
	void constructLabel(const std::string& text);
	void onClick(std::function<void(CheckBox* cb)> func);
	void setCheckState(bool checked);
	void applyStyle(const CheckBoxStyle& style);
	void press();
	void raiseOnChange();
	rc<Button> m_check;
	rc<Button> m_label;
	bool m_isFocusable = true;
	bool m_radio;
	float m_checkFontSize;
	bool m_eventCall = false;
	std::any m_tag;
	std::function<void(bool value)> m_onPress;
	std::function<void(CheckBox* cb)> m_cbPress;

	template<typename T> friend class RadioBox;
};

}
