// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <stdexcept>
#include "imagedata.h"
#define STBI_WINDOWS_UTF8
#include "nanovg/stb_image.h"

void throw_load_error()
{
	char what[120];
	snprintf(what, sizeof(what), "ImageData loading error: %s", stbi_failure_reason());
    throw std::runtime_error(what);
}

ImageData::ImageData(std::string_view filePath)
{
	m_data = stbi_load((const char*)filePath.data(), &m_width, &m_height, &m_channels, 4);
	if (m_data == nullptr)
		throw_load_error();
}

ImageData::ImageData(const unsigned char* ImageDataData, int ImageDataSize)
{
	m_data = stbi_load_from_memory((unsigned char*)ImageDataData, ImageDataSize, &m_width, 
						&m_height, &m_channels, 4);
	if (m_data == nullptr)
		throw_load_error();
}

ui::Size ImageData::getImageSize(const unsigned char* imageData, int dataSize)
{
    int x, y, n;
	if (stbi_info_from_memory((unsigned char*)imageData, dataSize, &x, &y, &n))
		return { (float)x, (float)y };
	return ui::Size::null;
}

ui::Size ImageData::getImageSize(std::string_view filePath)
{
    int x, y, n;
	if (stbi_info(filePath.data(), &x, &y, &n))
		return { (float)x, (float)y };
	return ui::Size::null;
}

ImageData::~ImageData()
{
	if (m_data != nullptr)
		stbi_image_free(m_data);
}

unsigned char* ImageData::scanlines()
{
	return m_data;
}

int ImageData::width()
{
	return m_width;
}

int ImageData::height()
{
	return m_height;
}

int ImageData::channels()
{
	return m_channels;
}
