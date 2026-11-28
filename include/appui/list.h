/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <memory>
#include <exception>
#include <typeinfo>
#include <algorithm>
#include <cassert>
#include <appui/icons.h>
#include <appui/scroller.h>
#include <appui/text.h>
#include <appui/utf.h>
#include <appui/model.h>
#include <appui/binding.h>

namespace ui
{

class ListBase;

/** Selection container holding selected item indices.
For single-select lists the @ref Selection::index method returns
the selected item index. For multi-select lists the count of selected
items is returned by @ref Selection::count and the actual selected
item index by @ref Selection::operator[].
@code
vector<string> strings;
...
ListView().onSelectionChange([this](const Selection& sel) {
		ui::messageBox(strings[sel.index()]);
})
@endcode */
class Selection
{
public:
	/// Returns true if the selection is empty.
	bool empty() const { return m_list.empty(); }

	/// Checks whether the given item index is selected.
	/// @param itemIndex Item index to check.
	/// @return true if selected; otherwise false.
	bool contains(size_t itemIndex) const;

	/// Returns the actual item index at the selection's index.
	/// @param selectionIndex Index into the Selection object.
	/// @return Actual item index.
	size_t operator [](size_t selectionIndex) const { return m_list[selectionIndex]; }

	/// Returns number of selected items.
	size_t count() const { return m_list.size(); }

	/// Returns a const iterator to the beginning.
	auto cbegin() const { return m_list.cbegin(); }

	/// Returns a const iterator to the end.
	auto cend() const { return m_list.cend(); }

	/// Returns the index of the selected item. For multi-select lists,
	/// this will be the index corresponding to the visually highlighted "cursor".
	size_t index() const { return (size_t)m_cursor; }

	/// Returns a pointer to the list this selection object belongs to. 
	/// The pointer must be used only inside event handlers.
	/// Use static_cast or dynamic_cast to cast the pointer
	/// to the actual list type.
	ListBase* list() const;

private:
	std::vector<size_t> m_list;
	int64_t m_cursor = 0;
	bool m_flagAddOne = false;
	ListBase* m_listWidget = nullptr;
	void add(int64_t newCursor);
	void addOne(bool plus);
	void multiSelect(int64_t cursor);
	void singleSelect(int64_t cursor);
	void selectAll(int64_t range);
	void selectFromCursor(int64_t index);
	void clear();
	void clearCursor();
	void setList(ListBase* list);
	int64_t cursor() const;
	friend class ListBase;
};

/// Abstract base class for list widgets supporting navigation and selection.
/// 
/// @remarks It is recommended to derive list classes from CustomList.
/// 
/// Override the ListBase::itemCount and ListBase::getItem methods to provide
/// items for the list.
/// 
/// The ListBase::itemsChanged method must be called when it is necessary to pass
/// a new set of items to the list. This method clears the list state and 
/// prepares the list for new data.
/// 
/// ListBase does not load a default style; use the ListBase::applyStyle method 
/// to set a list style.
class ListBase : public Widget, public Bindable<ListBase, size_t>
{
	using super = Widget;
public:
	/// Creates a list.
	ListBase();
	/// Creates a list with the given orientation.
	/// @param orientation List orientation.
	ListBase(Orientation orientation);	
	/// Selects the first item, if it exists.
	void selectFirst();
	/// Finds the specified item or a nearest item to the specified item.
	/// This method may be useful if the `itemIndex` argument was previously 
	/// removed or could be invalid.
	/// @param itemIndex Item index to use by default.
	/// @return `itemIndex`, or the nearest item index or ui::NoSelection if the list
	/// is empty.
	size_t selectNearest(size_t itemIndex);
	/// Selects the last item, if it exists.
	void selectLast();
	/// Returns true if any item is selected.
	bool hasSelected() const { return !m_selection.empty(); }
	/// Returns true if the list is empty.
	bool empty() const { return !hasItems(); }

