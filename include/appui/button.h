/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <appui/layout.h>
#include <appui/text.h>
#include <appui/binding.h>
#include <appui/icons.h>

namespace ui
{

/// Push button widget with configurable text, icon, style, and click handler.
/// @copydetails button
class Button : public CustomWidget<Button, Widget>
{
	using super = CustomWidget<Button, Widget>;
public:
	/// Creates a themed Button.
	Button(themed = themed::yes);

	/// Creates a Button with text.
	/// @param text Button text.
	Button(const std::string& text);

	/// Creates a Button with an icon.
	/// @param icon Icon to display.
	Button(const Icon& icon);

	/// Creates a Button with an icon and style.
	/// @param icon Icon to display.
	/// @param style Button style.
	Button(const Icon& icon, const ButtonStyle& style);

	/// Creates a Button with text and style.
	/// @param text Button text.
	/// @param style Button style.
	Button(const std::string& text, const ButtonStyle& style);

	/// Sets the Button text.
	/// @param text New button text.
	Button& text(const std::string& text);

	/// Sets left text alignment.
	Button& textAlignLeft();

	/// Sets center text alignment.
	Button& textAlignCenter();

	/// Sets right text alignment.
	Button& textAlignRight();

	/// Sets the font name.
	/// @param name Font family/name.
	Button& font(const std::string& name);

	/// Sets the font size.
	/// @param size Font size.
	Button& fontSize(float size);

	/// Sets the text color.
	/// @param color Text color.
	Button& textColor(Color color);

	/// Sets the brush used while hovered.
	/// @param brush Hovered brush.
	Button& hoveredBrush(const Brush& brush);

	/// Sets the brush used while pressed.
	/// @param brush Pressed brush.
	Button& pressedBrush(const Brush& brush);

	/// Sets the click event handler.
	/// @param func Function called on click.
	Button& onClick(std::function<void()> func);

	/// Specifies whether the button can accept keyboard focus.
	/// @param value If true then the button can accept keyboard focus.
	Button& focusable(bool value);

	UIWIDGET(Button)
protected:
	virtual void render(Graphics& g) override;
	virtual void renderContent(ui::Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	virtual void onMouseUp(MouseEvent& e) override;
	virtual void onMouseDown(MouseEvent& e) override;
	virtual void onMouseEnter() override;
	virtual void onMouseLeave() override;
	void onKeyDown(KeyEvent& e) override;
	bool isFocusable(FocusReason reason) const override;
private:
	void applyStyle(const ButtonStyle& style);
	void preRender(Graphics& g);
	void setText(const std::string& text);
	std::function<void()> m_onPress;
	Brush m_hoverBr, m_pressedBr;
	Label m_label;
	Color m_textColor;
	bool m_isFocusable = true;
	enum class State { Normal, Hover, Pressed };
	State m_state = State::Normal;
	friend class Dialog;
};

/// Represents a push button with no background or border.
/// The color of the text is defined by Scheme::linkColor.
class TextButton : public Button
{
	using super = Button;
public:
	/// Creates a TextButton with text.
	/// @param text Button text.
	TextButton(const std::string& text);

	/// Creates a TextButton with text and style.
	/// @param text Button text.
	/// @param style TextButton style.
	TextButton(const std::string& text, const TextButtonStyle& style);

	/// Creates a TextButton with an icon.
	/// @param icon Icon to display.
	TextButton(const Icon& icon);

	/// Creates a TextButton with an icon and style.
	/// @param icon Icon to display.
	/// @param style TextButton style.
	TextButton(const Icon& icon, const TextButtonStyle& style);
};


/// Represents a push button with no background.
class OutlinedButton : public Button
{
	using super = Button;
public:
	/// Creates an OutlinedButton with text.
	/// @param text Button text.
	OutlinedButton(const std::string& text);

	/// Creates an OutlinedButton with text and style.
	/// @param text Button text.
	/// @param style OutlinedButton style.
	OutlinedButton(const std::string& text, const OutlinedButtonStyle& style);

	/// Creates an OutlinedButton with an icon.
	/// @param icon Icon to display.
	OutlinedButton(const Icon& icon);

	/// Creates an OutlinedButton with an icon and style.
	/// @param icon Icon to display.
	/// @param style OutlinedButton style.
	OutlinedButton(const Icon& icon, const OutlinedButtonStyle& style);
};

/// Represents a push button with transparent background color and without a border.
class ToolButton : public Button
{
	using super = Button;
public:
	/// Creates an ToolButton with text.
	/// @param text Button text.
	ToolButton(const std::string& text);

	/// Creates an ToolButton with text and style.
	/// @param text Button text.
	/// @param style ToolButton style.
	ToolButton(const std::string& text, const ToolButtonStyle& style);

	/// Creates an ToolButton with an icon.
	/// @param icon Icon to display.
	ToolButton(const Icon& icon);

