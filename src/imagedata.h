/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string_view>
#include <appui/geometry.h>

class ImageData
{
public:
	ImageData(std::string_view filePath); // ex
	ImageData(const unsigned char* ImageDataData, int ImageDataSize); // ex
	~ImageData();

	// scanlines of x(width) pixels, starting from top-left pixel.
	// next scanline is scanlines() + (y * width())
	unsigned char* scanlines();
	int width();
	int height();
	int channels();

	static ui::Size getImageSize(std::string_view filePath);
	static ui::Size getImageSize(const unsigned char *imageData, int dataSize);

private:
	ImageData() = delete;
	ImageData(ImageData&) = delete;
	int m_width, m_height, m_channels;
	unsigned char* m_data = nullptr;
   
};
