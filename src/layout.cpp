// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/layout.h>
#include <appui/text.h>
#include <appui/spacer.h>
#include "mix.h"

namespace ui
{

using limits = std::numeric_limits<float>;

// SINGLE CHILD

SingleChild::SingleChild()
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
}

void SingleChild::setChild(const rc<Widget>& widget)
{
	ASSERT(widget);
	m_child = widget;
	refresh();
}

void SingleChild::afterLayout()
{
	super::afterLayout();

	if (m_child)
	{
		Size childSize = m_child->renderSize();

		Size contentArea = contentSize();

		if (childSize != contentArea)
		{
			Point lt = LayoutTools::alignBox(contentArea, childSize,
				m_child->horizontalAlign(), m_child->verticalAlign());
			m_child->renderPosition(lt);
		}
		else
			m_child->renderPosition(Point::null);
	}
}

void SingleChild::renderContent(Graphics& g, const Size& contentSize)
{
	if (!m_child) return;

	Point lt = m_child->renderPosition();
	g.translate(lt);

	m_child->render(g);

	g.translate(-lt);
}

Size SingleChild::desiredContentSize(TextInfo & info, const LayoutArgs& args)
{
	if (!m_child) return Size::null;
	return m_child->performLayout(info, args);
}

// LINEAR

Linear::Linear(Orientation orientation) : super()
{
	setOrientation(orientation);
}

void Linear::childHAlign(HAlign align){
	m_childHAlign = align;
}

void Linear::childVAlign(VAlign align){
	m_childVAlign = align;
}

void Linear::setChildren(std::initializer_list<rc<Widget>> children)
{
	m_widgets = children;
	initDividers();
	refresh();
}

void Linear::setChildren(std::vector<rc<Widget>>&& children)
{
	m_widgets = std::move(children);
	initDividers();
	refresh();
}

void Linear::afterLayout()
{
	super::afterLayout();

	Size contentSize = this->contentSize();

	finishDividerSize(contentSize);

	Point current;

	for (auto& child : m_widgets)
	{
		if (child->collapsed()) continue;

		Size childBox = child->renderSize();
		Size childArea = getChildArea(contentSize, childBox);

		Point boxLT = LayoutTools::alignBox(childArea, childBox,
			m_childHAlign == (HAlign)0 ? child->horizontalAlign() : m_childHAlign,
			m_childVAlign == (VAlign)0 ? child->verticalAlign() : m_childVAlign);

		Point childLT = getChildLeftTop(current, boxLT, childBox);
		// note: 'current' is changed inside 

		child->renderPosition(childLT);

		contentSize = reserveSize(contentSize, childArea);

		if (contentSize.empty())
			break;
	}
}

void Linear::renderContent(Graphics& g, const Size& contentSize)
{
	Size reminder = contentSize;
	Point leftTop;

	for (auto& child : m_widgets)
	{
		if (child->collapsed()) continue;

		Size childSize = child->renderSize();
		Point lt = child->renderPosition();

		g.translate(lt);

		child->render(g);

		g.translate(-lt);

		reminder = reserveSize(reminder, childSize);
		if (reminder.empty())
			break;
	}
}

Size Linear::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return inner::limitChildSize(info, args,
		m_limitChildWidth, m_limitChildHeight,
		[this](TextInfo& info, const LayoutArgs& args) { 
			return calcContentSize(info, args); 
		});
}

Size Linear::calcContentSize(TextInfo & info, const LayoutArgs& args)
{
	Size result;
	float expandCount = 0;
	Size reminder = args.available;

	// pass 1, process non-Expanded
    for (size_t i = 0; i < childCount(); i++)
	{
		rc<Widget> w = child(i);
		if (w->collapsed()) continue;

		initDividerSize(w);

		if (isMainAxisExpand(w))
		{
			expandCount++;
			continue;
		}

		Size renderSize = w->performLayout(info, args.with(reminder));

		result = inflateSize(result, renderSize);

		reminder = reserveSize(reminder, renderSize);

		if (reminder.empty())
			break;
	}

	// pass 2, process Expanded
	if (expandCount > 0)
	{
		float expandSize = getFreeSize(reminder);
		if (expandSize <= 0) return result;

		float expandPart = expandSize / expandCount;

        for (size_t i = 0; i < childCount(); i++)
		{
			rc<Widget> w = child(i);
			if (w->collapsed()) continue;

			if (!isMainAxisExpand(w)) continue;

			Size renderSize = w->performLayout(info, 
						args.with( getExpandPart(reminder, expandPart) ));

			result = inflateSize(result, renderSize);

			reminder = reserveSize(reminder, renderSize);

			if (reminder.empty())
				break;
		}
	}

	return result;
}

