// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <appui/tabview.h>
#include <appui/container.h>
#include <appui/rectangle.h>
#include "mix.h"

namespace ui
{

using namespace inner;
///////////////////////////////////////////////////////////////////////////
// TabView

constexpr int TAB_CHILD_INDEX = 2;

TabView::TabView(Orientation orientation) : 
	TabView(orientation, Theme::current().TabView) {}

TabView::TabView(Orientation orientation, const std::vector<Tab>& tabs) :
	TabView(orientation)
{
	for (auto& tab : tabs)
		add(tab.icon, tab.title, tab.content);
}

TabView::TabView(const TabViewStyle& style) :
	TabView(Orientation::Horizontal, style) {}

TabView::TabView(Orientation orientation, const TabViewStyle& style)
{
	setOrientation(orientation == Orientation::Horizontal ? Orientation::Vertical : 
						Orientation::Horizontal);
	m_font = style.font;
	m_fontSize = style.fontSize;
	m_textColor = style.textColor;
	applyStyle(style);

	m_selector = new ListView(orientation, themed::no);
	m_selector->showScrollers(orientation == Orientation::Vertical);
	m_selector->selectedBrush(style.selectedColor);
	m_selector->selectedAltBrush(style.selectedColor);
	m_selector->hoveredBrush(style.hoveredColor);
	if (orientation == Orientation::Horizontal) {
		m_selector->expandWidth();
		m_selector->dividerWidth(0.5);
		m_selector->dividerColor(style.selectedColor);
	}
	else
		m_selector->limitChildWidth();
	
	rc<Row> selectorRow(new Row());
	selectorRow->addChild(m_selector);

	if (orientation == Orientation::Horizontal) {
		m_tabBox = new ComboBox(new ListView());
		m_tabBox->margin({ 2,0,2,0 });
		m_tabBox->showItem(false);
		m_tabBox->background(Brush());
		m_tabBox->visibility(Visibility::Hidden);
		selectorRow->addChild(m_tabBox);
	}

	addChild(selectorRow);

	m_div = new Divider();
	m_div->margin(0);
	m_div->color(style.selectedColor);
	m_div->width(style.dividerWidth);
	m_div->visibility(Visibility::Hidden);
	addChild(m_div);
}

void TabView::onInit()
{
	Linear::onInit();

	m_selector->builder([this](size_t index) {
		return Row({
				iif(m_tabs[index].icon, m_tabs[index].icon, Spacer(-1)),
				Text(m_tabs[index].title)
					.width(m_titleWidth).margin(3).padding(3)
					.font(m_font).textColor(m_textColor).fontSize(m_fontSize),
				iif(m_selector->orientation() == Orientation::Vertical, Spacer(), Spacer(-1)),
				ToolButton(Icons::Close)
					.fontSize(Scheme::current().fontSize - 2)
					.margin(3).padding(3).borderWidth(0)
					.focusable(false)
					.visibility(m_canClose && selected() == index
							? Visibility::Visible : Visibility::Hidden)
					.onClick([this, index] { selectorCloseTab(index); })
			});
	});

	m_selector->onSelectionChange([this](auto& sel) {
		selectorOnChange(sel.index());
		});

	if (m_tabBox) {
		tabBoxList()->builder([this](size_t index) {
			return Text(m_tabs[index].title);
			});

		tabBoxList()->onSelectionChange([this](auto& sel) {
			selectorOnChange(sel.index());
			});
	}

	setSelected(m_selected);
}

void TabView::rebuildSelector() {
	if (!active()) return;
	m_selector->itemCount(m_tabs.size(), true);
	if (m_tabBox) tabBoxList()->itemCount(m_tabs.size(), true);
}

TabView& TabView::add(const std::string& title, const rc<Widget>& content)
{
	add(nullptr, title, content);
	return *this;
}

TabView& TabView::add(const rc<Widget>& icon, const std::string& title,
	const rc<Widget>& content)
{
	content->horizontalAlign(HAlign::Left);
	content->verticalAlign(VAlign::Top);

	m_tabs.push_back({icon, title, content });

	if (m_tabs.size() == 1) { // set default tab
		addChild(content);
		m_div->visibility(Visibility::Visible);
		if (m_tabBox )m_tabBox->visibility(Visibility::Visible);
		setSelected(0);
	}
	else
		rebuildSelector();

	return *this;
}

TabView& TabView::select(size_t tabIndex)
{
	if (m_selected != tabIndex)
		setSelected(tabIndex);
	return *this;
}

void TabView::selectorOnChange(size_t tabIndex)
{
	setSelected(tabIndex);
	raiseOnChange(tabIndex);
}

void TabView::selectorCloseTab(size_t tabIndex)
{
	if (m_onClosing && !m_onClosing(tabIndex))
		return;

	m_tabs.erase(m_tabs.begin() + tabIndex);

	if (m_tabs.size() == 0)
		clear();
	else
		setSelected(tabIndex);
}

void TabView::setSelected(size_t tabIndex)
{
	if (m_tabs.size() == 0) return;

	tabIndex = std::clamp(tabIndex, (size_t)0, m_tabs.size() - 1);

	m_selected = tabIndex;

	if (!active()) return;
	setChild(TAB_CHILD_INDEX, m_tabs[m_selected].content);
	rebuildSelector();
	m_selector->select(m_selected);
	if (m_tabBox) tabBoxList()->select(m_selected);
}

rc<ListView> TabView::tabBoxList()
{
	return m_tabBox->list<ListView>();
}

rc<Widget> TabView::tabContent(size_t tabIndex) const
{
	return m_tabs.at(tabIndex).content;
}

const std::string& TabView::tabTitle(size_t tabIndex) const
{
	return m_tabs.at(tabIndex).title;
}

size_t TabView::count() const
{
	return m_tabs.size();
}

TabView& TabView::onTabSelect(std::function<void(size_t tabIndex)> func)
{
	m_onChange = func;
	return *this;
}

TabView& TabView::onTabClosing(std::function<bool(size_t tabIndex)> func)
{
	m_onClosing = func;
	return *this;
}

size_t TabView::selected() const
{
	return m_selected;
}
	
TabView& TabView::canClose()
{
	m_canClose = true;
	refresh();
	return *this;
}

void TabView::clear() {
	if (m_tabBox) m_tabBox->visibility(Visibility::Hidden);
	removeChild(TAB_CHILD_INDEX);
	m_div->visibility(Visibility::Collapsed);
	m_tabs.clear();
	m_selected = NoSelection;
	rebuildSelector();
}

TabView& TabView::titleWidth(Dim width)
{
	m_titleWidth = width;
	return *this;
}

void TabView::raiseOnChange(size_t tabIndex)
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onChange)
		m_onChange(tabIndex);
}

TabView& TabView::font(const std::string& name)
{
	m_font = name;
	refresh();
	return *this;
}

TabView& TabView::fontSize(float size)
{
	m_fontSize = size;
	refresh();
	return *this;
}

TabView& TabView::textColor(Color color)
{
	m_textColor = color;
	refresh();
	return *this;
}

TabView& TabView::selectedBrush(const Brush& brush)
{
	m_selector->selectedBrush(brush);
	m_div->color(brush.solidColor());
	refresh();
	return *this;
}


}
