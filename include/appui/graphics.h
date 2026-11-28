/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <appui/geometry.h>
#include <appui/color.h>

class GraphicsImpl;

namespace ui
{

/** Defines how line segment end caps are rendered. */
enum class LineCap
{
	Butt = 0, 	///< Butt end cap. Default.
	Round = 1,	///< Round end cap. 
	Square = 2	///< Square end cap. 
};

/** Defines how line segment corners are rendered. */
enum class LineJoin
{
	Round = 0,	///< Round join.
	Bevel = 1,	///< Bevel join.
	Miter = 2	///< Miter join. Default.
};

/** Defines whether a shape is filled (solid) or represents a hole. */
enum class Solidity
{
	Solid = 1,	///< Filled shape.
	Hole = 2	///< Hole (cut-out) shape.
};

/** Defines horizontal alignment options. */
enum class HAlign
{
	Left = 1 << 0,		///< Left alignment.
	Center = 1 << 1,	///< Center alignment.
	Right = 1 << 2		///< Right alignment.
};

/** Defines vertical alignment options. */
enum class VAlign
{
	Top = 1 << 3,		///< Top alignment.
	Center = 1 << 4,	///< Center alignment.
	Bottom = 1 << 5		///< Bottom alignment.
};

/** Provides font identifiers. */
struct Font
{
	/// Font name/identifier for Regular.
	static constexpr const char* Regular = "R";
	/// Font name/identifier for Bold.
	static constexpr const char* Bold = "B";
	/// Font name/identifier for Light.
	static constexpr const char* Light = "L";
	/// Font name/identifier for Italic.
	static constexpr const char* Italic = "I";
	/// Font name/identifier for Monospaced.
	static constexpr const char* Mono = "M";
	/// Font name/identifier for icons.
	static constexpr const char* Icons = "@";
};

/** Represents glyph positioning metrics. */
struct GlyphPos
{
	/// Position of the glyph in the input string.
	const char* pos;
	/// The x-coordinate of the logical glyph position.
	float logX;
	/// Minimum X bound.
	float minX;
	/// Maximum X bound.
	float maxX;
};

/// Represents a bitmap resource.
class Bitmap
{
public:
	/// Move-constructs a bitmap.
	Bitmap(Bitmap&& other) noexcept;
	/// Move-assigns a bitmap.
	Bitmap& operator =(Bitmap&& other) noexcept;
	/// Destroys the bitmap and releases any owned resource.
	~Bitmap();
	/// Returns the bitmap size.
	Size size();
	/// Copy construction is not supported.
	Bitmap(const Bitmap&) = delete;
	/// Constructs an empty, non-initialized bitmap.
	Bitmap() {}
	/// Returns whether the bitmap has no initialized resource.
	bool empty() { return !isInited(); }
	/// Disposes of the bitmap resources.
	void dispose();
	/// Checks whether the bitmap is initialized.
	operator bool() { return isInited(); }
private:
	Bitmap(int id, void* ctx);
	int id() const { return m_image; }
	bool isInited() const { return m_image != 0 && m_ctx; }
	int m_image = 0;
	void* m_ctx = nullptr;
    friend class ::GraphicsImpl;
	friend struct Paint;
};

/// Provides drawing paint configuration and gradient/pattern creation.
struct Paint
{
	/// Creates a linear gradient shader from start/end points and colors.
	/// - Gradient from left to right: start(0,0) end(1,0)
	/// - Gradient from right to end: start(1,0) end(0,0)
	/// - Gradient from top to bottom: start(0,0) end(0,1)
	/// - Gradient from bottom to top: start(0,1) end(0,0)
	/// - Gradient from left-top to right-bottom: start(0,0) end(1,1)
	/// @param start Gradient start point.
	/// @param end Gradient end point.
	/// @param startColor Color at the start point.
	/// @param endColor Color at the end point.
	void createLinearGradient(const Point& start, const Point& end,
		const Color& startColor, const Color& endColor);

