// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/image.h>
#include "imagedata.h"
#include "mix.h"
#include <optional>

using namespace std;

namespace ui
{

Image::Image() : Image(Theme::current().Image) {}

Image::Image(const std::string& filePath) : Image(Theme::current().Image)
{
	this->file(filePath);
}

Image::Image(const std::vector<unsigned char>& data)
{
	this->data(data);
}

Image::Image(const BinRes& imageRes) : Image(Theme::current().Image)
{
	resource(imageRes);
}

Image::Image(const ImageStyle& style)
{
	applyStyle(style);
}

Image& Image::file(const std::string& path)
{
    if (!std::filesystem::exists(path)) return *this;
    
    clearSourceVars();
    m_path = path;
	m_bitmap.dispose();
	m_realSize = ImageData::getImageSize(path);
	refresh();
	return *this;
}

Image &Image::resource(const BinRes& imageRes)
{
	if (imageRes.empty()) return *this;

    clearSourceVars();
    m_imageRes = imageRes;
    m_bitmap.dispose();
    m_realSize = ImageData::getImageSize(m_imageRes.data(), m_imageRes.size());
	refresh();
	return *this;
}

Image& Image::data(const std::vector<unsigned char>& data)
{
	if (data.empty()) return *this;

	clearSourceVars();
	m_data = data;
	m_bitmap.dispose();
	m_realSize = ImageData::getImageSize(data.data(), (int)data.size());
	refresh();
	return *this;
}

Size Image::imageRealSize()
{
	return m_realSize;
}

// lazy loading
bool Image::loadBitmap(Graphics& g)
{
    if (!m_bitmap.empty()) return true;
    
    // files
	if (!m_path.empty())
	{
		m_bitmap = g.loadBitmap(m_path);
		if (m_bitmap)
			m_realSize = m_bitmap.size();
		
		m_path.clear();
		
		return !m_bitmap.empty();
	}
	
	// resource
	if (!m_imageRes.empty())
	{
		m_bitmap = g.loadBitmap((const unsigned char*)m_imageRes.data(), m_imageRes.size());
		if (m_bitmap)
			m_realSize = m_bitmap.size();
        
		m_imageRes = BinRes();
        
        return !m_bitmap.empty();
	}

	// memory
	if (!m_data.empty())
	{
		m_bitmap = g.loadBitmap((const unsigned char*)m_data.data(), (int)m_data.size());
		if (m_bitmap)
			m_realSize = m_bitmap.size();

		m_data.resize(0);

		return !m_bitmap.empty();
	}
	
	return false;
}

Rect calcCenteredRect(const Rect& outer, const Rect& inner) 
{
    float aspectRatio = inner.width() / inner.height();

    float maxWidth = outer.width();
    float maxHeight = outer.height();

    float newWidth, newHeight;

    if (maxWidth / aspectRatio <= maxHeight) {
        // fit by width
        newWidth = maxWidth;
        newHeight = maxWidth / aspectRatio;
    }
    else {
        // fit by height
        newHeight = maxHeight;
        newWidth = maxHeight * aspectRatio;
    }

    // calculate the position to center the inner rectangle within the outer rectangle
    float centerX = outer.left + (outer.width() - newWidth) / 2.f;
    float centerY = outer.top + (outer.height() - newHeight) / 2.f;

    return { centerX, centerY, newWidth, newHeight };
}

void Image::render(Graphics& g)
{
	if (!visible() || !loadBitmap(g)) return;

	Rect box = Rect(renderSize());

	box.deflate(margin());  // margin
	if (box.empty()) return;
	
	float bordWidth = borderWidth();

	box.deflate(bordWidth, bordWidth);
	box.deflate(padding()); // padding
	if (box.empty()) return;

	Rect centeredImage = calcCenteredRect(box, Rect(m_bitmap.size()));
	
	// back to margins
	box = centeredImage;
	box.inflate(padding());
	box.inflate(bordWidth, bordWidth);
	g.translate(box.leftTop());
	drawDropShadow(g, box.size());
	drawBackground(g, box.size());
	g.translate(-box.leftTop());

	// render image
	Paint paint;
	paint.createPattern(m_bitmap, centeredImage.leftTop(), centeredImage.size());
	g.setFillPaint(paint);
	g.fillRoundRect(Rect(centeredImage.leftTop(), centeredImage.size()), cornerRadius());

	g.translate(box.leftTop());
	drawBorder(g, box.size());
	g.translate(-box.leftTop());
}

Size preserveAspect(const Size orig, std::optional<float> x, std::optional<float> y)
{
	if (x && y) {
		float scaleW = floor(*x / orig.width);
		float scaleH = floor(*y / orig.height);
		float s = (scaleW < scaleH) ? scaleW : scaleH;
		return { orig.width * s, orig.height * s };
	}

	float aspect = orig.height / orig.width;

	if (x) {
		return { *x, floor((*x) * aspect) };
	}

	if (y) {
		float w = floor((*y) / aspect);
		return { w, *y };
	}

	return orig;
}

Size Image::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	if (m_realSize.empty())
		return Size::null;

	Size size = preserveAspect(m_realSize, 
		width().isPixel() ? optional(width().value()) 
			: std::nullopt,
		height().isPixel() ? optional(height().value())
			: std::nullopt);
	return size;
}

void Image::applyStyle(const ImageStyle& style)
{
	super::applyStyle(style);
}

void Image::clearSourceVars() {
    m_bitmap.dispose();
    m_path.clear();
	m_data.resize(0);
	m_imageRes = BinRes();
    m_realSize = {0,0};
}

}
