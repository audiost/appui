// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/menu.h>
#include <appui/utf.h>
#include "mix.h"

#define CHECK_TITLE_SPACE 5

namespace ui
{

MenuItem::MenuItem(const std::string& title)
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);

	if (!title.empty())
	{
		m_title = title;
		m_list = new ListBox();
		m_list->expandItemWidth();
	}
}

MenuItem& MenuItem::items(std::vector<rc<MenuItem>>&& items)
{
	if (isDiv()) return *this;

	m_list->clear();
	for (auto& item : items)
		add(item);
	refresh();
	return *this;
}

MenuItem& MenuItem::add(const rc<MenuItem>& menu)
{
	if (isDiv()) return *this;

	m_list->add(menu);
	item(count() - 1)->setBar(m_bar);
	refresh();
	return *this;
}

void MenuItem::remove(size_t index)
{
	if (isDiv()) return;

	m_list->remove((int64_t)index);
	refresh();
}

size_t MenuItem::count() const
{
	if (isDiv()) return 0;
	return ((ListBox*)m_list)->itemCount();
}

MenuItem& MenuItem::checked(bool checked)
{
	if (isDiv() || isSub() || isRoot()) return *this;

	m_checked = checked;
	refresh();
	return *this;
}

bool MenuItem::checked() const
{
	return m_checked;
}

MenuItem& MenuItem::enabled(bool value)
{
	if (!isDiv())
		super::enabled(value);
	return *this;
}

bool MenuItem::matchShortcut(const KeyEvent& e)
{
	if (m_key == Key::None) return false;

	return (m_key == e.key && m_modifiers == e.modifiers);
}

bool MenuItem::handleShortcuts(const KeyEvent& e)
{
	if (isDiv() || !enabled() || !visible()) return false;

	if (matchShortcut(e))
	{
		click();
		return true;
	}

	for (size_t i = 0; i < count(); i++)
	{
		if (item(i)->handleShortcuts(e))
			return true;
	}

	return false;
}

MenuItem& MenuItem::key(MenuMod modifiers, Key key, const std::string& abbr)
{
	if (isDiv()) return *this;

	m_abbr = abbr;
	m_key = key;
	m_modifiers = modifiers;
	return *this;
}

MenuItem& MenuItem::key(Key key, const std::string& abbr)
{
	if (isDiv()) return *this;

	m_abbr = abbr;
	m_key = key;
	return *this;
}

MenuItem& MenuItem::onClick(std::function<void()> func)
{
	if (isDiv()) return *this;
	m_onClick = func;
	return *this;
}

MenuItem& MenuItem::preRender(std::function<void(MenuItem& item)> func)
{
	if (isDiv()) return *this;
	m_preRender = func;
	return *this;
}

MenuItem& MenuItem::onClick(std::function<void(MenuItem& item)> func)
{
	if (isDiv()) return *this;
	m_onClickPar = func;
	return *this;
}

void MenuItem::render(Graphics& g)
{
	if (!visible()) return;

	if (isDiv())
	{
		Brush bg = background();
		background(m_bar->m_dividerColor);
		super::render(g);
		background(bg);
		return;
	}

	if ((m_hover || m_isExpanded) && enabled())
	{
		Brush bg = background();
		background(m_bar->m_hoverColor);
		super::render(g);
		background(bg);
		return;
	}

	super::render(g);
}

void MenuItem::renderContent(ui::Graphics& g, const Size& contentSize)
{
	if (isDiv()) return;

	g.setFillColor(m_bar->m_textColor.withOpacity(enabled() ? 1.f : (float)Scheme::current().disabledOpacity));

	if (isRoot())
	{
		setFontProps(g);
		g.setTextAlign(HAlign::Center, VAlign::Center);
		g.drawText(contentSize.center(), m_title);
	}
	else if (isSub())
	{
		Size check = getCheckSize(g);

		setFontProps(g);
		g.setFontName(Font::Icons);
		Size caret = g.getTextSize(Icons::ChevronRight);

		// clip and draw the title
		g.save();
		g.clip(Rect(check.width + CHECK_TITLE_SPACE, 0,
			contentSize.width - (check.width + CHECK_TITLE_SPACE * 2.f + caret.width),
			contentSize.height));
		setFontProps(g);
		g.drawText(Point(check.width + CHECK_TITLE_SPACE, 0), m_title);
		g.restore();

		// draw the arrow
		g.setFontName(Font::Icons);
		g.drawText(Point(contentSize.width - caret.width,
			(contentSize.height - caret.height) / 2.f), Icons::ChevronRight);
	}
	else
	{
		Size check = getCheckSize(g);
		if (m_checked)
			g.drawText(Point(0, (contentSize.height - check.height) / 2.f), Icons::Check);

		setFontProps(g);
		Size abbr = g.getTextSize(m_abbr);

		// clip and draw the title
		g.save();
		g.clip(Rect(check.width + CHECK_TITLE_SPACE, 0,
			contentSize.width - (check.width + CHECK_TITLE_SPACE * 2.f + abbr.width),
			contentSize.height));
		g.drawText(Point(check.width + CHECK_TITLE_SPACE, 0), m_title);
		g.restore();

		// draw the key abbreviation
		g.drawText(Point(contentSize.width - abbr.width, 0), m_abbr);
	}
}

