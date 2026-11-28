// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <appui/knob.h>
#include <appui/spacer.h>
#include <appui/inner.h>
#include "mix.h"

using namespace std;

#define MIN_KNOB_SIZE 8.f

namespace ui
{

Knob::Knob(double min, double max)
{
	construct(Theme::current().Knob);
	range(min, max);
}

Knob::Knob(double min, double max, const KnobStyle& style)
{
	construct(style);
	range(min, max);
}

Knob::Knob(double min, double max, double wheelStep)
{
	construct(Theme::current().Knob);
	range(min, max, wheelStep);
}

Knob::Knob(double min, double max, double wheelStep, const KnobStyle& style)
{
	construct(style);
	range(min, max, wheelStep);
}

void Knob::construct(const KnobStyle& style)
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	size(MIN_KNOB_SIZE);
	m_trackWidth = 2;
	m_knobBorderWidth = 1;
	m_min = 0;
	m_max = 10;
	setBoundValue(0);
	applyStyle(style);
}

Knob& Knob::range(double min, double max)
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

Knob& Knob::range(double min, double max, double wheelStep)
{
	range(min, max);
	if (wheelStep > 0) m_wheelStep = wheelStep;
	return *this;
}

Knob& Knob::value(double value)
{
	updateValue(value);
	return *this;
}

double Knob::value()
{
	return std::clamp(getBoundValue(), m_min, m_max);
}

Knob& Knob::sensitivity(float value)
{
	if (value > 0)
		m_sens = value;
	return *this;
}

Knob& Knob::trackColor(const Color& color)
{
	m_trackColor = color;
	refresh();
	return *this;
}

Knob& Knob::trackFillColor(const Color& color)
{
	m_trackFillColor = color;
	refresh();
	return *this;
}

Knob& Knob::trackWidth(float width)
{
	if (width >= 0)
	{
		m_trackWidth = width;
		refresh();
	}
	return *this;
}

Knob& Knob::size(float size)
{
	if (size >= MIN_KNOB_SIZE)
	{
		m_knobSize = size;
		refresh();
	}
	return *this;
}

Knob& Knob::knobBrush(const Brush& brush)
{
	m_knobBrush = brush;
	refresh();
	return *this;
}

Knob& Knob::knobBorderWidth(float width)
{
	if (width >= 0)
	{
		m_knobBorderWidth = width;
		refresh();
	}
	return *this;
}

Knob& Knob::knobBorderColor(const Color& color)
{
	m_knobBorderColor = color;
	refresh();
	return *this;
}

Knob& Knob::hoveredBrush(const Brush& brush)
{
	m_knobHoverBrush = brush;
	refresh();
	return *this;
}

Knob& Knob::onChange(std::function<void(double value)> func)
{
	m_onChange = func;
	return *this;
}

void Knob::applyStyle(const KnobStyle& style)
{
	super::applyStyle(style);
	trackColor(style.trackColor);
	trackFillColor(style.trackFillColor);
	trackWidth(style.trackWidth);
	sensitivity(style.sensitivity);
	size(style.knobSize);
	knobBrush(style.knobBrush);
	knobBorderWidth(style.knobBorderWidth);
	knobBorderColor(style.knobBorderColor);
	hoveredBrush(style.hoveredBrush);
}

Size Knob::desiredContentSize(TextInfo & info, const LayoutArgs& args)
{
	return { m_knobSize, m_knobSize };
}

Point getPointOnCircle(const Point& center, float radius, float angle)
{
	float x = center.x + radius * cos(angle);
	float y = center.y + radius * sin(angle);
	return Point(x, y);
}