void Linear::initDividerSize(const rc<Widget>& w)
{
	float width = w->isDivider(getOrientation());

	if (width > 0)
	{
		if (m_row)
		{
			w->width(width);
			w->height(0);
		}
		else
		{
			w->width(0);
			w->height(width);
		}
	}
}

void Linear::finishDividerSize(const Size& contentSize)
{
    for (size_t i = 0; i < childCount(); i++)
	{
		rc<Widget> w = child(i);
		if (w->collapsed()) continue;

		if (w->isDivider(getOrientation()) > 0)
		{
			Size rs = w->renderSize();
			if (m_row)
				w->renderSize(Size(rs.width, contentSize.height));
			else
				w->renderSize(Size(contentSize.width, rs.height));
		}
	}
}

Point Linear::getChildLeftTop(Point& current,
	const Point& childLocalLeftTop,
	const Size& childSize)
{
	Point p;
	if (m_row)
	{
		p.x = current.x;
		p.y = childLocalLeftTop.y;
		current.x += childSize.width;
		current.y = childLocalLeftTop.y;
	}
	else
	{
		p.x = childLocalLeftTop.x;
		p.y = current.y;
		current.x = childLocalLeftTop.x;
		current.y += childSize.height;
	}
	return p;
}

Size Linear::getChildArea(const Size& contentSize, const Size& childSize)
{
	if (m_row)
	{
		return Size(childSize.width, contentSize.height);
	}
	else
		return Size(contentSize.width, childSize.height);
}

Size Linear::getExpandPart(const Size& reminder, float expandPart)
{
	if (m_row)
		return Size(reminder.width < expandPart ? reminder.width : expandPart,
			reminder.height);
	else
		return Size(reminder.width,
			reminder.height < expandPart ? reminder.height : expandPart);
}

bool Linear::isMainAxisExpand(const rc<Widget>& w)
{
	if (m_row)
		return w->width().isExpand();
	else
		return w->height().isExpand();
}

void Linear::initDividers()
{
	for (const auto& w : m_widgets) 
		w->isDivider(getOrientation());
}

Size Linear::inflateSize(const Size& current, const Size& plus)
{
	if (m_row)
		return Size(current.width + plus.width, max(current.height, plus.height));
	else
		return Size(max(current.width, plus.width), current.height + plus.height);
}

Size Linear::reserveSize(const Size& available, const Size& reserve)
{
	if (m_row)
		return Size(available.width - reserve.width, available.height);
	else
		return Size(available.width, available.height - reserve.height);
}

float Linear::getFreeSize(const Size& size)
{
	if (m_row)
		return size.width;
	else
		return size.height;
}

void Linear::addChild(const rc<Widget>& child)
{
	ASSERT(child);
	m_widgets.push_back(child);
	child->isDivider(getOrientation());
	refresh();
}

size_t Linear::childCount() const
{
	return m_widgets.size();
}

void Linear::removeChild(size_t index)
{
	ASSERT_INDEX(index, m_widgets.size());
	vremove(m_widgets, index);
	refresh();
}

void Linear::setChild(size_t index, const rc<Widget> widget)
{
	m_widgets.at(index) = widget;
	m_widgets[index]->isDivider(getOrientation());
	refresh();
}

void Linear::clear()
{
	vclear(m_widgets);
	refresh();
}

rc<Widget> Linear::child(size_t index)
{
	VRF_INDEX(index, m_widgets.size());
	return m_widgets[index];
}

void Linear::limitChildWidth()
{
	m_limitChildWidth = true;
	refresh();
}

void Linear::limitChildHeight()
{
	m_limitChildHeight = true;
	refresh();
}

void Linear::setOrientation(Orientation orientation)
{
	m_row = orientation == Orientation::Horizontal;
}