	/// Returns the orientation of the list.
	Orientation orientation();
	
protected:
	/// @copydoc Linear::limitChildWidth
	void limitChildWidth();
	/// @copydoc Linear::limitChildHeight
	void limitChildHeight();

	/// Gets the widget at the given index.
	/// @param itemIndex Item index.
	/// @return The widget item at the index.
	/// @throws std::out_of_range if the `itemIndex` is invalid
	rc<Widget> item(size_t itemIndex);

	/// Gets the item as a specific widget type.
	/// @tparam T Target widget type.
	/// @param itemIndex Item index.
	/// @return Item cast to type T.
	/// @throws ui_error if cannot cast to the specified type.
	/// @throws std::out_of_range if `itemIndex` is invalid
	template<typename T> rc<T> item(size_t itemIndex)
	{
		T* w = getItem(itemIndex).dyn_cast<T>();
		if (!w) throw ui_error("ListBox::item<T> cannot cast to the specified type.");
		return w;
	}

	/// Gets the text of the item.
	/// @param itemIndex Item index.
	/// @return The text of the item if the item's widget is Text; an empty string otherwise.
	/// @throws std::out_of_range if the `itemIndex` is invalid
	std::string itemText(size_t itemIndex);

	/// Returns the number of items in the list.
	virtual size_t itemCount() const = 0;

	/// Changes the list orientation. Must be called before the list is initialized by
	/// ListBase::onInit.
	/// @param orientation The new orientation.
	void orientation(Orientation orientation);

	/// Notifies the list that its items have been changed. The list
	/// will clear its state; the current selection will be lost.
	/// @param restoreMainOffset Specifies whether to restore the main offset of the
	/// list by X or Y axis.
	void itemsChanged(bool restoreMainOffset = false);

	/// Returns a widget that wraps the list item.
	/// @param itemIndex The index of an item.
	/// @returns nullptr if `itemIndex` is invalid or it is impossible to get 
	/// the item currently.
	virtual rc<Widget> getItem(size_t itemIndex) = 0;

	void onInit() override;
	void onBoundValueChange() override;
	void onMouseDown(MouseEvent& e) override;
	bool isFocusable(FocusReason) const override;
	/// Moves the list's main offset to the start of the list. 
	/// The selection will not be changed.
	void moveToStart();
	/// Moves the list's main offset to the end of the list. 
	/// The selection will not be changed.
	void moveToEnd();
	/// Changes the list style.
	/// @param style The new list style.
	void applyStyle(const ListStyle& style);
	/// Specifies whether to show the scrollbars.
	/// @param show Show/hide scrollbars.
	void showScrollers(bool show);
	/// Specifies whether to show the currently selected items.
	/// @param show Show/hide the selected items.
	void showSelection(bool show);
	/// Sets the color of dividers.
	/// @param color A color value.
	void dividerColor(const Color& color);
	/// Sets the width of dividers (0 by default).
	/// @param width The width of dividers.
	void dividerWidth(float width);
	/// Sets the style of scrollers.
	/// @param style The style of scrollers.
	void scrollerStyle(const ScrollerStyle& style);
	/// Specifies whether the list  can be scrolled using the mouse and keyboard.
	/// @param canScroll A boolean value.
	void scrollable(bool canScroll);
private:
	bool m_limitChildWidth = false, m_limitChildHeight = false;

	rc<Widget> m_context;
	void onContext(std::function<rc<Widget>(const Selection& selection)> func);
	bool contains(size_t index);

	void selectedAltBrush(const Brush& brush);
	void selectedBrush(const Brush& brush);
	const Brush& selectedBrush();
	const Brush& selectedAltBrush();
	void headerDividerColor(const Color& color);
	void headerDividerWidth(float width);
	void hoveredBrush(const Brush& brush);

	size_t select(size_t index);
	const Selection& selectedItems() const;
	void clearSelection(Notify notify);
	size_t	selected() const;
	void multiSelect();
	void singleSelect();

