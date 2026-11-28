/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */
 
#pragma once

#include <appui/layout.h>
#include <appui/textedit.h>
#include <appui/combobox.h>
#include <appui/slider.h>

namespace ui {

/// Displays a colored rectangle.
/// @copydetails colorbox
class ColorBox : public CustomWidget<ColorBox, Widget>,
	public Bindable<ColorBox, Color, true>
{
	using super = CustomWidget<ColorBox, Widget>;
public:
	/// Creates a color box with an initial color.
	/// @param color Initial color.
	ColorBox(const Color& color);
	/// Sets the current color value.
	/// @param color New color.
	ColorBox& value(const Color& color);
	/// Gets the current color value.
	Color value();
	/// Registers an event handler invoked when the color box is clicked.
	/// @param func Event handler receiving the new color.
	ColorBox& onClick(std::function<void(const Color& value)> func);
	UIWIDGET(ColorBox)
protected:
	void onInit() override;
	void onMouseDown(MouseEvent& e) override;
	void renderContent(Graphics& g, const Size& contentSize) override;
	void onBoundValueChange() override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
private:
	void updateBackground(const Color& value);
	std::function<void(const Color& value)> m_onClick;
};

/// Color chooser widget.
/// @copydetails colorchooser
class ColorChooser : public CustomWidget<ColorChooser, Widget>,
	public Bindable<ColorChooser, Color, true>
{
	using super = CustomWidget<ColorChooser, Widget>;
public:
	/// Creates a color chooser with default state.
	ColorChooser();
	/// Creates a color chooser with an initial color.
	/// @param color Initial color.
	ColorChooser(const Color& color);
	/// Sets the current color value.
	/// @param color New color.
	ColorChooser& value(const Color& color);
	/// Gets the current color value.
	Color value();
	/// Registers an event handler invoked when the color is changed by the user.
	/// @param func Handler receiving the new color.
	ColorChooser& onChange(std::function<void(const Color& value)> func);

	UIWIDGET(ColorChooser)
protected:
	void onInit() override;
	void onMouseDown(MouseEvent& e) override;
	void renderContent(Graphics& g, const Size& contentSize) override {}
	void onBoundValueChange() override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
private:
	void updateUI(const Color& value);
	void updateSlider(const Color& value);
	void buildPopup();
	std::function<void(const Color& value)> m_onChange;
	rc<Column> m_popup;
	rc<ColorBox> m_colorVal;
	rc<TextEdit> m_red, m_green, m_blue, m_alpha;
	Color m_sliderColor;
	rc<Slider> m_slider;
	bool m_eventCall = false;
	void raiseOnChange(const Color& color);
	void resetSlider();
	void sliderChanged(int val);
	void changeValueAndNotify(const Color& newColor);
	bool changeValue(const Color& newColor);
	void setR(int val);
	void setG(int val);
	void setB(int val);
	void setA(int val);
	void setColor(const Color& color);
	void copy();
	void paste();
	void syncColors();
	void moveSlider(int step);
};

}
