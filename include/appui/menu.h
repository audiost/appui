/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/layout.h>
#include <appui/list.h>

namespace ui
{

class Menu;

/// Key modifiers for MenuItem shortcuts.
struct MenuMod
{
	/// Enables Alt modifier.
	MenuMod& alt() { k |= 1; return *this; }
	/// Enables Control modifier.
	MenuMod& control() { k |= 2; return *this; }
	/// Enables Shift modifier.
	MenuMod& shift() { k |= 4; return *this; }
	/// Enables Command modifier.
	MenuMod& command() { k |= 8; return *this; }
	/// Enables Command or Control modifier. This method can be used to react
	/// to the Command modifier under macOS and to the Control modifier under other 
	/// operating systems.
	MenuMod& cmdCtrl() { k |= 8; k |= 2; cmdctrl = true; return *this; }
	bool operator ==(const MenuMod& m) const { return k == m.k; }
	bool operator ==(const ModKeys& m) const;
private:
	unsigned char k = 0;
	bool cmdctrl = false;
};

/// Menu item widget with optional sub-items and event handlers.
class MenuItem : public Widget
{
	using super = Widget;
public:
	/// Creates a menu item with a title.
	/// @param title Item title.
	MenuItem(const std::string& title);
	/// Sets the menu item's child items.
	/// @param items Child items.
	MenuItem& items(std::vector<rc<MenuItem>>&& items);
	/// Adds a child menu item.
	/// @param menu Child menu item.
	MenuItem& add(const rc<MenuItem>& menu);
	/// Removes the child item at the given index.
	/// @param index Child index.
	void remove(size_t index);
	/// Returns the number of child items.
	size_t count() const;
	/// Sets the checked state.
	/// @param checked Checked state.
	MenuItem& checked(bool checked);
	/// Returns the checked state.
	bool checked() const;
	/// Sets the enabled state.
	/// @param enabled Enabled state.
	MenuItem& enabled(bool enabled);
	/// Returns whether the item is enabled.
	/// @return True if enabled.
	bool enabled() { return super::enabled(); }
	/// Sets a keyboard shortcut with modifiers and a key.
	/// @param modifiers Modifier keys.
	/// @param key Shortcut key.
	/// @param abbr Shortcut abbreviation/label.
	MenuItem& key(MenuMod modifiers, Key key, const std::string& abbr);
	/// Sets a keyboard shortcut.
	/// @param key Shortcut key.
	/// @param abbr Shortcut abbreviation/label.
	MenuItem& key(Key key, const std::string& abbr);
	/// Registers a click handler that receives the clicked MenuItem.
	/// @param func Callback receiving the clicked item.
	MenuItem& onClick(std::function<void(MenuItem& item)> func);
	/// Registers a click handler without arguments.
	/// @param func Callback invoked on click.
	MenuItem& onClick(std::function<void()> func);
	/// Sets a callback which will be executed before the item is rendered.
	/// The callback can check the current application state and 
	/// for example enable/disable the item.
	/// @param func A callback function.
	MenuItem& preRender(std::function<void(MenuItem& item)> func);
	UIWIDGET(MenuItem)
protected:
	void render(Graphics& g) override final;
	void renderContent(Graphics& g, const Size& contentSize) override final;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override final;
	float isDivider(Orientation) override;
	void onMouseDown(MouseEvent& e) override;
	void onMouseEnter() override;
	void onMouseLeave() override;
	virtual size_t childCount() const override;
	virtual rc<Widget> child(size_t index) override;
	FindResult findMenuWidget(const Point& parentPoint, Point& outPoint);
	void onInit() override;
	void beforeLayout() override;
private:
    using super::renderPopup;
	using super::visibility;
	bool matchShortcut(const KeyEvent& e);
	bool handleShortcuts(const KeyEvent& e);
	Size getCheckSize(TextInfo& info);
	void click();
	void renderPopup(Graphics& g, const Size& window, const Point& pos);
	void renderPopupAt(Graphics& g, const Size& window, const Point& pos);
	bool isDiv() const { return m_title.empty(); }
	bool isRoot() const { return m_isRoot; }
	bool isSub() const;
	bool hasItems() const;
	bool isExpanded() const { return m_isExpanded; }
	bool isRootAndExpanded() { return isRoot() && isExpanded(); }
	bool isSubAndExpanded() const { return isSub() && isExpanded(); }
	void collapse();
	void collapseItems();
	void expand();
	void setAsRootItem() { m_isRoot = true; }
	rc<MenuItem> item(int64_t index);
	void setFontProps(TextInfo& g);
	rc<MenuItem> findParent(const rc<MenuItem>& root, const rc<MenuItem>& child);
	Menu* m_bar = nullptr;
	void setBar(Menu* bar, bool isRootMenu = false);
	rc<ListBox> m_list;
	bool m_checked = false;
	std::string m_abbr;
	Key m_key = Key::None;
	MenuMod m_modifiers;
	std::string m_title;
	std::function<void(MenuItem& item)> m_onClickPar;
	std::function<void()> m_onClick;
	std::function<void(MenuItem& item)> m_preRender;
	bool m_hover = false;
	bool m_isRoot = false;
	bool m_isExpanded = false;