	/// Creates a box gradient shader with rounded corners and inner/outer colors.
	/// @param leftTop Top-left point of the box.
	/// @param size Box size.
	/// @param cornerRadius Corner radius.
	/// @param feather Feather amount.
	/// @param innerColor Color used in the inner region.
	/// @param outerColor Color used in the outer region.
	void createBoxGradient(const Point& leftTop, const Size& size,
		float cornerRadius, float feather,
		const Color& innerColor, const Color& outerColor);

	/// Creates a radial gradient shader centered at a point with inner/outer radii and colors.
	/// @param center Gradient center point.
	/// @param innerRadius Radius for the inner color region.
	/// @param outerRadius Radius for the outer color region.
	/// @param startColor Color at the inner radius.
	/// @param endColor Color at the outer radius.
	void createRadialGradient(const Point& center,
		float innerRadius, float outerRadius,
		const Color& startColor, const Color& endColor);

	/// Creates a pattern shader from a bitmap mapped to a rectangle with optional opacity.
	/// @param bitmap Source bitmap.
	/// @param leftTop Top-left point where the pattern mapping starts.
	/// @param size Mapping size.
	/// @param opacity Pattern opacity multiplier.
	void createPattern(const Bitmap& bitmap, const Point& leftTop,
		const Size& size, float opacity = 1.f);

	/// Returns whether this paint has been initialized.
    bool active() const { return isInitialized; }
private:
	unsigned char m_buf[84];
	bool isInitialized = false;
    friend class ::GraphicsImpl;
};

/// Provides an interface for configuring and measuring text rendering.
class TextInfo
{
public:
	/// Sets the font name/identifier to use for rendering.
	/// @param fontName Font name/identifier.
	virtual void setFontName(std::string_view fontName) = 0;

	/// Sets the font size to use for rendering.
	/// @param size Font size.
	virtual void setFontSize(float size) = 0;

	/// Sets text horizontal and vertical alignment.
	/// @param halign Horizontal alignment.
	/// @param valign Vertical alignment.
	virtual void setTextAlign(HAlign halign, VAlign valign) = 0;

	/// Returns the pixel size of the given text.
	/// @param text Text to measure.
	/// @return Size of the rendered text.
	virtual Size getTextSize(std::string_view text) = 0;

	/// Returns the size of the given text when constrained to a maximum width.
	/// @param text Text to measure.
	/// @param maxWidth Maximum width constraint.
	/// @return Size of the rendered text within the constraint.
	virtual Size getTextBoxSize(std::string_view text, float maxWidth) = 0;

	/// Computes per-glyph positions for the given text.
	/// @param leftTop Top-left origin point for the text layout.
	/// @param text Text whose glyph positions are requested.
	/// @param positions Output array to fill with glyph positions.
	/// @param size Maximum number of glyph positions to write to the output array.
	/// @return Number of glyph positions written.
	virtual int getTextGlyphPos(const Point& leftTop,
		std::string_view text, GlyphPos positions[], int size) = 0;
};

/// Represents per-corner radii for a rounded rectangle.
struct CornerRadius
{
	/// Top-left corner radius.
	float topLeft = 0;

	/// Top-right corner radius.
	float topRight = 0;

	/// Bottom-left corner radius.
	float bottomLeft = 0;

	/// Bottom-right corner radius.
	float bottomRight = 0;

	/// Constructs a CornerRadius with all radii set to 0.
	CornerRadius() {}

	/// Constructs a CornerRadius with all corners set to the same radius.
	/// @param radius Radius value for all corners.
	CornerRadius(float radius) : topLeft(radius), topRight(radius), bottomLeft(radius), bottomRight(radius) {}

	/// Constructs a CornerRadius with explicit radii for each corner.
	/// @param topLeft Top-left radius.
	/// @param topRight Top-right radius.
	/// @param bottomLeft Bottom-left radius.
	/// @param bottomRight Bottom-right radius.
	CornerRadius(float topLeft, float topRight, float bottomLeft, float bottomRight) :
		topLeft(topLeft), topRight(topRight), bottomLeft(bottomLeft), bottomRight(bottomRight) {}

