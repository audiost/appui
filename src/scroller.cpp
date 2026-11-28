// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <appui/scroller.h>
#include <appui/system.h>
#include "mix.h"

#define MIN_THUMB_SIZE 4

namespace ui
{

void Scroller::construct(Orientation orientation, const ScrollerStyle& style)
{
	m_type = orientation;
	if (m_type == Orientation::Horizontal)
	{
		width(Dim::Expand);
		height(Dim::WrapContent);
	}
	else
	{
		width(Dim::WrapContent);
		height(Dim::Expand);
	}

	m_minThumbSize = MIN_THUMB_SIZE;
	m_thumbCorner = 0;
	m_range = 0;
	m_position = m_pageSize = 0;

	applyStyle(style);
}

Scroller::Scroller(Orientation orientation)
{
	construct(orientation, Theme::current().Scroller);
}

Scroller::Scroller(Orientation orientation, const ScrollerStyle& style)
{
	construct(orientation, style);
}

void Scroller::applyStyle(const ScrollerStyle& style)
{
	Widget::applyStyle(style);
	minThumbSize(style.minThumbSize);
	thumbBrush(style.thumbBrush);
	thumbCornerRadius(style.thumbCornerRadius);
}

Scroller& Scroller::set(double range, double pageSize, double position)
{
	if (range >= 0)
	{
		m_range = range;
		if (pageSize >= 0) m_pageSize = pageSize;
		if (pageSize >= m_range) m_pageSize = m_range;
		refreshPos(position);
	}
	return *this;
}

Scroller& Scroller::position(double value)
{
	refreshPos(value);
	return *this;
}

double Scroller::position()
{
	return m_position;
}

Scroller& Scroller::minThumbSize(float size)
{
	if (size >= MIN_THUMB_SIZE)
	{
		m_minThumbSize = size;
		refresh();
	}
	return *this;
}

Scroller& Scroller::thumbBrush(const Brush& brush)
{
	m_thumbBr = brush;
	refresh();
	return *this;
}

Scroller& Scroller::thumbCornerRadius(float radius)
{
	if (radius >= 0)
	{
		m_thumbCorner = radius;
		refresh();
	}
	return *this;
}

Scroller& Scroller::onChange(std::function<void(double position)> func)
{
	m_onChange = func;
	return *this;
}

Rect Scroller::getThumbBox(const Size& contentSize)
{
	if (noRange())
		return Rect::null;

	if (isHorizontal())
	{
		Rect r(float(m_position / m_range) * contentSize.width,
			0,
			std::max(float(m_pageSize / m_range) * contentSize.width, m_minThumbSize),
			contentSize.height);

		if (r.right > contentSize.width)
			r.move(-(r.right - contentSize.width), 0);

		return r;
	}
	else
	{
		Rect r(0,
			float(m_position / m_range) * contentSize.height,
			contentSize.width,
			std::max(float(m_pageSize / m_range) * contentSize.height, m_minThumbSize));

		if (r.bottom > contentSize.height)
			r.move(0, -(r.bottom - contentSize.height));

		return r;
	}
}

void Scroller::render(Graphics& g)
{
	if (!enabled())
	{
		Brush saved = background();
		background(disabledColor());
		super::render(g);
		background(saved);
	}
	else
		super::render(g);
}

void Scroller::renderContent(ui::Graphics& g, const Size& contentSize)
{
	if (noRange()) return;
	Rect box = getThumbBox(contentSize);
	m_thumbBr.applyAsFill(g, box);
	g.fillRoundRect(box, m_thumbCorner);
}

Size Scroller::desiredContentSize(TextInfo & info, const LayoutArgs& args)
{
	if (isHorizontal())
		return Size(args.available.width, m_minThumbSize);
	else
		return Size(m_minThumbSize, args.available.height);
}

void Scroller::refreshPosAndNotify(double newPos)
{
	if (refreshPos(newPos))
		raiseOnChange();
}

void Scroller::raiseOnChange() 
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onChange)
		m_onChange(m_position);
}

inline double balanceOffset(double offset, double range, double pageSize)
{
	offset = std::clamp(offset, 0.0, range);
	if (range > pageSize)
		return (range - offset >= pageSize) ? offset : range - pageSize;
	return 0.0;
}

bool Scroller::refreshPos(double newPos)
{
	newPos = std::clamp(newPos, 0.0, m_range);

	if (newPos != m_position)
	{
		m_position = balanceOffset(newPos, m_range, m_pageSize);
		refresh();

		return true;
	}

	return false;
}

void Scroller::onMouseDown(MouseEvent& e)
{
	e.setHandled();

	if (e.button != MouseButton::Left) return;
	if (noRange()) return;

	Size box = contentSize();
	if (!box.contains(e.localPos))  return;

	Rect thumb = getThumbBox(box);

	if (thumb.contains(e.localPos))
	{
		m_dragPosition = m_position;
		startDrag(e);
		return;
	}

	if (isHorizontal())
	{
		if (e.localPos.x < thumb.left)
			refreshPosAndNotify(m_position - m_pageSize);
		else
			refreshPosAndNotify(m_position + m_pageSize);
	}
	else
	{
		if (e.localPos.y < thumb.top)
			refreshPosAndNotify(m_position - m_pageSize);
		else
			refreshPosAndNotify(m_position + m_pageSize);
	}

	if (active())
		setTimeout(200, [this]()
			{
				repeatMouseClick();
			});
}

void Scroller::repeatMouseClick()
{
	if (active())
	{
		MouseState mouse = mouseState();
		if (mouse.pressed == MouseButton::Left)
		{
			MouseEvent e;
			e.localPos = mouse.localPos;
			e.windowPos = mouse.window;
			e.button = mouse.pressed;
			onMouseDown(e);
		}
	}
}

void Scroller::onDragMove(const DragEvent& e)
{
	if (noRange()) return;

	Size box = contentSize();
	if (box.empty()) return;

	if (isHorizontal())
		refreshPosAndNotify(m_dragPosition + e.offsetX * (m_range / box.width));
	else
		refreshPosAndNotify(m_dragPosition + e.offsetY * (m_range / box.height));
}


}
