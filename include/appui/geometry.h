/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <cmath>
#include <limits>
#include <string>

namespace ui
{
/** Converts degrees to radians. */
float degreeToRadian(float deg);
/** Converts radians to degrees. */
float radianToDegree(float rad);

/** Allows to specify the widget dimensions in pixels or to use special 
	constants for layouts. 
	Constants: 
	- @ref Dim::Expand to take all available width/height;
	- @ref Dim::WrapContent to take as much width/height as widget's content requires.*/
struct Dim
{
	constexpr Dim() {}
	/** Specifies the width or height.
	    @param size width/height in pixels or Expand or WrapContent. */
	constexpr Dim(float size) {	
		if (isValid(size)) m_size = size; }
	/** Take all available width/height which the widget's parent offers. */
	static const Dim Expand;
	/** Take as much width/height as the widget's content requires. */
	static const Dim WrapContent;
	/** Returns true if the dimension is specified as Dim::Expand. */
	bool isExpand() const { return std::isinf(m_size); }
	/** Returns true if the dimension is specified as Dim::WrapContent. */
	bool isWrapContent() const { return std::isnan(m_size); }
	/** Returns true if the dimension is specified in pixels. */
	bool isPixel() const { return isPixel(m_size); }
	/** Returns true if the dimension is initialized. */
	bool isSet() const { return isValid(m_size); }
	/** Returns the value of the dimension. */
	float value() const { return m_size; }
	operator float() const { return m_size; }
	bool operator == (const Dim& d) const { return m_size == d.m_size; }
	/** Converts the value of the dimension to string. */
	std::string toString();
private:
	bool isPixel(float val) const { return !std::isinf(val) && !std::isnan(val) && 
		(val >= 0.f && val <= std::numeric_limits<float>::max()); }
	constexpr bool isValid(float val) const {
		if (val != val) return true; // NaN == WrapContent
		return val == std::numeric_limits<float>::infinity() || val >= 0.f;
	}
	float m_size = -1.f;
};

// GEOMETRY
struct Rect;

/** Represents a x/y point in 2D coordinate space, where coordinates start from 
	the left-top corner (0,0).*/
struct Point
{
	float x; ///< x coordinate
	float y; ///< y coordinate
	/// Creates a point with x and y set to 0.
	constexpr Point() : x(0.f), y(0.f) {}
	/// Creates a point with the specifed x and y coordinates.
	Point(float x, float y) : x(x), y(y) {}
	/** Moves the point. 
	 * @param dx Adds dx to x.
	 * @param dy Adds dy to y.
	 */
	void move(float dx, float dy) { x += dx; y += dy; }
	/** Sets x/y to 0. */
	void setNull() { x = y = 0.f; }
	Point operator -() const { return { -x,-y }; }
	Point operator -(const Point& p) const { return { x - p.x, y - p.y }; }
	Point operator +(const Point& p) const { return { x + p.x, y + p.y }; }
	bool operator ==(const Point& p) const { return x == p.x && y == p.y; }
	Point operator +=(const Point& p) { x += p.x; y += p.y; return *this; }
	Point operator -=(const Point& p) { x -= p.x; y -= p.y; return *this; }
	/** Converts the point into a rectangle. 
	 * @param width Inflates the x by width/2.
	 * @param height Inflated the y by height/2.
	 */
	Rect makeRect(float width, float height);
	static const Point null;
};

/** Represents object dimensions as width/height.*/
struct Size
{
	float width; ///< An object width.
	float height; ///< An object height.
	// construct
	constexpr Size() : width(0.f), height(0.f) {}
	Size(float w, float h) : width(w), height(h) {}
	/** Returns true is width or height are negative. */
	bool empty() const { return (width <= 0 || height <= 0); }
	bool operator==(const Size& o) const { return width == o.width && height == o.height; }
	bool operator!=(const Size& o) const { return !(*this == o); }
	/** Returns the center point. */
	Point center() const { return Point(width / 2.f, height / 2.f); }
	void inflate(float dx, float dy) { width += dx * 2.f; height += dy * 2.f; }
	void deflate(float dx, float dy) { width -= dx * 2.f; height -= dy * 2.f; }
	void clamp(const Size& limits);
	/** Sets width/height to 0. */
	void setNull() { width = height = 0; }
	/** Returns true if the Size contains at least on point of the rectangle. */
	bool intersects(const Rect& r) const;
	/** Returns true if the Size contains the point. */
	bool contains(const Point& p) const { return p.x >= 0 && p.y >= 0 && p.x < width&& p.y < height; }
	/** Returns true if the Size contains another Size. */
	bool contains(const Size& s) const { return width >= s.width && height >= s.height; }
	/** A Size whose width/height are 0.*/
	static const Size null;
    /** Maximum possible size for `float` type.*/
    static Size max();
};

/** Represents an offset rectangle with separate left, top, right, and bottom values. */
struct Offset
{
	/** Constructs an offset with all values set to 0. */
	Offset() : Offset(0, 0, 0, 0) {}