	/// Returns the maximum corner radius value.
	/// @return Maximum of topLeft, topRight, bottomLeft, and bottomRight.
	float max() const;
};

/// Provides drawing operations (state, shapes, transforms, clipping, 
/// paths, and text/bitmaps).
class Graphics : public TextInfo
{
public:
	/// Saves the current graphics state.
	virtual void save() = 0;

	/// Restores the most recently saved graphics state.
	virtual void restore() = 0;

	/// Enables or disables shape antialiasing.
	/// @param enabled True to enable antialiasing; otherwise false.
	virtual void setShapeAntialias(bool enabled) = 0;

	/// Sets the stroke color.
	/// @param color Stroke color.
	virtual void setStrokeColor(const Color& color) = 0;

	/// Sets the stroke paint (e.g., solid/gradient).
	/// @param paint Stroke paint.
	virtual void setStrokePaint(const Paint& paint) = 0;

	/// Sets the fill color.
	/// @param color Fill color.
	virtual void setFillColor(const Color& color) = 0;

	/// Sets the fill paint (e.g., solid/gradient).
	/// @param paint Fill paint.
	virtual void setFillPaint(const Paint& paint) = 0;

	/// Sets the stroke width.
	/// @param width Stroke width.
	virtual void setStrokeWidth(float width) = 0;

	/// Sets the miter limit used for sharp corners.
	/// @param limit Miter limit.
	virtual void setMiterLimit(float limit) = 0;

	/// Sets the style of line end caps.
	/// @param cap Line cap style.
	virtual void setLineCap(LineCap cap) = 0;

	/// Sets the style of line joins.
	/// @param join Line join style.
	virtual void setLineJoin(LineJoin join) = 0;

	/// Sets the global alpha for subsequent drawing.
	/// @param alpha Alpha multiplier.
	virtual void setGlobalAlpha(float alpha) = 0;

	/// Translates the current transform by the given deltas.
	/// @param x Translation on X axis.
	/// @param y Translation on Y axis.
	virtual void translate(float x, float y) = 0;

	/// Translates the current transform by the given point components.
	/// @param p Translation point (x,y).
	virtual void translate(const Point& p);

	/// Rotates the current transform.
	/// @param angleRad Rotation angle in radians.
	virtual void rotate(float angleRad) = 0;

	/// Resets the current transform to identity.
	virtual void resetTransform() = 0;

	/// Clips drawing to the given rectangle region.
	/// @param rect Clip rectangle.
	virtual void clip(const Rect& rect) = 0;

	/// Resets clipping to the full drawable region.
	virtual void resetClip() = 0;

	/// Begins a new path.
	virtual void beginPath() = 0;

	/// Moves the current path point to the given point.
	/// @param p New path point.
	virtual void moveTo(const Point& p) = 0;

	/// Adds a line segment from the current point to the given point.
	/// @param p End point of the line segment.
	virtual void lineTo(const Point& p) = 0;

	/// Closes the current path (connects the last point to the first).
	virtual void closePath() = 0;

	/// Sets the solidity rule for path filling.
	/// @param ps Path solidity rule.
	virtual void pathSolidity(Solidity ps) = 0;

	/// Adds an arc segment to the current path.
	/// @param center Arc center.
	/// @param radius Arc radius.
	/// @param startAngle Arc start angle in radians.
	/// @param endAngle Arc end angle in radians.
	/// @param clockwise Whether the arc is drawn clockwise.
	virtual void arc(const Point& center, float radius, float startAngle,
		float endAngle, bool clockwise = true) = 0;

	/// Adds a rectangle shape to the current path.
	/// @param rect Rectangle to add to the path.
	virtual void rect(const Rect& rect) = 0;

	/// Adds a rounded rectangle to the current path with a uniform radius.
	/// @param rect Base rectangle.
	/// @param radius Rounded corner radius.
	virtual void roundRect(const Rect& rect, float radius) = 0;

	/// Adds a rounded rectangle to the current path with per-corner radii.
	/// @param rect Base rectangle.
	/// @param cr Corner radii.
	virtual void roundRect(const Rect& rect, const CornerRadius& cr) = 0;

