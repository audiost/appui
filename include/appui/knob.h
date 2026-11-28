/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <appui/widget.h>
#include <appui/binding.h>
#include <appui/textedit.h>
#include <appui/layout.h>
#include <appui/button.h>

namespace ui
{

/// Knob control widget for selecting a numeric value.
/// @copydetails knob
class Knob : public CustomWidget<Knob, Widget>,
	public Bindable<Knob, double>
{
	using super = CustomWidget<Knob, Widget>;
public:
	/// Creates a knob with a value range.
	/// @param min Minimum value.
	/// @param max Maximum value.
	Knob(double min, double max);
	/// Creates a knob with a value range and wheel step.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param wheelStep Wheel step size.
	Knob(double min, double max, double wheelStep);
	/// Creates a knob with a value range and style.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param style Knob style.
	Knob(double min, double max, const KnobStyle& style);
	/// Creates a knob with a value range, wheel step, and style.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param wheelStep Wheel step size.
	/// @param style Knob style.
	Knob(double min, double max, double wheelStep, const KnobStyle& style);
	/// Sets the current knob value.
	/// @param value New value.
	Knob& value(double value);
	/// Returns the current knob value.
	double value();
	/// Sets how sensitive the knob is to input.
	/// @param value Sensitivity value.
	Knob& sensitivity(float value);
	/// Sets the track color.
	/// @param color Track color.
	Knob& trackColor(const Color& color);
	/// Sets the track fill color.
	/// @param color Track fill color.
	Knob& trackFillColor(const Color& color);
	/// Sets the track width.
	/// @param width Track width.
	Knob& trackWidth(float width);
	/// Sets the knob size.
	/// @param size Knob size.
	Knob& size(float size);
	/// Sets the knob brush.
	/// @param brush Knob brush.
	Knob& knobBrush(const Brush& brush);
	/// Sets the knob border width.
	/// @param width Border width.
	Knob& knobBorderWidth(float width);
	/// Sets the knob border color.
	/// @param color Border color.
	Knob& knobBorderColor(const Color& color);
	/// Sets the brush used when the knob is hovered.
	/// @param brush Hovered brush.
	Knob& hoveredBrush(const Brush& brush);
	/// Registers an event handler invoked when the value is changed by the user.
	/// @param func Event handler receiving the new value.
	Knob& onChange(std::function<void(double value)> func);
	UIWIDGET(Knob)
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
	bool isFocusable(FocusReason) const override;
private:
	using super::width;
	using super::height;
	void applyStyle(const KnobStyle& style);
	void construct(const KnobStyle& style);
	void updateValueAndNotify(double value);
	void raiseOnChange(double value);
	float valueToRadians();
	Knob& range(double min, double max);
	Knob& range(double min, double max, double wheelStep);
	double calcStep();
    void updateValue(double val);

	std::function<void(double value)> m_onChange;
	Color m_trackColor;
	Color m_trackFillColor;
	float m_trackWidth;
	float m_knobSize;
	Brush m_knobBrush;
	float m_knobBorderWidth;
	Color m_knobBorderColor;
	Brush m_knobHoverBrush;
	float m_sens = 1;
	double m_min, m_max;
	double m_wheelStep = 0;
	bool m_isHover = false;
	double m_dragValue = 0;
	bool m_eventCall = false;
    
};


}
