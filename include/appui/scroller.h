/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <appui/widget.h>

namespace ui
{

/// Scroll control with a draggable thumb.
/// @copydetails scroller
class Scroller : public CustomWidget<Scroller, Widget>
{
	using super = CustomWidget<Scroller, Widget>;
public:
	/// Creates a scroller with the given orientation.
	/// @param orientation Scroller orientation.
	Scroller(Orientation orientation);
	/// Creates a scroller with the given orientation and style.
	/// @param orientation Scroller orientation.
	/// @param style Scroller style.
	Scroller(Orientation orientation, const ScrollerStyle& style);
	/// Sets range, page size, and current position.
	/// @param range Total scroll range.
	/// @param pageSize Visible/page size used for snapping.
	/// @param position Initial position.
	Scroller& set(double range, double pageSize, double position);
	/// Sets the current position.
	/// @param value New position.
	Scroller& position(double value);
	/// Returns the current position.
	double position();
	/// Sets the minimum thumb size.
	/// @param size Minimum thumb size.
	Scroller& minThumbSize(float size);
	/// Sets the thumb brush.
	/// @param brush Thumb brush.
	Scroller& thumbBrush(const Brush& brush);
	/// Sets the thumb corner radius.
	/// @param radius Corner radius.
	Scroller& thumbCornerRadius(float radius);
	/// Registers an event handler invoked when position is changed by the user.
	/// @param func Event handler receiving the new position.
	Scroller& onChange(std::function<void(double position)> func);
	/// Applies a scroller style.
	/// @param style Scroller style.
	void applyStyle(const ScrollerStyle& style);

	UIWIDGET(Scroller)
protected:
	virtual void render(ui::Graphics& g) override;
	virtual void renderContent(ui::Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	virtual void onMouseDown(MouseEvent& e) override;
	virtual void onDragMove(const DragEvent& e) override;
private:
	bool isHorizontal() { return m_type == Orientation::Horizontal; }
	void construct(Orientation type, const ScrollerStyle& style);
	void refreshPosAndNotify(double value);
	bool refreshPos(double value);
	Rect getThumbBox(const Size& contentSize);
	bool noRange() { return m_range <= 0; }
	void repeatMouseClick();
	void raiseOnChange();

	std::function<void(double position)> m_onChange;
	Brush m_thumbBr;
	float m_thumbCorner;
	float m_minThumbSize;
	bool m_eventCall = false;
	double m_range, m_position, m_pageSize, m_dragPosition;
	Orientation m_type = Orientation::Horizontal;
};

}