	/** Constructs an offset with explicit left, top, right, and bottom values.
		@param left Left offset.
		@param top Top offset.
		@param right Right offset.
		@param bottom Bottom offset.*/
	Offset(float left, float top, float right, float bottom)
		: left(left), top(top), right(right), bottom(bottom) {}

	/** Constructs an offset with all values set to the same scalar.
		@param all The value for left, top, right, and bottom.*/
	Offset(float all) : Offset(all, all, all, all) {}

	/** Constructs an offset with symmetric horizontal and vertical values.
		@param horizontal Horizontal offset (left and right).
		@param vertical Vertical offset (top and bottom).*/
	Offset(float horizontal, float vertical)
		: Offset(horizontal, vertical, horizontal, vertical) {}

	/** Inflates the given size by this offset.
		@param size The original size.
		@return The inflated size.*/
	Size inflate(const Size& size) const;

	/** Deflates the given size by this offset.
		@param size The original size.
		@return The deflated size.*/
	Size deflate(const Size& size) const;

	/** Returns the top-left point represented by this offset.
		@return A point at (left, top).*/
	Point leftTop() const { return Point(left, top); }

	/** Returns the total horizontal space covered by this offset (left + right).
		@return left + right.*/
	float horizontalSpace() const { return left + right; }

	/** Returns the total vertical space covered by this offset (top + bottom).
		@return top + bottom.*/
	float verticalSpace() const { return top + bottom; }

	/** Left offset value. */
	float left;

	/** Top offset value. */
	float top;

	/** Right offset value. */
	float right;

	/** Bottom offset value. */
	float bottom;

	/** Normalizes the offset values into a consistent state. */
	void fix();
};


/** Represents a margin with left, top, right, and bottom offsets. */
struct Margin : Offset
{
public:
	/** Inherits constructors from Offset. */
	using Offset::Offset;

	/** Creates a Margin with its left value replaced.
		@param offset New left margin.
		@return A new Margin instance.
	*/
	Margin fromLeft(float offset) { return Margin(offset, top, right, bottom); }

	/** Creates a Margin with its right value replaced.
		@param offset New right margin.
		@return A new Margin instance.
	*/
	Margin fromRight(float offset) { return Margin(left, top, offset, bottom); }

	/** Creates a Margin with its top value replaced.
		@param offset New top margin.
		@return A new Margin instance.
	*/
	Margin fromTop(float offset) { return Margin(left, offset, right, bottom); }