Size MenuItem::getCheckSize(TextInfo& info)
{
	info.setFontName(Font::Icons);
	info.setFontSize(m_bar->m_fontSize - 4);
	return info.getTextSize(Icons::Check);
}

Size MenuItem::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	if (isDiv()) return Size::null;

	Size result;
	stringstream line;

	if (isRoot())
	{
		setFontProps(info);
		line << "   " << m_title << "   ";
		return info.getTextSize(line.str());
	}
	else if (isSub())
	{
		Size check = getCheckSize(info);
		line << m_title << "     " << Icons::ChevronRight.str();
		setFontProps(info);
		result = info.getTextSize(line.str());
		result.width += (check.width + CHECK_TITLE_SPACE);
		return result;
	}
	else
	{
		Size check = getCheckSize(info);
		line << m_title << "     " << m_abbr;
		setFontProps(info);
		result = info.getTextSize(line.str());
		result.width += (check.width + CHECK_TITLE_SPACE);
		return result;
	}
}

void MenuItem::setBar(Menu* bar, bool isRootMenu)
{
	if (!bar) return;

	m_bar = bar;
	padding(bar->m_itemPadding);
	cornerRadius(bar->m_hoverCornerRadius);

	if (isDiv()) {
		height(m_bar->m_dividerWidth);
		background(m_bar->m_dividerColor);
	}

	if (m_list) {
		m_list->applyStyle(bar->m_subMenu);
		ScrollerStyle scroll = Theme::current().Scroller;
		scroll.padding = 1;
		scroll.minThumbSize = 4;
		scroll.background = Brush(); // disable background
		m_list->scrollerStyle(scroll);
	}

	m_isRoot = isRootMenu;

	for (size_t i = 0; i < count(); i++)
	{
		item(i)->setBar(bar);
	}
}

float MenuItem::isDivider(Orientation)
{
	return m_title.empty() ? 1.f : 0;
}

void MenuItem::onMouseDown(MouseEvent& e)
{
	e.setHandled();
	if (isDiv() || e.button != MouseButton::Left) return;

	m_bar->onClick(this);
}

void MenuItem::onMouseEnter()
{
	if (isDiv()) return;
	if (isRoot())
	{
		m_hover = true;
		refresh();
	}
	m_bar->onHover(this);
}

void MenuItem::onMouseLeave()
{
	if (isDiv()) return;
	if (m_hover)
	{
		m_hover = false;
		refresh();
		m_bar->onHoverEnd(this);
	}
}

size_t MenuItem::childCount() const
{
	return (isSub() || isRoot()) && isExpanded() ? 1 : 0;
}

rc<Widget> MenuItem::child(size_t index)
{
	return m_list;
}

FindResult MenuItem::findMenuWidget(const Point& parentPoint, Point& outPoint)
{
	if (isDiv()) return FindResult();

	for (size_t i = 0; i < count(); i++)
	{
		if (item(i)->isExpanded())
		{
			auto result = item(i)->findMenuWidget(parentPoint, outPoint);
			if (result) return result;
		}
	}

	return m_list->findWidgetAtPoint(parentPoint);
}

void MenuItem::onInit()
{
	super::onInit();
	if (m_list)
	{
		m_list->onMainOffsetChange([this]() {
			//collapseItems();
			//refresh();
			});
	}
}

void MenuItem::beforeLayout()
{
	if (m_preRender) m_preRender(*this);
}

