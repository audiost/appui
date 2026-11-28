// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/table.h>
#include "mix.h"

#define NO_SORT Icons::ChevronUp

namespace ui
{

TableView::TableView() : TableView(Theme::current().Table) {}

TableView::TableView(const TableStyle& style)
{
	m_state = make_shared<inner::TState>();

	m_header = new TableColumns();
	header(m_header);
	m_header->visibility(Visibility::Visible);

	applyStyle(style);
}

void TableView::calcColumnWidth(size_t index, float width)
{
	if (index >= columnCount()) return;
	column(index)->calcColumnWidth(width);
}

bool TableView::isLastColumn(size_t index)
{
	return (index == 0 && columnCount() == 1) || index == columnCount() - 1;
}

bool TableView::isLastColumn(TableColumn* col)
{
	for (size_t i = 0; i < columnCount(); i++)
	{
		if (column(i) == col && isLastColumn(i))
			return true;
	}
	return false;
}

float TableView::columnWidth(size_t index)
{
	return column(index)->columnWidth();
}

void TableView::rebuildHeader(std::vector<rc<TableColumn>>&& columns)
{
	if (m_header->childCount() > 0) return;

	m_header->clear();
	for (auto& col : columns)
	{
		col->setTable(m_state.get());

		if (col->width().isExpand())
			col->width(Dim::WrapContent);

		m_header->addChild(col);
	}
}

TableView& TableView::columns(std::initializer_list<rc<TableColumn>> columns)
{
	rebuildHeader(columns);
	refresh();
	return *this;
}

TableView& TableView::columns(std::vector<rc<TableColumn>>&& columns)
{
	rebuildHeader(std::move(columns));
	refresh();
	return *this;
}

TableView& TableView::showHeader(bool value)
{
	m_header->visibility(value ? Visibility::Visible : Visibility::Collapsed);
	refresh();
	return *this;
}

void TableView::applyStyle(const TableStyle& style)
{
	super::applyStyle(style);
	columnDividerColor(style.columnDividerColor);
	columnDividerWidth(style.columnDividerWidth);
	showColumnDivider(style.showColumnDivider);
}

bool TableView::sort(TableColumn* col, SortOrder order)
{
	for (size_t i = 0; i < columnCount(); i++)
	{
		if (col == column(i)) continue;
		column(i)->resetSort();
	}

	if (m_adapter.hasModel())
		return m_adapter.model()->sort(col->m_id, order);

	if (m_onSort)
	{
		m_onSort(col->m_id, order);
		return true;
	}

	return false;
}

TableView& TableView::columnDividerColor(const Color& color)
{
	m_state->columnDividerColor = color;
	refresh();
	return *this;
}

TableView& TableView::columnDividerWidth(float width)
{
	if (width > 0)
	{
		m_state->columnDividerWidth = width;
		itemsChanged(true);
		refresh();
	}
	return *this;
}

TableView& TableView::showColumnDivider(bool value)
{
	m_state->showColumnDivider = value;
	refresh();
	return *this;
}

const Selection& TableView::selectedRows()
{
	return super::selectedItems();
}

TableView::operator const rc<ListBase>()
{
	rc<ListBase> lb(new TableView(std::move(*this)));
	return lb;
}

TableView& TableView::model(const std::shared_ptr<TableModel>& model)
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

TableView& TableView::rowCount(size_t rowCount, bool keepSelection)
{
	size_t sel = selected();
	
	reset();
	m_genericRowCount = rowCount;
	prepareCache();
	itemsChanged();

	if (keepSelection && sel != NoSelection && sel < itemCount())
		select(sel);

	return *this;
}

TableView& TableView::builder(std::function <rc<TableRow>(size_t row)> builder)
{
	m_buildFunc = builder;

	if (m_adapter.hasModel())
	{
		prepareCache();
		itemsChanged();
	}
	return *this;
}

void TableView::prepareCache()
{
	m_builtItems.clear();
	m_builtItems.resize(itemCount());
}

void TableView::notifyCrossOffsetChanged(double offset)
{
	Point pos = m_header->renderPosition();
	m_header->renderPosition(Point(-(float)offset, pos.y));
}

void TableView::reset()
{
	m_genericRowCount = 0;
	m_builtItems.clear();
	m_adapter.reset();
	itemsChanged();
}

rc<TableRow> TableView::row(size_t index)
{
	return getItem(index).st_cast<TableRow>();
}

rc<TableColumn> TableView::column(size_t index)
{
	return m_header->child(index).st_cast<TableColumn>();
}

size_t TableView::columnCount()
{
	return m_header->childCount();
}

rc<TableRow> TableView::buildRow(size_t item)
{
	if (m_buildFunc)
	{
		rc<TableRow> row = m_buildFunc(item);
		row->setTable(m_state.get());
		return row;
	}
	return new TableRow();
}

size_t TableView::itemCount() const
{
	return m_adapter.hasModel() ? m_adapter.model()->rowCount() : m_genericRowCount;
}

rc<Widget> TableView::getItem(size_t index)
{
	if (!m_builtItems.empty())
	{
		if (m_builtItems[index])
			return m_builtItems[index];
		else
		{
			m_builtItems[index] = buildRow(index);
			return m_builtItems[index];
		}
	}
	return nullptr;
}

void TableView::onInit()
{
	super::onInit();
	m_adapter.initialize(this);
	m_state->table = this;
}

void TableView::rebuildItems(bool restoreMainOffset)
{
	if (m_adapter.hasModel())
	{
		prepareCache();
		itemsChanged(restoreMainOffset);
	}
}

void TableView::notifyItemsChanged()
{
	for (size_t rowIndex = 0; rowIndex < rowCount(); rowIndex++)
	{
		// row-by-row
		TableRow* row = this->row(rowIndex);
		if (!row) continue;

		float offset = 0;

		// update cell pos/size
		for (size_t col = 0; col < columnCount(); col++)
		{
			row->setCellPosition(col, offset, column(col)->columnWidth());
			offset += (columnWidth(col) + m_state->columnDividerWidth);
		}
	}
}

void TableView::rowChanged(size_t rowIndex)
{
	assert(rowIndex < itemCount());
	size_t selectedIndex = selected();
	m_builtItems[rowIndex] = nullptr;
	itemsChanged(true);
	if (selectedIndex != NoSelection && contains(selectedIndex))
		select(selectedIndex);
}

void TableView::rowInserted(size_t rowIndex)
{
	assert(rowIndex < itemCount());
	rebuildItems(true);
	select(rowIndex);
}

void TableView::rowDeleted(size_t rowIndex)
{
	rebuildItems(true);
}

void TableView::rowsChanged(bool keepSelection)
{
	size_t selectedIndex = selected();
	rebuildItems(keepSelection);
	if (selectedIndex != NoSelection && contains(selectedIndex))
		select(selectedIndex);
}

void TableView::modelDisposed()
{
    reset();
}

TableView& TableView::onSort(std::function<void(const ColumnId& columnId,
	SortOrder order)> func)
{
	m_onSort = func;
	return *this;
}

//////////////////////////////////////////////////////////////////////////////////
// TableRow
//////////////////////////////////////////////////////////////////////////////////
TableRow::TableRow(std::initializer_list<rc<Widget>> row)
{
	setChildren(row);
	fixExpanded();
}

TableRow::TableRow(std::vector<rc<Widget>>&& row)
{
	setChildren(std::move(row));
	fixExpanded();
}

void TableRow::afterLayout()
{
	ASSERT(m_state->table);
	super::afterLayout();

	for (size_t i = 0; i < cellCount(); i++)
		m_state->table->calcColumnWidth(i, cell(i)->renderSize().width);
}

void TableRow::renderContent(Graphics& g, const Size& contentSize)
{
	super::renderContent(g, contentSize);

	if (!m_state->showColumnDivider) return;

	float offset = 0;

	g.setFillColor(m_state->columnDividerColor);

	for (size_t i = 0; i < cellCount(); i++)
	{
		if (isLastColumn(i)) break;

		auto cell = this->cell(i);
		if (!cell) return;

		Size size = cell->renderSize();
		offset += (size.width + (i != 0 ? m_state->columnDividerWidth : 0));
		
		g.fillRect(Rect(offset, 0, m_state->columnDividerWidth, contentSize.height + 1));
	}
}

rc<Widget> TableRow::cell(size_t index)
{
	if (index >= childCount()) return nullptr;
	return child(index);
}

void TableRow::setTable(inner::TState* table)
{
	ASSERT(table);
	m_state = table;
}

void TableRow::setCellPosition(size_t index, float x, float width)
{
	if (!m_state) return;
	if (index >= childCount()) return;

	rc<Widget> curr = this->cell(index);

	Point pos = curr->renderPosition();
	pos.x = x;
	curr->renderPosition(pos);

	if (width > 0)
	{
		Size size = curr->renderSize();
		size.width = width;
		curr->renderSize(size);
	}

	if (index > 0 && index < childCount())
	{
		rc<Widget> prev = this->cell(index - 1);
		float prevEnd = prev->renderPosition().x + prev->renderSize().width +
			m_state->columnDividerWidth;

		Size prevSize = prev->renderSize();
		if (prevEnd > pos.x) // moved to left
			prev->renderSize({ prevSize.width - (prevEnd - pos.x), prevSize.height });
		else // moved to right
			prev->renderSize({ prevSize.width + (pos.x - prevEnd), prevSize.height });
	}

	updateWidth();
}

void TableRow::updateWidth()
{
	if (!m_state) return;

	float width = 0;

	for (auto& w : children())
		width += w->renderSize().width;

	Size size = renderSize();
	size.width = width + m_state->columnDividerWidth * cellCount();
	renderSize(size);
}

void TableRow::fixExpanded()
{
	for (auto& w : children())
	{
		if (w->width().isExpand())
			w->width(Dim::WrapContent);
	}
}

bool TableRow::isLastColumn(size_t index)
{
	return (index == 0 && cellCount() == 1) || index == cellCount() - 1;
}

///////////////////////////////////////////////////////////////////////////////
// TableColumn
///////////////////////////////////////////////////////////////////////////////
TableColumn::TableColumn(const std::string& title) : 
	TableColumn(title, Theme::current().TableColumn)
{}

TableColumn::TableColumn(const std::string& title, const TableColumnStyle& style)
{
	if (title.find('\n') != string::npos)
		m_title = new Text(title);
	else
		m_title = new Label(title);
	addChild(m_title);

	m_sortBtn = new Label(NO_SORT);
	m_sortBtn->padding(Padding(1, m_sortBtn->padding().top));
	resetSort();
	m_sortBtn->visibility(Visibility::Collapsed);
	addChild(m_sortBtn);

	applyStyle(style);
}

TableColumn& TableColumn::id(const ColumnId& id)
{
	m_id = id;
	return *this;
}

TableColumn& TableColumn::sortable(bool value)
{
	m_sortable = value;

	if (m_sortable)
		m_sortBtn->visibility(Visibility::Hidden);
	else
		m_sortBtn->visibility(Visibility::Collapsed);

	return *this;
}

TableColumn& TableColumn::font(const std::string& fontName)
{
	m_title->font(fontName);
	return *this;
}

TableColumn& TableColumn::fontSize(float size)
{
	m_title->fontSize(size);
	m_sortBtn->fontSize(size);
	return *this;
}

TableColumn& TableColumn::textColor(const Color& color)
{
	m_title->textColor(color);
	m_sortBtn->textColor(color);
	return *this;
}

TableColumn& TableColumn::dividerColor(const Color& color)
{
	m_divColor = color;
	return *this;
}

TableColumn& TableColumn::hoveredBrush(const Brush& brush)
{
	m_hoverBrush = brush;
	refresh();
	return *this;
}

void TableColumn::onInit()
{
	super::onInit();
}

void TableColumn::render(Graphics& g)
{
	if (m_hover && enabled())
	{
		Brush bg = background();
		background(m_hoverBrush);
		super::render(g);
		background(bg);
		return;
	}

	super::render(g);
}

void TableColumn::renderContent(ui::Graphics& g, const Size& contentSize)
{
	super::renderContent(g, contentSize);
	if (!m_state) return;
	if (isLastColumn()) return;

	g.setFillColor(m_divColor);
	g.fillRect(Rect(contentSize.width - m_state->columnDividerWidth, 0,
		m_state->columnDividerWidth, contentSize.height));
}

Size TableColumn::desiredSize(TextInfo& info, const LayoutArgs& args)
{
	if (!m_state) return Size::null;

	Size desired = super::desiredSize(info, args);
	if (m_columnWidth > 0)
		desired.width = std::max(m_columnWidth, desired.width);
	desired.width += m_state->columnDividerWidth;
	return desired;
}

void TableColumn::onMouseDown(MouseEvent& e)
{
	if (!m_sortable || e.button != MouseButton::Left) return;
	e.setHandled();

	SortOrder order = m_sortOrder;

	if (m_sortOrder == SortOrder::None)
		order = SortOrder::Ascending;
	else if (m_sortOrder == SortOrder::Ascending)
		order = SortOrder::Descending;
	else
		order = SortOrder::Ascending;

	if (!m_state->table->sort(this, order))
		return;

	m_sortOrder = order;

	if (m_sortOrder == SortOrder::Ascending)
		m_sortBtn->text(Icons::ChevronUp.str());
	else
		m_sortBtn->text(Icons::ChevronDown.str());

	m_sortBtn->visibility(Visibility::Visible);
}

void TableColumn::onMouseEnter()
{
	if (!m_sortable || !m_hoverBrush.isSet()) return;
	m_hover = true;
	refresh();
}

void TableColumn::onMouseLeave()
{
	if (m_hover)
	{
		m_hover = false;
		refresh();
	}
}

void TableColumn::applyStyle(const TableColumnStyle& style)
{
	super::applyStyle(style);
	font(style.font);
	fontSize(style.fontSize);
	textColor(style.textColor);
	dividerColor(style.dividerColor);
	hoveredBrush(style.hoveredBrush);
}

void TableColumn::resetSort()
{
	if (!m_sortable) return;
	m_sortBtn->visibility(Visibility::Hidden);
	m_sortOrder = SortOrder::None;
}

void TableColumn::calcColumnWidth(float width)
{
	m_columnWidth = std::max(m_columnWidth, width);
}

float TableColumn::columnWidth()
{
	return renderSize().width - m_state->columnDividerWidth;
}

void TableColumn::setTable(inner::TState* state)
{
	ASSERT(state);
	m_state = state;
}

bool TableColumn::isLastColumn()
{
	return m_state->table->isLastColumn(this);
}

}