	/// Creates an ToolButton with an icon and style.
	/// @param icon Icon to display.
	/// @param style ToolButton style.
	ToolButton(const Icon& icon, const ToolButtonStyle& style);
};

/// Toggleable button.
/// Use @ref ToggleButton::pressed to set/get the pressed state.
class ToggleButton : public CustomWidget<ToggleButton, Widget>,
	public Bindable<ToggleButton, bool>
{
	using super = CustomWidget<ToggleButton, Widget>;
public:
	/// Creates a themed ToggleButton.
	ToggleButton(themed = themed::yes);

	/// Creates a ToggleButton with an icon.
	/// @param icon Icon to display.
	ToggleButton(const Icon& icon);

	/// Creates a ToggleButton with an icon and style.
	/// @param icon Icon to display.
	/// @param style ToggleButton style.
	ToggleButton(const Icon& icon, const ToggleButtonStyle& style);

	/// Creates a ToggleButton with text.
	/// @param text Button text.
	ToggleButton(const std::string& text);

	/// Creates a ToggleButton with text and style.
	/// @param text Button text.
	/// @param style ToggleButton style.
	ToggleButton(const std::string& text, const ToggleButtonStyle& style);

	/// Sets the Button text.
	/// @param text New button text.
	ToggleButton& text(const std::string& text);

	/// Sets left text alignment.
	ToggleButton& textAlignLeft();

	/// Sets center text alignment.
	ToggleButton& textAlignCenter();

	/// Sets right text alignment.
	ToggleButton& textAlignRight();

	/// Sets the font family/name.
	/// @param fontName Font family/name.
	ToggleButton& font(const std::string& fontName);

	/// Sets the font size.
	/// @param size Font size.
	ToggleButton& fontSize(float size);

	/// Sets the text color.
	/// @param color Text color.
	ToggleButton& textColor(Color color);

	/// Sets the brush used while hovered.
	/// @param brush Hovered brush.
	ToggleButton& hoveredBrush(const Brush& brush);

	/// Sets the brush used while pressed.
	/// @param brush Pressed brush.
	ToggleButton& pressedBrush(const Brush& brush);

	/// Sets the pressed state.
	/// @param value true for pressed; false for not pressed.
	ToggleButton& pressed(bool value);

	/// Gets the pressed state.
	bool pressed();

	/// Sets an event handler invoked when the user clicked on the button.
	/// @param func Event handler with new pressed state.
	ToggleButton& onChange(std::function<void(bool pressed)> func);

	UIWIDGET(ToggleButton)
protected:
	virtual void render(Graphics& g) override;
	virtual void renderContent(ui::Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	virtual void onMouseUp(MouseEvent& e) override;
	virtual void onMouseDown(MouseEvent& e) override;
	virtual void onMouseEnter() override;
	virtual void onMouseLeave() override;
	void onInit() override;
	void onBoundValueChange() override;
private:
	void applyStyle(const ButtonStyle& style);
	void preRender(Graphics& g);
	void setText(const std::string& text);
	void raiseOnChange();

	std::function<void(bool value)> m_onChange;
	Brush m_hoverBr, m_pressedBr;
	Label m_label;
	Color m_textColor;
	enum class State { Normal, Hover, Pressed };
	State m_state = State::Normal;
	bool m_eventCalls = false;
};

/// Single-choice selection widget which contains ToggleButton items.
/// @copydetails togglebox
class ToggleBox : public CustomWidget<ToggleBox, Linear>,
	public Bindable<ToggleBox, size_t>
{
public:
	/// Creates a horizontal ToggleBox.
	ToggleBox(Orientation orientation = Orientation::Horizontal);

	/// Creates a ToggleBox from a list of toggle buttons.
	/// @param buttons List of toggle buttons.
	/// @param orientation Orientation of toggle buttons.
	ToggleBox(std::initializer_list<rc<ToggleButton>> buttons, Orientation orientation =
	Orientation::Horizontal);
	/// Creates a ToggleBox from a list of toggle buttons.
	/// @param buttons List of toggle buttons.
	/// @param orientation Orientation of toggle buttons.
	ToggleBox(std::vector<rc<ToggleButton>>&& buttons, Orientation orientation =
		Orientation::Horizontal);
	/// Sets a list of toggle buttons.
	/// @param buttons List of toggle buttons.
	ToggleBox& buttons(std::initializer_list<rc<ToggleButton>> buttons);
	/// Sets a list of toggle buttons.
	/// @param buttons List of toggle buttons.
	ToggleBox& buttons(std::vector<rc<ToggleButton>>&& buttons);
	/// @param button A button.
	ToggleBox& add(const rc<ToggleButton>& button);

	/// Selects an button by index.
	/// @param itemIndex Item index.
	ToggleBox& select(size_t itemIndex);
	/// Returns the currently selected button index or ui::NoSelection if no buttons
	/// is selected.
	size_t selected();
	/// Returns true if any button is selected.
	bool hasSelected();
	/// Registers an event handler invoked when selection is changed by the user.
	/// @param func Event handler receiving the selected button index.
	ToggleBox& onChange(std::function<void(size_t selected)> func);

	UIWIDGET(ToggleBox)
protected:
	void onInit() override;
	void onBoundValueChange() override;
private:
	std::function<void(size_t selected)> m_onChange;
	void connectEvents();
	rc<ToggleButton> item(size_t index);
	void updateUi();
	void raiseOnChange();
	void addItem(const rc<ToggleButton>& button);
	bool m_eventCall = false;
};

}
