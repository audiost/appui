/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <appui/widget.h>
#include <appui/binding.h>

namespace ui
{

/// Switch widget with on/off state.
/// @copydetails switch
class Switch : public CustomWidget<Switch, Widget>,
	public Bindable<Switch, bool>
{
	using super = CustomWidget<Switch, Widget>;
public:
	/// Constructs a Switch with default settings.
	Switch();
	/// Constructs a Switch with the given style.
	/// @param style Switch style configuration.
	Switch(const SwitchStyle& style);
	/// Sets the brush used when the switch is hovered.
	/// @param brush Hovered brush.
	Switch& hoveredBrush(const Brush& brush);
	/// Sets the brush used when the switch is on.
	/// @param brush On brush.
	Switch& onBrush(const Brush& brush);
	/// Sets the brush used for the on-state background.
	/// @param brush On background brush.
	Switch& onBackBrush(const Brush& brush);
	/// Sets the brush used when the switch is off.
	/// @param brush Off brush.
	Switch& offBrush(const Brush& brush);
	/// Sets the brush used for the off-state background.
	/// @param brush Off background brush.
	Switch& offBackBrush(const Brush& brush);
	/// Sets the switch size.
	/// @param size Switch size.
	Switch& size(float size);
	/// Sets whether the switch is on.
	/// @param value New on/off value.
	Switch& isOn(bool value);
	/// Gets whether the switch is on.
	/// @return True if on; otherwise false.
	bool isOn();
	/// Sets an event handler invoked when the switch state is changed by the user.
	/// @param func Event handler taking the new on/off value.
	Switch& onChange(std::function<void(bool isOn)> func);
	UIWIDGET(Switch)
protected:
	void render(Graphics& g) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void onMouseDown(MouseEvent& e) override;
	void onMouseEnter() override;
	void onMouseLeave() override;
	void onKeyDown(KeyEvent& e) override;
	void onBoundValueChange() override;
	void onInit() override;
	bool isFocusable(FocusReason) const override;
private:
	using super::width;
	using super::height;
	void construct(const SwitchStyle& style);
	void raiseOnChange();
	void applyStyle(const SwitchStyle& style);
	void renderBackground(Graphics& g, const Brush& bg);

	std::function<void(bool isOn)> m_onChange;
	Brush m_hoverBr, m_onBr, m_onBackBr, m_offBr, m_offBackBr;
	bool m_hover = false;
	bool m_eventCall = false;
};

}