	virtual void notifyItemsChanged();
	virtual void notifyMainOffsetChanged(double offset);
	virtual void notifyCrossOffsetChanged(double offset);
	virtual void notifySelectionChange(const Selection& selection);
	virtual void notifySubmit(size_t index);

	void onSelectionChange(std::function<void(const Selection& selection)> func);
	void onSelectionCleared(std::function<void()> func);
	void onSubmit(std::function<void(size_t index)> func);
	void onItemsChanged(std::function<void()> func);
	void onClick(std::function<void(size_t itemIndex)> func);

	void scrollStep(float step);
	bool showScrollers();
	void header(const rc<Widget>& widget);

	void afterLayout() override;
	void render(Graphics& g) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	Size calcContentSize(TextInfo& info, const LayoutArgs& args);
	void onResize() override;
	void onMouseWheel(MouseEvent& e) override;
	void onPreviewMouseDown(MouseEvent& e) override;
	void onKeyDown(KeyEvent& e) override;
	void onKeyUp(KeyEvent& e) override;
	void onMouseEnter() override;
	void onMouseLeave() override;
	void onMouseMove(MouseEvent& e) override;
	void onMouseDoubleClick(MouseEvent& e) override;
	void onGotFocus() override;
	void onLostFocus() override;
	void onHidePopup() override;

	size_t childCount() const override;
	rc<Widget> child(size_t index) override;

	double crossOffset() { return m_crossOffset; }
	void setCrossOffset(double offset);
	void ensureCrossOffsetVisible(double offset);
	void forceItemsChanged(bool restoreMainOffset = false);

	bool itemsNeedRefresh();
	bool isAvailableSizeChanged(const LayoutArgs& args);
	void clearListState();
	size_t fixedChildCount() const;
	void onMainOffsetChange(std::function<void()> func);
	void rightClick(MouseEvent& e);
	void horizontalPosition(double position);
	void verticalPosition(double position);
	bool isHorizontal();
	bool isSelectable();
	bool isMultiSelectable();
	bool isIndexInRange(int64_t index);
	bool hasItems() const;
	void updateItemsRanges(TextInfo& info, const LayoutArgs& args);
	bool updateItemsRanges(TextInfo& info, const LayoutArgs& args, bool reportOverflow);
	Rect getSelectBox(const Rect& itemRect);
	void setMainOffset(double offset);
	void moveMainOffset(double step);
	void moveCrossOffset(double step);
	float itemSize(const rc<Widget>& w, bool addDiv);
	float viewCrossSize();
	float viewMainSize();
	void setItemRenderLeftTop(const rc<Widget>& w, float mainAxis);
	void notifyPositionChange();
	int64_t getItemAtPoint(const Point& p, Rect* itemBox = nullptr);
	void drawSelectBox(Graphics& g, const Rect& box);
	void expandItemWidth() { m_expandItemWidth = true; }
	void expandItemWidth(const rc<Widget>& w, const Rect& viewRect);

	void updateViewItems(TextInfo& info, const LayoutArgs& args);
	void updateViewLayout();
	void viewInitItems();
	void viewClearState();
	void viewAddStart(int64_t startItem, double startItemOffs);
	void viewAddNext();
	void viewEnd(double endOffs, double endItemOffset);
	int64_t viewCount() const { return m_viewCount; }
	rc<Widget> viewGetItem(int64_t viewIndex);
	int64_t viewItemIndex(int64_t viewIndex) const { return m_viewStart + viewIndex; }
	double viewStartExtra() const { return m_viewStartExtra; }
	double viewEndExtra() const { return m_viewEndExtra; }
	double viewEndItemOffs() const { return m_viewEndItemOffs; }
	int64_t viewStartItem() const { return m_viewStart; }
	int64_t viewEndItem() const { return m_viewStart + m_viewCount - 1; }
	bool viewEmpty() const { return m_viewCount == 0; }
	bool viewContains(int64_t itemIndex);
	bool viewIsAbove(int64_t itemIndex);
	bool viewIsBelow(int64_t itemIndex);
	int64_t viewItemsInPage();
	int64_t m_viewStart = 0, m_viewCount = 0;
	double m_viewStartExtra = 0, m_viewEndExtra = 0, m_viewEndItemOffs = 0;
	Rect m_viewSize;