void MenuItem::click()
{
	if (m_onClickPar)
		m_onClickPar(*this);
	if (m_onClick)
		m_onClick();
}

void MenuItem::renderPopup(Graphics& g, const Size& window, const Point& pos)
{
	if (isDiv()) return;

	if (isExpanded())
		renderPopupAt(g, window, pos);

	for (size_t i = 0; i < count(); i++)
	{
		auto item = this->item(i);
		if (item->isSubAndExpanded())
		{
			Point newPos = pos + item->renderPosition();
			newPos.move(item->renderSize().width, 0);
			item->renderPopup(g, window, newPos);
			return;
		}
	}
}

void MenuItem::renderPopupAt(Graphics& g, const Size& window, const Point& pos)
{
	if (window.empty()) return;

    m_list->performLayout(g, LayoutArgs(window.width, window.height - pos.y));

	m_list->renderPosition(pos);

	g.translate(pos);
	m_list->render(g);
	g.translate(-pos);
}

inline bool MenuItem::isSub() const
{
	return !isDiv() && !isRoot() && ((ListBase*)m_list)->itemCount() > 0;
}

inline bool MenuItem::hasItems() const
{
	return count() > 0;
}

void MenuItem::collapse()
{
	if (isDiv()) return;
	m_isExpanded = false;
	m_list->clearSelection();
	m_list->moveToStart();
	for (size_t i = 0; i < count(); i++)
		item(i)->collapse();
}

void MenuItem::collapseItems()
{
	if (isDiv()) return;
	for (size_t i = 0; i < count(); i++)
		item(i)->collapse();
}

void MenuItem::expand()
{
	if (hasItems())
	{
		m_isExpanded = true;
		refresh();
	}
}

rc<MenuItem> MenuItem::item(int64_t index)
{
	return m_list->item<MenuItem>(index);
}

void MenuItem::setFontProps(TextInfo& info)
{
	info.setFontName(m_bar->m_font);
	info.setFontSize(m_bar->m_fontSize);
	info.setTextAlign(HAlign::Left, VAlign::Top);
}

rc<MenuItem> MenuItem::findParent(const rc<MenuItem>& root, const rc<MenuItem>& child)
{
	for (size_t i = 0; i < root->count(); i++)
	{
		if (root->item(i) == child) return root;

		rc<MenuItem> parent = findParent(root->item(i), child);
		if (parent) return parent;
	}

	return nullptr;
}
//////////////////////////////////////////////////////////////////////////////
// Menu
//////////////////////////////////////////////////////////////////////////////
Menu::Menu(Orientation orientation)
{
	setOrientation(orientation);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	style(Theme::current().Menu);
}

Menu& Menu::style(const MenuStyle& style)
{
	super::applyStyle(style);
	font(style.font);
	fontSize(style.fontSize);
	textColor(style.textColor);
	selectedColor(style.selectedColor);
	separatorWidth(style.separatorWidth);
	separatorColor(style.separatorColor);
	itemPadding(style.itemPadding);
	subMenu(style.subMenu);
	return *this;
}

Menu& Menu::items(const std::vector<rc<MenuItem>>& items)
{
	clear();
	for (auto& item : items)
		add(item);
	refresh();
	return *this;
}

Menu& Menu::add(const rc<MenuItem>& menu)
{
	addChild(menu);
	item(count() - 1)->setBar(this, true);
	return *this;
}

void Menu::remove(size_t index)
{
	removeChild(index);
}

size_t Menu::count() const
{
	return childCount();
}

Menu& Menu::font(const std::string& name)
{
	m_font = name;
	refresh();
	return *this;
}

Menu& Menu::fontSize(float size)
{
	if (size != m_fontSize)
	{
		m_fontSize = size;
		refresh();
	}
	return *this;
}

Menu& Menu::textColor(const Color& color)
{
	m_textColor = color;
	refresh();
	return *this;
}

Menu& Menu::selectedColor(const Color& color)
{
	m_hoverColor = color;
	refresh();
	return *this;
}

Menu& Menu::separatorWidth(float width)
{
	if (width != m_dividerWidth)
	{
		m_dividerWidth = width;
		refresh();
	}
	return *this;
}

Menu& Menu::separatorColor(const Color& color)
{
	m_dividerColor = color;
	refresh();
	return *this;
}

