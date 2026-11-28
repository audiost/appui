/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/color.h>
#include <appui/widget.h>
#include <appui/theme.h>

namespace ui
{

/// Spacer widget adds space between widgets.
/// @copydetails spacer
class Spacer : public Widget
{
public:
	/// Constructs a Spacer that expands to all available to it space.
	Spacer();
	/// Constructs a Spacer with the given value in pixels.
	/// @param space A value in pixels.
	Spacer(float space);
	operator rc<Widget>();
protected:
	void render(Graphics& g) override {}
	void renderContent(Graphics& g, const Size& contentSize) override {}
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override
	{ return Size::null; }
	virtual float isDivider(Orientation) override;
private:
	float m_space = 0;
	bool m_initialized = false;
};

/// Divider widget for visual separation.
/// @copydetails divider
class Divider : public Widget
{
	using super = Widget;
public:
	/// Constructs a Divider with default settings.
	Divider();
	/// Constructs a Divider with the given style.
	/// @param style Divider style configuration.
	Divider(const DividerStyle& style);
	/// Constructs a Divider with the given thickness.
	/// @param thickness Divider thickness.
	Divider(float thickness);
	/// Constructs a Divider with the given thickness and style.
	/// @param thickness Divider thickness.
	/// @param style Divider style configuration.
	Divider(float thickness, const DividerStyle& style);
	/// Sets the divider thickness in pixels.
	/// @param thickness Divider thickness.
	Divider& thickness(float thickness);
	/// Gets the divider thickness.
	float thickness();
	/// Sets the divider color.
	/// @param color Divider color.
	Divider& color(const Color& color);
	/// Sets the divider margin.
	/// @param value Divider margin value.
	Divider& margin(float value);

	operator rc<Widget>();
protected:
	void applyStyle(const DividerStyle& style);
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override
	{ return Size::null;}
	void renderContent(Graphics& g, const Size& contentSize) override {}
	virtual float isDivider(Orientation) override { return m_thickness; }
	float m_thickness;
};

}