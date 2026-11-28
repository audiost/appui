// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/appui.h>
#include "graphicsNVG.h"
#include "mix.h"

using namespace ui;

NVGcolor makeNVG(const Color& color)
{
	auto& c = color.rgb();
	return nvgRGBA(c.r, c.g, c.b, (unsigned char)c.a);
}

void GraphicsImpl::setContext(NVGcontext* ctx)
{
	ASSERT(ctx);
	m_ctx = ctx;
}

void GraphicsImpl::setTextVAlign(VAlign align)
{
	m_valign = align;
	nvgTextAlign(m_ctx, (int)m_valign | (int)m_halign);
}

void GraphicsImpl::setTextHAlign(HAlign align)
{
	m_halign = align;
	nvgTextAlign(m_ctx, (int)m_valign | (int)m_halign);
}

void GraphicsImpl::save()
{
	nvgSave(m_ctx);
}

void GraphicsImpl::restore()
{
	nvgRestore(m_ctx);
}

void GraphicsImpl::setShapeAntialias(bool enabled)
{
	nvgShapeAntiAlias(m_ctx, enabled ? 1 : 0);
}

void GraphicsImpl::setStrokeColor(const Color& color)
{
	nvgStrokeColor(m_ctx, makeNVG(color));
}

void GraphicsImpl::setStrokePaint(const Paint& paint)
{
    if (!paint.active()) return;
		
	NVGpaint nvgPaint;
	memcpy(&nvgPaint, paint.m_buf, sizeof(NVGpaint));
	nvgStrokePaint(m_ctx, nvgPaint);
}

void GraphicsImpl::setFillColor(const Color& color)
{
	nvgFillColor(m_ctx, makeNVG(color));
}

void GraphicsImpl::setFillPaint(const Paint& paint)
{
    if (!paint.active()) return;

	NVGpaint nvgPaint;
	memcpy(&nvgPaint, paint.m_buf, sizeof(NVGpaint));
	nvgFillPaint(m_ctx, nvgPaint);
}

void GraphicsImpl::setStrokeWidth(float width)
{
	nvgStrokeWidth(m_ctx, width);
}

void GraphicsImpl::setMiterLimit(float limit)
{
	nvgMiterLimit(m_ctx, limit);
}

void GraphicsImpl::setLineCap(LineCap cap)
{
	NVGlineCap nvgCap = NVG_BUTT;
	if (cap == LineCap::Round) 
		nvgCap = NVG_ROUND;
	else
		nvgCap = NVG_SQUARE;

	nvgLineCap(m_ctx, nvgCap);
}

void GraphicsImpl::setLineJoin(LineJoin join)
{
	NVGlineCap nvgJoin = NVG_MITER;
	if (join == LineJoin::Round)
		nvgJoin = NVG_ROUND;
	else
		nvgJoin = NVG_BEVEL;

	nvgLineJoin(m_ctx, nvgJoin);
}

void GraphicsImpl::setGlobalAlpha(float alpha)
{
	nvgGlobalAlpha(m_ctx, alpha);
}

void GraphicsImpl::translate(float x, float y)
{
	nvgTranslate(m_ctx, x, y);
}

void GraphicsImpl::rotate(float angleRad)
{
	nvgRotate(m_ctx, angleRad);
}

void GraphicsImpl::resetClip()
{
	nvgResetScissor(m_ctx);
}

void GraphicsImpl::beginPath()
{
	nvgBeginPath(m_ctx);
}

void GraphicsImpl::moveTo(const Point& p)
{
	nvgMoveTo(m_ctx, p.x, p.y);
}

void GraphicsImpl::lineTo(const Point& p)
{
	nvgLineTo(m_ctx, p.x, p.y);
}

void GraphicsImpl::closePath()
{
	nvgClosePath(m_ctx);
}

void GraphicsImpl::pathSolidity(Solidity ps)
{
	nvgPathWinding(m_ctx, ps == Solidity::Solid ? NVG_SOLID : NVG_HOLE);
}

void GraphicsImpl::arc(const Point& center, float radius, float startAngle, float endAngle, bool clockwise)
{
	nvgArc(m_ctx, center.x, center.y, radius, startAngle, endAngle, clockwise ? NVG_CW : NVG_CCW);
}

void GraphicsImpl::rect(const Rect& rect)
{
	nvgRect(m_ctx, rect.left, rect.top, rect.width(), rect.height());
}

void GraphicsImpl::roundRect(const Rect& rect, float radius)
{
	nvgRoundedRect(m_ctx, rect.left, rect.top, rect.width(), rect.height(), radius);
}

void GraphicsImpl::setTextAlign(HAlign halign, VAlign valign)
{
	setTextHAlign(halign);
	setTextVAlign(valign);
}

void GraphicsImpl::ellipse(const Point& center, float radiusX, float radiusY)
{
	nvgEllipse(m_ctx, center.x, center.y, radiusX, radiusY);
}

void GraphicsImpl::circle(const Point& center, float radius)
{
	nvgCircle(m_ctx, center.x, center.y, radius);
}