	struct ViewSize { double mainSize; double crossSize; };
	ViewSize calculateViewSize(double mainSize, double crossSize);
	float m_scrollerSpace = 0;
	bool m_expandItemWidth = false;
	rc<Scroller> m_hScroll, m_vScroll;
	bool m_scrollable = true;
	void updateViewCrossAxis();

	// header
	rc<Widget> m_header;
	Color m_headerLineColor = Color::LightGray;
	float m_headerLineWidth = 1;
	float headerHeight();

	// selection
	bool m_showSelection = true;
	Selection m_selection;
	bool m_shiftPressed = false;
	int64_t selectedIndex();
	void selectPrev(Notify notify);
	void selectNext(Notify notify);
	void selectStart(Notify notify);
	void selectPagePrev(Notify notify);
	void selectPageNext(Notify notify);
	void selectEnd(Notify notify);
	void selectItem(int64_t cursor, Notify notify);
	// m_selection begin
	void singleSelect(int64_t index, Notify notify);
	void multiSelect(int64_t index, Notify notify);
	void selectFromCursor(int64_t index, Notify notify);
	void addToSelect(int64_t index, Notify notify);
	void selectAll(Notify notify);
	// m_selection end
	void ensureItemVisible(int64_t index, Notify notify);
	void ensureSelectedIndexVisible();

	struct State { bool restore = false; double mainOffset = 0, crossOffset = 0; };
	State m_state;
	void saveState(bool restore);
	void restoreState();

	Orientation m_orientation = Orientation::Vertical;
	bool m_multiSelect = false;
	std::function<void(const Selection& selection)> m_selectChangeFunc;
	std::function<void()>  m_selectClearedFunc;
	std::function<void(size_t itemIndex)> m_submitFunc;
	std::function<void(size_t itemIndex)> m_clickFunc;
	std::function<void()> m_itemsChangeFunc;
	std::function<void()> m_mainOffsetChanged;
	std::function<rc<Widget>(const Selection& selection)> m_onContext;
	double m_mainOffset = 0, m_crossOffset = 0;
	double m_mainRange = 0, m_crossRange = 0;
	bool m_itemsChanged = true;
	bool m_sizeChanged = true;
	Brush m_selectAltBrush, m_selectBrush, m_hoverBrush;
	float m_scrollStep = 30;
	bool m_showScroll = true;
	bool m_isHover = false;
	Point m_hoverPoint;
	float m_selectRadius = 0;
	void clearHoverPoint();
	// divider
	Color m_dividerColor = Color::LightGray;
	float m_dividerWidth = 0.f;
	// parent size
	Size m_lastAvailable;
	// events 
	bool m_eventCall = false;
	void raiseOnSelectionChange();
	void raiseOnSubmit();
	void raiseOnClick();

	friend class ComboBox; friend class MenuItem; friend class Menu;
	friend class FileList; friend class ListBox; friend class ListView;
	friend class ListModelView; friend class Form; friend class ContextMenu;
	friend class TableView; friend class MTextEdit;
	template<typename T> friend class TListView;
	template<typename FinalWidget> friend class CustomList;
};

/// Custom list base that forwards configuration and selection methods 
/// (for the @ref builderpattern "builder pattern") to the 
/// final widget type.
template<typename FinalWidget>
class CustomList : public CustomWidget<FinalWidget, ListBase>
{
	using super = CustomWidget<FinalWidget, ListBase>;
public:
	/// Creates a list with orientation and optional theme styling.
	/// @param orientation List orientation.
	/// @param th Theme flag.
	CustomList(Orientation orientation, themed th)
	{
		super::orientation(orientation);
		if (th == themed::yes)
            super::applyStyle(Theme::current().List);
	}

