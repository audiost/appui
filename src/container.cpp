// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/container.h>
#include "mix.h"

namespace ui
{

Container::Container()
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
}

Container::Container(const rc<Widget>& child)
{
	ASSERT(child);
	this->child(child);
}

Container::Container(const rc<Widget>& child, const Style& style) : Container(child)
{
	applyStyle(style);
}

Container& Container::child(const rc<Widget>& child)
{
	setChild(child);
	return *this;
}

}