void Knob::renderContent(Graphics& g, const Size& contentSize)
{
	g.save();

	Point center = contentSize.center();
	float knobRadius = m_knobSize / 2.f;
	float valueAngle = valueToRadians();

	// knob
	Rect knobBox(center);
	knobBox.inflate(knobRadius, knobRadius);

	if (enabled())
	{
		if (m_isHover && m_knobHoverBrush.isSet())
			m_knobHoverBrush.applyAsFill(g, knobBox);
		else
			m_knobBrush.applyAsFill(g, knobBox);
	}
	else
	{
		g.setFillColor(disabledColor()); // disabled
	}

	g.fillCircle(center, knobRadius - m_trackWidth);

	if (m_knobBorderWidth > 0)
	{
		g.setStrokeWidth(m_knobBorderWidth);
		g.setStrokeColor(m_knobBorderColor);
		g.strokeCircle(center, knobRadius - m_trackWidth - m_knobBorderWidth / 2.f);
	}

	// unfilled track
	g.setStrokeWidth(m_trackWidth / 2.f);
	g.setStrokeColor(m_trackColor);
	g.beginPath();
	g.arc(center, knobRadius - m_trackWidth * (3.f / 4.f),
		degreeToRadian(120), degreeToRadian(60));
	g.strokePath();

	// filled track
	g.setStrokeWidth(m_trackWidth);
	g.setStrokeColor(m_trackFillColor);
	g.beginPath();
	g.arc(center, knobRadius - m_trackWidth / 2.f,
		degreeToRadian(120), valueAngle);
	g.strokePath();

	// pointer
	g.setStrokeWidth((m_trackWidth / 4.f < 1.f) ? 1.f : m_trackWidth / 2.f);
	g.strokeLine(center, getPointOnCircle(center, knobRadius, valueAngle));

	g.restore();
}

float Knob::valueToRadians()
{
	double angle = 120 + 300.0 * ((value() - m_min) / (m_max - m_min));

	return degreeToRadian((float)angle);
}

void Knob::onMouseDown(MouseEvent& e)
{
	e.setHandled();
	if (e.button != MouseButton::Left) return;

	m_dragValue = value();
	startDrag(e);
}

void Knob::updateValueAndNotify(double val)
{
	if (val != value())
	{
		val = std::clamp(val, m_min, m_max);
		if (setBoundValue(val))
		{
			refresh();
			raiseOnChange(val);
		}
	}
}

void Knob::updateValue(double val)
{
    if (val != value())
    {
        val = std::clamp(val, m_min, m_max);
        if (setBoundValue(val))
        {
            refresh();
        }
    }
}

void Knob::raiseOnChange(double value)
{
	if (!active()) return;
	if (!m_onChange) return; 

	LOCK_CALL(m_eventCall);	
	m_onChange(value);
}

void Knob::onMouseEnter()
{
	if (m_knobHoverBrush.isSet())
	{
		m_isHover = true;
		refresh();
	}
}

void Knob::onMouseLeave()
{
	m_isHover = false;
	refresh();
}

void Knob::onMouseWheel(MouseEvent& e)
{
	e.setHandled();

	double step = calcStep();
	
	updateValueAndNotify(
		-e.scrollY < 0 ? // minus for natural scrolling
		value() - step :
		value() + step);
}

void Knob::onDragMove(const DragEvent& e)
{
	double offset = -e.offsetY;
	double value = 0;

	if (offset < 0)
		value = m_dragValue - abs(offset) * (m_max - m_min) / 300.0 * m_sens;
	else
		value = m_dragValue + abs(offset) * (m_max - m_min) / 300.0 * m_sens;

	if (m_wheelStep > 0 && fmod(abs(m_wheelStep), 1.0) == 0.0)
		value = round(value);

	updateValueAndNotify(value);
}

void Knob::onInit()
{
	super::onInit();
	initBinding();
}

void Knob::onBoundValueChange()
{
	refresh();
}

bool Knob::isFocusable(FocusReason) const
{
	return true;
}

void Knob::onKeyDown(KeyEvent& e)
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

double Knob::calcStep() {
	return m_wheelStep == 0 ? (m_max - m_min) / 100.0 :	m_wheelStep;
}


}