	/** Creates a Margin with its bottom value replaced.
		@param offset New bottom margin.
		@return A new Margin instance.
	*/
	Margin fromBottom(float offset) { return Margin(left, top, right, offset); }
};

/** Represents padding with left, top, right, and bottom offsets. */
struct Padding : Offset
{
public:
	/** Inherits constructors from Offset. */
	using Offset::Offset;
};

/** Represents a rectangle in 2D coordinate space, where coordinates start from the left-top corner (0,0). */
struct Rect
{
	/** Left coordinate. */
	float left;
	/** Top coordinate. */
	float top;
	/** Right coordinate. */
	float right;
	/** Bottom coordinate. */
	float bottom;
	/** Constructs a rectangle with all coordinates set to 0. */
	constexpr Rect() : left(0.f), top(0.f), right(0.f), bottom(0.f) {}
	/** Constructs a rectangle from top-left position and size values.
		@param left Left coordinate.
		@param top Top coordinate.
		@param width Rectangle width (right - left).
		@param height Rectangle height (bottom - top).
	*/
	Rect(float left, float top, float width, float height) : left(left), top(top), right(left + width), bottom(top + height) {}
	/** Constructs a rectangle from top-left position and size.
		@param left Left coordinate.
		@param top Top coordinate.
		@param size Rectangle size.
	*/
	Rect(float left, float top, const Size& size) : Rect(left, top, size.width, size.height) {}    
	/** Constructs a rectangle starting at (0,0) with the given size.
		@param size Rectangle size.
	*/
	Rect(const Size& size) : Rect(0, 0, size.width, size.height) {}
	/** Constructs a square/rect position from a point by setting left=right and top=bottom to the point coordinates.
		@param p Point used as both the left-right and top-bottom coordinates.
	*/
	Rect(const Point& p) { left = right = p.x; top = bottom = p.y; }
	/** Constructs a rectangle from a top-left point and size.
		@param leftTop Top-left point.
		@param size Rectangle size.
	*/
	Rect(const Point& leftTop, const Size& size) : Rect(leftTop.x, leftTop.y, size) {}
    /** Constructs a rectangle from top-left position and size values.
        @param leftTop Top-left point.
        @param width Rectangle width (right - left).
        @param height Rectangle height (bottom - top).
    */
    Rect(const Point& leftTop, float width, float height) : Rect(leftTop, Size(width, height)) {}
	
	/** Moves the rectangle by the given deltas. */
	void move(float deltaX, float deltaY) { left += deltaX; right += deltaX; top += deltaY; bottom += deltaY; }

	/** Moves the rectangle so its top-left corner becomes the given point. */
	void moveToPoint(float newX, float newY)
	{
		right += newX - left; bottom += newY - top;
		left = newX; top = newY;
	}

	/** Moves the rectangle so its top-left corner becomes the given point. */
	void moveToPoint(const Point& p) { moveToPoint(p.x, p.y); }

	/** Returns the rectangle width (right - left). */
	float width() const { return right - left; }

	/** Returns the rectangle height (bottom - top). */
	float height() const { return bottom - top; }

	/** Returns the rectangle size as (width, height). */
	Size size() const { return { width(), height() }; }

	/** Returns the top-left corner as a point (left, top). */
	Point leftTop() const { return Point(left, top); }

	/** Returns the top-center point as (left + width()/2, top). */
	Point centerTop() const { return Point(left + width() / 2.f, top); }

	/** Returns the top-right corner as a point (right, top). */
	Point rightTop() const { return Point(right, top); }

	/** Returns the left-center point as (left, top + height()/2). */
	Point leftCenter() const { return Point(left, top + height() / 2.f); }

	/** Returns the center point as (left + width()/2, top + height()/2). */
	Point center() const { return Point(left + width() / 2.f, top + height() / 2.f); }

	/** Returns the right-center point as (right, top + height()/2). */
	Point rightCenter() const { return Point(right, top + height() / 2.f); }

	/** Returns the bottom-left corner as a point (left, bottom). */
	Point leftBottom() const { return Point(left, bottom); }

	/** Returns the bottom-center point as (left + width()/2, bottom). */
	Point centerBottom() const { return Point(left + width() / 2.f, bottom); }

	/** Returns the bottom-right corner as a point (right, bottom). */
	Point rightBottom() const { return Point(right, bottom); }

	/** Inflates the rectangle by the given amounts. */
	void inflate(float x, float y);

	/** Deflates the rectangle by the given amounts. */
	void deflate(float x, float y);

	/** Inflates the rectangle by the given offsets. */
	void inflate(const Offset& offs);

