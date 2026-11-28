// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <cmath>
#include <appui/list.h>
#include <appui/spacer.h>
#include <appui/layout.h>
#include "mix.h"

using limits = std::numeric_limits<float>;
#define NO_HOVER -limits::infinity()

namespace ui
{

ListBase::ListBase() : m_hoverPoint(NO_HOVER, NO_HOVER)
{
	m_selection.setList(this);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	m_hScroll = new Scroller(Orientation::Horizontal);
	m_vScroll = new Scroller(Orientation::Vertical);	
}

ListBase::ListBase(Orientation orientation) : ListBase()
{
	this->orientation(orientation);
}

void ListBase::orientation(Orientation orientation)
{
	m_orientation = orientation;
}

Orientation ListBase::orientation()
{
	return m_orientation;
}

void ListBase::applyStyle(const ListStyle& style)
{
	super::applyStyle(style);
	m_hScroll->applyStyle(Theme::current().Scroller);
	m_vScroll->applyStyle(Theme::current().Scroller);
	background(style.background);
	selectedBrush(style.selectedBrush);
	selectedAltBrush(style.selectedAltBrush);
	hoveredBrush(style.hoveredBrush);
	dividerColor(style.dividerColor);
	dividerWidth(style.dividerWidth);
	headerDividerColor(style.headerDividerColor);
	headerDividerWidth(style.headerDividerWidth);
}

void ListBase::onInit()
{
	super::onInit();
	initBinding();
	m_selection.setList(this);
	m_hScroll->onChange([this](double pos) {
		horizontalPosition(pos);
		});
	m_vScroll->onChange([this](double pos) {
		verticalPosition(pos);
		});
}

void ListBase::onBoundValueChange()
{
	size_t index = getBoundValue();
	if (index == NoSelection || !isIndexInRange((int64_t)index))
		clearSelection(Notify::No);
	else
		select(index);
}

void ListBase::selectedAltBrush(const Brush& brush)
{
	m_selectAltBrush = brush;
	refresh();
}

void ListBase::scrollerStyle(const ScrollerStyle& style)
{
	m_hScroll->applyStyle(style);
	m_vScroll->applyStyle(style);
	refresh();
}

void ListBase::scrollable(bool scroll)
{
	m_scrollable = true;
	showScrollers(scroll);
	m_scrollable = scroll;
}

const Brush& ListBase::selectedAltBrush()
{
	return m_selectAltBrush;
}

void ListBase::selectedBrush(const Brush& brush)
{
	m_selectBrush = brush;
	refresh();
}

const Brush& ListBase::selectedBrush()
{
	return m_selectBrush;
}

void ListBase::dividerColor(const Color& color)
{
	m_dividerColor = color;
	refresh();
}

void ListBase::dividerWidth(float width)
{
	if (width > 0)
	{
		m_dividerWidth = width;
		itemsChanged(true);
		refresh();
	}
}

void ListBase::headerDividerColor(const Color& color)
{
	m_headerLineColor = color;
	refresh();
}

void ListBase::headerDividerWidth(float width)
{
	if (width > 0)
	{
		m_headerLineWidth = width;
		refresh();
	}
}

void ListBase::hoveredBrush(const Brush& brush)
{
	m_hoverBrush = brush;
	refresh();
}

rc<Widget> ListBase::item(size_t itemIndex)
{
	VRF_INDEX(itemIndex, itemCount());
	return getItem(itemIndex);
}

std::string ListBase::itemText(size_t itemIndex)
{
	rc<Text> w = getItem(itemIndex).dyn_cast<Text>();
	if (!w) return std::string();
	return w->text();
}

size_t ListBase::select(size_t index)
{
	selectItem((int64_t)index, Notify::No);
	return selected();
}

const Selection& ListBase::selectedItems() const
{
	return m_selection;
}

size_t ListBase::selected() const
{
	return (size_t)m_selection.cursor();
}

void ListBase::multiSelect()
{
    m_multiSelect = true;
}

void ListBase::singleSelect()
{
    m_multiSelect = false;
}

void ListBase::onSelectionChange(std::function<void(const Selection& selection)> func)
{
	m_selectChangeFunc = func;
}

void ListBase::onSelectionCleared(std::function<void()> func)
{
	m_selectClearedFunc = func;
}

void ListBase::onSubmit(std::function<void(size_t index)> func)
{
	m_submitFunc = func;
}

void ListBase::onClick(std::function<void(size_t index)> func)
{
	m_clickFunc = func;
}

void ListBase::rightClick(MouseEvent& e)
{
	if (!m_onContext) return;
	e.setHandled();

	m_context = m_onContext(m_selection);
	if (!m_context) return;

	showPopup(m_context, e.windowPos);
	m_context->focus();
}

void ListBase::onItemsChanged(std::function<void()> func)
{
	m_itemsChangeFunc = func;
}

bool ListBase::contains(size_t itemIndex)
{
	return isIndexInRange((int64_t)itemIndex);
}

void ListBase::itemsChanged(bool restoreMainOffset)
{
	m_itemsChanged = true;
	saveState(restoreMainOffset);
	clearListState();
	refresh();
}

bool ListBase::itemsNeedRefresh()
{
	if (viewCount() == 0) return false;

	return false;
}

void ListBase::clearListState()
{
	m_scrollerSpace = 0;
	m_mainOffset = m_crossOffset = m_mainRange = m_crossRange = 0;
	clearSelection(Notify::No);
	viewClearState();
}

inline size_t ListBase::fixedChildCount() const
{
	return 2 + (m_header ? 1 : 0);
}

Rect ListBase::getSelectBox(const Rect& itemRect)
{
	if (isHorizontal())
		return Rect(itemRect.left, 0,
			Size(itemRect.width(), m_viewSize.height()));
	else
		return Rect(0, itemRect.top,
			Size(m_viewSize.width(), itemRect.height()));
}

void ListBase::render(Graphics& g)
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

void ListBase::drawSelectBox(Graphics& g, const Rect& box)
{
	CornerRadius rad = cornerRadius();

	if (isHorizontal())
	{
		if (box.left > m_viewSize.left)
			rad.topLeft = rad.bottomLeft = 0;
		if (box.right < m_viewSize.right || m_vScroll->visible())
			rad.topRight = rad.bottomRight = 0;
		if (m_hScroll->visible())
			rad.bottomLeft = rad.bottomRight = 0;
	}
	else
	{
		if (box.top > m_viewSize.top || m_header)
			rad.topLeft = rad.topRight = 0;
		if (box.bottom < m_viewSize.bottom || m_hScroll->visible())
			rad.bottomLeft = rad.bottomRight = 0;
		if (m_vScroll->visible())
			rad.topRight = rad.bottomRight = 0;
	}

	Rect clip = m_viewSize.intersect(box);
	g.fillRoundRect(clip, rad);
}

void ListBase::renderContent(Graphics& g, const Size& contentSize)
{
	g.save();
	g.clip(m_viewSize);

	for (int64_t i = 0; i < viewCount(); i++)
	{
		rc<Widget> item = viewGetItem(i);
		if (!item) return;

		Point leftTop = item->renderPosition();

		if (m_showSelection && item->enabled())
		{
			// SELECTION LINE
			int64_t itemIndex = viewItemIndex(i);
			if (m_selection.contains(itemIndex))
			{
				Rect box = getSelectBox(Rect(leftTop, item->renderSize()));

				if (focused() && enabled())
					m_selectBrush.applyAsFill(g, box);
				else
					m_selectAltBrush.applyAsFill(g, box);

				drawSelectBox(g, box);
			}
			// HOVER LINE
			else if (m_isHover && enabled())
			{
				Rect box = getSelectBox(Rect(leftTop, item->renderSize()));

				if (box.contains(m_hoverPoint))
				{
					m_hoverBrush.applyAsFill(g, box);
					drawSelectBox(g, box);
				}
			}
		}

		// ITEM
		g.translate(leftTop);
		item->render(g);
		g.translate(-leftTop);

		// DIVIDER
		if (m_dividerWidth > 0)
		{
			g.setFillColor(m_dividerColor);

			Size itemSize = item->renderSize();

			if (isHorizontal())
			{
				Rect divider(leftTop.x + itemSize.width, 0, m_dividerWidth, m_viewSize.height());
				g.fillRect(divider);
			}
			else
			{
				Rect divider(0, leftTop.y + itemSize.height, m_viewSize.width(), m_dividerWidth);
				g.fillRect(divider);
			}
		}
	}

	g.restore();

	// HEADER
	if (m_header && m_header->visible())
	{
		g.translate(m_header->renderPosition());
		m_header->render(g);
		g.translate(-m_header->renderPosition());

		if (m_headerLineWidth > 0)
		{
			g.setStrokeColor(m_headerLineColor);
			g.setStrokeWidth(m_headerLineWidth);
			g.strokeLine(Point(0,headerHeight() - m_headerLineWidth/2.f), 
				Point(m_viewSize.width(), headerHeight() - m_headerLineWidth/2.f));
		}
	}

	// HSCROLL
	if (m_hScroll->visible())
	{
		Point lt(m_hScroll->renderPosition());
		g.translate(lt);
		m_hScroll->Widget::render(g);
		g.translate(-lt);
	}

	// VSCROLL
	if (m_vScroll->visible())
	{
		Point lt(m_vScroll->renderPosition());
		g.translate(lt);
		m_vScroll->Widget::render(g);
		g.translate(-lt);
	}

	// RIGHT-BOTTOM FILL
	if (m_hScroll->visible() && m_vScroll->visible())
	{
		Rect rect(m_viewSize.width(), m_viewSize.top + m_viewSize.height(), 
			m_scrollerSpace, m_scrollerSpace);
		m_vScroll->background().applyAsFill(g, rect);
		rect.left--;
		g.fillRoundRect(rect, { 0, 0, 0, cornerRadius().bottomRight });
		rect.left++; rect.top--;
		g.fillRoundRect(rect, { 0, 0, 0, cornerRadius().bottomRight });
	}
}

void ListBase::afterLayout()
{
	if (m_itemsChanged || m_sizeChanged)
	{
		m_sizeChanged = false;
		updateViewLayout();
		restoreState();
	}

	if (m_itemsChanged) {
		ensureSelectedIndexVisible();
		m_itemsChanged = false;
		notifyItemsChanged();
	}
}

void ListBase::notifyItemsChanged()
{
	if (m_itemsChangeFunc) m_itemsChangeFunc();
}

void ListBase::onResize()
{
	super::onResize();

	/*todo if (!m_itemsChanged)
	{
		updateItemsRanges(textInfo(), LayoutArgs(contentSize()));
		updateViewLayout();
		setMainOffset(m_mainOffset);
		setCrossOffset(m_crossOffset);
	}*/
}

bool ListBase::isAvailableSizeChanged(const LayoutArgs& args)
{
	if (args.limitChildWidth || args.limitChildHeight)
		return false; // measurement pass is detected

	bool result = false;

	result = m_lastAvailable != args.available;
	m_lastAvailable = args.available;

	return result;
}

Size ListBase::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return inner::limitChildSize(info, args,
		m_limitChildWidth, m_limitChildHeight,
		[this](TextInfo& info, const LayoutArgs& args) {
			return calcContentSize(info, args);
		});
}

