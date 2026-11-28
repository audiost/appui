/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/list.h>
#include <appui/combobox.h>

namespace ui
{

/// ComboBox widget that provides selection from a list.
/// @copydetails combobox
class ComboBox : public CustomWidget<ComboBox, Widget>
{
	using super = CustomWidget<ComboBox, Widget>;
public:
    /// Creates a combo box from a vector of widgets.
    /// @param items Items to set.
    ComboBox(std::vector<rc<Widget>>&& items);
    /// Creates a combo box from an initializer list of widgets.
    /// @param items Items to set.
    ComboBox(std::initializer_list<rc<Widget>> items);    
    /// Creates a combo box from a vector of strings.
    /// The strings will be converted to the Text widgets.
    /// @param items String items to set.
    ComboBox(const std::vector<std::string>& items);           
	/// Creates a combo box with the provided list.
	/// @param list List-based widget used to populate the combo box.
	ComboBox(const rc<ListBase>& list);
	/// Creates a combo box with the provided list.
	/// @param list List-based widget used to populate the combo box.
	ComboBox(const rc<ListBox>& list);
	/// Creates a combo box with the provided list and style.
	/// @param list List-based widget used to populate the combo box.
	/// @param style ComboBox style configuration.
	ComboBox(const rc<ListBase>& list, const ComboBoxStyle& style);
	/// Selects the item at the given index.
	/// @param itemIndex Item index to select.
	ComboBox& select(size_t itemIndex);
	/// Returns true if any item is selected.
	bool hasSelected() { return m_list->hasSelected(); }
	/// Gets the index of the selected item.
	/// @return Selected item index.
	size_t	selected();

	/// Returns the number of the items in the combo box's list.
	virtual size_t itemCount() const;

	/// Gets the widget at the given index.
	/// @param itemIndex Item index.
	/// @return The widget item at the index.
	/// @throws std::out_of_range if the `itemIndex` is invalid
	rc<Widget> item(size_t itemIndex);

	/// Gets the item as a specific widget type.
	/// @tparam T Target widget type.
	/// @param itemIndex Item index.
	/// @return Item cast to type T.
	/// @throws ui_error if cannot cast to the specified type.
	/// @throws std::out_of_range if `itemIndex` is invalid
	template<typename T> rc<T> item(size_t itemIndex)
	{
		return m_list->item<T>(itemIndex);
	}

	/// Gets the text of the item.
	/// @param itemIndex Item index.
	/// @return The text of the item if the item's widget is Text; an empty string otherwise.
	/// @throws std::out_of_range if the `itemIndex` is invalid
	std::string itemText(size_t itemIndex);

	/// Sets an event handler invoked when the selection is changed by the user.
	/// @param func Event handler receiving the selected index.
	ComboBox& onChange(std::function<void(size_t itemIndex)> func);
	/// Sets the arrow icon.
	/// @param arrowIcon Arrow icon.
	ComboBox& arrowIcon(const Icon& arrowIcon);
	/// Sets the arrow icon size.
	/// @param size Arrow icon size.
	ComboBox& arrowSize(float size);
	/// Sets the arrow icon color.
	/// @param color Arrow icon color.
	ComboBox& arrowColor(const Color& color);
	/// Shows the selected item, otherwise shows only the arrow button.
	/// @param show Show/hide the selected item.
	ComboBox& showItem(bool show);
	/// Gets the list associated with the combo box.
	/// @tparam T Target list type.
	/// @return Cast to the list type T.
	/// @throws ui_error if cannot cast to the specified type.
	template<typename T> rc<T> list()
	{
		auto list = m_list.dyn_cast<T>();
		if (!list) throw ui_error("ComboBox::item<T> cannot cast to the specified type.");
		return list;
	}

	/// @copydoc Bindable::bind
	template <auto Getter, auto Setter = nullptr, typename ObjectT>
	ComboBox& bind(ObjectT* object){
		m_list->bind<Getter, Setter>(object);
		return *this;
	}

	/// @copydoc Bindable::removeBinding
	void removeBinding();

	UIWIDGET(ComboBox)
protected:
	void onInit() override;
	void render(Graphics& g) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	
	void onMouseDown(MouseEvent& e) override;
	void onKeyDown(KeyEvent& e) override;
	void onHidePopup() override;
	void applyStyle(const ComboBoxStyle& style);
	bool isFocusable(FocusReason) const override { return true; }
private:
	Size setArrowProps(TextInfo& info);
	void renderArrow(Graphics& g, const Size& contentSize);
	rc<ListBase> m_list;
	Icon m_arrowIcon = Icons::ArrowDown;
	float m_arrowSize = 16;
	Color m_arrowColor = Color::Black;
	Size m_itemSize;
	bool m_showItem = true;
	bool m_eventCall = false;
	std::function<void(size_t index)> m_onSelectionChange;
    void updateItemSize(const rc<Widget>& item, TextInfo &info, const LayoutArgs& args);
	void expand();
	void raiseOnChange(size_t selected);
};


}
