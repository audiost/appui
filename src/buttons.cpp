// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/button.h>

namespace ui
{

Button::Button(themed th) : m_label(themed::no)
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	m_label.text(" ");
	m_label.textAlignCenter();
	m_label.textAlignVCenter();

	if (themed::yes == th)
		applyStyle(Theme::current().Button);
}

Button::Button(const std::string& text) : Button()
{
	setText(text);
}

Button::Button(const Icon& icon) : Button() {
	setText(icon.str());
	font(icon.font());
}

Button::Button(const Icon& icon, const ButtonStyle& style) : Button(themed::no) {
	applyStyle(style);
	setText(icon.str());
	font(icon.font());
}

Button::Button(const std::string& text, const ButtonStyle& style) : Button(themed::no)
{
	setText(text);
	applyStyle(style);
}

Button& Button::text(const std::string& text)
{
	setText(text);
	return *this;
}

Button& Button::textAlignLeft()
{
	m_label.textAlignLeft();
	return *this;
}

Button& Button::textAlignCenter()
{
	m_label.textAlignCenter();
	return *this;
}

Button& Button::textAlignRight()
{
	m_label.textAlignRight();
	return *this;
}

void Button::applyStyle(const ButtonStyle& style)
{
	Widget::applyStyle(style);
	fontSize(style.fontSize);
	textColor(style.textColor);
	font(style.font);
	pressedBrush(style.pressedBrush);
	hoveredBrush(style.hoveredBrush);
}

Button& Button::font(const std::string& name)
{
	m_label.font(name);
	refresh();
	return *this;
}

Button& Button::fontSize(float size)
{
	m_label.fontSize(size);
	refresh();
	return *this;
}

Button& Button::textColor(Color color)
{
	m_label.textColor(color);
	m_textColor = color;
	refresh();
	return *this;
}

Button& Button::hoveredBrush(const Brush& br)
{
	m_hoverBr = br;
	return *this;
}

Button& Button::pressedBrush(const Brush& br)
{
	m_pressedBr = br;
	return *this;
}

Button& Button::onClick(std::function<void()> func)
{
	m_onPress = func;
	return *this;
}

Button& Button::focusable(bool value)
{
	m_isFocusable = value;
	return *this;
}

void Button::render(Graphics& g)
{
	Brush backgr = background();
	preRender(g);
	super::render(g);
	background(backgr);
}

void Button::preRender(Graphics& g)
{
	if (!enabled())
	{
		m_label.textColor(m_textColor.withOpacity((float)Scheme::current().disabledOpacity));
		background(disabledColor());
		return;
	}
	else
	{
		m_label.textColor(m_textColor);
	}

	if (m_state == State::Hover)
	{
		background(m_hoverBr);
	}
	else if (m_state == State::Pressed)
	{
		background(m_pressedBr);
	}
}

void Button::setText(const std::string& text)
{
	m_label.text(text);
	m_label.singleLine(text.find('\n') == std::string::npos);
	refresh();
}

void Button::renderContent(ui::Graphics& g, const Size& contentSize)
{
	m_label.renderContent(g, contentSize);
}

Size Button::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return m_label.desiredContentSize(info, args);
}

void Button::onMouseUp(MouseEvent& e)
{
	e.setHandled();

	if (m_state == State::Pressed)
	{
		m_state = State::Hover;
		refresh();

		if (m_onPress)
			m_onPress();
	}
}

void Button::onMouseDown(MouseEvent& e)
{
	if (e.button != MouseButton::Left) return;
	e.setHandled();
	m_state = State::Pressed;
	refresh();
}

void Button::onMouseEnter()
{
	m_state = State::Hover;
	refresh();
}

void Button::onMouseLeave()
{
	m_state = State::Normal;
	refresh();
}

void Button::onKeyDown(KeyEvent& e)
{
	if ((e.key == Key::Enter || e.key == Key::Space) && m_onPress)
	{
		e.setHandled();
		m_onPress();
	}
}

bool Button::isFocusable(FocusReason reason) const
{
	return reason == FocusReason::TabKey ? m_isFocusable : false;
}

////////////////////////////////////////////////////////////////////////////////
// TOOL BUTTON
////////////////////////////////////////////////////////////////////////////////

ToggleButton::ToggleButton(themed th) : m_label(themed::no)
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	m_label.text(" ");
	m_label.textAlignCenter();
	m_label.textAlignVCenter();

	if (themed::yes == th)
		applyStyle(Theme::current().ToggleButton);
}