Size ListBase::calcContentSize(TextInfo& info, const LayoutArgs& args)
{
	m_sizeChanged = isAvailableSizeChanged(args);

	if (m_itemsChanged || m_sizeChanged)
	{
		if (m_scrollerSpace == 0)
			m_scrollerSpace = m_showScroll ? 
				m_hScroll->desiredSize(info, LayoutArgs(100.f,100.f)).height : 0;
		updateItemsRanges(info, args);
	}
    
	Size result;
	const Size& available = args.available;

	if (isHorizontal()) result =
		Size(std::min(available.width,
			(float)m_mainRange + (m_crossRange > available.height ? m_scrollerSpace : 0)),

			std::min(available.height,
				(float)m_crossRange + (m_mainRange > available.width ? m_scrollerSpace : 0)));
	else result =
		Size(std::min(available.width,
			(float)m_crossRange + (m_mainRange > available.height ? m_scrollerSpace : 0)),

			std::min(available.height,
				(float)m_mainRange + headerHeight() +
				(m_crossRange > available.width ? m_scrollerSpace : 0)));

	return result;
}

bool ListBase::viewContains(int64_t itemIndex)
{
	return itemIndex >= m_viewStart && itemIndex < m_viewStart + m_viewCount;
}

bool ListBase::viewIsAbove(int64_t itemIndex)
{
	return itemIndex < m_viewStart;
}