	friend class Menu;
};

/// A menu separator item.
class MenuSeparator : public MenuItem
{
public:
	/// Creates a menu separator.
	MenuSeparator();
};

/// A menu widget containing menu items and sub-menus.
/// @copydetails menu
class Menu : public CustomWidget<Menu, Linear>
{
	using super = CustomWidget<Menu, Linear>;
public:
	/// Creates a menu with the given orientation.
	/// @param orientation Menu orientation.
	Menu(Orientation orientation = Orientation::Horizontal);
	/// Sets the menu style.
	/// @param style Menu style.
	Menu& style(const MenuStyle& style);
	/// Sets the menu items.
	/// @param items Menu items.
	Menu& items(const std::vector<rc<MenuItem>>& items);
	/// Adds a menu item.
	/// @param menu Menu item to add.
	Menu& add(const rc<MenuItem>& menu);
	/// Removes the item at the given index.
	/// @param index Item index.
	void remove(size_t index);
	/// Returns the number of menu items.
	size_t count() const;
	/// Sets the font name.
	/// @param name Font name.
	Menu& font(const std::string& name);
	/// Sets the font size.
	/// @param size Font size.
	Menu& fontSize(float size);
	/// Sets the text color.
	/// @param color Text color.
	Menu& textColor(const Color& color);
	/// Sets the selected text color.
	/// @param color Selected text color.
	Menu& selectedColor(const Color& color);
	/// Sets the width of separators.
	/// @param width Separator width.
	Menu& separatorWidth(float width);
	/// Sets the separator color.
	/// @param color Separator color.
	Menu& separatorColor(const Color& color);
	/// Sets the item padding.
	/// @param padding Item padding.
	Menu& itemPadding(Padding padding);
	/// Sets sub-menu style.
	/// @param style Sub-menu style.
	Menu& subMenu(const Style& style);
	/// Sets menu visibility.
	/// @param visible Whether the menu is visible.
	Menu& visible(bool visible);
	using super::visible;
	UIWIDGET(Menu)
protected:
	void onInit() override;
	void renderPopup(Graphics& g, const PopupArgs& args) override;
	void onHidePopup() override;
	FindResult findWidgetAtPoint(const Point& parentPoint) override;
private:
	bool hasExpanded();
	using super::visibility;
	void handleShortcuts(KeyEvent& e);
	void onClick(const rc<MenuItem>& item);
	void collapse();
	void collapseParentItems(const rc<MenuItem>& item);
	void onHover(const rc<MenuItem>& item);
	void onHoverEnd(const rc<MenuItem>& item);
	rc<MenuItem> findParent(const rc<MenuItem>& item);
	void updateItems();
	rc<MenuItem> item(size_t index);
	std::string m_font = Font::Regular;
	float m_fontSize = 16;
	Color m_textColor = Color::Black;
	Color m_hoverColor = Color::LightGray;
	float m_hoverCornerRadius = 0;
	float m_dividerWidth = 1;
	Color m_dividerColor = Color::LightGray;
	Padding m_itemPadding;
	ListStyle m_subMenu;
	friend class MenuItem;
	friend class Window;
};

}

