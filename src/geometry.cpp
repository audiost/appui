// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <cmath>
#include <appui/geometry.h>

using namespace std;

namespace ui
{

constexpr Point Point::null = Point();
constexpr Size Size::null = Size();
constexpr Rect Rect::null = Rect();

void Rect::inflate(float ox, float oy)
{
	left -= ox;
	right += ox;
	top -= oy;
	bottom += oy;
}

void Rect::deflate(float ox, float oy)
{
	left += ox;
	right -= ox;
	top += oy;
	bottom -= oy;
}

void Rect::inflate(const Offset& offs)
{
	left -= offs.left;
	right += offs.right;
	top -= offs.top;
	bottom += offs.bottom;
}

void Rect::deflate(const Offset& offs)
{
	left += offs.left;
	right -= offs.right;
	top += offs.top;
	bottom -= offs.bottom;
}

Rect Rect::intersect(const Rect& r2) const
{
	float x1 = std::max(left, r2.left);
	float y1 = std::max(top, r2.top);
	float x2 = std::min(left + width(), r2.left + r2.width());
	float y2 = std::min(top + height(), r2.top + r2.height());

	// Check if there is an intersection
	if (x1 < x2 && y1 < y2) {
		return Rect(x1, y1, x2 - x1, y2 - y1);
	}

	return Rect::null;
}

// CONSTRAINTS

using limits = std::numeric_limits<float>;

Constraints::Constraints() :
	Constraints(0.f, 0.f, limits::max(), limits::max()) {}

Constraints::Constraints(float minWidth, float minHeight)
{
	set(minWidth, minHeight, limits::max(), limits::max());
}

Constraints::Constraints(float minWidth, float minHeight, float maxWidth, float maxHeight)
{
	set(minWidth, minHeight, maxWidth, maxHeight);
}

Constraints& Constraints::minHeight(float val)
{
	set(m_minWidth, val, m_maxWidth, m_maxHeight);
	return *this;
}

Constraints& Constraints::maxHeight(float val)
{
	set(m_minWidth, m_minHeight, m_maxWidth, val);
	return *this;
}

Constraints& Constraints::minWidth(float val)
{
	set(val, m_minHeight, m_maxWidth, m_maxHeight);
	return *this;
}

Constraints& Constraints::maxWidth(float val)
{
	set(m_minWidth, m_minHeight, val, m_maxHeight);
	return *this;
}

Size Constraints::clamp(const Size& size) const
{
	Size result;
	result.width = clampWidth(size.width);
	result.height = clampHeight(size.height);
	return result;
}

float Constraints::clampWidth(float width) const
{
	return std::clamp(width, m_minWidth, m_maxWidth);
}

float Constraints::clampHeight(float height) const
{
	return std::clamp(height, m_minHeight, m_maxHeight);
}

void Constraints::set(float minW, float minH, float maxW, float maxH)
{
	m_maxWidth = std::clamp(maxW, 0.f, limits::max());
	m_minWidth = std::clamp(minW, 0.f, m_maxWidth);
	m_maxHeight = std::clamp(maxH, 0.f, limits::max());
	m_minHeight = std::clamp(minH, 0.f, m_maxHeight);
}

// OFFSET

void Offset::fix()
{
	if (left < 0.f) left = 0;
	if (top < 0.f) top = 0;
	if (right < 0.f) right = 0;
	if (bottom < 0.f) bottom = 0;
}

Size Offset::inflate(const Size& size) const
{
	return Size(size.width + left + right, size.height + top + bottom);
}

Size Offset::deflate(const Size& size) const
{
	return Size(size.width - left - right, size.height - top - bottom);
}


Rect LineSegment::boundBox() const
{
	Rect r;
	r.left = std::min(start.x, end.x);
	r.top = std::min(start.y, end.y);
	r.right = std::max(start.x, end.x);
	r.bottom = std::max(start.y, end.y);
	return r;
}

float LineSegment::length() const
{
	float dx = end.x - start.x;
	float dy = end.y - start.y;
	return std::sqrt(dx * dx + dy * dy);
}

Rect Point::makeRect(float width, float height)
{
	Rect r(*this); r.inflate(width, height); return r;
}

void Size::clamp(const Size& limits)
{
	if (limits.width > 0)
		width = std::clamp(width, 0.f, limits.width);
	if (limits.height > 0)
		height = std::clamp(height, 0.f, limits.height);
}

bool Size::intersects(const Rect& r) const
{
	return contains(r.leftTop()) || contains(r.leftBottom())
		|| contains(r.rightTop()) || contains(r.rightBottom());
}

Size Size::max()
{
    return { std::numeric_limits<float>::max(), std::numeric_limits<float>::max() };
}

// Dim

using limits = std::numeric_limits<float>;

constexpr Dim Dim::Expand = Dim(limits::infinity());
constexpr Dim Dim::WrapContent = Dim(limits::quiet_NaN());

std::string Dim::toString()
{
	if (isExpand()) return "Expand";
	if (isWrapContent()) return "WrapContent";
	if (!isSet()) return "NotSet";
	return to_string(m_size);
}

}