void GraphicsImpl::fillPath()
{
	nvgFill(m_ctx);
}

void GraphicsImpl::strokePath()
{
	nvgStroke(m_ctx);
}

void GraphicsImpl::setFontName(std::string_view fontName)
{
	nvgFontFace(m_ctx, (const char*)fontName.data());
}

void GraphicsImpl::setFontSize(float size)
{
	nvgFontSize(m_ctx, size);
}

void GraphicsImpl::clip(const Rect& rect)
{
	nvgIntersectScissor(m_ctx, rect.left, rect.top, rect.width(), rect.height());
}

void GraphicsImpl::setTextLetterSpacing(float spacing)
{
	nvgTextLetterSpacing(m_ctx, spacing);
}

void GraphicsImpl::setTextLineHeight(float lineHeight)
{
	nvgTextLineHeight(m_ctx, lineHeight);
}

float GraphicsImpl::drawText(const Point & p, std::string_view text)
{
	return nvgText(m_ctx, p.x, p.y, text.data(), text.data()+text.size());
}

void GraphicsImpl::drawTextBox(const Point & p, float maxWidth, std::string_view text)
{
	return nvgTextBox(m_ctx, p.x, p.y, maxWidth, text.data(), nullptr);
}

Size GraphicsImpl::getTextSize(std::string_view text)
{
	float size[4];
	float width = ceil(nvgTextBounds(m_ctx, 0, 0, text.data(), nullptr, size));
	return Size(width, ceil(size[3]- size[1]));
}

Size GraphicsImpl::getTextBoxSize(std::string_view text, float maxWidth)
{
	float size[4];
	float width = ceil(nvgTextBoxBoundsW(m_ctx, 0, 0, maxWidth, text.data(), nullptr, size));
	return Size(width, ceil(size[3] - size[1]));
}

int GraphicsImpl::getTextGlyphPos(const Point& leftTop, std::string_view text, GlyphPos pos[], int size)
{
	ASSERT(pos);
	return nvgTextGlyphPositions(m_ctx, leftTop.x, leftTop.y, text.data(), nullptr, (NVGglyphPosition*)pos, size);
}

void GraphicsImpl::resetTransform()
{
	nvgResetTransform(m_ctx);
}

void GraphicsImpl::roundRect(const Rect& rect, const CornerRadius& cr)
{
	nvgRoundedRectVarying(m_ctx, rect.left, rect.top, rect.width(), rect.height(), 
		cr.topLeft, cr.topRight, cr.bottomRight, cr.bottomLeft);
}

Bitmap GraphicsImpl::loadBitmap(std::string_view filePath)
{
	int id = nvgCreateImage(m_ctx, filePath.data(), 0);
	if (id == 0) return Bitmap();

	return Bitmap(id, m_ctx);
}

Bitmap GraphicsImpl::loadBitmap(const unsigned char data[], int dataSize)
{
	int id = nvgCreateImageMem(m_ctx, 0, (unsigned char*)data, dataSize);
	if (id == 0) return Bitmap();

	return Bitmap(id, m_ctx);
}

namespace ui
{

Bitmap::Bitmap(Bitmap&& other) noexcept
{
	*this = std::move(other);
}

Bitmap& Bitmap::operator=(Bitmap&& other) noexcept
{
	m_image = other.m_image;
	m_ctx = other.m_ctx;
	other.m_image = 0;
	other.m_ctx = nullptr;
	return *this;
}

void Bitmap::dispose()
{
	if (isInited())
	{
		nvgDeleteImage((NVGcontext*)m_ctx, m_image);
		m_image = 0;
		m_ctx = nullptr;
	}
}

Bitmap::Bitmap(int id, void* ctx)
{
	m_image = id;
	m_ctx = ctx;
}

Bitmap::~Bitmap()
{
	dispose();
}

Size Bitmap::size()
{
	if (!isInited()) return Size::null;
	int w = 0, h = 0;
	nvgImageSize((NVGcontext*)m_ctx, m_image, &w, &h);
	return Size((float)w, (float)h);
}

float degreeToRadian(float deg)
{
	return nvgDegToRad(deg);
}

float radianToDegree(float rad)
{
	return nvgRadToDeg(rad);
}

void Paint::createLinearGradient(const Point& start, const Point& end, const Color& startColor, const Color& endColor)
{
	NVGpaint p = nvgLinearGradient(nullptr, start.x, start.y, end.x, end.y,
		makeNVG(startColor), makeNVG(endColor));
	memcpy(m_buf, &p, sizeof(NVGpaint));
	isInitialized = true;
}

void Paint::createBoxGradient(const Point& leftTop, const Size& size, float cornerRadius, float feather, const Color& innerColor, const Color& outerColor)
{
	NVGpaint p = nvgBoxGradient(nullptr, leftTop.x, leftTop.y, size.width, size.height, cornerRadius, feather,
		makeNVG(innerColor), makeNVG(outerColor));
	memcpy(m_buf, &p, sizeof(NVGpaint));
	isInitialized = true;
}

void Paint::createRadialGradient(const Point& center, float innerRadius, float outerRadius, const Color& startColor, const Color& endColor)
{
	NVGpaint p = nvgRadialGradient(nullptr, center.x, center.y, innerRadius, outerRadius,
		makeNVG(startColor), makeNVG(endColor));
	memcpy(m_buf, &p, sizeof(NVGpaint));
	isInitialized = true;
}

void Paint::createPattern(const Bitmap& bitmap, const Point& leftTop,
	const Size& size, float opacity)
{
	if (!bitmap.isInited()) return;
	NVGpaint p = nvgImagePattern(nullptr, leftTop.x, leftTop.y, size.width, size.height,
		0, bitmap.id(), opacity);
	memcpy(m_buf, &p, sizeof(NVGpaint));
	isInitialized = true;
}

}