	/// Creates a vertically oriented list.
	CustomList(Orientation orientation = Orientation::Vertical) :
		CustomList(orientation, Theme::current().List) {}

	/// Creates a list with the provided style.
	/// @param orientation List orientation.
	/// @param style List style.
	CustomList(Orientation orientation, const ListStyle& style)
	{
		super::orientation(orientation);
		super::applyStyle(style);
	}

	/// Selects an item by index. This method is safe to call if the item index
	/// is invalid; the method will select an item within the valid range.
	/// The actually selected item can be obtained via the CustomList::selected method.
 	/// @param itemIndex Item index.
	FinalWidget& select(size_t itemIndex)
	{
		super::select(itemIndex);
		return *static_cast<FinalWidget*>(this);
	}

	/// Returns the currently selected item index or ui::NoSelection if no items
	/// is selected.
	size_t selected() const
	{
		return super::selected();
	}

	/// Returns the current set of selected item indices.
	const Selection& selectedItems() const
	{
		return super::selectedItems();
	}

	/// Sets the brush for the inactive state of selected items.
	/// @param brush A brush or color.
	FinalWidget& selectedAltBrush(const Brush& brush)
	{
		super::selectedAltBrush(brush);
		return *static_cast<FinalWidget*>(this);
	}

	/// Returns the brush for the inactive state of selected items.
	const Brush& selectedAltBrush() {
		return super::selectedAltBrush();
	}

	/// Sets the brush for selected items.
	/// @param brush A brush or color.
	FinalWidget& selectedBrush(const Brush& brush)
	{
		super::selectedBrush(brush);
		return *static_cast<FinalWidget*>(this);
	}

	/// Returns the brush of selected items.
	const Brush& selectedBrush() {
		return super::selectedBrush();
	}

	/// Sets the brush for hovered items.
	/// @param brush A brush or color.
	FinalWidget& hoveredBrush(const Brush& brush)
	{
		super::hoveredBrush(brush);
		return *static_cast<FinalWidget*>(this);
	}

