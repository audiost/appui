/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/text.h>

namespace ui
{

/// Progress indicator type.
enum class ProgressType
{
	Linear = 0,
	Circular = 1,
	LinearInfinite = 2,
	CircularInfinite = 3
};

/// Progress indicator widget.
/// @copydetails progress
class Progress : public CustomWidget<Progress, Widget>
{
	using super = CustomWidget<Progress, Widget>;
public:
	/// Creates a progress indicator with a maximum and type.
	/// @param max Maximum progress value.
	/// @param type Progress type.
	Progress(double max, ProgressType type = ProgressType::Linear);
	/// Creates a progress indicator with the given type.
	/// @param type Progress type.
	Progress(ProgressType type = ProgressType::Linear);
	/// Creates a progress indicator with the given type and style.
	/// @param type Progress type.
	/// @param style Progress style.
	Progress(ProgressType type, const ProgressStyle& style);
	/// Sets the maximum value.
	/// @param value Maximum progress value.
	Progress& maximum(double value);
	/// Sets the current value.
	/// @param value Current progress value.
	Progress& value(double value);
	/// Returns the current value.
	double value();
	/// Sets the progress foreground brush.
	/// @param brush Foreground brush.
	Progress& foreground(const Brush& brush);
	/// Sets the circle width (for circular type).
	/// @param width Circle stroke width.
	Progress& circleWidth(float width);
	/// Enables/disables showing the percentage text.
	/// @param value Whether to show percentage.
	Progress& showPercentage(bool value);
	/// Returns true is the progress type is Linear or LinearInfinite. 
	bool isLinear() { return isLinearType(m_type); }
	/// Returns true is the progress type is infinite.
	bool isInfinite() { return m_type == ProgressType::CircularInfinite || m_type == ProgressType::LinearInfinite; }

	UIWIDGET(Progress)
protected:
	void render(Graphics& g) override;
	virtual void renderContent(ui::Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	virtual void onInit() override;
private:
	void renderPercentage(Graphics& g, const Size& contentSize);
	void nextStepInfinite();
	void updateValue(double value);
	void applyStyle(const ProgressStyle& style);
	float normValue();
	static bool isLinearType(ProgressType type);
	double m_value = 0, m_max = 0;
	Brush m_foreground = Color::Blue;
	bool m_showPercentage = true;
	int m_timeoutMs = 25;
	IntervalHandle m_timerId;
	TextDrawer m_text;
	ProgressType m_type;
	float m_circleWidth = 5;
	Brush m_background;
};

}