Menu& Menu::itemPadding(Padding padding)
{
	m_itemPadding = padding;
	updateItems();
	refresh();
	return *this;
}

Menu& Menu::subMenu(const Style& style)
{
	(Style&)m_subMenu = style;
	m_subMenu.hoveredBrush = m_hoverColor;
	updateItems();
	refresh();
	return *this;
}

Menu& Menu::visible(bool visible)
{
	visibility(visible ? Visibility::Visible : Visibility::Collapsed);
	return *this;
}

void Menu::onInit()
{
	super::onInit();
	updateItems();
}

void Menu::renderPopup(Graphics& g, const PopupArgs& args)
{
	auto& parent = args.parentRect;

	for (size_t i = 0; i < count(); i++)
	{
		auto item = this->item(i);
		if (item->isRootAndExpanded())
		{
			Point pos = parent.leftTop() + renderPosition() + 
				decorationOffset().leftTop() + item->renderPosition();

			pos.y += item->renderSize().height;

			item->renderPopup(g, args.windowSize, pos);
			return;
		}
	}
}

void Menu::onHidePopup()
{
	collapse();
}

FindResult Menu::findWidgetAtPoint(const Point& parentPoint)
{
	auto res = super::findWidgetAtPoint(parentPoint);
	if (res) return res;

	Point outPoint;

	for (size_t i = 0; i < count(); i++)
	{
		if (item(i)->isExpanded())
			return item(i)->findMenuWidget(parentPoint, outPoint);
	}

	return FindResult();
}

void Menu::handleShortcuts(KeyEvent& e)
{
	for (size_t i = 0; i < count(); i++)
	{
		if (item(i)->handleShortcuts(e))
		{
			e.setHandled();
			return;
		}
	}
}

void Menu::onClick(const rc<MenuItem>& item)
{
	if (item->isRoot())
	{
		if (!item->hasItems())
		{
			hidePopup();
			item->click();
			return;
		}

		if (item->isExpanded())
		{
			collapse();
			hidePopup();
		}
		else
		{
			collapse();
			showPopup(this);
			item->expand();
		}
	}
	else if (item->isSub())
	{
		collapseParentItems(item);
		item->expand();
	}
	else
	{
		collapse();
		hidePopup();
		item->click();
	}
}

bool Menu::hasExpanded()
{
	for (size_t i = 0; i < count(); i++)
		if (item(i)->isExpanded()) return true;

	return false;
}

void Menu::collapse()
{
	for (size_t i = 0; i < count(); i++)
		item(i)->collapse();
}

void Menu::collapseParentItems(const rc<MenuItem>& item)
{
	rc<MenuItem> parent = findParent(item);
	if (parent)
		parent->collapseItems();
}

void Menu::onHover(const rc<MenuItem>& item)
{
	if (item->isRoot())
	{
		if (!item->hasItems())
		{
			collapse();
			hidePopup();
			return;
		}

		if (hasExpanded())
		{
			collapse();
			showPopup(this);
			item->expand();
		}
	}
	else if (item->isSub())
	{
		collapseParentItems(item);
		item->expand();
	}
	else
		collapseParentItems(item);
}

void Menu::onHoverEnd(const rc<MenuItem>& item)
{
}

rc<MenuItem> Menu::findParent(const rc<MenuItem>& child)
{
	for (size_t i = 0; i < count(); i++)
	{
		if (item(i) == child) return nullptr;

		rc<MenuItem> parent = item(i)->findParent(item(i), child);
		if (parent) return parent;
	}

	return nullptr;
}

void Menu::updateItems()
{
	for (size_t i = 0; i < count(); i++)
		item(i)->setBar(this, true);
}

inline rc<MenuItem> Menu::item(size_t index)
{
	return child(index).st_cast<MenuItem>();
}

inline bool MenuMod::operator==(const ModKeys& m) const
{
	if (cmdctrl)
		return ((m.Alt == bool(k & 1)) && 
			(m.Control == bool(k & 2) || m.Command == bool(k & 8)) &&
			(m.Shift == bool(k & 4)));
	else
		return ((m.Alt == bool(k & 1)) &&
			(m.Control == bool(k & 2)) &&
			(m.Command == bool(k & 8)) &&
			(m.Shift == bool(k & 4)));
}

MenuSeparator::MenuSeparator() : MenuItem("") {}

}