bool ListBase::viewIsBelow(int64_t itemIndex)
{
	return itemIndex > m_viewStart + m_viewCount - 1;
}

void ListBase::viewInitItems()
{
	if (!hasItems()) return;

	viewClearState();

	double itemOffset = 0, itemSize = 0;

	float viewSize = isHorizontal() ? m_viewSize.width() : m_viewSize.height();
	const int64_t items = (int64_t)itemCount();

	for (int64_t i = 0; i < items; i++)
	{
		rc<Widget> item = getItem(i);
		if (!item) return;

		itemSize = this->itemSize(item, i < items - 1);

		if (m_mainOffset < itemOffset + itemSize && viewEmpty()) // start item
		{
			ASSERT(itemOffset <= m_mainOffset);
			viewAddStart(i, m_mainOffset - itemOffset);
			setItemRenderLeftTop(item, float(itemOffset - m_mainOffset));
			expandItemWidth(item, m_viewSize);
		}
		else if (!viewEmpty()) // next item
		{
			viewAddNext();
			setItemRenderLeftTop(item, float(itemOffset - m_mainOffset));
			expandItemWidth(item, m_viewSize);
		}

		// stop iterating items
		if (m_mainOffset + viewSize <= itemOffset + itemSize)
		{
			viewEnd((itemOffset + itemSize) - (m_mainOffset + viewSize),
				(itemSize > viewSize) ? itemOffset : 0.0);
			break;
		}

		itemOffset += itemSize;
	}
}

void ListBase::viewClearState()
{
	m_viewStart = m_viewCount = 0;
	m_viewStartExtra = m_viewEndExtra = m_viewEndItemOffs = 0;
}

float ListBase::itemSize(const rc<Widget>& w, bool addDiv)
{
	if (isHorizontal())
		return w->renderSize().width + (addDiv ? m_dividerWidth : 0);
	else
		return w->renderSize().height + (addDiv ? m_dividerWidth : 0);
}

void ListBase::setItemRenderLeftTop(const rc<Widget>& w, float mainAxis)
{
	if (isHorizontal())
		return w->renderPosition(Point(mainAxis, (float)-m_crossOffset));
	else
		return w->renderPosition(Point((float)-m_crossOffset, m_viewSize.top + mainAxis));
}

void ListBase::expandItemWidth(const rc<Widget>& w, const Rect& viewRect)
{
	if (!m_expandItemWidth) return;

	if (isHorizontal())
		return w->renderSize({ w->renderSize().width, (float)m_crossOffset + viewRect.height() });
	else
		return w->renderSize({ (float)m_crossOffset + viewRect.width(), w->renderSize().height });
}

void ListBase::updateViewCrossAxis()
{
	for (int64_t i = 0; i < viewCount(); i++)
	{
		rc<Widget> item = viewGetItem(i); 
		if (!item) return;

		Point leftTop = item->renderPosition();

		expandItemWidth(item, m_viewSize);

		if (isHorizontal())
			item->renderPosition({ leftTop.x, (float)-m_crossOffset });
		else
			item->renderPosition({ (float)-m_crossOffset, leftTop.y });
	}
}

float ListBase::headerHeight()
{
	return (m_orientation == Orientation::Vertical && m_header && m_header->visible()) ?
		m_header->renderSize().height + m_headerLineWidth : 0;
}

void ListBase::updateItemsRanges(TextInfo& info, const LayoutArgs& args)
{
	const Size& available = args.available;

	bool overflow = updateItemsRanges(info, args, true);
	if (overflow)
	{
		if (isHorizontal())
			updateItemsRanges(info,
				args.with(available.width,
					available.height > m_scrollerSpace ?
					available.height - m_scrollerSpace : available.height ), false);
		else
			updateItemsRanges(info,
				args.with(available.width > m_scrollerSpace ?
					available.width - m_scrollerSpace : available.width,
					available.height), false);
	}
}

bool ListBase::updateItemsRanges(TextInfo& info, const LayoutArgs& args,
				bool reportOverflow)
{
	m_mainRange = m_crossRange = 0;

	const int64_t items = (int64_t)itemCount();

	for (int64_t i = 0; i < items; i++)
	{
		rc<Widget> item = getItem(i);
		if (!item) return false;

		Size itemSize = item->performLayout(info, args);

		float divWidth = (i < items - 1) ? m_dividerWidth : 0;

		if (isHorizontal())
		{
			m_mainRange += (itemSize.width + divWidth);
			m_crossRange = std::max((double)itemSize.height, m_crossRange);

			if (reportOverflow && m_mainRange > args.available.width)
				return true; // overflow
		}
		else
		{
			m_crossRange = std::max((double)itemSize.width, m_crossRange);
			m_mainRange += (itemSize.height + divWidth);

			if (reportOverflow && m_mainRange > args.available.height)
				return true; // overflow
		}
	}

	if (m_header && !isHorizontal())
	{
		Size header = m_header->performLayout(info, 
			args.with(numeric_limits<float>::max(), numeric_limits<float>::max()));
		m_crossRange = std::max(header.width, (float)m_crossRange);
	}
	return false;
}

inline double balanceOffset(double offset, double range, double pageSize)
{
	offset = std::clamp(offset, 0.0, range);
	if (range > pageSize)
		return (range - offset >= pageSize) ? offset : range - pageSize;
	return 0.0;
}

void ListBase::setMainOffset(double newOffset)
{
	newOffset = std::clamp(newOffset, 0.0, m_mainRange);
	m_mainOffset = balanceOffset(newOffset, m_mainRange, viewMainSize());
	viewInitItems();
	refresh();
	notifyPositionChange();
	notifyMainOffsetChanged(m_mainOffset);
}