Orientation Linear::getOrientation()
{
	return m_row ? Orientation::Horizontal : Orientation::Vertical;
}


// LAYOUT
Point LayoutTools::alignBox(const Size& screen, const Size& box, HAlign h, VAlign v)
{
	Point p;

	switch (h)
	{
	case HAlign::Left:
		p.x = 0;
		break;
	case HAlign::Center:
		p.x = (screen.width - box.width) / 2.f;
		break;
	case HAlign::Right:
		p.x = screen.width - box.width;
		break;
	}

	switch (v)
	{
	case VAlign::Top:
		p.y = 0;
		break;
	case VAlign::Center:
		p.y = (screen.height - box.height) / 2.f;
		break;
	case VAlign::Bottom:
		p.y = screen.height - box.height;
		break;
	}

	return p;
}

Point LayoutTools::popupPosition(const Size& screen, const Rect& parent, const Size& child)
{
	Point lt;

	// left
	if (child.height <= screen.height - parent.bottom)
		lt.y = parent.bottom;
	else if (child.height <= parent.top)
		lt.y = parent.top - child.height;
	else
		lt.y = screen.height - child.height;

	// top
	if (child.width <= screen.width - parent.left)
		lt.x = parent.left;
	else
		lt.x = screen.width - child.width;

	return lt;
}

// ROW

Row::Row()
{
	setOrientation(Orientation::Horizontal);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
}

Row::Row(const Style& style) : Row()
{
	applyStyle(style);
}

Row::Row(std::initializer_list<rc<Widget>> children) : Row()
{
	setChildren(children);
}

Row::Row(vector<rc<Widget>>&& list) : Row()
{
	setChildren(std::move(list));
}

Row& Row::limitChildWidth()
{
	Linear::limitChildWidth();
	return *this;
}

Row& Row::limitChildHeight()
{
	Linear::limitChildHeight();
	return *this;
}

Row& Row::children(vector<rc<Widget>>&& list)
{
	setChildren(std::move(list));
	refresh();
	return *this;
}

Row& Row::children(initializer_list<rc<Widget>> list)
{
	setChildren(list);
	refresh();
	return *this;
}

Row& Row::alignChildren(VAlign align)
{
	childVAlign(align);
	refresh();
	return *this;
}

Row& Row::centerChildren()
{
	alignChildren(VAlign::Center);
	return *this;
}


// COLUMN

Column::Column()
{
	setOrientation(Orientation::Vertical);
	width(Dim::WrapContent);
	height(Dim::WrapContent);
}

Column::Column(const Style& style) : Column()
{
	applyStyle(style);
}

Column::Column(std::initializer_list<rc<Widget>> children) : Column()
{
	setChildren(children);
}

Column::Column(std::vector<rc<Widget>>&& children) : Column()
{
	setChildren(std::move(children));
}

Column& Column::limitChildWidth()
{
	Linear::limitChildWidth();
	return *this;
}

Column& Column::limitChildHeight()
{
	Linear::limitChildHeight();
	return *this;
}

Column& Column::children(vector<rc<Widget>>&& list)
{
	setChildren(std::move(list));
	refresh();
	return *this;
}

Column& Column::children(initializer_list<rc<Widget>> list)
{
	setChildren(list);
	refresh();
	return *this;
}

Column& Column::alignChildren(HAlign align)
{
	childHAlign(align);
	refresh();
	return *this;
}

Column& Column::centerChildren()
{
	alignChildren(HAlign::Center);
	return *this;
}

/////////////////////////////////////////////////////////////////////////////
// Form
Form::Form(float labelWidth)
{
	if (labelWidth > 0) m_labelWidth = labelWidth;
	orientation(Orientation::Vertical);
	showSelection(false);
	m_labelStyle = Theme::current().Text;
}

Form& Form::labelStyle(const TextStyle& style)
{
	m_labelStyle = style;
	return *this;
}

Form& Form::row(const std::string& label, const rc<Widget>& widget)
{
	rc<Text> lb(new Text(label, m_labelStyle));
	addRow(lb, widget);
	return *this;
}

Form& Form::row(const rc<Widget>& label, const rc<Widget>& widget)
{
	addRow(label, widget);
	return *this;
}