	/** Deflates the rectangle by the given offsets. */
	void deflate(const Offset& offs);

	/** Sets all sides to zero, producing an empty rectangle. */
	void setNull() { left = top = right = bottom = 0; }

	/** Sets the rectangle using top-left coordinates and size.
		@param x Left coordinate.
		@param y Top coordinate.
		@param width Rectangle width (right - left).
		@param height Rectangle height (bottom - top).
	*/
	void set(float x, float y, float width, float height)
	{
		this->left = x; this->top = y; this->right = x + width; this->bottom = y + height;
	}

	/** Sets the rectangle using a top-left point and size.
		@param leftTop Top-left point.
		@param size Rectangle size.
	*/
	void set(const Point& leftTop, const Size& size)
	{
		this->left = leftTop.x; this->top = leftTop.y; right = left + size.width; bottom = top + size.height;
	}

	/** Returns whether the point is inside the rectangle. */
	bool contains(const Point& p)
	{
		return p.x >= left && p.x < right && p.y >= top && p.y < bottom;
	}

	/** Returns whether the rectangle is empty. */
	bool empty()
	{
		return left >= right || top >= bottom;
	}

	/** Computes the intersection of this rectangle with another rectangle.
		@param r Other rectangle.
		@return Intersection rectangle.
	*/
	Rect intersect(const Rect& r) const;

	bool intersects(const Rect& r) {
		return !(left + width() <= r.left || r.left + r.width() <= left ||
			top + height() <= r.top || r.top + r.height() <= top);
	}

	/** A rectangle whose members are all 0. */
	static const Rect null;
};

/// Represents a line segment defined by a start point and an end point.
struct LineSegment
{
	/// Segment start point. 
	Point	start;
	/// Segment end point.
	Point	end;
	/// Returns the minimal bounding rectangle covering the segment endpoints.
	Rect	boundBox() const;
	/// Returns the Euclidean length of the segment.
	float	length() const;
};

/** Represents size constraints with minimum and maximum width/height. */
class Constraints
{
public:
	/** Constructs constraints with default values. */
	Constraints();

	/** Constructs constraints with minimum width and height (no explicit maximum). */
	Constraints(float minWidth, float minHeight);

	/** Constructs constraints with minimum and maximum width/height. */
	Constraints(float minWidth, float minHeight, float maxWidth, float maxHeight);

	/** Clamps the given size to fit within these constraints.
		@param size Input size.
		@return Clamped size.
	*/
	Size clamp(const Size& size) const;

	/** Clamps the given width to fit within these constraints.
		@param width Input width.
		@return Clamped width.
	*/
	float clampWidth(float width) const;

	/** Clamps the given height to fit within these constraints.
		@param height Input height.
		@return Clamped height.
	*/
	float clampHeight(float height) const;

	/** Sets the minimum width constraint.
		@param val New minimum width.
		@return Reference to this constraints object.
	*/
	Constraints& minWidth(float val);

	/** Sets the maximum width constraint.
		@param val New maximum width.
		@return Reference to this constraints object.
	*/
	Constraints& maxWidth(float val);

	/** Sets the minimum height constraint.
		@param val New minimum height.
		@return Reference to this constraints object.
	*/
	Constraints& minHeight(float val);

	/** Sets the maximum height constraint.
		@param val New maximum height.
		@return Reference to this constraints object.
	*/
	Constraints& maxHeight(float val);

	/** Returns the minimum width constraint. */
	float minWidth() const { return m_minWidth; }

	/** Returns the maximum width constraint. */
	float maxWidth() const { return m_maxWidth; }

	/** Returns the minimum height constraint. */
	float minHeight() const { return m_minHeight; };

	/** Returns the maximum height constraint. */
	float maxHeight() const { return m_maxHeight; };

private:
	void set(float minWidth, float minHeight, float maxWidth, float maxHeight);
	float m_minWidth;
	float m_maxWidth;
	float m_minHeight;
	float m_maxHeight;
};

}