#if 0
Size GraphicsImpl::getTextBoxSize(const std::string& text, float maxWidth)
{
	float size[4];
	nvgTextBoxBounds(m_ctx, 0, 0, maxWidth, text.c_str(), nullptr, size);
	return Size(ceil(size[2]) - size[0], size[3] - size[1]);
}

virtual int getTextGlyphPositions(const Point& leftTop, const std::string& text, GlyphPosition* positions, int maxPositions) override;
virtual void getTextMetrics(TextMetrics& tm) override;
virtual int getTextBreakLines(const std::string& text, float maxWidth, TextRow* rows, int maxRows) override;

void GraphicsImpl::getTextMetrics(TextMetrics& tm)
{
	nvgTextMetrics(m_ctx, &tm.ascent, &tm.descent, &tm.lineHeight);
}

int GraphicsImpl::getTextBreakLines(const std::string& text, float maxWidth, TextRow* rows, int maxRows)
{
	ASSERT(rows);
	return nvgTextBreakLines(m_ctx, text.c_str(), nullptr, maxWidth, (NVGtextRow*)rows, maxRows);
}
#endif

#if 0
// fixed NVG version that returns the actual width of multiline text for layouting
// https://github.com/memononen/nanovg/issues/206
float nvgTextBoxBoundsW(NVGcontext* ctx, float x, float y, float breakRowWidth, const char* string, const char* end, float* bounds)
{
	NVGstate* state = nvg__getState(ctx);
	NVGtextRow rows[2];
	float width = 0; // !!
	float scale = nvg__getFontScale(state) * ctx->devicePxRatio;
	float invscale = 1.0f / scale;
	int nrows = 0, i;
	int oldAlign = state->textAlign;
	int haling = state->textAlign & (NVG_ALIGN_LEFT | NVG_ALIGN_CENTER | NVG_ALIGN_RIGHT);
	int valign = state->textAlign & (NVG_ALIGN_TOP | NVG_ALIGN_MIDDLE | NVG_ALIGN_BOTTOM | NVG_ALIGN_BASELINE);
	float lineh = 0, rminy = 0, rmaxy = 0;
	float minx, miny, maxx, maxy;

	if (state->fontId == FONS_INVALID) {
		if (bounds != NULL)
			bounds[0] = bounds[1] = bounds[2] = bounds[3] = 0.0f;
		return;
	}

	nvgTextMetrics(ctx, NULL, NULL, &lineh);

	state->textAlign = NVG_ALIGN_LEFT | valign;

	minx = maxx = x;
	miny = maxy = y;

	fonsSetSize(ctx->fs, state->fontSize * scale);
	fonsSetSpacing(ctx->fs, state->letterSpacing * scale);
	fonsSetBlur(ctx->fs, state->fontBlur * scale);
	fonsSetAlign(ctx->fs, state->textAlign);
	fonsSetFont(ctx->fs, state->fontId);
	fonsLineBounds(ctx->fs, 0, &rminy, &rmaxy);
	rminy *= invscale;
	rmaxy *= invscale;

	while ((nrows = nvgTextBreakLines(ctx, string, end, breakRowWidth, rows, 2))) {
		for (i = 0; i < nrows; i++) {
			NVGtextRow* row = &rows[i];
			float rminx, rmaxx, dx = 0;
			// Horizontal bounds
			if (haling & NVG_ALIGN_LEFT)
				dx = 0;
			else if (haling & NVG_ALIGN_CENTER)
				dx = breakRowWidth * 0.5f - row->width * 0.5f;
			else if (haling & NVG_ALIGN_RIGHT)
				dx = breakRowWidth - row->width;
			rminx = x + row->minx + dx;
			rmaxx = x + row->maxx + dx;
			minx = nvg__minf(minx, rminx);
			maxx = nvg__maxf(maxx, rmaxx);
			// Vertical bounds.
			miny = nvg__minf(miny, y + rminy);
			maxy = nvg__maxf(maxy, y + rmaxy);
			width = nvg__maxf(width, row->width); //!!

			y += lineh * state->lineHeight;
		}
		string = rows[nrows - 1].next;
	}

	state->textAlign = oldAlign;

	if (bounds != NULL) {
		bounds[0] = minx;
		bounds[1] = miny;
		bounds[2] = maxx;
		bounds[3] = maxy;
	}
	return width; // !!
}
#endif