ToggleButton::ToggleButton(const std::string& text) : ToggleButton()
{
	setText(text);
}

ToggleButton::ToggleButton(const std::string& text, const ToggleButtonStyle& style) : ToggleButton(themed::no)
{
	setText(text);
	applyStyle(style);
}

ToggleButton::ToggleButton(const Icon& icon) : ToggleButton() {
	setText(icon.str());
	font(icon.font());
}

ToggleButton::ToggleButton(const Icon& icon, const ToggleButtonStyle& style) : ToggleButton(themed::no) {
	applyStyle(style);
	setText(icon.str());
	font(icon.font());
}

ToggleButton& ToggleButton::text(const std::string& text)
{
	setText(text);
	return *this;
}

ToggleButton& ToggleButton::textAlignLeft()
{
	m_label.textAlignLeft();
	return *this;
}

ToggleButton& ToggleButton::textAlignCenter()
{
	m_label.textAlignCenter();
	return *this;
}

ToggleButton& ToggleButton::textAlignRight()
{
	m_label.textAlignRight();
	return *this;
}

void ToggleButton::applyStyle(const ButtonStyle& style)
{
	Widget::applyStyle(style);
	fontSize(style.fontSize);
	textColor(style.textColor);
	font(style.font);
	pressedBrush(style.pressedBrush);
	hoveredBrush(style.hoveredBrush);
}

ToggleButton& ToggleButton::font(const std::string& name)
{
	m_label.font(name);
	refresh();
	return *this;
}

ToggleButton& ToggleButton::fontSize(float size)
{
	m_label.fontSize(size);
	refresh();
	return *this;
}

ToggleButton& ToggleButton::textColor(Color color)
{
	m_label.textColor(color);
	m_textColor = color;
	refresh();
	return *this;
}

ToggleButton& ToggleButton::hoveredBrush(const Brush& br)
{
	m_hoverBr = br;
	refresh();
	return *this;
}

ToggleButton& ToggleButton::pressedBrush(const Brush& br)
{
	m_pressedBr = br;
	return *this;
}

ToggleButton& ToggleButton::pressed(bool value)
{
	setBoundValue(value);
	refresh();
	return *this;
}

bool ToggleButton::pressed()
{
	return getBoundValue();
}

ToggleButton& ToggleButton::onChange(std::function<void(bool value)> func)
{
	m_onChange = func;
	return *this;
}

void ToggleButton::render(Graphics& g)
{
	Brush backgr = background();
	preRender(g);
	super::render(g);
	background(backgr);
}

void ToggleButton::preRender(Graphics& g)
{
	if (!enabled())
	{
		m_label.textColor(m_textColor.withOpacity((float)Scheme::current().disabledOpacity));
		background(disabledColor());
		return;
	}
	else
	{
		m_label.textColor(m_textColor);
	}

	if (m_state == State::Hover)
	{
		background(m_hoverBr);
	}
	else if (m_state == State::Pressed || pressed())
	{
		background(m_pressedBr);
	}
}

void ToggleButton::setText(const std::string& text)
{
	m_label.text(text);
	m_label.singleLine(text.find('\n') == std::string::npos);
	refresh();
}

void ToggleButton::renderContent(ui::Graphics& g, const Size& contentSize)
{
	m_label.renderContent(g, contentSize);
}

Size ToggleButton::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return m_label.desiredContentSize(info, args);
}

void ToggleButton::onMouseDown(MouseEvent& e)
{
	if (e.button != MouseButton::Left) return;
	e.setHandled();
	m_state = State::Pressed;
	refresh();
}

void ToggleButton::onMouseUp(MouseEvent& e)
{
	e.setHandled();

	if (m_state == State::Pressed)
	{
		m_state = State::Normal;
		pressed(!pressed());
		raiseOnChange();
	}
}

void ToggleButton::raiseOnChange()
{
	if (!active()) return;
	LOCK_CALL(m_eventCalls);

	if (m_onChange)
		m_onChange(pressed());
}

void ToggleButton::onMouseEnter()
{
	m_state = State::Hover;
	refresh();
}

void ToggleButton::onMouseLeave()
{
	m_state = State::Normal;	
	refresh();
}

void ToggleButton::onInit()
{
	super::onInit();
	initBinding();
}

void ToggleButton::onBoundValueChange()
{
	refresh();
}


