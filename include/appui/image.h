/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/widget.h>
#include <appui/resources.h>

namespace ui
{

/// Image widget displays PNG, JPEG, BMP, GIF, PIC, TGA, PSD image file formats.
/// @copydetails image
class Image : public CustomWidget<Image, Widget>
{
	using super = CustomWidget<Image, Widget>;
public:
	/// Creates an empty image widget.
	Image();
	/// Creates an Image widget from the image file.
	/// @param filePath A path to the image file.
	Image(const std::string& filePath);
	/// Creates an Image widget from binary data.
	/// @param data A vector array with data bytes.
	Image(const std::vector<unsigned char>& data);
	/// Creates an Image widget from the image resource.
	/// @param imageRes Identifier of an image resource.
	Image(const BinRes& imageRes);
	/// Creates an Image widget with the given style.
	/// @param style Image style.
	Image(const ImageStyle& style);
	/// Loads image from a file.
	/// @param filePath A path to the image file.
	Image& file(const std::string& filePath);
	/// Loads the image from resources.
	/// See @ref resources for more information.
    /// @param imageRes Identifier of an image resource.
	Image& resource(const BinRes& imageRes);
	/// Load the image  from binary data.
	/// @param data A vector array with data bytes.
	Image& data(const std::vector<unsigned char>& data);
	/// Returns the real size of the image from the image data.
	Size imageRealSize();
	UIWIDGET(Image)
protected:
	void render(Graphics& g) override;
	void renderContent(Graphics& g, const Size& contentSize) override {}
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void applyStyle(const ImageStyle& style);
private:
	bool loadBitmap(Graphics& g);
	Bitmap m_bitmap;
	// filePath
	std::string m_path;
	Size m_realSize;	
	BinRes m_imageRes;
	std::vector<unsigned char> m_data;
    void clearSourceVars();
};

}