void ListBase::setCrossOffset(double newOffset)
{
	newOffset = std::clamp(newOffset, 0.0, m_crossRange);
	m_crossOffset = balanceOffset(newOffset, m_crossRange, viewCrossSize());
	updateViewCrossAxis();
	refresh();
	notifyPositionChange();
	notifyCrossOffsetChanged(m_crossOffset);
}

void ListBase::ensureCrossOffsetVisible(double offset)
{
	if (offset < m_crossOffset)
		setCrossOffset(offset);
	else if (offset > m_crossOffset + viewCrossSize())
		moveCrossOffset(offset - m_crossOffset - viewCrossSize());
}

void ListBase::forceItemsChanged(bool restoreMainOffset)
{
	itemsChanged(restoreMainOffset);
	performLayout(textInfo(), LayoutArgs(renderSize()));
}

void ListBase::notifyMainOffsetChanged(double offset)
{
	if (m_mainOffsetChanged) 
		m_mainOffsetChanged();
}

void ListBase::notifyCrossOffsetChanged(double offset){}

void ListBase::moveMainOffset(double step)
{
	setMainOffset(m_mainOffset + step);
}

void ListBase::moveCrossOffset(double step)
{
	setCrossOffset(m_crossOffset + step);
}

void ListBase::notifyPositionChange()
{
	if (isHorizontal())
	{
		m_hScroll->set(m_mainRange, m_viewSize.width(), m_mainOffset);
		m_vScroll->set(m_crossRange, m_viewSize.height(), m_crossOffset);
	}
	else
	{
		m_hScroll->set(m_crossRange, m_viewSize.width(), m_crossOffset);
		m_vScroll->set(m_mainRange, m_viewSize.height(), m_mainOffset);
	}
}

void ListBase::onMouseWheel(MouseEvent& e)
{
	if (!m_scrollable) return;

	e.setHandled();
	if (!hasItems()) return;

	if (e.scrollY > 0)
		moveMainOffset(-m_scrollStep);
	else
		moveMainOffset(m_scrollStep);
}

void ListBase::onPreviewMouseDown(MouseEvent& e)
{
	if (e.button == MouseButton::Right) {
		rightClick(e);
		return;
	}

	if (e.button != MouseButton::Left || !isSelectable())
		return;

	if (isPopupVisible())
		hidePopup();

	int64_t index = getItemAtPoint(e.localPos);
	if (index < 0) return;

	if (isMultiSelectable())
	{
		if (e.modifiers.Command || e.modifiers.Control)
		{
			multiSelect(index, Notify::Yes);
			return;
		}
		else if (e.modifiers.Shift)
		{
			selectFromCursor(index, Notify::Yes);
			return;
		}
	}

	selectItem(index, Notify::Yes);
}

int64_t ListBase::selectedIndex()
{
	return m_selection.cursor();
}

void ListBase::singleSelect(int64_t index, Notify notify)
{
	ASSERT_INDEX(index, (int64_t)itemCount());
    
	setBoundValue((size_t)index);
	m_selection.singleSelect(index);
	refresh();
	if (notify == Notify::Yes)
		raiseOnSelectionChange();
}

void ListBase::multiSelect(int64_t index, Notify notify)
{
	ASSERT_INDEX(index, (int64_t)itemCount());

	m_selection.multiSelect(index);
	setBoundValue((size_t)m_selection.cursor());
	refresh();
	if (notify == Notify::Yes)
		raiseOnSelectionChange();
}

void ListBase::selectFromCursor(int64_t index, Notify notify)
{
	ASSERT_INDEX(index, (int64_t)itemCount());

	m_selection.selectFromCursor(index);
	refresh();
	if (notify == Notify::Yes)
		raiseOnSelectionChange();
}

void ListBase::addToSelect(int64_t index, Notify notify)
{
	ASSERT_INDEX(index, (int64_t)itemCount());

	m_selection.add(index);
	refresh();
	if (notify == Notify::Yes)
		raiseOnSelectionChange();
}

void ListBase::selectAll(Notify notify)
{
	if (!isMultiSelectable()) return;

	m_selection.selectAll((int64_t)itemCount());
	refresh();
	if (notify == Notify::Yes)
		raiseOnSelectionChange();
}

void ListBase::onMouseDown(MouseEvent& e)
{
	super::onMouseDown(e);

	if (!m_scrollable) return;
	if (e.button != MouseButton::Left || !isSelectable()) return;

	e.setHandled();
	raiseOnClick();
}

void ListBase::raiseOnClick()
{
	size_t sel = selected();
	if (m_clickFunc && sel != NoSelection)
		m_clickFunc(sel);
}

void ListBase::raiseOnSubmit()
{
	if (!active()) return;
	if (!isSelectable() || m_selection.empty()) return;
	LOCK_CALL(m_eventCall);

	notifySubmit((size_t)selectedIndex());
}

void ListBase::notifySubmit(size_t index)
{
	if (m_submitFunc)
		m_submitFunc(selectedIndex());
}

