/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/button.h>
#include <appui/spacer.h>
#include <appui/combobox.h>

namespace ui
{

/// Represents a tab in the TabView widget.
class Tab {
	/// Defines a tab.
	/// @param title The tab's title.
	/// @param content A widget that will be used as the tab content.
	Tab(const std::string& title, const rc<Widget>& content) : title(title),
		content(content) {}
	/// Defines a tab.
	/// @param icon The tab's icon.
	/// @param title The tab's title.
	/// @param content A widget that will be used as the tab content.
	Tab(const rc<Widget>& icon, const std::string& title, const rc<Widget>& content)
		: icon(icon), title(title), content(content) {}
private:
	/// The tab's icon.
	rc<Widget> icon;
	/// The tab's title.
	std::string title;
	/// A widget that will be used as the tab content.
	rc<Widget> content;
	friend class TabView;
};

/// The TabView class provides a stack of tabbed widgets.
/// @copydetails tabview
class TabView : public CustomWidget<TabView, Linear>
{
public:
	/// Creates a TabView with the specified orientation.
	TabView(Orientation orientation = Orientation::Horizontal);
	/// Creates a TabView with the specified orientation and tabs.
	TabView(Orientation orientation, const std::vector<Tab>& tabs);
	/// Creates a horizontal TabView with the specified style.
	TabView(const TabViewStyle& style);
	/// Creates a TabView with the specified style.
	TabView(Orientation orientation, const TabViewStyle& style);
	/// Adds a tab.
	/// @param title The tab's title.
	/// @param content A widget that will be used as the tab content.
	TabView& add(const std::string& title, const rc<Widget>& content);
	/// Adds a tab.
	/// @param icon The tab's icon widget.
	/// @param title The tab's title widget.
	/// @param content A widget that will be used as the tab content.
	TabView& add(const rc<Widget>& icon, const std::string& title, const rc<Widget>& content);
	/// @brief Selects the current tab.
	/// @param tabIndex Tab index.
	/// @throws std::out_of_range if the `tabIndex` is invalid.
	TabView& select(size_t tabIndex);
	/// Returns the tab's title.
	/// @throws std::out_of_range if the `tabIndex` is invalid.
	const std::string& tabTitle(size_t tabIndex) const;
	/// Returns the tab's content widget.
	/// @throws std::out_of_range if the `tabIndex` is invalid.
	rc<Widget> tabContent(size_t tabIndex) const;
	/// Returns the number of tabs.
	size_t count() const;
	/// Sets an event handler invoked when another tab is selected by the user.
	/// @param func Callback receiving the new tab index.
	TabView& onTabSelect(std::function<void(size_t tabIndex)> func);
	/// Sets an event handler invoked when a tab is about to close. The handler
	/// may return `false` to prevent the tab from closing.
	/// @param func A handler receiving the closing tab index. The handler
	/// will be called when the user clicks on the 'X' button.
	TabView& onTabClosing(std::function<bool(size_t tabIndex)> func);
	/// Returns the currently selected item index or ui::NoSelection if no items
	/// is selected.
	size_t selected() const;
	/// Allows tabs to be closed by the user.
	TabView& canClose();
	/// Removes all tabs. The %TabView events will not be raised.
	void clear();
	/// Specifies the width of the tab titles.
	/// @param width The width of the tab titles.
	TabView& titleWidth(Dim width);

	/// Sets the font name.
	/// @param name Font family/name.
	TabView& font(const std::string& name);
	/// Sets the font size.
	/// @param size Font size.
	TabView& fontSize(float size);
	/// Sets the text color.
	/// @param color Text color.
	TabView& textColor(Color color);
	/// Sets the brush for the selected tab.
	/// @param brush A brush or color.
	TabView& selectedBrush(const Brush& brush);

	UIWIDGET(TabView);
protected:
	void onInit() override;
private:
	rc<ListView> m_selector;
	rc<Divider> m_div;
	rc<ComboBox> m_tabBox;
	size_t m_selected = ui::NoSelection;
	std::vector<Tab> m_tabs;
	Color m_selectedColor;
	Color m_hoveredColor;
	bool m_eventCall = false;
	bool m_canClose = false;
	std::function<void(size_t tabIndex)> m_onChange;
	std::function<bool(size_t tabIndex)> m_onClosing;
	void raiseOnChange(size_t tabIndex);
	void rebuildSelector();
	void selectorOnChange(size_t tabIndex);
	void selectorCloseTab(size_t tabIndex);
	void setSelected(size_t tabIndex);
	rc<ListView> tabBoxList();
	float m_fontSize;
	std::string m_font;
	Color m_textColor;
	Dim m_titleWidth = Dim::WrapContent;
};

}