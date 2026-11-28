// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/spacer.h>
#include <appui/theme.h>

namespace ui
{

Spacer::Spacer()
{
	width(0);
	height(0);
}

Spacer::Spacer(float space) : Spacer()
{
	if (space > 0)
		m_space = space;
	else if (space < 0) {
		m_space = -1;
		visibility(Visibility::Collapsed);
	}
}

float Spacer::isDivider(Orientation orientation)
{
	if (!m_initialized) {
		if (orientation == Orientation::Horizontal)
		{
			width(Dim::Expand);
			height(1);
		}
		else
		{
			width(1);
			height(Dim::Expand);
		}
		m_initialized = true;
	}
	return m_space > 0 ? m_space : 0;
}

Spacer::operator rc<Widget>()
{
	rc<Widget> w(new Spacer(*this));
	return w;
}

Divider::Divider()
{
	width(0);
	height(0);
	applyStyle(Theme::current().Divider);
}

Divider::Divider(const DividerStyle& style) : Divider()
{
	applyStyle(style);
}

Divider::Divider(float thickness) : Divider()
{
	if (thickness > 0) 
		m_thickness = thickness;
}

Divider::Divider(float thickness, const DividerStyle& style) : Divider()
{
	applyStyle(style);
	if (thickness > 0)
		m_thickness = thickness;
}

Divider& Divider::thickness(float thickness)
{
	if (thickness > 0)
	{
		m_thickness = thickness;
		refresh();
	}
	return *this;
}

float Divider::thickness()
{
	return m_thickness;
}

Divider& Divider::color(const Color& color)
{
	super::background(color);
	refresh();
	return *this;
}

Divider& Divider::margin(float value)
{
	super::margin(value);
	refresh();
	return *this;
}

void Divider::applyStyle(const DividerStyle& style)
{
	m_thickness = style.thickness;
	super::background(style.color);
	super::margin(style.margin);
}

Divider::operator rc<Widget>()
{
	rc<Widget> w(new Divider(*this));
	return w;
}

}
