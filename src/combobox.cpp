// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/combobox.h>
#include <appui/layout.h>
#include "mix.h"

namespace ui
{

#define ARROW_SPACE 0.f
#define ARROW_MARGIN 2.f
#define ITEM_MIN_WIDTH 10.f

ComboBox::ComboBox(std::vector<rc<Widget> > &&items) :
    ComboBox(rc<ListBox>(new ListBox(std::move(items)))) {}

ComboBox::ComboBox(std::initializer_list<rc<Widget> > items) :
    ComboBox(rc<ListBox>(new ListBox(items))) {}

ComboBox::ComboBox(const std::vector<std::string>& items) :
    ComboBox(rc<ListBox>(new ListBox(items))) {}

ComboBox::ComboBox(const rc<ListBase>& list) :
	ComboBox(list, Theme::current().ComboBox) {}

ComboBox::ComboBox(const rc<ListBox>& list) :
	ComboBox(list.st_cast<ListBase>(), Theme::current().ComboBox)
{}

ComboBox::ComboBox(const rc<ListBase>& list, const ComboBoxStyle& style)
{
	ASSERT(list);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	applyStyle(style);
	m_list = list;
	m_list->margin(0);
	m_list->singleSelect();
}

ComboBox& ComboBox::select(size_t itemIndex)
{
	m_list->select(itemIndex);
	refresh();
	return *this;
}

std::string ComboBox::itemText(size_t itemIndex)
{
	return m_list->itemText(itemIndex);
}

ComboBox& ComboBox::onChange(std::function<void(size_t index)> func)
{
	m_onSelectionChange = func;
	return *this;
}

size_t	ComboBox::selected()
{
	return m_list->selected();
}

size_t ComboBox::itemCount() const
{
	return m_list->itemCount();
}

rc<Widget> ComboBox::item(size_t itemIndex)
{
	return m_list->item(itemIndex);
}

void ComboBox::render(Graphics& g)
{
	if (!enabled())
	{
		Brush saved = background();
		background(disabledColor());
		super::render(g);
		background(saved);
	}
	else
		super::render(g);
}

void ComboBox::removeBinding()
{
	m_list->removeBinding();
}

void ComboBox::onInit()
{
	super::onInit();
	auto click = [this](size_t itemIndex)
		{
			hidePopup();
			refresh();
		};
	m_list->onClick(click);
	m_list->onSubmit(click);
	m_list->onItemsChanged([this]()
		{
			refresh();
		});
	m_list->onSelectionChange([this](const Selection& selection)
		{
			if (!selection.empty())
				raiseOnChange(selection.index());
		});
}

void ComboBox::renderContent(ui::Graphics& g, const Size& contentSize)
{
	if (m_list->hasSelected() && m_showItem)
	{
		rc<Widget> item = m_list->getItem(selected());        

		Point lt = LayoutTools::alignBox(contentSize, m_itemSize, HAlign::Left, VAlign::Center);
		
		g.translate(lt);
		item->enabled(enabled());
		item->render(g);
		item->enabled(true);
		g.translate(-lt);
	}

	renderArrow(g, contentSize);
}

void ComboBox::renderArrow(Graphics& g, const Size& contentSize)
{
	Size arrowBox = setArrowProps(g);

	Point lt = LayoutTools::alignBox(contentSize, arrowBox, HAlign::Right, VAlign::Center);

	// ARROW BACKGROUND
	if (background().isSet()) {
		Rect bgRect(lt.x, 0, arrowBox.width, contentSize.height);
		background().applyAsFill(g, bgRect);
		g.fillRect(bgRect);
	}

	// ARROW
	lt.x += ARROW_MARGIN;
	g.setFontName(Font::Icons);
	g.setFontSize(m_arrowSize);
	g.setTextAlign(HAlign::Left, VAlign::Top);
	g.drawText(lt, m_arrowIcon, m_arrowColor);
}

Size ComboBox::setArrowProps(TextInfo& info)
{
	info.setFontName(Font::Icons);
	info.setFontSize(m_arrowSize);
	Size arrowSize = info.getTextSize(m_arrowIcon);
	arrowSize.inflate(ARROW_MARGIN, 0);
	return arrowSize;
}

Size ComboBox::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	Size arrowBox = setArrowProps(info);

	rc<Widget> item;
    
    if (m_list->itemCount() > 0)
    {
        if (m_list->hasSelected())
            item = m_list->getItem(m_list->selected());            
        else
            item = m_list->getItem(0);
    }
    
	if (item && m_showItem)
	{
        if (m_list->renderSize().empty()) {
            updateItemSize(item, info, args); 
            m_list->width(m_itemSize.width + ARROW_SPACE + arrowBox.width);
        }

		return Size(m_itemSize.width + ARROW_SPACE + arrowBox.width,
			std::max(m_itemSize.height, arrowBox.height));
	}
	else
	{
		m_itemSize = { m_showItem ? ITEM_MIN_WIDTH : 0, arrowBox.height };
		return Size((m_showItem ? ITEM_MIN_WIDTH + ARROW_SPACE : 0) + arrowBox.width,
				arrowBox.height);
	}
}

void ComboBox::updateItemSize(const rc<Widget>& item, TextInfo& info, const LayoutArgs& args)
{
    ASSERT(item);
    
    if (m_list->renderSize().empty())
        m_list->performLayout(info, args.with(windowSize()));
        
    m_itemSize = { std::min(m_list->renderSize().width, args.available.width),
                   item->renderSize().height };
}

ComboBox& ComboBox::arrowIcon(const Icon& arrowIcon)
{
	m_arrowIcon = arrowIcon;
	refresh();
	return *this;
}

ComboBox& ComboBox::arrowSize(float size)
{
	if (size > 0)
	{
		m_arrowSize = size;
		refresh();
	}
	return *this;
}

ComboBox& ComboBox::arrowColor(const Color& color)
{
	m_arrowColor = color;
	refresh();
	return *this;
}

ComboBox& ComboBox::showItem(bool show)
{
	m_showItem = show;
	refresh();
	return *this;
}

void ComboBox::applyStyle(const ComboBoxStyle& style)
{
	super::applyStyle(style);
	arrowColor(style.arrowColor);
	arrowIcon(style.arrowIcon);
	arrowSize(style.arrowSize);
}

void ComboBox::onMouseDown(MouseEvent& e)
{
	e.setHandled();
	if (e.button != MouseButton::Left || m_list->itemCount() == 0)
		return;

	expand();
}

void ComboBox::raiseOnChange(size_t selected)
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onSelectionChange)
		m_onSelectionChange(selected);
}

void ComboBox::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Space)
	{
		e.setHandled();
		expand();
	}
}

void ComboBox::onHidePopup()
{
	focus();
}

void ComboBox::expand() {
	if (!isPopupVisible()) {
		showPopup(m_list);
		m_list->focus();
	}
	else {
		hidePopup();
	}
}

}