	/// Adds an ellipse to the current path.
	/// @param center Ellipse center.
	/// @param radiusX Horizontal radius.
	/// @param radiusY Vertical radius.
	virtual void ellipse(const Point& center, float radiusX, float radiusY) = 0;

	/// Adds a circle to the current path.
	/// @param center Circle center.
	/// @param radius Circle radius.
	virtual void circle(const Point& center, float radius) = 0;

	/// Fills the current path.
	virtual void fillPath() = 0;

	/// Strokes the current path.
	virtual void strokePath() = 0;

	/// Draws the given rectangle outline.
	/// @param rect Rectangle to draw.
	void drawRect(const Rect& rect);

	/// Strokes the given rectangle.
	/// @param rect Rectangle to stroke.
	void strokeRect(const Rect& rect);

	/// Fills the given rectangle.
	/// @param rect Rectangle to fill.
	void fillRect(const Rect& rect);

	/// Draws a rounded rectangle outline with uniform radius.
	/// @param rect Base rectangle.
	/// @param radius Rounded corner radius.
	void drawRoundRect(const Rect& rect, float radius);

	/// Draws a rounded rectangle outline with per-corner radii.
	/// @param rect Base rectangle.
	/// @param cr Corner radii.
	void drawRoundRect(const Rect& rect, const CornerRadius& cr);

	/// Strokes a rounded rectangle with uniform radius.
	/// @param rect Base rectangle.
	/// @param radius Rounded corner radius.
	void strokeRoundRect(const Rect& rect, float radius);

	/// Strokes a rounded rectangle with per-corner radii.
	/// @param rect Base rectangle.
	/// @param cr Corner radii.
	void strokeRoundRect(const Rect& rect, const CornerRadius& cr);

	/// Fills a rounded rectangle with uniform radius.
	/// @param rect Base rectangle.
	/// @param radius Rounded corner radius.
	void fillRoundRect(const Rect& rect, float radius);

	/// Fills a rounded rectangle with per-corner radii.
	/// @param rect Base rectangle.
	/// @param cr Corner radii.
	void fillRoundRect(const Rect& rect, const CornerRadius& cr);

	/// Strokes a line from start to end.
	/// @param start Line start point.
	/// @param end Line end point.
	void strokeLine(const Point& start, const Point& end);

	/// Draws a circle outline.
	/// @param center Circle center.
	/// @param radius Circle radius.
	void drawCircle(const Point& center, float radius);

	/// Strokes a circle.
	/// @param center Circle center.
	/// @param radius Circle radius.
	void strokeCircle(const Point& center, float radius);

	/// Fills a circle.
	/// @param center Circle center.
	/// @param radius Circle radius.
	void fillCircle(const Point& center, float radius);

	/// Sets the current font name/identifier.
	/// @param fontName Font name/identifier.
	/// 
	/// @code
	/// g.setFontName(Font::Bold);
	/// @endcode
	/// @see Font
	virtual void setFontName(std::string_view fontName) = 0;

	/// Sets the current font size.
	/// @param size Font size.
	virtual void setFontSize(float size) = 0;

	// text 
	/// Draws text with the origin at the given point.
	/// @param p Text origin point.
	/// @param text Text to draw.
	/// @return Rendered text width.
	virtual float drawText(const Point& p, std::string_view text) = 0;

	/// Draws text with the origin at the given point and the provided color.
	/// @param p Text origin point.
	/// @param text Text to draw.
	/// @param color Text color.
	/// @return Rendered text width.
	virtual float drawText(const Point& p, std::string_view text,
		const Color& color);

	/// Draws text constrained to a maximum width.
	/// @param p Text origin point.
	/// @param maxWidth Maximum width for text layout.
	/// @param text Text to draw.
	virtual void drawTextBox(const Point& p, float maxWidth, std::string_view  text) = 0;

	// text info
	/// Returns the size of the given text.
	/// @param text Text to measure.
	/// @return Text size.
	virtual Size getTextSize(std::string_view  text) = 0;

	/// Returns the size of the given text when constrained to a maximum width.
	/// @param text Text to measure.
	/// @param maxWidth Maximum width constraint.
	/// @return Text box size.
	virtual Size getTextBoxSize(std::string_view  text, float maxWidth) = 0;

