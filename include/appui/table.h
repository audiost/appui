/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/layout.h>
#include <appui/button.h>
#include <appui/list.h>
#include <appui/spacer.h>

namespace ui
{

class TableView;

/// TableColumn widget representing a column in a table.
class TableColumn : public CustomWidget<TableColumn, Linear>
{
	using super = CustomWidget<TableColumn, Linear>;
public:
	/// Constructs a TableColumn with the given caption.
	/// @param caption Column caption text.
	TableColumn(const std::string& caption);
	/// Constructs a TableColumn with the given caption and style.
	/// @param caption Column caption text.
	/// @param style TableColumn style configuration.
	TableColumn(const std::string& caption, const TableColumnStyle& style);
	/// Sets the column id.
	/// @param id Column identifier.
	TableColumn& id(const ColumnId& id);
	/// Sets whether the column is sortable.
	/// @param value True to enable sorting; otherwise false.
	TableColumn& sortable(bool value);
	/// Sets the column font.
	/// @param fontName Font name.
	TableColumn& font(const std::string& fontName);
	/// Sets the column font size.
	/// @param size Font size.
	TableColumn& fontSize(float size);
	/// Sets the column text color.
	/// @param color Text color.
	TableColumn& textColor(const Color& color);
	/// Sets the column divider color.
	/// @param color Divider color.
	TableColumn& dividerColor(const Color& color);
	/// Sets the column hovered brush.
	/// @param brush Hovered brush.
	TableColumn& hoveredBrush(const Brush& brush);

	UIWIDGET(TableColumn)
protected:
	void onInit() override;
	void render(Graphics& g) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredSize(TextInfo& info, const LayoutArgs& args) override;
	void onMouseDown(MouseEvent& e) override;
	void onMouseEnter() override;
	void onMouseLeave() override;
private:
	void applyStyle(const TableColumnStyle& style);
	void resetSort();
	void calcColumnWidth(float width);
	float columnWidth();
	void setTable(inner::TState* state);
	bool isLastColumn();
	
	ColumnId m_id;
	SortOrder m_sortOrder = SortOrder::None;
	rc<Text> m_title;
	rc<Text> m_sortBtn;
	bool m_sortable = false;
	Color m_divColor = Color::LightGray;
	float m_columnWidth = 0;
	Brush m_hoverBrush;
	inner::TState* m_state;
	bool m_hover = false;

	friend class TableRow;
	friend class TableView;
};

/// TableRow widget containing a list of cells.
class TableRow : public Linear
{
	using super = Linear;
public:
	/// Constructs an empty TableRow.
	TableRow() {}
	/// Constructs a TableRow from an initializer list of cells.
	/// @param cells Cells for the row.
	TableRow(std::initializer_list<rc<Widget>> cells);
	/// Constructs a TableRow from a vector of cells.
	/// @param cells Cells for the row.
	TableRow(std::vector<rc<Widget>>&& cells);
	UIWIDGET(TableRow)
protected:
	void afterLayout() override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
private:
	rc<Widget> cell(size_t index);
	size_t cellCount() { return childCount(); }
	void setTable(inner::TState* table);
	void setCellPosition(size_t index, float x, float width = 0);
	void updateWidth();
	void fixExpanded();
	bool isLastColumn(size_t index);
	inner::TState* m_state = nullptr;
	friend class TableView;
};

/// TableView widget displays rows and columns backed by a TableModel or custom
/// data source.
/// @copydetails tableview
class TableView : public CustomList<TableView>, public TableModelNotifications
{
	using super = CustomList<TableView>;
public:
	/// Constructs a TableView with default settings.
	TableView();
	/// Constructs a TableView with the given style.
	/// @param style TableView style configuration.
	TableView(const TableStyle& style);
	/// Sets the table columns from an initializer list. The columns can be set only once.
	/// @param columns Table columns.
	TableView& columns(std::initializer_list<rc<TableColumn>> columns);
	/// Sets the table columns from a vector. The columns can be set only once.
	/// @param columns Table columns.
	TableView& columns(std::vector<rc<TableColumn>>&& columns);
	/// Shows or hides the header row.
	/// @param visible True to show; otherwise false.
	TableView& showHeader(bool visible);
	/// Sets the row builder callback.
	/// @param builder Callback that builds a row for a given row index.
	TableView& builder(std::function <rc<TableRow>(size_t row)> builder);
	/// Clears the table and detaches the model from the table.
	void reset();
	/// Sets a table model.
	/// @param model The pointer to a table model.
	TableView& model(const std::shared_ptr<TableModel>& model);
	/// Sets the column divider color.
	/// @param color Divider color.
	TableView& columnDividerColor(const Color& color);
	/// Sets the column divider width.
	/// @param width Divider width.
	TableView& columnDividerWidth(float width);
	/// Shows or hides column dividers.
	/// @param value True to show; otherwise false.
	TableView& showColumnDivider(bool value);
	/// Sets the sort callback.
	/// @param func Callback invoked with the sorted column id and order.
	TableView& onSort(std::function<void(const ColumnId& columnId,
		SortOrder order)> func);
	/// Gets the selected rows.
	/// @return The selected rows, can be @ref Selection::empty.
	const Selection& selectedRows();
	
	/// Sets the new number of rows and initializes the table. The table
	/// will call the TableView::builder method on demand. 
	/// 
	/// This variant does not use a table model. If the number of the rows or the content
	/// of the rows is changed, you have to call this method again to update the table view.
	/// @param rowCount New number of rows.
	/// @param keepSelection If true, the table will try to select 
	/// the previously selected row again.
	TableView& rowCount(size_t rowCount, bool keepSelection = false);

	operator const rc<ListBase>();
	UIWIDGET(TableView)
protected:
	using super::header;
	
	size_t	itemCount() const override;
	rc<Widget> getItem(size_t index) override;
	void onInit() override;
	void notifyItemsChanged() override;
	void notifyCrossOffsetChanged(double offset) override;
	// TableModelNotifications
	void rowChanged(size_t rowIndex) override;
	void rowInserted(size_t rowIndex) override;
	void rowDeleted(size_t rowIndex) override;
	void rowsChanged(bool keepSelection) override;
    void modelDisposed() override;
private:
	using super::selectedItems;
	class TableColumns : public Linear
	{
		using super = Linear;
	public:
		TableColumns() { setOrientation(Orientation::Horizontal); }
		using super::addChild;
		using super::childCount;
		using super::clear;
		using super::child;
		using super::setChildren;
	};

	std::vector<rc<TableRow>> m_builtItems;
	rc<TableColumns> m_header;
	TableModelAdapter m_adapter;
	size_t m_genericRowCount = 0;
	std::function <rc<TableRow>(size_t row)> m_buildFunc;

	void calcColumnWidth(size_t column, float width);
	bool isLastColumn(size_t index);
	bool isLastColumn(TableColumn* col);

	float columnWidth(size_t column);
	void rebuildHeader(std::vector<rc<TableColumn>>&& columns);
	void applyStyle(const TableStyle& style);

	bool sort(TableColumn* column, SortOrder order);
	std::function<void(const ColumnId& columnId, SortOrder order)> m_onSort;

	std::shared_ptr<inner::TState> m_state;
	float columnDividerWidth() { return m_state->columnDividerWidth; }

	rc<TableRow> row(size_t index);
	size_t rowCount() { return itemCount(); }
	rc<TableColumn> column(size_t index);
	size_t columnCount();

	rc<TableRow> buildRow(size_t index);

	void prepareCache();
	void rebuildItems(bool restoreMainOffset);

	friend class TableRow;
	friend class TableColumn;
};

}
