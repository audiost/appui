/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <cmath>
#include <vector>
#include <appui/list.h>

namespace ui
{

/// The iif (immediate if) macro takes a boolean condition and two arguments and returns
/// the first argument if the condition evaluates to true, otherwise it returns the 
/// second argument.
/// @param condition A boolean condition.
/// @param arg1 A widget.
/// @param arg2 A widget.
#define iif(condition, arg1, arg2) (condition) ? rc<Widget>(arg1) : rc<Widget>(arg2)

/// This helper function makes a widget by executing the callback function.
/// This function may be helpful if initialization of a widget requires 
/// some processing that cannot be easily performed in the UI declaration code.
/// @tparam T Widget type.
/// @param func A callback function that must return a Widget.
/// @return Returns a widget.
template<typename T>
rc<T> make(std::function<rc<T>()> func) {
	return func();
}

/// Iterates over a C++ container(e\.g\., std::vector) and applies the specified callback 
/// function to each element. The function returns a std::vector of rc<Widget> objects.
/// @tparam Container The type of the C++ container being iterated over.
/// @param container A reference to the C++ container object.
/// @param func A callback function that takes an element from the container as input 
/// and returns a widget or nullptr.
/// @return Returns a std::vector of rc<Widget> objects.
template<typename Container>
std::vector<rc<Widget>> for_each(Container& container,
	std::function<rc<Widget>(typename Container::value_type& elem)> func) 
{
	std::vector<rc<Widget>> list;
	for (auto it = container.begin(); it != container.end(); it++) {
		auto w = func(*it);
		if (w) list.push_back(w);
	}
	return list;
}

/// Base class for single-child widgets.
class SingleChild : public Widget
{
	using super = Widget;
public:
	SingleChild();
protected:
	void setChild(const rc<Widget>& child);
	virtual size_t childCount() const override { return m_child ? 1 : 0; }
	virtual rc<Widget> child(size_t index) override { return m_child; }
	virtual void renderContent(Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void afterLayout() override;
private:
	rc<Widget> m_child;
};

/// Base class for row or column widgets.
class Linear : public Widget
{
	using super = Widget;
public:
	Linear(Orientation orientation = Orientation::Horizontal);
	void addChild(const rc<Widget>& widget);
	virtual size_t childCount() const override;
	void removeChild(size_t index);
	void setChild(size_t index, const rc<Widget> widget);
	void clear();
	virtual rc<Widget> child(size_t index) override;
	/// Limits the width available to children whose width is set to 
	///	@ref Dim::Expand to the width calculated from the layout’s content.
	/// 
	/// Measures the layout’s content to determine the content width, 
	/// then uses that width when laying out children whose width is set to
	/// @ref Dim::Expand, instead of the full available width provided by the Column's
	/// parent. This may require an additional layout pass and increase layout cost.
	void limitChildWidth();
	/// Limits the width available to children whose height is set to 
	///	@ref Dim::Expand to the height calculated from the layout’s content.
	/// 
	/// Measures the layout's content to determine the content height, 
	/// then uses that height when laying out children whose width is set to
	/// @ref Dim::Expand, instead of the full available height provided by the Column's
	/// parent. This may require an additional layout pass and increase layout cost.
	void limitChildHeight();
protected:
	void setOrientation(Orientation orientation);
	Orientation getOrientation();
	virtual void renderContent(Graphics& g, const Size& contentSize) override;
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	virtual Size calcContentSize(TextInfo& info, const LayoutArgs& args);
	void afterLayout() override;
	void childHAlign(HAlign align);
	void childVAlign(VAlign align);
	void setChildren(std::initializer_list<rc<Widget>> children);
	void setChildren(std::vector<rc<Widget>>&& children);
	const std::vector<rc<Widget>>& children() const { return m_widgets; }
private:
	bool m_row, m_limitChildWidth = false, m_limitChildHeight = false;
	HAlign m_childHAlign = (HAlign)0;
	VAlign m_childVAlign = (VAlign)0;
	std::vector<rc<Widget>> m_widgets;
	void initDividerSize(const rc<Widget>& w);
	void finishDividerSize(const Size& contentSize);
	Point getChildLeftTop(Point& current, const Point& childLocalLeftTop, const Size& childSize);
	Size getChildArea(const Size& contentSize, const Size& childSize);
	Size getExpandPart(const Size& reminder, float expandPart);
	Size inflateSize(const Size& current, const Size& plus);
	Size reserveSize(const Size& available, const Size& reserve);
	float getFreeSize(const Size& size);
	bool isMainAxisExpand(const rc<Widget>& w);
	void initDividers();
	friend class Window;
};

/// A layout widget that arranges its children horizontally.
/// @copydetails row
class Row : public CustomWidget<Row, Linear>
{
public:
	/// Creates an empty row.
	Row();
	/// Creates a Row with the given style.
	/// @param style Row style.
	Row(const Style& style);
	/// Creates a Row with the given children.
	/// @param children Child widgets.
	Row(std::initializer_list<rc<Widget>> children);
	/// Creates a Row with the given children.
	/// @param list Child widgets.
	Row(std::vector<rc<Widget>>&& list);
	/// Adds a widget.
	using Linear::addChild;
	/// Returns the number of children.
	using Linear::childCount;
	/// Removes a child widget.
	using Linear::removeChild;
	/// Removes all children.
	using Linear::clear;
	/// Sets a child widget at the index position.
	using Linear::setChild;
	/// Returns a child widget at the index position.
	using Linear::child;
	/// @copydoc Linear::limitChildWidth
	Row& limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	Row& limitChildHeight();
	/// Replaces the Row's children.
	/// @param children Child widgets.
	Row& children(std::vector<rc<Widget>>&& children);
	/// Replaces the Row's children.
	/// @param children Child widgets.
	Row& children(std::initializer_list<rc<Widget>> children);
	/// Overrides alignment for all children.
	/// @param align Alignment mode.
	Row& alignChildren(VAlign align);
	/// Centers all children vertically.
	Row& centerChildren();
	UIWIDGET(Row)
};

/// A layout widget that arranges its children vertically.
/// @copydetails column
class Column : public CustomWidget<Column, Linear>
{
public:
	/// Creates an empty column.
	Column();
	/// Creates a column with the given style.
	/// @param style Column style.
	Column(const Style& style);
	/// Creates a Column with the given children.
	/// @param children Child widgets.
	Column(std::initializer_list<rc<Widget>> children);
	/// Creates a Column with the given children.
	/// @param list Child widgets.
	Column(std::vector<rc<Widget>>&& list);
	/// Adds a widget.
	using Linear::addChild;
	/// Returns the number of children.
	using Linear::childCount;
	/// Removes a child widget.
	using Linear::removeChild;
	/// Removes all children.
	using Linear::clear;
	/// Returns a child widget at the index position.
	using Linear::child;
	/// Sets a child widget at the index position.
	using Linear::setChild;
	/// @copydoc Linear::limitChildWidth
	Column& limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	Column& limitChildHeight();
	/// Replaces the Column's children.
	/// @param children Child widgets.
	Column& children(std::vector<rc<Widget>>&& children);
	/// Replaces the Column's children.
	/// @param children Child widgets.
	Column& children(std::initializer_list<rc<Widget>> children);
	/// Overrides alignment for all children.
	/// @param align Alignment mode.
	Column& alignChildren(HAlign align);
	/// Centers all children horizontally.
	Column& centerChildren();
	UIWIDGET(Column)
};

/// Panel is a layout widget which accepts up to five widgets and
/// anchors them to its edges or center.
/// @copydetails panel
class Panel : public CustomWidget<Panel, Linear>
{
public:
	/// Create a Panel.
	Panel();
	/// Anchors a widget to the top edge.
	/// @param widget A widget.
	Panel& top(const rc<Widget>& widget);
	/// Anchors a widget to the left edge.
	/// @param widget A widget.
	Panel& left(const rc<Widget>& widget);
	/// Anchors a widget to the center.
	/// @param widget A widget.
	Panel& center(const rc<Widget>& widget);
	/// Anchors a widget to the right edge.
	/// @param widget A widget.
	Panel& right(const rc<Widget>& widget);
	/// Anchors a widget to the bottom edge.
	/// @param widget A widget.
	Panel& bottom(const rc<Widget>& widget);
	/// @copydoc Linear::limitChildWidth
	Panel& limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	Panel& limitChildHeight();
	UIWIDGET(Panel)
protected:
	void onInit() override;
private:
	rc<Widget> t, l, c, r, b;
	rc<Linear> lcr;
	void createLCR();
	void updateLayout();
	bool replaceWidget(const rc<Linear>& parent, const rc<Widget>& from,
		const rc<Widget>& to);
};

/// A scrollable grid layout.
/// @copydetails grid
class Grid : public CustomWidget<Grid, ListBase>
{
public:
	/// Creates a grid with the specified number of columns. The columns will
	/// have the same width and will stretch if the width of the grid is changed.
	/// @param columnCount The number of columns.
	/// @throws ui_error if columnCount is 0.
	Grid(size_t columnCount);
	/// Creates a grid with the specified number of columns and widgets. 
	/// @param columnCount The number of columns.
	/// @param list A list of widgets.
	/// @throws ui_error if columnCount is 0.
	Grid(size_t columnCount, const std::vector<rc<Widget>>& list);
	/// Creates a grid with the specified number of columns and widgets. 
	/// @param columns The list of columns. The width of a column must be specified
	/// in pixels or as Dim::Expand.
	/// @param list A list of widgets.
	/// @throws ui_error if columnCount is 0.
	Grid(const std::vector<Dim>& columns, const std::vector<rc<Widget>>& list);
	/// Creates a grid with the specified number of columns.
	/// @param columns The list of columns. The width of a column must be specified
	/// in pixels or as Dim::Expand.
	/// @throws ui_error if columns.size() is 0.
	Grid(const std::vector<Dim>& columns);
	/// Add rows from a list of widgets.
	/// @param list A list of widgets.
	Grid& rows(const std::vector<rc<Widget>>& list);
	/// Adds a row.If the number of widgets in the row is less than the number
	/// of columns, the missing widgets will be added as Spacer widgets.
	/// @param row A row of widgets.
	/// @throws ui_error if the number of widgets is more than the number of columns
	/// of the grid.
	Grid& row(std::vector<rc<Widget>>&& row);
	/// Returns a widget at the specified row and column.
	/// @param row Row number.
	/// @param column Column number.
	/// @return A widget or `nullptr` if the row was created with 
	/// the number of widgets less than the number of columns.
	rc<Widget> cell(size_t row, size_t column);
	/// Returns the number of rows. 
	size_t rowCount();
	/// Returns the number of columns.
	size_t columnCount();
	/// Removes the rows.
	void clear();
	/// Specifies whether the grid can be focused by using the mouse and keyboard.
	Grid& focusable(bool focusable);
	/// Specifies whether the grid can be scrolled using the mouse and keyboard.
	/// @param canScroll A boolean value.
	Grid& scrollable(bool canScroll);
	/// Shows or hides the scroll indicators.
	/// @param show true to show the scroll indicators; false to hide.
	Grid& showScrollers(bool show);
	/// Sets the width of dividers (0 by default).
	/// @param width The width of dividers.
	Grid& dividerWidth(float width);
	/// Sets the color of dividers.
	/// @param color A color value.
	Grid& dividerColor(const Color& color);
	/// Updates the grid layout if some of the widgets have been changed.
	void updateLayout();
	/// @copydoc Linear::limitChildWidth
	Grid& limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	Grid& limitChildHeight();
	/// The minumum cell width.
	/// @param width Width in pixels.
	Grid& minCellWidth(float width);
	UIWIDGET(Grid)
private:
	size_t itemCount() const override;
	rc<Widget> getItem(size_t index) override;
	bool isFocusable(FocusReason) const override;
	void addRow(std::vector<rc<Widget>>&& row, bool notifyList);
	void construct();
	bool m_focusable = true;
	float m_minCellWidth = 0;
	std::vector<rc<Row>> m_rows;
	std::vector<Dim> m_columns;
};

/// Form-like scrollable layout widget with labels and associated edit widgets. 
/// @copydetails form
class Form : public CustomWidget<Form, ListBase>
{
public:
	/// Creates a two-column form.
	/// @param labelWidth The maximum width of the labels.
	Form(float labelWidth);
	/// Specifies the style of labels.
	/// @param style The label style.
	Form& labelStyle(const TextStyle& style);
	/// Adds a label and widget.
	/// @param label A string.
	/// @param widget A widget.
	Form& row(const std::string& label, const rc<Widget>& widget);
	/// Adds a label column and widget column.
	/// @param label A string.
	/// @param widget A widget.
	Form& row(const rc<Widget>& label, const rc<Widget>& widget);
	/// Adds a widget.
	/// @param widget A widget.
	Form& row(const rc<Widget>& widget);
	/// Adds a list of widgets. The widgets can be aligned inside the form.
	/// @param list A list of widgets.
	/// @param align Alignment type (HAlign::Left by default).
	Form& row(std::initializer_list<rc<Widget>> list, HAlign align = HAlign::Left);
	/// Adds a divider.
	Form& divider();
	/// @copydoc Linear::limitChildWidth
	Form& limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	Form& limitChildHeight();
	UIWIDGET(Form);
protected:
	size_t itemCount() const override;
	rc<Widget> getItem(size_t index) override;
	bool isFocusable(FocusReason) const override { return false; }
private:
	float m_labelWidth = 100;
	TextStyle m_labelStyle;
	std::vector<rc<Widget>> m_items;
	void addRow(const rc<Widget>& label, const rc<Widget>& widget);
};



/// Layout utility functions for positioning and alignment.
class LayoutTools
{
public:
	/// Aligns a box within a parent area.
	/// @param parent Parent size.
	/// @param box Box size.
	/// @param h Horizontal alignment.
	/// @param v Vertical alignment.
	/// @return Top-left position for the aligned box.
	static Point alignBox(const Size& parent, const Size& box, HAlign h, VAlign v);
	/// Computes a popup position relative to a parent rect.
	/// @param screen Screen size.
	/// @param parent Parent rect.
	/// @param popup Popup size.
	/// @return Suggested popup top-left position.
	static Point popupPosition(const Size& screen, const Rect& parent, const Size& popup);
};


}