	/// Computes per-glyph positions for the given text.
	/// @param leftTop Top-left origin point for the text layout.
	/// @param text Text whose glyph positions are requested.
	/// @param positions Output array to fill with glyph positions.
	/// @param size Maximum number of glyph positions to write to the output array.
	/// @return Number of glyph positions written.
	virtual int getTextGlyphPos(const Point& leftTop,
		std::string_view text, GlyphPos positions[], int size) = 0;

	/// Sets vertical alignment for text rendering.
	/// @param align Vertical alignment.
	virtual void setTextVAlign(VAlign align) = 0;

	/// Sets horizontal alignment for text rendering.
	/// @param align Horizontal alignment.
	virtual void setTextHAlign(HAlign align) = 0;

	// bitmaps
	/// Loads a bitmap from a file path.
	/// @param filePath Path to the image file.
	/// @return Loaded bitmap.
	virtual Bitmap loadBitmap(std::string_view filePath) = 0;

	/// Loads a bitmap from raw image data.
	/// @param data Pointer to raw image data.
	/// @param dataSize Size of the raw data in bytes.
	/// @return Loaded bitmap.
	virtual Bitmap loadBitmap(const unsigned char data[], int dataSize) = 0;
private:
	virtual void setTextLineHeight(float lineHeight) = 0;
	virtual void setTextLetterSpacing(float spacing) = 0;
};

/// Represents a brush definition (solid color, linear gradient, or radial gradient).
class Brush
{
public:
	/// Constructs an unset brush.
	Brush();

	/// Constructs a solid-color brush.
	/// @param solidColor Solid fill/stroke color.
	Brush(const Color& solidColor);

	/// Creates a linear gradient brush from start/end points and colors.
	/// - Gradient from left to right: start(0,0) end(1,0)
	/// - Gradient from right to end: start(1,0) end(0,0)
	/// - Gradient from top to bottom: start(0,0) end(0,1)
	/// - Gradient from bottom to top: start(0,1) end(0,0)
	/// - Gradient from left-top to right-bottom: start(0,0) end(1,1)
	/// @param start Gradient start point.
	/// @param end Gradient end point.
	/// @param startColor Color at the start point.
	/// @param endColor Color at the end point.
	/// @return A brush configured as a linear gradient.
	static Brush linearGradient(const Point& start, const Point& end,
		const Color& startColor, const Color& endColor);

	/// Creates a radial gradient brush from inner/outer colors.
	/// @param startColor Color at the inner radius/center.
	/// @param endColor Color at the outer radius.
	/// @return A brush configured as a radial gradient.
	static Brush radialGradient(const Color& startColor, const Color& endColor);

	/// Returns whether this brush is set to a drawable configuration.
	/// @return True if the brush is set; otherwise false.
	bool isSet() const;

	/// Applies this brush as a filled shape over the given rectangle.
	/// @param g Target graphics context.
	/// @param rect Destination rectangle.
	void applyAsFill(Graphics& g, const Rect& rect) const;

	/// Applies this brush as a stroked shape over the given rectangle.
	/// @param g Target graphics context.
	/// @param rect Destination rectangle.
	void applyAsStroke(Graphics& g, const Rect& rect) const;

	/// Applies this brush as a filled shape over the given size (origin at 0,0).
	/// @param g Target graphics context.
	/// @param box Destination size.
	void applyAsFill(Graphics& g, const Size& box) const;

	/// Applies this brush as a stroked shape over the given size (origin at 0,0).
	/// @param g Target graphics context.
	/// @param box Destination size.
	void applyAsStroke(Graphics& g, const Size& box) const;

	/// Returns the solid-color of the brush.
	const Color& solidColor() const { return m_startColor; };

private:
	Point m_start, m_end;
	Color m_startColor, m_endColor;
	float m_amount;
	enum class BrushType { NotSet, Solid, Linear, Radial };
	BrushType m_type = BrushType::NotSet;
	void applyTo(Graphics& g, const Size& box, bool stroke = false) const;
	void applyTo(Graphics& g, const Rect& rect, bool stroke = false) const;
};


}
