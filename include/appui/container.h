/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/layout.h>

namespace ui
{
/// A container widget that can be used to add border, shadow
/// or draw background color around a single child widget.
/// @copydetails container
class Container : public CustomWidget<Container, SingleChild>
{
	using super = CustomWidget<Container, SingleChild>;
public:
	/// Creates an empty container.
	Container();
	/// Creates a container with the given child.
	/// @param child Child widget.
	Container(const rc<Widget>& child);
	/// Creates a container with the given child and style.
	/// @param child Child widget.
	/// @param style Container style.
	Container(const rc<Widget>& child, const Style& style);
	/// Sets/replaces the container child.
	/// @param child Child widget.
	Container& child(const rc<Widget>& child);
	UIWIDGET(Container)
private:
    using super::child;
};

}
