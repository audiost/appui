/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <appui/widget.h>
#include <appui/binding.h>

namespace ui
{

/// Slider widget with configurable orientation, range, styling, 
/// and value-change callback.
/// @copydetails slider
class Slider : public CustomWidget<Slider, Widget>,
	public Bindable<Slider, double>
{
	using super = CustomWidget<Slider, Widget>;
public:
	/// Constructs a Slider with the given orientation.
	/// @param type Slider orientation.
	Slider(Orientation type = Orientation::Horizontal);
	/// Constructs a Slider with the given orientation and min/max range.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param wheelStep Wheel step.
	/// @param type Slider orientation.
	Slider(double min, double max, double wheelStep = 1.0, Orientation type = Orientation::Horizontal);
	/// Constructs a Slider with the given orientation and style.
	/// @param type Slider orientation.
	/// @param style Slider style configuration.
	Slider(Orientation type, const SliderStyle& style);
	/// Sets the slider range.
	/// @param min Minimum value.
	/// @param max Maximum value.
	Slider& range(double min, double max);
	/// Sets the slider range and mouse wheel step.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param wheelStep Wheel step increment.
	Slider& range(double min, double max, double wheelStep);
	/// Sets the current slider value.
	/// @param value New value.
	Slider& value(double value);
	/// Gets the current slider value.
	/// @return Current value.
	double value();
	/// Sets the slider track brush.
	/// @param brush Track brush.
	Slider& trackBrush(const Brush& brush);
	/// Sets the slider track fill brush.
	/// @param brush Track fill brush.
	Slider& trackFillBrush(const Brush& brush);
	/// Sets the slider track width.
	/// @param width Track width.
	Slider& trackWidth(float width);
	/// Sets the slider thumb size.
	/// @param size Thumb size.
	Slider& thumbSize(const Size& size);
	/// Sets the slider thumb brush.
	/// @param brush Thumb brush.
	Slider& thumbBrush(const Brush& brush);
	/// Sets the slider thumb border width.
	/// @param width Thumb border width.
	Slider& thumbBorderWidth(float width);
	/// Sets the slider thumb corner radius.
	/// @param radius Thumb corner radius.
	Slider& thumbCornerRadius(float radius);
	/// Sets the slider thumb border brush.
	/// @param brush Thumb border brush.
	Slider& thumbBorderBrush(const Brush& brush);
	/// Sets the brush used when the slider is hovered.
	/// @param brush Hovered brush.
	Slider& hoveredBrush(const Brush& brush);
	/// Sets an event handler invoked when the slider value is changed by the user.
	/// @param func Event handler taking the new value.
	Slider& onChange(std::function<void(double value)> func);
	UIWIDGET(Slider)

protected:
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void onKeyDown(KeyEvent& e) override;
	void onMouseDown(MouseEvent& e) override;
	void onMouseEnter() override;
	void onMouseLeave() override;
	void onMouseWheel(MouseEvent& e) override;
	void onDragMove(const DragEvent& e) override;
	void onInit() override;
	void onBoundValueChange() override;
	bool isFocusable(FocusReason reason) const override;
private:
	void applyStyle(const SliderStyle& style);
	bool isHorizontal() { return m_type == Orientation::Horizontal; }
	void construct(Orientation type, const SliderStyle& style);
	void drawTrack(Graphics& g, const LineSegment& track);
	void drawThumb(Graphics& g, const LineSegment& track);
	Point getThumbPos(const LineSegment& track);
	LineSegment getTrack(const Size& contentSize);
	void updateValueAndNotify(const Point& click);
	void updateValueAndNotify(double value);
	void raiseOnChange();
	void updateValue(double value);
	double calcStep();

	std::function<void(double value)> m_onChange;
	Brush m_hoverBr, m_trackFillBr, m_trackBr, m_thumbBr, m_thumbBorderBr;
	float m_trackWidth;
	Size m_thumbSize;
	float m_thumbCorner;
	float m_thumbBorderWidth;
	double m_min, m_max;
	double m_wheelStep = 0;
	bool m_isHover = false;
	bool m_eventCall = false;
	Orientation m_type = Orientation::Horizontal;
	LineSegment m_track;
};

}