// SPECIAL

TextButton::TextButton(const std::string& text) : 
	TextButton(text, Theme::current().TextButton){}

TextButton::TextButton(const std::string& text, const TextButtonStyle& style) :
	super(text, style) {}

TextButton::TextButton(const Icon& icon, const TextButtonStyle& style) :
	super(icon, style) {
	font(icon.font());
}

TextButton::TextButton(const Icon& icon) :
	TextButton(icon, Theme::current().TextButton) {}

OutlinedButton::OutlinedButton(const std::string& text) : 
	OutlinedButton(text, Theme::current().OutlinedButton) {}

OutlinedButton::OutlinedButton(const std::string& text, const OutlinedButtonStyle& style) 
	: super(text, style) {}

OutlinedButton::OutlinedButton(const Icon& icon)
	: OutlinedButton(icon, Theme::current().OutlinedButton) {}

OutlinedButton::OutlinedButton(const Icon& icon, const OutlinedButtonStyle& style)
	: super(icon.str(), style) {
	font(icon.font());
}

ToolButton::ToolButton(const std::string& text) : 
	ToolButton(text, Theme::current().ToolButton) {}

ToolButton::ToolButton(const std::string& text, const ToolButtonStyle& style) 
	: super(text, style) {}

ToolButton::ToolButton(const Icon& icon)
	: ToolButton(icon, Theme::current().ToolButton) {}

ToolButton::ToolButton(const Icon& icon, const ToolButtonStyle& style)
	: super(icon.str(), style) {
	font(icon.font());
}

// ToggleBox

ToggleBox::ToggleBox(Orientation orientation)
{
	applyStyle(Style());
	setOrientation(orientation);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	setBoundValue(NoSelection);
}

ToggleBox::ToggleBox(std::initializer_list<rc<ToggleButton>> items, Orientation orientation) 
	: ToggleBox(orientation)
{
	buttons(std::move(items));
}

ToggleBox::ToggleBox(std::vector<rc<ToggleButton>>&& buttons, Orientation orientation)
	: ToggleBox(orientation)
{
	this->buttons(std::move(buttons));
}

ToggleBox& ToggleBox::select(size_t itemIndex)
{
	if (itemIndex >= childCount()) return *this;

	if (setBoundValue(itemIndex))
		updateUi();

	return *this;
}

void ToggleBox::onBoundValueChange()
{
	updateUi();
}

void ToggleBox::updateUi() {
	for (size_t i = 0; i < childCount(); i++)
		item(i)->pressed(false);

	size_t index = getBoundValue();
	if (index >= childCount()) return;

	item(index)->pressed(true);
	refresh();
}

void ToggleBox::raiseOnChange()
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	size_t index = getBoundValue();
	if (index >= childCount()) return;

	if (m_onChange)
		m_onChange(index);
}

void ToggleBox::addItem(const rc<ToggleButton>& button)
{
	addChild(button);
	connectEvents();
	refresh();
}

size_t ToggleBox::selected()
{
	return getBoundValue();
}

bool ToggleBox::hasSelected()
{
	return getBoundValue() != NoSelection;
}

ToggleBox& ToggleBox::onChange(std::function<void(size_t selected)> func)
{
	m_onChange = func;
	return *this;
}

void ToggleBox::onInit()
{
	Linear::onInit();
	initBinding();
	connectEvents();
}

void ToggleBox::connectEvents()
{
	if (!active()) return;

	for (size_t i = 0; i < childCount(); i++)
	{
		item(i)->onChange([this, i](auto pressed) {
			if (pressed) {
				select(i);
				raiseOnChange();
			}
			else if (i == getBoundValue())
				item(i)->pressed(true);
		});
	}
}

rc<ToggleButton> ToggleBox::item(size_t index)
{
	return child(index).st_cast<ToggleButton>();
}

ToggleBox& ToggleBox::buttons(std::initializer_list<rc<ToggleButton>> items)
{
	clear();
	for (auto& item : items)
		addChild(item);
	connectEvents();
	refresh();
	return *this;
}

ToggleBox& ToggleBox::buttons(std::vector<rc<ToggleButton>>&& buttons)
{
	clear();
	for (auto& item : buttons)
		addChild(item);
	connectEvents();
	refresh();
	return *this;
}

ToggleBox& ToggleBox::add(const rc<ToggleButton>& button)
{
	addItem(button);
	return *this;
}

}
