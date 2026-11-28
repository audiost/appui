// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <appui/slider.h>
#include "mix.h"

using namespace std;

#define MIN_THUMB_SIZE 2.f

namespace ui
{

Slider::Slider(Orientation type)
{
	construct(type, Theme::current().Slider);
}

Slider::Slider(Orientation type, const SliderStyle& style)
{
	construct(type, style);
}

Slider::Slider(double min, double max, double wheelStep, Orientation type)
{
	construct(type, Theme::current().Slider);
	range(min, max, wheelStep);
}

void Slider::construct(Orientation type, const SliderStyle& style)
{
	m_type = type;
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	m_thumbSize = { MIN_THUMB_SIZE, MIN_THUMB_SIZE };
	m_thumbCorner = 0;
	m_trackWidth = 3;
	m_thumbBorderWidth = 1;
	m_min = 0;
	m_max = 10;
	setBoundValue(0);
	applyStyle(style);
}

Slider& Slider::range(double min, double max)
{
	if (min < max)
	{
		m_min = min;
		m_max = max;
		setBoundValue(m_min);
		refresh();
	}
	return *this;
}

Slider& Slider::range(double min, double max, double wheelStep)
{
	range(min, max);
	if (wheelStep > 0) m_wheelStep = wheelStep;
	return *this;
}

Slider& Slider::value(double value)
{
	updateValue(value);
	return *this;
}

double Slider::value()
{
	return std::clamp(getBoundValue(), m_min, m_max);
}

Slider& Slider::trackBrush(const Brush& brush)
{
	m_trackBr = brush;
	refresh();
	return *this;
}

Slider& Slider::trackFillBrush(const Brush& brush)
{
	m_trackFillBr = brush;
	refresh();
	return *this;
}

Slider& Slider::trackWidth(float width)
{
	if (width > 0) m_trackWidth = width;
	refresh();
	return *this;
}

Slider& Slider::thumbSize(const Size& size)
{
	if (size.width > size.height)
	{
		if (isHorizontal())
		{
			m_thumbSize.width = std::max(size.height, MIN_THUMB_SIZE);
			m_thumbSize.height = std::max(size.width, MIN_THUMB_SIZE);
		}
		else
		{
			m_thumbSize.width = std::max(size.width, MIN_THUMB_SIZE);
			m_thumbSize.height = std::max(size.height, MIN_THUMB_SIZE);
		}
	}
	else
	{
		if (isHorizontal())
		{
			m_thumbSize.width = std::max(size.width, MIN_THUMB_SIZE);
			m_thumbSize.height = std::max(size.height, MIN_THUMB_SIZE);
		}
		else
		{
			m_thumbSize.width = std::max(size.height, MIN_THUMB_SIZE);
			m_thumbSize.height = std::max(size.width, MIN_THUMB_SIZE);
		}
	}

	refresh();
	return *this;
}

Slider& Slider::thumbBrush(const Brush& brush)
{
	m_thumbBr = brush;
	refresh();
	return *this;
}

Slider& Slider::thumbBorderWidth(float width)
{
	if (width >= 0)
	{
		m_thumbBorderWidth = width;
		refresh();
	}
	return *this;
}

Slider& Slider::thumbCornerRadius(float radius)
{
	if (radius >= 0)
	{
		m_thumbCorner = radius;
		refresh();
	}
	return *this;
}

Slider& Slider::thumbBorderBrush(const Brush& brush)
{
	m_thumbBorderBr = brush;
	refresh();
	return *this;
}

Slider& Slider::hoveredBrush(const Brush& br)
{
	m_hoverBr = br;
	refresh();
	return *this;
}

Slider& Slider::onChange(std::function<void(double value)> func)
{
	m_onChange = func;
	return *this;
}

void Slider::applyStyle(const SliderStyle& style)
{
	super::applyStyle(style);
	trackBrush(style.trackBrush);
	trackFillBrush(style.trackFillBrush);
	trackWidth(style.trackWidth);
	thumbSize(style.thumbSize);
	thumbBrush(style.thumbBrush);
	thumbBorderWidth(style.thumbBorderWidth);
	thumbCornerRadius(style.thumbCornerRadius);
	thumbBorderBrush(style.thumbBorderBrush);
	hoveredBrush(style.hoveredBrush);
}

Size Slider::desiredContentSize(TextInfo & info, const LayoutArgs& args)
{
	Size result;
	if (isHorizontal())
	{
		result.width = m_thumbSize.width + m_thumbSize.width * 3.f;
		result.height = std::max(m_thumbSize.height, m_trackWidth);
	}
	else
	{
		result.height = m_thumbSize.height + m_thumbSize.height * 3.f;
		result.width = std::max(m_thumbSize.width, m_trackWidth);
	}
	return result;
}

LineSegment Slider::getTrack(const Size& contentSize)
{
	LineSegment track;
	if (isHorizontal())
	{
		track.start.x = m_thumbSize.width / 2.f;
		track.start.y = track.end.y = contentSize.height / 2.f;
		track.end.x = contentSize.width - m_thumbSize.width / 2.f;
	}
	else
	{
		track.start.x = track.end.x = contentSize.width / 2.f;
		track.end.y = m_thumbSize.height / 2.f;
		track.start.y = contentSize.height - m_thumbSize.height / 2.f;
	}
	return track;
}

Point Slider::getThumbPos(const LineSegment& track)
{
	float filled = track.length() * (float)((value() - m_min) / (m_max - m_min));
	Point thumbCenter;

	if (isHorizontal())
	{
		thumbCenter = track.start;
		thumbCenter.x += filled;
	}
	else
	{
		thumbCenter = track.start;
		thumbCenter.y -= filled;
	}
	return thumbCenter;
}

void Slider::drawThumb(Graphics& g, const LineSegment& track)
{
	Point thumbPos = getThumbPos(track);

	Rect thumbBox(thumbPos);
	thumbBox.inflate(m_thumbSize.width / 2.f, m_thumbSize.height / 2.f);

	if (enabled())
	{
		if (m_isHover && m_hoverBr.isSet())
			m_hoverBr.applyAsFill(g, thumbBox);
		else
			m_thumbBr.applyAsFill(g, thumbBox);
	}
	else
		g.setFillColor(disabledColor());

	g.fillRoundRect(thumbBox, m_thumbCorner);

	if (m_thumbBorderWidth > 0 && m_thumbBorderBr.isSet())
	{
		thumbBox.deflate(m_thumbBorderWidth / 2.f, m_thumbBorderWidth / 2.f);
		m_thumbBorderBr.applyAsStroke(g, thumbBox);
		g.setLineCap(LineCap::Butt);
		g.setStrokeWidth(m_thumbBorderWidth);
		g.strokeRoundRect(thumbBox, m_thumbCorner);
	}
}

void Slider::drawTrack(Graphics& g, const LineSegment& track)
{
	g.setStrokeWidth(m_trackWidth);
	g.setLineCap(LineCap::Round);

	m_trackBr.applyAsStroke(g, track.boundBox());
	g.strokeLine(track.start, track.end);

	Point thumbPos = getThumbPos(track);
	m_trackFillBr.applyAsStroke(g, track.boundBox());
	g.strokeLine(track.start, thumbPos);

	g.setLineCap(LineCap::Butt);
}

void Slider::renderContent(Graphics& g, const Size& contentSize)
{
	m_track = getTrack(contentSize);
	drawTrack(g, m_track);
	drawThumb(g, m_track);
}

void Slider::onMouseDown(MouseEvent& e)
{
	e.setHandled();
	if (e.button != MouseButton::Left) return;

	updateValueAndNotify(e.localPos);
	startDrag(e);
}

void Slider::updateValueAndNotify(const Point& click)
{
	float pos = 0.f;

	if (isHorizontal())
	{
		pos = clamp(click.x, m_track.start.x, m_track.end.x);
		pos -= m_track.start.x;
	}
	else
	{
		pos = clamp(click.y, m_track.end.y, m_track.start.y);
		pos -= m_track.end.y;
		pos = m_track.length() - pos;
	}

	updateValueAndNotify(m_min + (m_max - m_min) * pos / m_track.length());
}

void Slider::updateValueAndNotify(double val)
{
	if (val != value())
	{
		val = std::clamp(val, m_min, m_max);
	
		setBoundValue(val);
		refresh();
		raiseOnChange();
	}
}


void Slider::raiseOnChange()
{
	if (!m_onChange || !active()) return;
	
	LOCK_CALL(m_eventCall);
	m_onChange(value());
}

void Slider::updateValue(double val)
{
	if (val != value())
	{
		val = std::clamp(val, m_min, m_max);
		setBoundValue(val);
		refresh();
	}
}

void Slider::onMouseEnter()
{
	if (!m_isHover && m_hoverBr.isSet())
	{
		m_isHover = true;
		refresh();
	}
}

void Slider::onMouseLeave()
{
	if (m_isHover)
	{
		m_isHover = false;
		refresh();
	}
}

void Slider::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Up || e.key == Key::Right)
	{
		e.setHandled();
		updateValueAndNotify(value() + calcStep());
	}
	else if (e.key == Key::Down || e.key == Key::Left)
	{
		e.setHandled();
		updateValueAndNotify(value() - calcStep());
	}
}

void Slider::onMouseWheel(MouseEvent& e)
{
	e.setHandled();

	double step = calcStep();

	if (-e.scrollY < 0) // minus for natural scrolling
		updateValueAndNotify(value() - step);
	else
		updateValueAndNotify(value() + step);
}

double Slider::calcStep() {
	return m_wheelStep == 0 ? (m_max - m_min) / 100.0 : m_wheelStep;
}

void Slider::onDragMove(const DragEvent& e)
{
	updateValueAndNotify(e.end);
}

void Slider::onInit()
{
	super::onInit();
	initBinding();
}

void Slider::onBoundValueChange()
{
	refresh();
}

bool Slider::isFocusable(FocusReason reason) const
{
	return true;
}

}