Form& Form::row(const rc<Widget>& widget)
{
	row({ widget }, widget->horizontalAlign());
	return *this;
}

void Form::addRow(const rc<Widget>& label, const rc<Widget>& widget) 
{
	label->width(m_labelWidth);
	
	rc<Row> row(new Row());
	row->addChild(label);
	row->addChild(widget);

	m_items.push_back(row);
}

Form& Form::row(std::initializer_list<rc<Widget>> list, HAlign align)
{
	rc<Row> aligned(new Row(list));
	aligned->horizontalAlign(align);

	rc<Column> row(new Column());
	row->expandWidth();
	row->addChild(aligned);
	m_items.push_back(row);
	return *this;
}

Form& Form::divider()
{
	rc<Divider> div(new Divider());
	div->width(Dim::Expand);
	div->height(div->thickness());
	m_items.push_back(div);
	return *this;
}

size_t Form::itemCount() const
{
	return m_items.size();
}

rc<Widget> Form::getItem(size_t index)
{
	return m_items[index];
}

Form& Form::limitChildWidth()
{
	ListBase::limitChildWidth();
	return *this;
}

Form& Form::limitChildHeight()
{
	ListBase::limitChildHeight();
	return *this;
}

//////////////////////////////////////////////////////////////////////
// Dock

Panel::Panel()
{
	setOrientation(Orientation::Vertical);
	expandWidth();
	expandHeight();
}

Panel& Panel::top(const rc<Widget>& widget)
{
	ASSERT(widget);

	widget->width(Dim::Expand);

	if (t && replaceWidget(this, t, widget)) {
		t = widget;
		return *this;
	}

	t = widget;
	updateLayout();
	return *this;
}

Panel& Panel::left(const rc<Widget>& widget)
{
	ASSERT(widget);

	widget->height(Dim::Expand);

	if (l && replaceWidget(lcr, l, widget)) {
		l = widget;
		return *this;
	}

	l = widget;
	updateLayout();
	return *this;
}

Panel& Panel::center(const rc<Widget>& widget)
{
	ASSERT(widget);

	widget->width(Dim::Expand);
	widget->height(Dim::Expand);

	if (c && replaceWidget(lcr, c, widget)) {
		c = widget;
		return *this;
	}

	c = widget;
	updateLayout();
	return *this;
}

Panel& Panel::right(const rc<Widget>& widget)
{
	ASSERT(widget);

	widget->height(Dim::Expand);

	if (r && replaceWidget(lcr, r, widget)) {
		r = widget;
		return *this;
	}

	r = widget;
	updateLayout();
	return *this;
}

Panel& Panel::bottom(const rc<Widget>& widget)
{
	ASSERT(widget);

	widget->width(Dim::Expand);

	if (b && replaceWidget(this, b, widget)) {
		b = widget;
		return *this;
	}

	b = widget;
	updateLayout();
	return *this;
}

void Panel::onInit()
{
	Linear::onInit();
	updateLayout();
}

void Panel::createLCR()
{
	if (lcr) return;
	lcr = new Row();
	lcr->width(Dim::Expand);
	lcr->height(Dim::Expand);
}

void Panel::updateLayout() {
	if (!active()) return;

	clear();
	if (lcr) lcr->clear();

	if (l || c || r) {
		createLCR();
	}

	// center temp row
	if (!(l || c) && r)
		lcr->addChild(new Spacer());

	if (l)
		lcr->addChild(l);

	if (c)
		lcr->addChild(c);
	else if ((l && !l->width().isExpand()) && (r && !r->width().isExpand()))
		lcr->addChild(new Spacer());

	if (r)
		lcr->addChild(r);

	// top row
	if (t)
		addChild(t);

	// center
	if (lcr)
		addChild(lcr);
	else if ((t && !t->height().isExpand()) && (b && !b->height().isExpand()))
		addChild(new Spacer());

	// bottom row
	if (b)
		addChild(b);
}

bool Panel::replaceWidget(const rc<Linear>& parent, const rc<Widget>& from, const rc<Widget>& to)
{
	if (parent) 
	{
		for (size_t i = 0; i < parent->childCount(); i++)
			if (parent->child(i) == from) {
				parent->setChild(i, to);
				return true;
			}
	}

	return false;
}

