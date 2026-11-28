/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <any>
#include <utility>
#include <appui/checkbox.h>
#include <appui/utf.h>
#include <appui/binding.h>

namespace ui
{

/// Single-choice selection widget.
/// @copydetails radiobox
template<typename T>
class RadioBox : public CustomWidget<RadioBox<T>, Linear>,
	public Bindable<RadioBox<T>, T, true>
{
    using super = Linear;
public:
	/// Creates a vertical RadioBox.
	RadioBox() {
		this->setOrientation(Orientation::Vertical);
		super::applyStyle(Theme::current().RadioBox);
	}

	/// Creates a RadioBox from a list of values (uses current theme style).
	/// @param items Radio options.
	RadioBox(const std::vector<T>& items) :
		RadioBox(items, Theme::current().RadioBoxButton) {}

	/// Creates a RadioBox from a list of values with a style.
	/// @param items Radio options.
	/// @param style Radio style for buttons.
	RadioBox(const std::vector<T>& items,
		const RadioStyle& style) : RadioBox()
	{
		for (int i = 0; i < items.size(); i++)
		{
			if constexpr (std::is_same_v<T, std::string>)
				this->addItem(items[i], style, items[i]);
			else
				this->addItem(std::to_string(items[i]), style, items[i]);
		}
	}

	/// Creates a RadioBox from (label, value) pairs.
	/// @param items Options as (label, value).
	RadioBox(const std::vector<std::pair<std::string, T>>& items) : RadioBox()
	{
		setItems(items, Theme::current().RadioBoxButton);
	}

	/// Creates a RadioBox from (label, value) pairs with a style.
	/// @param items Options as (label, value).
	/// @param style Radio style for buttons.
	RadioBox(const std::vector<std::pair<std::string, T>>& items,
		const RadioStyle& style) : RadioBox()
	{
		setItems(items, style);
	}

	/// Applies a new style for RadioBox itself.
	/// @param style Style to apply.
	RadioBox& style(const Style& style)
	{
		this->applyStyle(style);
		return *this;
	}

	/// Sets the selected value.
	/// @param value Value to select.
	RadioBox& value(const T& value)
	{
        if (selectByValue(value))
            this->setBoundValue(value);
		return *this;
	}

	/// Reads the currently selected value.
	/// @param value Output value.
	/// @return True if there is a selected value.
	bool getValue(T& value)
	{
		std::any v;
		if (!getSelectedValue(v)) return false;

		value = std::any_cast<T>(v);
		return true;
	}

	/// Registers an event handler invoked when selection is changed by the user.
	/// @param func Event handler receiving the selected value.
	RadioBox& onChange(std::function<void(const T& value)> func)
	{
		m_onChange = func;
		return *this;
	}

	/// Registers an event handler invoked when the selected index is changed by the user.
	/// @param func Event handler receiving the new index.
	RadioBox& onIndexChange(std::function<void(int index)> func)
	{
		m_onIndexChange = func;
		return *this;
	}

	/// Sets the RadioBox orientation.
	/// @param value Orientation (vertical/horizontal).
	RadioBox& orientation(Orientation value)
	{
		this->setOrientation(value);
		return *this;
	}

	UIWIDGET(RadioBox<T>)
protected:

	bool isFocusable(FocusReason) const override { return true; }

	void onKeyDown(KeyEvent& e) override {
		if (this->getOrientation() == Orientation::Vertical) {
			if (e.key == Key::Down)
			{
				e.setHandled();
				selectByIndex(m_selected + 1);
			}
			else if (e.key == Key::Up)
			{
				e.setHandled();
				selectByIndex(m_selected - 1);
			}
		}
		else {
			if (e.key == Key::Left)
			{
				e.setHandled();
				selectByIndex(m_selected - 1);
			}
			else if (e.key == Key::Right)
			{
				e.setHandled();
				selectByIndex(m_selected + 1);
			}
		}
	}

	void onSelectionChanged(const std::any& value)
	{
		onSelectionChanged(std::any_cast<T>(value));
	}

	void onSelectionChanged(const T& value)
	{
		if (!this->active()) return;
		LOCK_CALL(m_eventCall);

		this->setBoundValue(value);
		if (m_onChange)	m_onChange(value);
		if (m_onIndexChange) m_onIndexChange(this->m_selected);
	}

	void onInit() override
	{
		super::onInit();
        for (int i = 0; i < this->childCount(); i++)
			checkBox(i)->onClick([this](CheckBox* cb) { cbPress(cb); });
		this->initBinding();
	}

	void onBoundValueChange() override
	{
		selectByValue(this->getBoundValue());
	}

private:
	int m_selected = -1;
	bool m_eventCall = false;
	std::function<void(const T& value)> m_onChange;
	std::function<void(int index)> m_onIndexChange;

	virtual void render(Graphics& g) override
	{
        for (int i = 0; i < this->childCount(); i++)
			checkBox(i)->enabled(this->enabled());
		super::render(g);
	}

	void addItem(const std::string& title, const CheckBoxStyle& style, const std::any& value)
	{
		rc<CheckBox> cb(new CheckBox(title, style, value));
		cb->focusable(false);
		this->addChild(cb);
	}

	rc<CheckBox> checkBox(int index)
	{
        return this->child(index).template st_cast<CheckBox>();
	}

	void setItems(const std::vector<std::pair<std::string, T>>& items,
		const RadioStyle& style)
	{
		this->clear();
		for (auto& item : items)
			this->addItem(
				std::get<0>(item),
				style,
				std::get<1>(item)
			);
	}

	bool selectByValue(const T& value)
	{
        for (int i = 0; i < this->childCount(); i++) {
			checkBox(i)->checked(false);
		}

        for (int i = 0; i < this->childCount(); i++) {
			std::any iVal = this->checkBox(i)->tag();
			if (std::any_cast<T>(iVal) == value)
			{
				m_selected = i;
				checkBox(m_selected)->setCheckState(true);
				return true;
			}
		}

		return false;
	}

	bool getSelectedValue(std::any& value)
	{
		if (m_selected < 0) return false;
		value = checkBox(m_selected)->m_tag;
		return true;
	}

	void cbPress(CheckBox* cb)
	{
		this->focus();
        for (int i = 0; i < this->childCount(); i++)
		{
            rc<Widget> item = this->child(i);
			if (item == cb)
			{
				if (m_selected != i)
				{
					m_selected = i;
					onSelectionChanged(checkBox(i)->m_tag);
				}
			}
			else
			{
				checkBox(i)->setCheckState(false);
			}
		}
	}

	void selectByIndex(int index) 
	{
		if (index == m_selected ||
			index < 0 ||
			index >= this->childCount()) return;

		checkBox(index)->setCheckState(true);
		cbPress(checkBox(index));
	}
};

}
