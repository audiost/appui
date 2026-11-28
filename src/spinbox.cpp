// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/spinbox.h>

namespace ui {

///////////////////////////////////////////////////////////////////////////////
// SpinBox
using namespace inner;

const int EDIT_MIN_WIDTH = 40;

SpinBox::SpinBox(double min, double max, double step) : step(step) {
	assert(min < max);
	if (min > max) std::swap(min, max);
	minValue = min; maxValue = max;

	TextButtonStyle minusStyle, plusStyle;
	minusStyle.cornerRadius = {0,0,0,0};
	minusStyle.margin = 0;
	minusStyle.background = Theme::current().TextEdit.background;
	minusStyle.borderWidth = 0;
	
	plusStyle.cornerRadius.bottomLeft = plusStyle.cornerRadius.topLeft = 0;
	plusStyle.margin = 0;
	plusStyle.background = Theme::current().TextEdit.background;
	plusStyle.borderWidth = 0;
	
	Style rowStyle;
	rowStyle.margin = 0; rowStyle.padding = 0;
	
	TextEditStyle tes;
	tes.borderWidth = 0;

	margin(Scheme::current().margin);
	cornerRadius(Scheme::current().cornerRadius);
	verticalAlign(VAlign::Center);
	borderWidth(Scheme::current().borderWidth);
	borderBrush(Scheme::current().borderColor);
	
	children({
		edit = TextEdit(tes).minWidth(EDIT_MIN_WIDTH).readOnly(true)
			.text(doubleToFullMantissa(minValue))
			.margin({0,0,0,0})
			.validator(DoubleValidator(min, max)),
		Row(rowStyle).children({
            Divider().margin(0),
			minus = TextButton(Icons::Minus, minusStyle).focusable(false),
			Divider().margin(0),
			plus = TextButton(Icons::Plus, plusStyle).focusable(false),
		})
	});
}

SpinBox& SpinBox::editWidth(Dim width)
{
	edit->width(width);
	return *this;
}

void SpinBox::removeBinding() { edit->removeBinding(); }

SpinBox& SpinBox::value(double val)
{
	if (val != value())
		edit->text(doubleToFullMantissa(val));
	return *this;
}

double SpinBox::value()
{ 
	return edit->empty() ? minValue : stod(edit->text());
}

void SpinBox::onInit() {
	super::onInit();
	minus->onClick([this] { incdec(-step); });
	plus->onClick([this] { incdec(step); });
}

void SpinBox::raiseOnChange()
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onChange)
		m_onChange(value());
}

bool SpinBox::isFocusable(FocusReason) const
{
	return true;
}

void SpinBox::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Up || e.key == Key::Right)
	{
		e.setHandled();
		incdec(step);
	}
	else if (e.key == Key::Down || e.key == Key::Left)
	{
		e.setHandled();
		incdec(-step);
	}
}

void SpinBox::incdec(double val) {
	val = value() + val;
	if (val < minValue || val > maxValue) return;
	value(val);
    raiseOnChange();
}

SpinBox& SpinBox::onChange(std::function<void(double value)> func)
{
	m_onChange = func;
	return *this;
}


}
