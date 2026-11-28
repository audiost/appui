// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <utility>
#include <appui/progress.h>
#include <appui/utf.h>

using namespace std;

#define MIN_WIDTH 50.f
#define MIN_HEIGHT 10.f
#define DEF_CIRCULAR_SIZE 30.f

namespace ui
{

Progress::Progress(double max, ProgressType type) : Progress::Progress(type)
{
	if (max > 0)
		m_max = max;
}

Progress::Progress(ProgressType type) : Progress(type, 
	!isLinearType(type) ? Theme::current().CircularProgress :
	Theme::current().LinearProgress)
{}

Progress::Progress(ProgressType type, const ProgressStyle& style)
{
	m_type = type;
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	applyStyle(style);
	m_text.align(HAlign::Center, VAlign::Center);
}

Progress& Progress::maximum(double max)
{
	if (max > 0)
	{
		m_max = max;
		updateValue(m_value);
		refresh();
	}
	return *this;
}

Progress& Progress::value(double value)
{
	updateValue(value);
	return *this;
}

double Progress::value()
{
	return m_value;
}

Progress& Progress::foreground(const Brush& brush)
{
	m_foreground = brush;
	refresh();
	return *this;
}

Progress& Progress::circleWidth(float width)
{
	if (width > 0)
	{
		m_circleWidth = width;
		refresh();
	}
	return *this;
}

Progress& Progress::showPercentage(bool value)
{
	m_showPercentage = value;
	refresh();
	return *this;
}


void Progress::applyStyle(const ProgressStyle& style)
{
	super::applyStyle(style);
	foreground(style.foreground);
	circleWidth(style.circleWidth);
	m_text.applyStyle(style);
}

float Progress::normValue()
{
	if (m_max == 0) return 0.f;
	return (float)(m_value / m_max);
}

bool Progress::isLinearType(ProgressType type) { 
	return type == ProgressType::Linear || type == ProgressType::LinearInfinite;
}

Size Progress::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	if (isLinear())
	{
		if (m_showPercentage && !isInfinite())
		{
			Size textSize = m_text.labelSize(info, "%100%");
			return Size(std::max(MIN_WIDTH, textSize.width), textSize.height);
		}
		else
		{
			return Size(MIN_WIDTH, MIN_HEIGHT);
		}
	}
	else
	{
		if (m_showPercentage && !isInfinite())
		{
			Size textSize = m_text.labelSize(info, "%100%");
			float size = std::max(textSize.width, textSize.height);
			size += (m_circleWidth * 2.f);
			return Size(size, size);
		}
		else
		{
			float size = (DEF_CIRCULAR_SIZE < m_circleWidth * 2.f) ?
				m_circleWidth * 2.f : DEF_CIRCULAR_SIZE;
			return Size(size, size);
		}
	}
}

void Progress::onInit()
{
	super::onInit();
	if (isInfinite())
	{
		m_value = isLinear() ? -10000 : 0;
		m_timerId = setInterval(m_timeoutMs, [this]() {
			nextStepInfinite();
			});
	}
}

void Progress::renderContent(Graphics& g, const Size& contentSize)
{
	if (!isInfinite())
	{
		if (isLinear())
		{
			m_foreground.applyAsFill(g, contentSize);
			float width = contentSize.width * normValue();
			if (width > 0)
				g.fillRoundRect(Rect(0, 0, width, contentSize.height), cornerRadius());
			renderPercentage(g, contentSize);
		}
		else
		{
			float radius = std::min(contentSize.width / 2.f, contentSize.height / 2.f) -
				m_circleWidth;

			// background
			m_background.applyAsStroke(g, contentSize);
			g.setStrokeWidth(m_circleWidth);
			g.strokeCircle(contentSize.center(), radius);

			// progress
			m_foreground.applyAsStroke(g, contentSize);
			g.setStrokeWidth(m_circleWidth);

			float deg = 360.f * normValue() - 90;

			g.setLineCap(LineCap::Round);
			g.beginPath();
			g.arc(contentSize.center(), radius, degreeToRadian(-90), degreeToRadian(deg));
			g.strokePath();
			g.setLineCap(LineCap::Butt);

			renderPercentage(g, contentSize);
		}
	}
	else // infinite
	{
		if (isLinear())
		{
			m_foreground.applyAsFill(g, contentSize);
			float width = std::max(contentSize.width / 5.f, 10.f);
			if (m_value >= contentSize.width)
				m_value = -width;
			else if (m_value + width < 0)
				m_value = -width;
			g.fillRoundRect(Rect((float)m_value, 0, width, contentSize.height),
				cornerRadius());
		}
		else
		{
			float radius = std::min(contentSize.width / 2.f, contentSize.height / 2.f)
				- m_circleWidth;

			// background
			m_background.applyAsStroke(g, contentSize);
			g.setStrokeWidth(m_circleWidth);
			g.strokeCircle(contentSize.center(), radius);

			// foreground
			m_foreground.applyAsStroke(g, contentSize);
			g.setStrokeWidth(m_circleWidth);

			g.setLineCap(LineCap::Round);
			g.beginPath();
			g.arc(contentSize.center(), radius,
				degreeToRadian((float)m_value), degreeToRadian((float)m_value + 200));
			g.strokePath();
			g.setLineCap(LineCap::Butt);
		}
	}
}

void Progress::render(Graphics& g)
{
	if (!isLinear())
	{
		m_background = background();
		background(Color::Transparent);
		super::render(g);
		background(m_background);
	}
	else
		super::render(g);
}

void Progress::renderPercentage(Graphics& g, const Size& contentSize)
{
	if (m_showPercentage)
	{
		string perc = to_string(int(normValue() * 100.f));
		perc.append("%");
		m_text.drawLabel(g, contentSize.center(), perc);
	}
}

void Progress::nextStepInfinite()
{
	if (isLinear())
		m_value += 1;
	else
	{
		if (m_value >= 360)
			m_value = 0;
		m_value += 7;
	}
	refresh();
}

void Progress::updateValue(double value)
{
	if (isInfinite()) return;

	value = std::clamp(value, 0.0, m_max);

	if (value != m_value)
	{
		m_value = value;
		refresh();
	}
}

}