Panel& Panel::limitChildWidth()
{
	Linear::limitChildWidth();
	return *this;
}

Panel& Panel::limitChildHeight()
{
	Linear::limitChildHeight();
	return *this;
}

//////////////////////////////////////////////////////////////////////
// Grid

void Grid::construct() {
	showSelection(false);
}

Grid::Grid(size_t columnCount)
{
	construct();

	if (columnCount == 0) 
		throw ui_error("The column count must not be null.");
	for (size_t i = 0; i < columnCount; i++)
		m_columns.push_back(Dim::Expand);
}

Grid::Grid(size_t columnCount, const std::vector<rc<Widget>>& list) :
	Grid(columnCount){
	rows(list);
}

Grid::Grid(const std::vector<Dim>& columns, const std::vector<rc<Widget>>& list) :
	Grid(columns){
	rows(list);
}

Grid::Grid(const std::vector<Dim>& columns)
{
	construct();

	if (columns.size() == 0) 
		throw ui_error("The column count must not be null.");
	m_columns = columns;
	for (auto& col : m_columns)
		if (col.isWrapContent()) col = Dim::Expand;
}

Grid& Grid::rows(const std::vector<rc<Widget>>& list)
{
	m_rows.clear();

	for (size_t i = 0; i < list.size();) {
		std::vector<rc<Widget>> newRow;

		const size_t cols = (list.size() - i >= m_columns.size()) ?
				m_columns.size() : list.size() - i;

		newRow.assign(list.begin() + i, 
					list.begin() + i + cols);

		addRow(std::move(newRow), false);

		i += cols;
	}

	itemsChanged();
	return *this;
}

Grid& Grid::row(std::vector<rc<Widget>>&& row)
{
	addRow(std::move(row), true);
	return *this;
}

void Grid::addRow(std::vector<rc<Widget>>&& row, bool notifyList)
{
	if (row.size() > m_columns.size())
		throw ui_error("The number of widgets is more than the number of columns in the Grid.");

	rc<Row> r = new Row(std::move(row));

	for (size_t i = 0; i < r->childCount(); i++) {
		rc<Widget> w = r->child(i);
		w->width(m_columns[i]);
		w->minWidth(m_minCellWidth);
		w->maxWidth(limits::max());
	}

	for (size_t i = r->childCount(); i < m_columns.size(); i++)
		r->addChild(new Spacer());

	m_rows.push_back(r);

	if (notifyList)
		itemsChanged();
}

rc<Widget> Grid::cell(size_t row, size_t column)
{
	rc<Widget> w = m_rows.at(row)->child(column);
	if (w.dyn_cast<Spacer>()) return nullptr;
	return w;
}

size_t Grid::rowCount()
{
	return m_rows.size();
}

size_t Grid::columnCount()
{
	return m_columns.size();
}

void Grid::clear()
{
	m_rows.clear();
	itemsChanged();
}

Grid& Grid::focusable(bool value)
{
	m_focusable = value;
	return *this;
}

Grid& Grid::scrollable(bool canScroll)
{
	ListBase::scrollable(canScroll);
	return *this;
}

Grid& Grid::showScrollers(bool show)
{
	ListBase::showScrollers(show);
	return *this;
}

Grid& Grid::dividerWidth(float width)
{
	ListBase::dividerWidth(width);
	return *this;
}

Grid& Grid::dividerColor(const Color& color)
{
	ListBase::dividerColor(color);
	return *this;
}

size_t Grid::itemCount() const
{
	return m_rows.size();
}

rc<Widget> Grid::getItem(size_t index)
{
	return m_rows[index];
}

bool Grid::isFocusable(FocusReason) const
{
	return m_focusable;
}

void Grid::updateLayout()
{
	itemsChanged(true);
}

Grid& Grid::limitChildWidth()
{
	ListBase::limitChildWidth();
	return *this;
}

Grid& Grid::limitChildHeight()
{
	ListBase::limitChildHeight();
	return *this;
}

Grid& Grid::minCellWidth(float width)
{
	if (width > 0) m_minCellWidth = width;
	refresh();
	return *this;
}


}
