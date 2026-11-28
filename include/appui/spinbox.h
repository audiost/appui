/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */
#pragma once

#include <appui/textedit.h>
#include <appui/layout.h>
#include <appui/button.h>
#include <appui/spacer.h>

namespace ui {

/// Numeric spin box with plus and minus buttons.
/// @copydetails spinbox
class SpinBox : public CustomWidget<SpinBox, Row> {
	using super = Row;
public:
	/// Creates a spin box with a value range and step.
	/// @param min Minimum value.
	/// @param max Maximum value.
	/// @param step Step/increment value.
	SpinBox(double min, double max, double step = 1);

	/// Sets the current value.
	/// @param val New value.
	SpinBox& value(double val);
	/// Returns the current value.
	double value();

	/// Sets the width of the edit widget.
	/// @param width Edit width.
	SpinBox& editWidth(Dim width);

	/// Binds the spin box value to a class member property.
	/// @tparam Getter Pointer to a class member field or method, 
	/// for example &State::value.
	/// @tparam Setter (optional) Pointer to a class member field or method, 
	/// for example &State::setValue. If Setter is a method, it must return 
	/// a boolean value: true means that the field has been changed 
	/// successfully (can be used for additional validation).
	/// @param object Object to bind to.
	template <auto Getter, auto Setter = nullptr, typename ObjectT>
	SpinBox& bind(ObjectT* object) {
		static_assert(std::is_arithmetic_v<std::decay_t <typename ValueBinding<Getter, Setter>::type >>,
			"Numeric type is required.");
		edit->bind<Getter, Setter>(object);
		return *this;
	}
    
    /// @copydoc Bindable::removeBinding
    void removeBinding();

	/// Registers an event handler invoked when the value is changed by the user.
	/// @param func Event handler receiving the new value.
	SpinBox& onChange(std::function<void(double value)> func);

	UIWIDGET(SpinBox)
protected:
	void onInit() override;
	bool isFocusable(FocusReason) const override;
	void onKeyDown(KeyEvent& e) override;
private:
	std::function<void(double value)> m_onChange;
	rc<TextEdit> edit;
	rc<Button> plus, minus;
	double minValue, maxValue, step;
	bool m_eventCall = false;
	void incdec(double val);
	void raiseOnChange();
};

}
