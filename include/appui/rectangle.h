/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/widget.h>

namespace ui
{

/// Rectangle widget with default expanded dimensions.
/// This widget can be used for decoration purposes and as a 
/// sample of a minimal custom widget that implements the 
/// abstract Rectangle::renderContent and Rectangle::desiredContentSize methods.
class Rectangle : public CustomWidget<Rectangle, Widget>
{
public:
	/// Creates a rectangle widget.
	Rectangle()
	{
		width(Dim::Expand);
		height(Dim::Expand);
	}
	UIWIDGET(Rectangle)
protected:
	virtual void renderContent(ui::Graphics& g, const Size& contentSize){}
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args)
	{
		return args.available;
	}
};

}