	/// Switches the selection mode from single to multi-selection.
	FinalWidget& multiSelect()
	{
		super::multiSelect();
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets an event handler invoked when the selection is changed by the user.
	/// @param func Event handler receiving the current selection.
	FinalWidget& onSelectionChange(std::function<void(const Selection& selection)> func)
	{
		super::onSelectionChange(func);
		return *static_cast<FinalWidget*>(this);
	}

	/// Clears the current selection. No events will be raised.
	void clearSelection()
	{
		super::clearSelection(Notify::No);
	}

	/// Sets an event handler invoked when the Enter key is pressed or the 
	/// mouse is double-clicked on an item.
	/// @param func Event handler receiving item index.
	FinalWidget& onSubmit(std::function<void(size_t itemIndex)> func)
	{
		super::onSubmit(func);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets a context menu invoked when the mouse is right-clicked. See the
	/// @ref contextmenu "Context Menu" topic for details.
	/// @param func Event handler receiving the selected items. 
	/// The `selection` argument can be @ref Selection::empty.
	FinalWidget& onContext(std::function<rc<Widget>(const Selection& selection)> func)
	{
		super::onContext(func);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the scroll step amount.
	/// @param step Scroll step.
	FinalWidget& scrollStep(float step)
	{
		super::scrollStep(step);
		return *static_cast<FinalWidget*>(this);
	}

	/// Shows or hides the scroll indicators.
	/// @param show true to show the  scroll indicators; false to hide.
	FinalWidget& showScrollers(bool show)
	{
		super::showScrollers(show);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the divider color.
	/// @param color Divider color.
	FinalWidget& dividerColor(const Color& color)
	{
		super::dividerColor(color);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the divider width.
	/// @param width Divider width.
	FinalWidget& dividerWidth(float width)
	{
		super::dividerWidth(width);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets a header widget.
	/// @param widget Header widget.
	FinalWidget& header(const rc<Widget>& widget)
	{
		super::header(widget);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the header divider color.
	/// @param color Header divider color.
	FinalWidget& headerDividerColor(const Color& color)
	{
		super::headerDividerColor(color);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the header divider width.
	/// @param width Header divider width.
	FinalWidget& headerDividerWidth(float width)
	{
		super::headerDividerWidth(width);
		return *static_cast<FinalWidget*>(this);
	}
	
	/// Show/hide the selection box.
    /// @param show If true, the selection box will be visible.
	FinalWidget& showSelection(bool show) {
		super::showSelection(show);
		return *static_cast<FinalWidget*>(this);
	}

	/// Sets the style of scrollers.
	/// @param style The scroller style.
	FinalWidget& scrollerStyle(const ScrollerStyle& style) {
		super::scrollerStyle(style);
		return *static_cast<FinalWidget*>(this);
	}

	/// @copydoc Bindable::bind
	template <auto Getter, auto Setter = nullptr, typename ObjectT>
	FinalWidget& bind(ObjectT* object) {
		super::template bind<Getter,Setter>(object);
		return *static_cast<FinalWidget*>(this);
	}

	/// @copydoc Linear::limitChildWidth
	FinalWidget& limitChildWidth() {
		super::limitChildWidth();
		return *static_cast<FinalWidget*>(this);
	}

	/// @copydoc Linear::limitChildHeight
	FinalWidget& limitChildHeight() {
		super::limitChildHeight();
		return *static_cast<FinalWidget*>(this);
	}
};

/// ListBox is a specialized list that can hold widgets of different types 
/// and provides item manipulation APIs.
/// @copydetails listbox
class ListBox : public CustomList<ListBox>
{
	using super = CustomList<ListBox>;
public:
	/// Inherit CustomList constructors.
	using CustomList::CustomList;
    
    /// Creates a list from a list of widgets.
    /// @param items Items to set.
    ListBox(std::vector<rc<Widget>>&& items);
    
    /// Creates a list from a list of widgets.
    /// @param items Items to set.
    ListBox(std::initializer_list<rc<Widget>> items);
    
    /// Creates a list from a list of strings.
    /// The strings will be added as Text widgets.
    /// @param items String items to set.
    ListBox(const std::vector<std::string>& items);

	/// Creates a list from a list of strings.
	/// The strings will be added as Text widgets.
	/// @param items String items to set.
	ListBox(std::initializer_list<std::string> items);
    
	/// Sets the list items from a list of widgets.
	/// @param items Items to set.
	ListBox& items(std::vector<rc<Widget>>&& items);

	/// Sets the list items from a list of widgets.
	/// @param items Items to set.
	ListBox& items(std::initializer_list<rc<Widget>> items);

	/// Sets the list items from a list of strings.
	/// The strings will be added as Text widgets.
	/// @param strings A list of strings.
	ListBox& items(const std::vector<std::string>& strings);

	/// Adds a widget item.
	/// @param widget Widget to add.
	void add(const rc<Widget>& widget);

	/// Adds a string item. The string will be added as a Text widget.
	/// @param str Text to add.
	void add(const std::string& str);

	/// Removes the item at the given index.
	/// @param itemIndex Index of the item to remove.
	void remove(size_t itemIndex);

	/// Inserts a widget item at the given position.
	/// @param where Insertion index.
	/// @param widget Widget to insert.
	void insert(size_t where, const rc<Widget>& widget);

	/// Inserts a string item at the given position. The string will be converted
	/// to the Text widget.
	/// @param where Insertion index.
	/// @param str Text to insert.
	void insert(size_t where, const std::string& str);

	/// Replaces the item at the given index with the provided widget.
	/// @param itemIndex Item index.
	/// @param widget Widget to set at the index.
	/// @throws std::out_of_range if `itemIndex` is invalid.
	void item(size_t itemIndex, const rc<Widget>& widget);

	using ListBase::item;
	using ListBase::itemText;

	size_t itemCount() const override;

	/// Removes all items from the list.
	void clear();
	UIWIDGET(ListBox)
protected:
	virtual rc<Widget> getItem(size_t index) override;
private:
	std::vector<rc<Widget>> m_items;
};

/// Specialized list that can visualize items on demand via an item builder callback.
/// @copydetails listview
class ListView : public CustomList<ListView>
{
	using super = CustomList<ListView>;
public:
	using CustomList::CustomList;

	/// Sets the item builder callback. 
	/// @param func Callback that builds an item for a given index.
	ListView& builder(std::function <rc<Widget>(size_t index)> func);

	/// Sets the new number of list items and initializes the list. The list
	/// will call the ListView::builder method on demand.
	/// @param itemCount The new number of list items.
	/// @param keepSelection If true, the list will try to select 
	/// the previously selected item again.
	ListView& itemCount(size_t itemCount, bool keepSelection = false);

	size_t itemCount() const override;

	operator rc<ListBase>();
	UIWIDGET(ListView)
protected:
	rc<Widget> getItem(size_t index) override;
private:
	/// Clears all cached items and widgets.
	void clear();
	std::function <rc<Widget>(size_t index)> m_buildFunc;
	std::vector<rc<Widget>> m_builtItems;
};

/// List view that displays data from a TableModel and builds items via a 
/// builder callback.
/// @copydetails listmodelview
class ListModelView : public CustomList<ListModelView>, public TableModelNotifications
{
	using super = CustomList<ListModelView>;
public:
	/// Creates a model-backed list view.
	/// @param orientation List orientation.
	ListModelView(Orientation orientation = Orientation::Vertical);

	/// Creates a model-backed list view with a style.
	/// @param orientation List orientation.
	/// @param style List style.
	ListModelView(Orientation orientation, const ListStyle& style);

	/// Sets the backing table model.
	/// @param model Shared pointer to the table model.
	ListModelView& model(const std::shared_ptr<TableModel>& model);

	/// Sets the item builder callback.
	/// @param builderFunc Callback that builds an item widget for the given index.
	ListModelView& builder(std::function <rc<Widget>(size_t itemIndex)> builderFunc);

	/// Clears the list state and detaches the model from the list.
	void reset();
	operator const rc<ListBase>();
	UIWIDGET(ListModelView)
protected:
	size_t	itemCount() const override;
	// returns nullptr if item is not available
	rc<Widget> getItem(size_t index) override;
	void onInit() override;
private:
	TableModelAdapter m_adapter;
	std::function <rc<Widget>(size_t itemIndex)> m_buildFunc;
	std::vector<rc<Widget>> m_builtItems;
	rc<Widget> buildItem(size_t index);
	void rebuildItems(bool restoreMainOffset);
	void prepareCache();

	void rowChanged(size_t rowIndex) override;
	void rowInserted(size_t rowIndex) override;
	void rowDeleted(size_t rowIndex) override;
	void rowsChanged(bool keepSelection) override;
    void modelDisposed() override;
};

// A context menu for widgets that support the @ref CustomList::onContext event.
class ContextMenu : public CustomWidget<ContextMenu, ListBase>
{
	using super = CustomWidget<ContextMenu, ListBase>;
public:
	/// Creates a menu.
	ContextMenu();
	/// Add a menu item.
	/// @param title Item title.
	/// @param func Item callback function.
	/// @param enabled Enabled/disabled state of the item.
	ContextMenu& item(const std::string& title, std::function<void()> func, bool enabled = true);
	/// Add a menu item.
	/// @param widget Item widget.
	/// @param func Item callback function.
	/// @param enabled Enabled/disabled state of the item.
	ContextMenu& item(const rc<Widget>& widget, std::function<void()> func, bool enabled = true);
	/// Adds a separator between menu items.
	ContextMenu& separator();
	UIWIDGET(ContextMenu)
protected:
	size_t itemCount()  const override;
	rc<Widget> getItem(size_t index) override;
	void onInit() override;
private:
	struct Item { rc<Widget> widget; std::function<void()> func; };
	std::vector<Item> m_items;
	void itemClicked(size_t index);
};

}
