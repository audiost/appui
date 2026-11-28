/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/appui.h>
#include "nanovg/nanovg.h"

using namespace ui;

class GraphicsImpl : public Graphics
{
	NVGcontext* m_ctx = nullptr;
	VAlign m_valign = VAlign::Top;
	HAlign m_halign = HAlign::Left;
public:
	void setContext(NVGcontext* ctx);
	void setTextVAlign(VAlign align) override;
	void setTextHAlign(HAlign align) override;

	// Inherited via Graphics
	virtual void save() override;
	virtual void restore() override;
	virtual void setShapeAntialias(bool enabled) override;
	virtual void setStrokeColor(const Color& color) override;
	virtual void setStrokePaint(const Paint& paint) override;
	virtual void setFillColor(const Color& color) override;
	virtual void setFillPaint(const Paint& paint) override;
	virtual void setStrokeWidth(float size) override;
	virtual void setMiterLimit(float limit) override;
	virtual void setLineCap(LineCap cap) override;
	virtual void setLineJoin(LineJoin join) override;
	virtual void setGlobalAlpha(float alpha) override;
	virtual void translate(float x, float y) override;
	virtual void rotate(float angleRad) override;
	virtual void resetClip() override;
	virtual void beginPath() override;
	virtual void moveTo(const Point& p) override;
	virtual void lineTo(const Point& p) override;
	virtual void closePath() override;
	virtual void pathSolidity(Solidity ps) override;
	virtual void arc(const Point& center, float radius, float startAngle, float endAngle, bool clockwise) override;
	virtual void ellipse(const Point& center, float raduisX, float radiusY) override;
	virtual void circle(const Point& center, float radius) override;
	virtual void fillPath() override;
	virtual void strokePath() override;
	virtual void setTextLetterSpacing(float spacing) override;
	virtual void setTextLineHeight(float lineHeight) override;
	virtual float drawText(const Point& leftTop, std::string_view text) override;
	virtual void drawTextBox(const Point& leftTop, float maxWidth, std::string_view text) override;
	virtual Size getTextSize(std::string_view text) override;
	virtual Size getTextBoxSize(std::string_view text, float maxWidth) override;
	virtual void setFontName(std::string_view fontName) override;
	virtual void setFontSize(float size) override;
	virtual void clip(const Rect& rect) override;
	virtual void rect(const Rect& rect) override;
	virtual void roundRect(const Rect& rect, float radius) override;
	virtual void setTextAlign(HAlign halign, VAlign valign) override;
	virtual int getTextGlyphPos(const Point& leftTop,
		const std::string_view text, GlyphPos positions[], int size) override;

	// Inherited via Graphics
	virtual void resetTransform() override;

	// Inherited via Graphics
	virtual void roundRect(const Rect& rect, const CornerRadius& cr) override;

	// Inherited via Graphics
	virtual Bitmap loadBitmap(const std::string_view filePath) override;
	virtual Bitmap loadBitmap(const unsigned char data[], int dataSize) override;
};


