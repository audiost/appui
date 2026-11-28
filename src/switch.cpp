// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/switch.h>

#define DEF_SIZE 16

namespace ui
{

void Switch::construct(const SwitchStyle& style)
{
	width(DEF_SIZE * 2.f);
	height(DEF_SIZE);
	applyStyle(style);
}

Switch::Switch()
{
	construct(Theme::current().Switch);
}

Switch::Switch(const SwitchStyle& style)
{
	construct(style);
}

void Switch::applyStyle(const SwitchStyle& style)
{
	Widget::applyStyle(style);
	width(style.size* 2.f);
	height(style.size);
	hoveredBrush(style.hoveredBrush);
	onBrush(style.onBrush);
	onBackBrush(style.onBackBrush);
	offBrush(style.offBrush);
	offBackBrush(style.offBackBrush);
}

Switch& Switch::hoveredBrush(const Brush& br)
{
	m_hoverBr = br;
	refresh();
	return *this;
}

Switch& Switch::onBrush(const Brush& brush)
{
	m_onBr = brush;
	refresh();
	return *this;
}

Switch& Switch::onBackBrush(const Brush& brush)
{
	m_onBackBr = brush;
	refresh();
	return *this;
}

Switch& Switch::offBrush(const Brush& brush)
{
	m_offBr = brush;
	refresh();
	return *this;
}

Switch& Switch::offBackBrush(const Brush& brush)
{
	m_offBackBr = brush;
	refresh();
	return *this;
}

Switch& Switch::size(float size)
{
	if (size >= 4)
	{
		width(size * 2.f);
		height(size);
	}
	return *this;
}

Switch& Switch::isOn(bool value)
{
	if (value != isOn())
	{
		setBoundValue(value);
		refresh();
	}
	return *this;
}

bool Switch::isOn()
{
	return getBoundValue();
}

Switch& Switch::onChange(std::function<void(bool state)> func)
{
	m_onChange = func;
	return *this;
}

void Switch::renderBackground(Graphics& g, const Brush& bg)
{
	Brush saved = background();
	background(bg);
	super::render(g);
	background(saved);
}

void Switch::render(Graphics& g)
{
	if (!enabled())
		renderBackground(g, disabledColor());
	else if (m_hover && !isOn())
		renderBackground(g, m_hoverBr);
	else if (isOn())
		renderBackground(g, m_onBackBr);
	else if (!isOn())
		renderBackground(g, m_offBackBr);
	else
		super::render(g);
}

void Switch::renderContent(ui::Graphics& g, const Size& contentSize)
{
	Rect box;

	if (isOn())
	{
		box.set(contentSize.width - contentSize.height, 0, contentSize.height, contentSize.height);
		m_onBr.applyAsFill(g, box);
	}
	else
	{
		box.set(0, 0, contentSize.height, contentSize.height);
		m_offBr.applyAsFill(g, box);
	}

	g.fillRoundRect(box, cornerRadius());
}

Size Switch::desiredContentSize(TextInfo & info, const LayoutArgs& args)
{
	return Size(DEF_SIZE * 2.f, DEF_SIZE);
}

void Switch::onMouseDown(MouseEvent& e)
{
	e.setHandled();
	if (e.button != MouseButton::Left) return;

	setBoundValue(!isOn());
	refresh();
	raiseOnChange();
}

void Switch::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Space)
	{
		setBoundValue(!isOn());
		refresh();
		raiseOnChange();
	}
}

void Switch::onMouseEnter()
{
	if (!m_hover)
	{
		m_hover = true;
		refresh();
	}
}

void Switch::onMouseLeave()
{
	if (m_hover)
	{
		m_hover = false;
		refresh();
	}
}

void Switch::onBoundValueChange()
{
	refresh();
}

void Switch::onInit()
{
	super::onInit();
	initBinding();
}

bool Switch::isFocusable(FocusReason reason) const
{
	return reason == FocusReason::TabKey;
}

void Switch::raiseOnChange()
{
	if (!active()) return;
	if (!m_onChange) return;
	
	LOCK_CALL(m_eventCall);
	m_onChange(isOn());
}

}
