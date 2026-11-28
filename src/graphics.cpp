// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/graphics.h>
#include <algorithm>

namespace ui {

#if 0
virtual int getTextBreakLines(const std::string& text, float maxWidth,
	TextRow* rows, int maxRows) = 0;
virtual int getTextGlyphPositions(const Point& leftTop, const std::string& text,
	GlyphPosition* positions, int maxPositions) = 0;
virtual void getTextMetrics(TextMetrics& tm) = 0;


struct TextMetrics
{
	float ascender;
	float descender;
	float lineHeight;
};

struct TextRow
{
	const char* textStart;
	const char* textEnd;
	const char* nextRow;
	float logicalWidth;
	float actualMinX, actualMaxX;
};
#endif

void Graphics::drawRect(const Rect& rect)
{
	beginPath();
	this->rect(rect);
	fillPath();
	strokePath();
}

void Graphics::strokeRect(const Rect& rect)
{
	beginPath();
	this->rect(rect);
	strokePath();
}

void Graphics::fillRect(const Rect& rect)
{
	beginPath();
	this->rect(rect);
	fillPath();
}

void Graphics::drawRoundRect(const Rect& rect, float radius)
{
	beginPath();
	roundRect(rect, radius);
	fillPath();
	strokePath();
}

void Graphics::drawRoundRect(const Rect& rect, const CornerRadius& cr)
{
	beginPath();
	roundRect(rect, cr);
	fillPath();
	strokePath();
}

void Graphics::strokeRoundRect(const Rect& rect, float radius)
{
	beginPath();
	roundRect(rect, radius);
	strokePath();
}

void Graphics::strokeRoundRect(const Rect& rect, const CornerRadius& cr)
{
	beginPath();
	roundRect(rect, cr);
	strokePath();
}

void Graphics::fillRoundRect(const Rect& rect, float radius)
{
	beginPath();
	roundRect(rect, radius);
	fillPath();
}

void Graphics::fillRoundRect(const Rect& rect, const CornerRadius& cr)
{
	beginPath();
	roundRect(rect, cr);
	fillPath();
}

void Graphics::strokeLine(const Point& start, const Point& end)
{
	beginPath();
	moveTo(start);
	lineTo(end);
	strokePath();
}

void Graphics::drawCircle(const Point& center, float radius)
{
	beginPath();
	circle(center, radius);
	fillPath();
	strokePath();
}

void Graphics::strokeCircle(const Point& center, float radius)
{
	beginPath();
	circle(center, radius);
	strokePath();
}

void Graphics::fillCircle(const Point& center, float radius)
{
	beginPath();
	circle(center, radius);
	fillPath();
}

void Graphics::translate(const Point& p)
{
	translate(p.x, p.y);
}

// BRUSH

Brush::Brush()
{
	m_type = BrushType::NotSet;
	m_amount = 0.f;
}

Brush::Brush(const Color& solidColor)
{
	m_startColor = solidColor;
	m_type = BrushType::Solid;
	m_amount = 0.f;
}

bool Brush::isSet() const
{
	return (m_type != BrushType::NotSet);
}

void Brush::applyAsStroke(Graphics& g, const Size& box) const
{
	applyTo(g, box, true);
}

void Brush::applyAsFill(Graphics& g, const Size& box) const
{
	applyTo(g, box, false);
}

void Brush::applyAsStroke(Graphics& g, const Rect& rect) const
{
	applyTo(g, rect, true);
}

void Brush::applyAsFill(Graphics& g, const Rect& rect) const
{
	applyTo(g, rect, false);
}

void Brush::applyTo(Graphics& g, const Size& box, bool stroke) const
{
	if (!isSet()) return;

	Paint p;

	switch (m_type)
	{
	case BrushType::Solid:
		if (stroke)
			g.setStrokeColor(m_startColor);
		else
			g.setFillColor(m_startColor);
		return;

	case BrushType::Linear:
		p.createLinearGradient(
			Point(box.width * m_start.x, box.height * m_start.y),
			Point(box.width * m_end.x, box.height * m_end.y),
			m_startColor, m_endColor);
		break;

	case BrushType::Radial:
		p.createRadialGradient(
			Point(box.center()), 1, 
			std::max(box.width * 0.67f, box.height * 0.67f),
			m_startColor, m_endColor);
		break;
    default: return;
	}

	if (p.active())
	{
		if (stroke)
			g.setStrokePaint(p);
		else
			g.setFillPaint(p);
	}
}

void Brush::applyTo(Graphics& g, const Rect& rect, bool stroke) const
{
	if (!isSet()) return;

	if (m_type == BrushType::Solid)
	{
		if (stroke)
			g.setStrokeColor(m_startColor);
		else
			g.setFillColor(m_startColor);
		return;
	}

	Paint p;

	switch (m_type)
    {
	case BrushType::Linear:
		p.createLinearGradient(
			Point(rect.left + rect.width() * m_start.x, 
				rect.top + rect.height() * m_start.y),
			Point(rect.left + rect.width() * m_end.x,
				rect.top + rect.height() * m_end.y),
			m_startColor, m_endColor);
		break;
	case BrushType::Radial:
		p.createRadialGradient(rect.center(), 1, 
			std::max(rect.width() / 2.f, rect.height() / 2.f),
			m_startColor, m_endColor);
        break;
    default: return;
	}

	if (p.active())
	{
		if (stroke)
			g.setStrokePaint(p);
		else
			g.setFillPaint(p);
	}
}

Brush Brush::radialGradient(const Color& startColor, const Color& endColor)
{
	Brush b;
	b.m_startColor = startColor;
	b.m_endColor = endColor;
	b.m_type = BrushType::Radial;
	return b;
}

Brush Brush::linearGradient(const Point& start, const Point& end, const Color& startColor, const Color& endColor)
{
	Brush b;
	b.m_start = start;
	b.m_end = end;
	b.m_startColor = startColor;
	b.m_endColor = endColor;
	b.m_type = BrushType::Linear;
	return b;
}

float Graphics::drawText(const Point& p, std::string_view text, const Color& color)
{
	setFillColor(color);
	return drawText(p, text);
}

float CornerRadius::max() const
{
	return std::max({ topLeft, topRight, bottomRight, bottomLeft });
}


}