void ListBase::onKeyDown(KeyEvent& e)
{
	if (!m_scrollable) return;
	if (!hasItems()) return;
	m_shiftPressed = e.modifiers.Shift;

	double crossStep = isHorizontal() ? m_viewSize.height() / 2.f : m_viewSize.width() / 2.0;

	if (e.key == Key::Enter)
	{
		raiseOnSubmit();
		e.setHandled();
	}
	else if (e.key == Key::A && (e.modifiers.Control || e.modifiers.Command))
	{
		selectAll(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::Left)
	{
		if (isHorizontal()) selectPrev(Notify::Yes); else moveCrossOffset(-crossStep);
		e.setHandled();
	}
	else if (e.key == Key::Right)
	{
		if (isHorizontal()) selectNext(Notify::Yes); else moveCrossOffset(crossStep);
		e.setHandled();
	}
	else if (e.key == Key::Up)
	{
		if (isHorizontal()) moveCrossOffset(-crossStep); else selectPrev(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::Down)
	{
		if (isHorizontal()) moveCrossOffset(crossStep); else selectNext(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::PageUp)
	{
		selectPagePrev(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::PageDown)
	{
		selectPageNext(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::Home)
	{
		selectStart(Notify::Yes);
		e.setHandled();
	}
	else if (e.key == Key::End)
	{
		selectEnd(Notify::Yes);
		e.setHandled();
	}
}

void ListBase::onKeyUp(KeyEvent& e)
{
	if (!m_scrollable) return;
	m_shiftPressed = e.modifiers.Shift;
}

void ListBase::onMouseEnter()
{
	if (viewEmpty()) return;
	if (m_hoverBrush.isSet())
	{
		m_isHover = true;
		clearHoverPoint();
	}
}

void ListBase::onMouseLeave()
{
	if (m_isHover)
	{
		m_isHover = false;
		clearHoverPoint();
	}
}

void ListBase::onMouseMove(MouseEvent& e)
{
	if (m_isHover)
	{
		Rect box;
		if (m_viewSize.contains(e.localPos) && getItemAtPoint(e.localPos, &box) >= 0)
		{
			if (box.contains(m_hoverPoint))
			{
				m_hoverPoint = e.localPos;
				return; // the same item, return
			}
			m_hoverPoint = e.localPos; // hover the new item
			refresh();
		}
		else
			clearHoverPoint();
	}
}

void ListBase::onMouseDoubleClick(MouseEvent& e)
{
	raiseOnSubmit();
}

void ListBase::clearHoverPoint()
{
	if (m_hoverPoint.x != NO_HOVER)
		refresh(); // clear previous hover
	m_hoverPoint = { NO_HOVER,NO_HOVER };
}

inline int64_t ListBase::viewItemsInPage()
{
	return viewCount() <= 1 ? 1 : viewCount() - 1;
}

void ListBase::onContext(std::function<rc<Widget>(const Selection& selection)> func)
{
	m_onContext = func;
}

void ListBase::moveToStart()
{
	setMainOffset(0.0);
}

void ListBase::moveToEnd()
{
	setMainOffset(m_mainRange);
}

void ListBase::selectPrev(Notify notify)
{
	if (isSelectable())
		selectItem(selectedIndex() - 1, notify);
	else
		moveMainOffset(-m_scrollStep);
	refresh();
}

void ListBase::selectNext(Notify notify)
{
	if (isSelectable())
		selectItem(selectedIndex() + 1, notify);
	else
		moveMainOffset(m_scrollStep);
	refresh();
}

void ListBase::selectStart(Notify notify)
{
	if (isSelectable())
		selectItem(0, notify);
	else
		setMainOffset(0.0);
}

void ListBase::selectEnd(Notify notify)
{
	if (isSelectable())
		selectItem(itemCount() - 1, notify);
	else
		setMainOffset(m_mainRange);
}

void ListBase::selectFirst()
{
    selectItem(0, Notify::No);
}

size_t ListBase::selectNearest(size_t index)
{
	if (isSelectable())
	{
		int64_t i = (int64_t)(index == NoSelection ? 0 : index);

		if (isIndexInRange(i)) {
			selectItem(i, Notify::No);
			return index;
		}
		else if (i < 0) {
			selectFirst();
			return 0;
		}
		else if (i >= (int64_t)itemCount()) {
			selectLast();
			return itemCount() - 1;
		}
	}

	return NoSelection;
}

void ListBase::selectLast()
{
    selectItem(itemCount() - 1, Notify::No);
}

void ListBase::showSelection(bool show)
{
    m_showSelection = show;
    refresh();
}

void ListBase::selectPagePrev(Notify notify)
{
	if (isSelectable())
		selectItem(selectedIndex() - viewItemsInPage(), notify);
	else
		moveMainOffset(-viewMainSize());
}

void ListBase::selectPageNext(Notify notify)
{
	if (isSelectable())
		selectItem(selectedIndex() + viewItemsInPage(), notify);
	else
		moveMainOffset(viewMainSize());
}

void ListBase::selectItem(int64_t index, Notify notify)
{
	if (selectedIndex() == index) return;
	ensureItemVisible(index, notify);
}

void ListBase::ensureItemVisible(int64_t index, Notify notify)
{
	if (!hasItems()) {
		setBoundValue(NoSelection);
		return;
	}

    const int64_t COUNT = (int64_t)itemCount();

    index = std::clamp(index, (int64_t)0, COUNT - 1);

	// multi or single select
	if (isMultiSelectable() && m_shiftPressed)
		addToSelect(index, notify);
	else
		singleSelect(index, notify);

	if (viewCount() == 0) return; // no items in the view currently

	if (viewIsAbove(selectedIndex()))
	{
		double offset = viewStartExtra();
		for (int64_t i = viewStartItem() - 1; i >= selectedIndex(); i--)
		{
			rc<Widget> item = getItem(i);
			if (!item) return;

			offset += itemSize(item, true);
		}
		setMainOffset(m_mainOffset - offset);
	}
	else if (viewIsBelow(selectedIndex()))
	{
		double offset = viewEndExtra();
		for (int64_t i = viewEndItem() + 1; i <= selectedIndex(); i++)
		{
			rc<Widget> item = getItem(i);
			if (!item) return;

			offset += itemSize(item, true);
		}
		setMainOffset(m_mainOffset + offset);
	}

	if (viewStartItem() == selectedIndex())
		setMainOffset(m_mainOffset - viewStartExtra());
	else if (viewEndItem() == selectedIndex())
	{
		if (!viewEndItemOffs())
			setMainOffset(m_mainOffset + viewEndExtra());
		else
			setMainOffset(viewEndItemOffs());
	}

	refresh();
}

void ListBase::raiseOnSelectionChange()
{
	if (!active())  return;
    if (!isSelectable()) return;

	LOCK_CALL(m_eventCall);
	notifySelectionChange(selectedItems());
}

void ListBase::notifySelectionChange(const Selection& selection)
{
	if (m_selectChangeFunc && !selection.empty())
		m_selectChangeFunc(selection);
	else if (m_selectClearedFunc && selection.empty())
		m_selectClearedFunc();
}

void ListBase::ensureSelectedIndexVisible()
{
	if (m_selection.empty()) return;
	ensureItemVisible(selectedIndex(), Notify::No);
}

void ListBase::saveState(bool restore)
{
	m_state = { restore, m_mainOffset, m_crossOffset };
}

void ListBase::restoreState()
{
	if (m_state.restore)
	{
		setMainOffset(m_state.mainOffset);
		setCrossOffset(m_state.crossOffset);
	}
	else
	{
		setMainOffset(m_mainOffset);
		setCrossOffset(m_crossOffset);
	}
	m_state.restore = false;
}

int64_t  ListBase::getItemAtPoint(const Point& p, Rect* itemBox)
{
	for (int64_t i = 0; i < viewCount(); i++)
	{
		rc<Widget> item = viewGetItem(i);
		if (item == nullptr)
			continue;

		Rect box = getSelectBox(Rect(item->renderPosition(), item->renderSize()));
		box = m_viewSize.intersect(box);

		if (box.contains(p))
		{
			if (itemBox) *itemBox = box;
			return viewItemIndex(i);
		}
	}

	return -1;
}

size_t ListBase::childCount() const
{
	if (m_itemsChanged) return 0; // items updated, needs re-layout
	if (!hasItems()) return 0;
	return (size_t)viewCount() + fixedChildCount();
}

rc<Widget> ListBase::child(size_t index)
{
	ASSERT_INDEX(index, childCount());

	if (index == 0) return m_hScroll;
	else if (index == 1) return m_vScroll;
	else if (m_header && index == 2) return m_header;

	return viewGetItem((int64_t)index - fixedChildCount());
}

bool ListBase::isFocusable(FocusReason) const
{
	return true;
}

void ListBase::onGotFocus()
{
	if (isSelectable() && viewContains(selectedIndex()))
		refresh();
}

void ListBase::onLostFocus()
{
	if (isSelectable() && viewContains(selectedIndex()))
		refresh();
}

void ListBase::onHidePopup() {
	focus();
}

inline bool ListBase::isHorizontal()
{
	return m_orientation == Orientation::Horizontal;
}

bool ListBase::isSelectable()
{
	return m_showSelection && hasItems();
}

bool ListBase::isMultiSelectable()
{
	return  m_multiSelect && hasItems();
}

bool ListBase::isIndexInRange(int64_t index)
{
	return index >= 0 && index < (int64_t)itemCount();
}

bool ListBase::hasItems() const
{
	return itemCount() > 0;
}

float ListBase::viewCrossSize()
{
	if (isHorizontal())
		return m_viewSize.height();
	else
		return m_viewSize.width();
}

float ListBase::viewMainSize()
{
	if (isHorizontal())
		return m_viewSize.width();
	else
		return m_viewSize.height();
}

void ListBase::scrollStep(float step)
{
	if (step > 0)
		m_scrollStep = step;
}

void ListBase::showScrollers(bool show)
{
	if (!m_scrollable) return;

	if (m_showScroll != show)
	{
		m_showScroll = show;
		refresh();
	}
}

bool ListBase::showScrollers()
{
	return m_showScroll;
}

void ListBase::header(const rc<Widget>& widget)
{
	ASSERT(widget);
	if (m_orientation == Orientation::Vertical)
	{
		m_header = widget;
		refresh();
	}
}

void ListBase::clearSelection(Notify notify)
{
	if (!m_selection.empty()) {
		m_selection.clear();
		refresh();
		if (notify == Notify::Yes)
			raiseOnSelectionChange();
	}
}

void ListBase::onMainOffsetChange(std::function<void()> func)
{
	m_mainOffsetChanged = func;
}

void ListBase::horizontalPosition(double position)
{
	if (isHorizontal())
		setMainOffset(position);
	else
		setCrossOffset(position);
}

void ListBase::verticalPosition(double position)
{
	if (isHorizontal())
		setCrossOffset(position);
	else
		setMainOffset(position);
}

void ListBase::viewAddStart(int64_t start, double startExtra)
{
	ASSERT(m_viewCount == 0);
	if (m_viewCount == 0)
	{
		m_viewStart = start;
		m_viewStartExtra = startExtra;
		m_viewCount = 1;
	}
}

void ListBase::viewAddNext()
{
	ASSERT(m_viewCount > 0);
	m_viewCount++;
}

void ListBase::viewEnd(double endExtra, double endItemOffset)
{
	m_viewEndExtra = endExtra;
	m_viewEndItemOffs = endItemOffset;
}

rc<Widget> ListBase::viewGetItem(int64_t viewIndex)
{
	int64_t index = viewItemIndex(viewIndex);
	if (index < 0 || index >= (int64_t)itemCount()) return nullptr;
	return getItem(index);
}

void ListBase::updateViewLayout()
{
	Size contentSize = this->contentSize();
	Size viewSize;

	if (isHorizontal())
	{
		ViewSize view = calculateViewSize(contentSize.width, contentSize.height);
		viewSize = Size((float)view.mainSize, (float)view.crossSize);
	}
	else
	{
		ViewSize view = calculateViewSize(contentSize.height - headerHeight(), contentSize.width);
		viewSize = Size((float)view.crossSize, (float)view.mainSize);
	}

	m_viewSize = viewSize;
	m_viewSize.move(0, headerHeight());

	m_hScroll->visibility(m_showScroll && contentSize.height - headerHeight() > m_viewSize.height() ?
		Visibility::Visible : Visibility::Collapsed);
	
	m_vScroll->visibility(m_showScroll && contentSize.width > m_viewSize.width() ?
		Visibility::Visible : Visibility::Collapsed);

	if (m_hScroll->visible())
	{
		m_hScroll->renderPosition({ 0, m_viewSize.height() + headerHeight()});
		m_hScroll->renderSize(Size(m_viewSize.width(), m_scrollerSpace));
		m_hScroll->cornerRadius(CornerRadius(0, 0, cornerRadius().bottomLeft,
			m_vScroll->visible() ? 0 : cornerRadius().bottomRight));
	}

	if (m_vScroll->visible())
	{
		m_vScroll->renderPosition({ m_viewSize.width(), 0});
		m_vScroll->renderSize(Size(m_scrollerSpace, m_viewSize.height() + headerHeight()));
		m_vScroll->cornerRadius(CornerRadius(0, cornerRadius().topRight, 0,
			m_hScroll->visible() ? 0 : cornerRadius().bottomRight));
	}
}

ListBase::ViewSize ListBase::calculateViewSize(double mainSize, double crossSize)
{
	ViewSize view;
	view.crossSize = crossSize;
	view.mainSize = mainSize;

	if (m_mainRange > mainSize) view.crossSize -= m_scrollerSpace;

	if (m_crossRange > crossSize) view.mainSize -= m_scrollerSpace;
	if (crossSize == view.crossSize && m_mainRange > view.mainSize)
		view.crossSize -= m_scrollerSpace;
	if (mainSize == view.mainSize && m_crossRange > view.crossSize)
		view.mainSize -= m_scrollerSpace;
	return view;
}

void ListBase::limitChildWidth()
{
	m_limitChildWidth = true;
	refresh();
}

void ListBase::limitChildHeight()
{
	m_limitChildHeight = true;
	refresh();
}

///////////////////////////////////////////////////////////////////////////////////
// ListBox 
///////////////////////////////////////////////////////////////////////////////////
ListBox::ListBox(std::vector<rc<Widget>>&& items)
{
    this->items(std::move(items));
}

ListBox::ListBox(std::initializer_list<rc<Widget> > items)
{
    this->items(items);
}

ListBox::ListBox(std::initializer_list<std::string> items)
{
	this->items(items);
}

ListBox::ListBox(const std::vector<std::string>& items)
{
    this->items(items);
}

ListBox& ListBox::items(std::vector<rc<Widget>>&& items)
{
	m_items = std::move(items);
	itemsChanged();
	return *this;
}

ListBox& ListBox::items(const std::vector<std::string>& items)
{
	clear();
	for (const auto& str : items) 
		m_items.push_back(new Label(str));
	itemsChanged();
	return *this;
}

ListBox& ListBox::items(std::initializer_list<rc<Widget>> items)
{
	m_items = std::move(items);
	itemsChanged();
	return *this;
}

size_t ListBox::itemCount() const
{
	return m_items.size();
}

void ListBox::add(const rc<Widget>& widget)
{
	if (widget)
	{
		m_items.push_back(widget);
		itemsChanged(true);
	}
}

void ListBox::add(const std::string& str)
{
	m_items.push_back(new Label(str));
	itemsChanged(true);
}

void	ListBox::insert(size_t index, const rc<Widget>& widget)
{
	if (widget)
	{
		vinsert(m_items, index, widget);
		itemsChanged(true);
	}
}

void	ListBox::insert(size_t index, const std::string& str)
{
	insert(index, new Label(str));
}

void ListBox::item(size_t itemIndex, const rc<Widget>& widget)
{
	VRF_INDEX(itemIndex, m_items.size());
	m_items[itemIndex] = widget;
	itemsChanged(true);
}

void ListBox::remove(size_t itemIndex)
{
	VRF_INDEX(itemIndex, m_items.size());
	vremove(m_items, (size_t)itemIndex);
	itemsChanged(true);
}

void ListBox::clear()
{
	if (!m_items.empty())
	{
		vclear(m_items);
		itemsChanged();
	}
}

rc<Widget> ListBox::getItem(size_t index)
{
	return m_items.at(index);
}


///////////////////////////////////////////////////////////////////////////////////
// ListView
///////////////////////////////////////////////////////////////////////////////////
rc<Widget> ListView::getItem(size_t index)
{
	ASSERT_INDEX(index, m_builtItems.size());
	if (!m_builtItems.empty())
	{
		if (m_builtItems.at(index))
			return m_builtItems[index];
		else if (m_buildFunc)
		{
			 auto widget = m_buildFunc(index);
			 if (!widget) widget = new Label();
			 m_builtItems[index] = widget;
			return m_builtItems[index];
		}
		else return new Label("ListView::builder is not set.");
	}
	
	return new Label("Invalid item index.");
}

void ListView::clear()
{
	vclear(m_builtItems);
	super::itemsChanged();
}

size_t ListView::itemCount() const
{
	return !m_builtItems.empty() ? m_builtItems.size() : 0;
}

ListView::operator rc<ListBase>()
{
	rc<ListBase> lb(new ListView(std::move(*this)));
	return lb;
}

ListView& ListView::builder(std::function <rc<Widget>(size_t index)> func)
{
	m_buildFunc = func;
	return *this;
}

ListView& ListView::itemCount(size_t itemCount, bool keepSelected)
{
	size_t sel = selected();
	m_builtItems.clear();
	m_builtItems.resize(itemCount);
	itemsChanged(keepSelected);

	if (keepSelected && sel != NoSelection && !empty())
		select(sel);
	return *this;
}

// ListView model
ListModelView::ListModelView(Orientation orientation) :
	super(orientation, Theme::current().List) {}

ListModelView::ListModelView(Orientation orientation, const ListStyle& style)
{
	super::orientation(orientation);
	super::applyStyle(style);
}

ListModelView& ListModelView::model(const std::shared_ptr<TableModel>& model)
{
	if (model)
	{
		reset();
		m_adapter.model(model);
		prepareCache();
		itemsChanged();
	}
	return *this;
}

ListModelView& ListModelView::builder(std::function<rc<Widget>(size_t itemIndex)> buildFunc)
{
	m_buildFunc = buildFunc;

	if (m_adapter.hasModel())
	{
		prepareCache();
		itemsChanged();
	}
	return *this;
}

size_t ListModelView::itemCount() const
{
	return m_adapter.hasModel() ? m_adapter.model()->rowCount() : 0;
}   

void ListModelView::prepareCache()
{
	m_builtItems.clear();
	m_builtItems.resize(itemCount());
}

void ListModelView::reset()
{
	m_builtItems.clear();
	m_builtItems.resize(0);
	m_adapter.reset();
	itemsChanged();
}

rc<Widget> ListModelView::buildItem(size_t item)
{
	if (m_buildFunc)
		return m_buildFunc(item);

	return Label("ListModelView::builder is not set.");
}

rc<Widget> ListModelView::getItem(size_t index)
{
	if (!m_builtItems.empty())
	{
		if (m_builtItems[index])
			return m_builtItems[index];
		else
		{
			m_builtItems[index] = buildItem(index);
			return m_builtItems[index];
		}
	}
	return new Label("Invalid item index.");
}

void ListModelView::onInit()
{
	super::onInit();
	m_adapter.initialize(this);
}

void ListModelView::rebuildItems(bool restoreMainOffset)
{
	if (m_adapter.hasModel())
	{
		prepareCache();
		itemsChanged(restoreMainOffset);
	}
}

void ListModelView::rowChanged(size_t rowIndex)
{
	assert(rowIndex < itemCount());
	size_t selectedIndex = selected();
	m_builtItems[rowIndex] = nullptr;
	itemsChanged(true);
	if (selectedIndex != NoSelection && contains(selectedIndex))
		select(selectedIndex);
}

void ListModelView::rowInserted(size_t rowIndex)
{
	assert(rowIndex < itemCount());
	rebuildItems(true);
	select(rowIndex);
}

void ListModelView::rowDeleted(size_t rowIndex)
{
	rebuildItems(true);
}

void ListModelView::rowsChanged(bool keepSelection)
{
	size_t sel = selected();

	rebuildItems(keepSelection);

	if (keepSelection && sel != NoSelection && sel < itemCount())
		select(sel);
}

ListModelView::operator const rc<ListBase>()
{
	rc<ListBase> lb(new ListModelView(std::move(*this)));
	return lb;
}

void ListModelView::modelDisposed()
{
    reset();
}

//////////////////////////////////////////////////////////////////////////////////////
// Selection
//////////////////////////////////////////////////////////////////////////////////////

ListBase* Selection::list() const
{
	return m_listWidget;
}

void Selection::add(int64_t newCursor)
{
	if (newCursor < 0) return;
	if (count() == 1 && m_cursor == newCursor) return;
	if (m_cursor < 0) m_cursor = 0;

	if (!m_flagAddOne)
	{
        std::erase_if(m_list, [this](size_t& i) { return i != (size_t)m_cursor; });
		m_flagAddOne = true;
	}

	try {
		if (newCursor > m_cursor) // ->
		{
			for (auto i = m_cursor; i < newCursor; i++)
				addOne(true);
		} 
		else // <-
		{
			for (auto i = m_cursor; i > newCursor; i--)
				addOne(false);
		}
	}
	catch (exception&) {}
}

void Selection::addOne(bool plus)
{
	int64_t newCursor = m_cursor + (plus ? 1 : -1);
	if (newCursor < 0) return;
	
	if (!contains(newCursor))
	{
		m_list.push_back((size_t)newCursor);
		m_cursor = newCursor;
	}
	else if (contains(m_cursor))
	{
		std::erase(m_list, m_cursor);
		m_cursor = newCursor;
	}
}

void Selection::multiSelect(int64_t cursor)
{
	m_flagAddOne = false;
	clearCursor();
	auto found = std::find(m_list.begin(), m_list.end(), cursor);
	try {
		if (found == m_list.end())
		{
			m_list.push_back((size_t)cursor);
			m_cursor = cursor;
		}
		else
		{
			m_list.erase(found);
			if (!empty()) m_cursor = m_list.back();
		}
	}
	catch (exception&) {}
}

void Selection::singleSelect(int64_t cursor)
{
	m_flagAddOne = false;
	clear();
	try {
		m_list.push_back((size_t)cursor);
		m_cursor = cursor;
	}
	catch (exception&) {}
}

void Selection::selectAll(int64_t range)
{
	m_flagAddOne = false;
	
	if (range == 0)
	{
		clearCursor();
		return;
	}
	
	if (m_cursor < 0) m_cursor = 0;
	m_cursor = std::clamp(m_cursor, (int64_t)0, range);
	
	try {
		m_list.resize(range);
		for (int64_t i = 0; i < range; i++) m_list[i] = i;
	}
	catch (exception&) {}
}

void Selection::selectFromCursor(int64_t index)
{
	m_flagAddOne = false;
	if (index < 0) return;
	m_list.clear();
	if (m_cursor < 0) m_cursor = 0;

	try {
		int64_t start = m_cursor;
		int64_t end = index;
		if (end < start) std::swap(start, end);
		m_list.resize(end - start + 1);
		for (int64_t i = 0; i < (int64_t)m_list.size(); i++) 
			m_list[i] = start++;
	}
	catch (exception&) {}
}

void Selection::clear() 
{ 
	m_list.clear(); 
	clearCursor();
}

void Selection::clearCursor()
{
	m_cursor = -1;
}

void Selection::setList(ListBase* list)
{
	m_listWidget = list;
}

int64_t Selection::cursor() const
{ 
	return empty() ? -1 : m_cursor; 
}

bool Selection::contains(size_t index) const
{
	return std::find(m_list.cbegin(), m_list.cend(), index) != m_list.cend();
}

// ContextMenu

ContextMenu::ContextMenu()
{
	ListStyle style = Theme::current().List;
	(Style&)style = Theme::current().Context;
	style.hoveredBrush = Scheme::current().hoveredColor;
	applyStyle(style);
}

ContextMenu& ContextMenu::item(const std::string& title, std::function<void()> func,
		bool enabled)
{
	rc<Widget> widget = new Text(title);
	widget->enabled(enabled);
	m_items.push_back({ widget, func });
	return *this;
}

ContextMenu& ContextMenu::item(const rc<Widget>& widget, std::function<void()> func,
	bool enabled)
{
	widget->enabled(enabled);
	m_items.push_back({ widget, func });
	return *this;
}

ContextMenu& ContextMenu::separator()
{
	rc<Divider> divider = new Divider();
	divider->margin(0);
	m_items.push_back({ divider, nullptr });
	return *this;
}

size_t ContextMenu::itemCount() const
{
	return m_items.size();
}

rc<Widget> ContextMenu::getItem(size_t index)
{
	return m_items[index].widget;
}

void ContextMenu::onInit()
{
	ListBase::onInit();
	auto click = [this](size_t itemIndex) {
		itemClicked(itemIndex);
		};
	onClick(click);
	onSubmit(click);
}

void ContextMenu::itemClicked(size_t index)
{
	if (m_items[index].widget->enabled() && m_items[index].func) {
		hidePopup();
		m_items[index].func();
	}
}

}

