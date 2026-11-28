// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/checkbox.h>
#include <appui/icons.h>
#include <appui/spacer.h>
#include "mix.h"

#define CHECK_PADDING 1.f
#define RADIO_PADDING 3.f

namespace ui
{

CheckBox::CheckBox(themed th)
{
	setOrientation(Orientation::Horizontal); // row
	setBoundValue(false);
	m_checkFontSize = 16;
	m_radio = false;

	m_check = new Button(themed::no);
	m_check->font(Font::Icons);
	m_check->borderWidth(1);
	m_check->focusable(false);

	addChild(m_check);

	if (themed::yes == th)
		applyStyle(Theme::current().CheckBox);
}

CheckBox::CheckBox(const CheckBoxStyle& style) : CheckBox(themed::no)
{
	applyStyle(style);
}

CheckBox::CheckBox(const std::string& text, const CheckBoxStyle& style, const std::any& value)
	: CheckBox(text, style)
{
	m_radio = true;
	m_tag = value;
	renewCheckSymbol();
}

void CheckBox::constructLabel(const std::string& text)
{
	m_label = new Button(themed::no);
	m_label->alignVCenter();
	m_label->textAlignLeft();
	m_label->focusable(false);

	addChild(new Spacer(5));
	addChild(m_label);

	this->text(text);
}

CheckBox::CheckBox(const std::string& text) : CheckBox(themed::no)
{
	constructLabel(text);
	applyStyle(Theme::current().CheckBox);
}

CheckBox::CheckBox(const std::string& text, const CheckBoxStyle& style) :
	CheckBox(themed::no)
{
	constructLabel(text);
	applyStyle(style);
}

void CheckBox::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Space)
	{
		e.setHandled();
		press();
	}
}

void CheckBox::press()
{
	if (m_radio && checked()) return; // filter second press for radio buttons

	setCheckState(!checked());
	if (m_isFocusable) focus();
	raiseOnChange();
}

void CheckBox::raiseOnChange()
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onPress)
		m_onPress(checked());

	if (m_cbPress)
		m_cbPress(this);
}

CheckBox& CheckBox::text(const std::string& text)
{
	if (m_label) m_label->text(text);
	return *this;
}

CheckBox& CheckBox::checked(bool value)
{
	if (value != this->checked()) {
		setCheckState(value);
	}
	return *this;
}

bool CheckBox::checked()
{
	return getBoundValue();
}

void CheckBox::setCheckState(bool checked)
{
	setBoundValue(checked);	
	renewCheckSymbol();
}

CheckBox& CheckBox::focusable(bool value)
{
	m_isFocusable = value;
	return *this;
}

void CheckBox::applyStyle(const CheckBoxStyle& style)
{
	// Widget
	width(style.width);
	height(style.height);
	margin(style.margin);
	padding(style.padding);
	constraints(style.constraints);
	verticalAlign(style.verticalAlign);
	horizontalAlign(style.horizontalAlign);
	cornerRadius(style.cornerRadius);
	// checkbox
	m_check->borderBrush(style.borderBrush);
	m_check->borderWidth(style.borderWidth);
	m_check->cornerRadius(style.cornerRadius);
	m_check->shadowColor(style.shadowColor);
	m_check->shadowSize(style.shadowSize);
	m_check->shadowOffset(style.shadowOffset);
	m_check->background(style.background);
	// checkbox & label
	fontSize(style.fontSize);
	textColor(style.textColor);
	font(style.font);
	pressedBrush(style.pressedBrush);
	hoveredBrush(style.hoveredBrush);
}

CheckBox& CheckBox::font(const std::string& name)
{
	if (m_label) m_label->font(name);
	return *this;
}

CheckBox& CheckBox::fontSize(float size)
{
	if (m_label) m_label->fontSize(size);

	m_checkFontSize = fmod(size, 2.f) > 0.f ? (size - 1) : size;
	m_check->minWidth(m_checkFontSize);
	m_check->minHeight(m_checkFontSize);

	renewCheckSymbol();

	return *this;
}

CheckBox& CheckBox::textColor(Color color)
{
	if (m_label) m_label->textColor(color);
	m_check->textColor(color);
	return *this;
}

CheckBox& CheckBox::hoveredBrush(const Brush& br)
{
	m_check->hoveredBrush(br);
	return *this;
}


CheckBox& CheckBox::pressedBrush(const Brush& br)
{
	m_check->pressedBrush(br);
	return *this;
}

CheckBox& CheckBox::onChange(std::function<void(bool checked)> func)
{
	m_onPress = func;
	return *this;
}

void CheckBox::onClick(std::function<void(CheckBox* cb)> func)
{
	m_cbPress = func;
}

void CheckBox::render(Graphics& g)
{
	m_check->enabled(enabled());
	if (m_label) m_label->enabled(enabled());
	super::render(g);
}

void CheckBox::onInit()
{
	super::onInit();
	m_check->onClick([this]() { press(); });
	if (m_label) m_label->onClick([this]() { press(); });
	initBinding();
}

void CheckBox::renewCheckSymbol()
{
	float padding;
	std::string icon;

	if (m_radio)
	{
		padding = RADIO_PADDING;
		icon = Icons::Circle;

		m_check->cornerRadius((m_checkFontSize +
			m_check->borderWidth() * 2.f
			+ RADIO_PADDING * 2.f) / 2.f);
	}
	else
	{
		padding = CHECK_PADDING;
		icon = Icons::CheckBold;
	}

	m_check->fontSize(m_checkFontSize -
		m_check->borderWidth() * 2.f
		- padding * 2.f);

	if (!checked())
		m_check->text(" ");
	else
		m_check->text(icon);

	m_check->padding(padding);
}

void CheckBox::onBoundValueChange()
{
	renewCheckSymbol();
}

bool CheckBox::isFocusable(FocusReason reason) const
{
	return reason == FocusReason::TabKey ? m_isFocusable : false;
}


}