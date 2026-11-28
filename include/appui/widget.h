/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <chrono>
#include <appui/rcobject.h>
#include <appui/graphics.h>
#include <appui/events.h>
#include <appui/theme.h>
#include <appui/system.h>
#include <appui/inner.h>
#include <appui/common.h>

/// The main namespace for AppUI classes and functions.
namespace ui
{
class Dialog;

/** Arguments for the @ref Widget::renderPopup method. */
struct PopupArgs
{
	Size windowSize;	///< The size of the window.
	/// The coordinates of the popup parent widget inside the window (in window coordinates).
	Rect parentRect;	
	rc<Widget> popup;	///< The popup widget.
	/// Optional position of the popup inside the window (in window coordinates)\. 
	/// Must be ignored if `popupPos.x` and `popupPos.y` are zero.
	Point popupPos;
};

/// Contains the result of the Widget::findWidgetAtPoint method.
/// The @ref FindResult::empty method returns true if nothing has been found.
/// The widgets are ordered from the top to the bottom widget.
/// The result can be iterated starting from the @ref FindResult::top call, then  
/// one or more @ref FindResult::next calls until the `next` method returns 
/// non-nullptr values.
class FindResult {
public:
	FindResult(){}
	FindResult(const rc<Widget>& topWidget, const Point& point);
	~FindResult();
	FindResult(const FindResult&) = delete;
	FindResult& operator= (const FindResult&) = delete;
	FindResult(FindResult&&) = default;
	FindResult& operator=(FindResult&&) = default;
	/// Returns true if no widgets have been found.
	bool empty();
	/// Returns the found top widget or nullptr.
	/// @param[out] point The point in the coordinates of the widget.
	rc<Widget> top(Point& point);
	/// Returns the found top widget or nullptr.
	rc<Widget> top();
	/// Returns the point inside the top widget, relative to the top widget coordinates.
	const Point& topPoint();
	/// Returns the next widget or nullptr that indicates that there are no more widgets.
	/// @param[out] point The point in the coordinates of the widget.
	rc<Widget> next(Point& point);
	/// Returns true if at least one widget has been found.
	operator bool();
private:
	rc<Widget> m_topWidget;
	rc<Widget> m_next;
	Point m_topPoint;
};

/// The base abstract class for all AppUI widgets.
/// @copydetails widget
class Widget : public RCObject
{
public:
	/** Constructs the widget. */
	Widget();
	/** Sets the user-defined width. The width does not include margin, similar to
		the CSS border-box model.
		@param width A number of pixels, or @ref Dim::Expand to
		take all available width within the parent widget, or @ref Dim::WrapContent to take 
		as much width as widget's content requires. */
	void width(Dim width);
	/** Sets the user-defined height. The height does not include margin, similar to
		the CSS border-box model.
		@param height A number of pixels, or @ref Dim::Expand to
			take all available height within the parent widget, or @ref Dim::WrapContent to 
			take as much height as widget's content requires. */
	void height(Dim height); 
	/** Returns the user-defined width. */
	Dim width() const { return m_width; }
	/** Returns the user-defined height. */
	Dim height() const { return m_height; }

	/** Sets the keyboard focus to this widget. */
	void focus();
	/** Removes the keyboard focus from this widget. */
	void unfocus();

	/** Returns the real size of the widget after layout (includes the margin). */
	const Size& renderSize() const { return m_renderSize; }
	/** Sets the real size of the widget (includes the margin). */
	void renderSize(const Size& size);
	/** Returns the top-left position of the widget relative to its parent widget. */
	const Point& renderPosition() const { return m_renderPos; }
	/** Sets the top-left position of the widget relative to its parent widget. */
	void renderPosition(const Point& leftTop);
	
	/** Returns the count of the widget's children. */
	virtual size_t childCount() const { return 0; }
	/** Returns the widget's child widget.
		@param index Zero-based index of a child. 
		@throws std::out_of_range if the `index` is invalid. */
	virtual rc<Widget> child(size_t index);

	/** Sets the cursor type. */
	void cursor(Cursor cursor);

	/** Returns true if the widget is visible. */
	bool visible() const { return m_visibility == Visibility::Visible; }
	/** Returns true if the widget is hidden. */
	bool hidden() const { return m_visibility == Visibility::Hidden; }
	/** Returns true if the widget is invisible. */
	bool collapsed() const { return m_visibility == Visibility::Collapsed; }
	/** Returns true if the widget accepts events. */
	bool enabled() const;
	/** Returns true if the widget has keyboard input. */
	virtual bool focused() const;
	/** Sets the visibility state of the widget. */
	void visibility(Visibility value);

	/** Returns the background brush/color. */
	const Brush& background() const { return m_backgr; }
	/** Returns the border brush/color. */
	const Brush& borderBrush() const { return m_border; }
	/** Returns the background width. */
	float borderWidth() const { return m_borderWidth; }
	/** Returns the radius of the widget's corners. */
	const CornerRadius& cornerRadius() const { return m_cornerRadius; }
	/** Returns the alignment by x-axis. */
	HAlign horizontalAlign() const { return m_halign; }
	/** Returns the alignment by y-axis. */
	VAlign verticalAlign() const { return m_valign; }
	/** Returns the margin around the widget. */
	const Margin& margin() const { return m_margin; }
	/** Returns the padding around the widget content box. */
	const Padding& padding() const { return m_padding; }

	/** Sets the background brush/color. */
	void background(const Brush& bg);
	/** Sets the min-max width and height of the widget. */
	void constraints(const Constraints& c);
	/** Sets the margin around the widget. */
	void margin(const Margin& m);
	/** Sets the padding around the widget content. */
	void padding(const Padding& p);
	/** Sets the minimum width in pixels.
		@param width Pixels. */
	void minWidth(float width);
	/** Returns the minimum width in pixels. */
	float minWidth() const { return m_constraints.minWidth(); }
	/** Sets the maximum width in pixels.
		@param width Pixels. */
	void maxWidth(float width);
	/** Sets the minimum height in pixels.
		@param height Pixels. */
	void minHeight(float height);
	/** Returns the minimum height in pixels. */
	float minHeight() const { return m_constraints.minHeight(); }
	/** Sets the maximum height in pixels.
		@param height Pixels. */
	void maxHeight(float height);
	/** Sets the border brush/color. */
	void borderBrush(const Brush& br);
	/** Sets the border width 
		@param width Pixels. */
	void borderWidth(float width);
	/** Sets the radius of the widget's corners. */
	void cornerRadius(const CornerRadius& radius);
	/** Sets the alignment by x-axis. */
	void horizontalAlign(HAlign align);
	/** Sets the alignment by y-axis. */
	void verticalAlign(VAlign align);
	/** Sets the enabled/disabled state. */
	void enabled(bool enabled);
	/** Sets the shadow color. */
	void shadowColor(const Color& color);
	/** Sets the shadow size. */
	void shadowSize(float size);
	/** Sets the vertical/horizontal offset of the shadow.
		@param offset x - horizontal offset, y - vertical offset. */
	void shadowOffset(const Point& offset);
	
	/** Renders the widget, including its border.
		@param g Graphics context used for rendering. */
	virtual void render(Graphics& g);
	/** Called by a layout widget or main window.
	 * @param info Text size interface.
	 * @param args Layout arguments.
	 * @param clamp Limits the desired widget size to the available size.
	 * @return The desired size of the widget.
	 */
	Size performLayout(TextInfo& info, const LayoutArgs& args, bool clamp = false);
	
	/** Returns true if this widget accepts keyboard input and focus changing 
		via the Tab key or the mouse (false by default). 
		@param reason Specifies how the widget will be focused.
	*/
	virtual bool isFocusable(FocusReason reason) const { return false; }
	/** Returns a non-zero width in pixels if the widget is a divider.
		@param orientation Specifies the orientation of the divider.*/
	virtual float isDivider(Orientation orientation) { return 0.f; }

	/** Returns the desired size of the widget. This method is called by the
		@ref performLayout method. The calculates the available size for the widget's
		content (LayoutArgs::available minus margins, padding, border size) and
		passes it to the desiredContentSize method.
		@param info Text size interface.
		@param args Layout arguments.
		@return The desired size of the widget in pixels.
	*/
	virtual Size desiredSize(TextInfo& info, const LayoutArgs& args);

	/** Returns true if all the widget's children successfully validated their data. */
	bool validateChildren();

	/// Sets a text which is displayed when the mouse pointer is over the widget.
	/// @param text The tooltip text.
	void toolTip(const std::string& text);

	/// Returns the widget's tooltip text. 
	const std::string& toolTip();

	/** Tries to find a widget by filtering.
	 * @param filter A filter function, will be called for the widget and its children.
	 * @return The found widget or nullptr. */
	rc<Widget> findWidget(std::function<bool(const rc<Widget>& widget)> filter);

	/**  Returns the widget's refresh flag. */
	bool needRefresh();

protected:
	/** This helper method returns the color of the disabled
		state of the widget from the current Scheme. */
	const Color& disabledColor() const;
	/** This helper method returns the color of the focused
		state of the widget from the current Scheme. */
	const Color& focusedColor() const;
	/** This helper method returns the color of the hovered
		state of the widget from the current Scheme. */
	const Color& hoveredColor() const;

	/** Renders a tooltip near the widget. The text will be shown during
	the next rendering  cycle and then cleared.
	 * @param text Text string. */
	void renderTooltip(const std::string& text);
	/** Returns true if the widget successfully validated its data value. */
	virtual bool validate() { return true; }
	/** Sets the widget's refresh flag. The widget will be repainted on the next rendering cycle. */
	void refresh();

	/** Applies a style to the widget.
	 * @param style A new style.
	 */
	void applyStyle(const Style& style);
	
	/** Returns true if the widget has beed added to the tree of widgets and is ready
	to be rendered and handle mouse and keyboard events. */
	bool active();
	/** Called after the widget received the keyboard focus. */
	virtual void onGotFocus() {}
	/** Called after the widget lost the keyboard focus. */
	virtual void onLostFocus() {}
	/** Called after the widget has been added to the visual tree for the first time.
		If overriden, the base class's `onInit` must be called first.

		This method can be used for adding event handlers from internal widgets (if any) and
		other one-time initialization tasks.
	
		See the @ref oninit "Custom Widgets" topic for details. */
	virtual void onInit() {}
	/** Called when a text keyboard key has been pressed. */
	virtual bool onKeyPress(uint32_t codePoint) { return false; }
	/** Called when a keyboard key was released. */
	virtual void onKeyUp(KeyEvent& e) {}
	/** Called when a keyboard key has been pressed. */
	virtual void onKeyDown(KeyEvent& e) {}
	/** Called when the mouse has been moved. */
	virtual void onMouseMove(MouseEvent& e) {}
	/** Called when the mouse enters the widget's area. */
	virtual void onMouseEnter() {}
	/** Called when the mouse leaves the widget's area. */
	virtual void onMouseLeave() {}
	/** Called when the user double-clicks within the widget's area. */
	virtual void onMouseDoubleClick(MouseEvent& e) {}
	/** Called when the user clicks within the widget's area. */
	virtual void onMouseDown(MouseEvent& e);
	/** Called when the user releases the mouse button over the widget. */
	virtual void onMouseUp(MouseEvent& e) {}
	/** Called when the user scrolls the mouse wheel. */
	virtual void onMouseWheel(MouseEvent& e) {}
	/** Called continuously as a drag operation moves.
	 *	@param e New dragging position. */
	virtual void onDragMove(const DragEvent& e) {}
	/** Indicates that dragging has been finished. */
	virtual void onDragEnd() {}
	/** Indicates that the render size of the widget has been changed. 
	*/
	virtual void onResize() {}
	/** Allows the widget to preview mouse clicks before its child widgets.
		@param e A mouse click event. */
	virtual void onPreviewMouseDown(MouseEvent& e) {}
	/** Allows the widget to preview mouse clicks before its child widgets.
		@param e A mouse click event. */
	virtual void onPreviewMouseUp(MouseEvent& e) {}
	
	/**  Implement this method to render the widget.
	 @param g Graphics context used for rendering.
	 @param contentSize The size the content box of the widget. */
	virtual void renderContent(ui::Graphics& g, const Size& contentSize) = 0;

	/** Draws a frame around the widget after it has been focused using the Tab key. 
		
		By default, it draws the frame using:
		- the color specified by Scheme::focusedColor; 
		- the corner radius returned by the widget's @ref cornerRadius method;
		- the width returned by the widget's @ref borderWidth method or
		1 pixel width if `borderWidth` is zero.
		
		You may override this method to draw a custom shape or 
		leave the method empty and move rendering into the @ref render or 
		@ref renderContent methods (use the @ref focused method to detect the focused
		state of the widget).
	 @param g Graphics context used for rendering.
	 @param borderBox The border box of the widget, does not include the margin (which
	 can be zero). The variable is temporary and can be modified.
	 @param reason Indicates how the widget has been focused. The default implementation
	 draws the frame if this parameter is `TabKey`.*/
	virtual void drawFocusFrame(ui::Graphics& g, Rect& borderBox, FocusReason reason);

	/** Renders the popup widget. The library calls this method to display the popup.
	You can provide your own implementation.
	 @param g Graphics context used for rendering.
	 @param args Rendering arguments. */
	virtual void renderPopup(Graphics& g, const PopupArgs& args);
	/** Override this method to be notified that the popup is now hidden. */
	virtual void onHidePopup() {}
	/** Call this method to notify the library that a popup must be displayed.
	*	@param popup A popup widget.
	*	@param popupPos (optional) Position of the popup inside the widget.
	*/
	void showPopup(const rc<Widget>& popup, const Point& popupPos = Point::null);
	/** Returns true if the widget's popup is visible. */
	bool isPopupVisible() const;
	/** Call this method to hide the popup. */
	virtual void hidePopup();
	
	/** Implement this method to return the desired(minimal) widget content size.
	 * @param info Text size interface. 
	 * @param args Layout arguments.
	 * @return The desired size of the widget in pixels.
	 */
	virtual Size desiredContentSize(TextInfo& info, const LayoutArgs& args) = 0;
	/** Called before the widget is laid out. */
	virtual void beforeLayout() {}
	/** Called after the widget has been laid out. 
		Call Widget::renderSize to get new render size. */
	virtual void afterLayout() {}
	
	/** Call to start dragging. 
	 * @param start The starting mouse position.
	 */
	void startDrag(const MouseEvent& start);
	/** Sets a handler for a continuous interval.
	 * @param intervalMs Interval value in milliseconds.
	 * @param intervalFunc Interval handler.
	 * @return A handle to the interval that can be cleared manually or is 
	 		cleared automatically by its destructor. */
	IntervalHandle setInterval(int intervalMs, std::function<void()> intervalFunc);
	/** Sets a handler for a one-time interval.
		@param timeoutMs Timeout value in milliseconds.
		@param timeoutFunc Timeout handler. */
	void setTimeout(int timeoutMs, std::function<void()> timeoutFunc);

	/// Invokes a function on the main UI thread.
	/// This method can be called from another thread.
	/// @param func Function to invoke.
	void invokeOnUiThread(std::function<void()> func);
	
	/** Calculates the content size of the widget. */
	Size contentSize();

	/** Tries to find a widget at a point.
	 * @param point The point in the coordinates of the calling widget.
	 * @return A structure width found widgets ordered from top to bottom.
	 */
	virtual FindResult findWidgetAtPoint(const Point& point);
	
	/** Draws the widget's background.
	 * @param g Provides drawing interface.
	 * @param box The area in pixels that must be filled using the current background brush.
	 */
	void drawBackground(Graphics& g, const Size& box);
	/** Draws the widget's border.
	 * @param g Graphics context used for rendering.
	 * @param box The area in pixels that must be outlined using the current border brush.
	 */
	void drawBorder(Graphics& g, const Size& box);
	/** Draws the widget's shadow.
	 * @param g Graphics context used for rendering.
	 * @param box The initial area in pixels to draw the shadow around it.
	 */
	void drawDropShadow(Graphics& g, const Size& box);
	/** Returns the current mouse state. */
	MouseState mouseState();
	/** Returns the size of the window. */
	Size windowSize();
	/** Returns the text metrics interface. */
	TextInfo& textInfo();
	/** Returns the parent widget, or nullptr. */
	rc<Widget> parent();
	/** Returns an offset that includes the widget's margin, border width and padding. */
	Offset decorationOffset();

private:
	FocusReason focusReason() const;
    inner::Root* getRoot() const;

	struct WSize { Dim width; Dim height; };

	void raiseOnInit();
	Point parentToContentBox(const Point& parentPoint);
	bool isPointInBorderBox(const Point& parentPoint);
	bool isPointInContentBox(const Point& parentPoint);

	Point borderPosition();
	Point contentPosition();

	Size calcContentBox(const Size& renderSize);
	Size calcBorderBox(const Size& renderSize);
	Size getBorderBox();
	Point getBorderBoxLeftTop(const Point& screenPoint);
	bool isBorderSet();

	bool containsWidget(const rc<Widget>& widget);
	rc<Widget> getParent(const rc<Widget>& widget);

	Padding m_padding;
	Margin m_margin;
	Constraints m_constraints;
	Brush m_border;
	Brush m_backgr;
	float m_borderWidth = 0;
	CornerRadius m_cornerRadius = 0.f;
	Color m_shadow;
	Point m_shadowOffset;
	float m_shadowSize = 0;
	Cursor m_cursor = Cursor::Arrow;

	WSize size() { return { m_width, m_height }; }
	Dim m_width;
	Dim m_height;
	Size m_renderSize;
	Point m_renderPos;
	Visibility m_visibility = Visibility::Visible;
	bool m_enabled = true;
	VAlign m_valign;
	HAlign m_halign;
	bool m_inited = false;

	// tips
	std::string m_toolTip;

	// dragging
	MouseEvent m_startDrag;
	void dragMouseMove(const Point& screen, const ModKeys& keys);

	// bubbling events
	rc<Widget> getBottomWidget(Point& contentPoint);
	void setBottomWidget(const rc<Widget>& w, const Point& contentPoint);
	void resetBottomWidget();
	rc<Widget> m_bottomWidget = nullptr;
	Point m_bottomWidgetPoint;

	// double click
	class Chronometer {
	public: int press(int msLimit);
	private: std::chrono::high_resolution_clock::time_point start_time; bool is_running = false;
	};
	Chronometer m_doubleClickTime;
	Point m_doubleClickPrev;

	Size calcProjectedSize(const WSize& user, const Size& available);
	Size calcFinalSize(const WSize& user, const Size& projected, 
		const Size& content, const LayoutArgs& args);

	// debug
	void debugDrawMargin(Graphics& g, const Size& box);
	void debugDrawPadding(Graphics& g, const Size& box);

	friend class FindResult;
	friend class Window;
	template<typename T> friend class wvector;

	static void needGlobalRefresh(bool val);
	static bool needGlobalRefresh();
	static bool g_needRefresh;
};

/** An extension class for the @ref Widget which allows to declare user interfaces
	using the builder pattern. */
template <typename FinalWidget, typename BaseWidget>
class CustomWidget : public BaseWidget
{
	using super = BaseWidget;
public:

	/**  @copydoc Widget::enabled() */
	bool enabled() const { return super::enabled(); }
	/**  @copydoc Widget::margin() */
	const Margin& margin() const { return super::margin(); }
	/**  @copydoc Widget::borderWidth() */
	float borderWidth() const { return super::borderWidth(); }
	/**  @copydoc Widget::borderBrush() */
	const Brush& borderBrush() const { return super::borderBrush(); }
	/**  @copydoc Widget::background() */
	const Brush& background() const { return super::background(); }
	/**  @copydoc Widget::padding() */
	const Padding& padding() const { return super::padding(); }
	/**  @copydoc Widget::cornerRadius() */
	const CornerRadius& cornerRadius() const { return super::cornerRadius(); }
	/** Returns the user-defined width.  */
	Dim width() const { return super::width(); }
	/**  Returns the user-defined height. */
	Dim height() const { return super::height(); }
	/**  @copydoc Widget::minWidth() const */
	float minWidth() const { return super::minWidth(); }
	/**  @copydoc Widget::minHeight() const */
	float minHeight() const { return super::minHeight(); }
	/**  @copydoc Widget::verticalAlign() */
	VAlign verticalAlign() const { return super::verticalAlign(); }
	/**  @copydoc Widget::horizontalAlign() */
	HAlign horizontalAlign() const { return super::horizontalAlign(); }
	/**  @copydoc Widget::horizontalAlign() */
	bool visible() const { return super::visible(); }

	/**  @copydoc Widget::toolTip(const std::string&) */
	FinalWidget& toolTip(const std::string& text)
	{
		super::toolTip(text);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::width(Dim) */
	FinalWidget& width(Dim width)
	{
		super::width(width);
		return *static_cast<FinalWidget*>(this);
	}
	/**  @copydoc Widget::height(Dim) */
	FinalWidget& height(Dim height)
	{
		super::height(height);
		return *static_cast<FinalWidget*>(this);
	}

	/** Expands the widget width to all available width and height inside its parent. */
	FinalWidget& expand()
	{
		super::width(Dim::Expand);
		super::height(Dim::Expand);
		return *static_cast<FinalWidget*>(this);
	}

	/** Expands the widget width to all available width inside its parent. */
	FinalWidget& expandWidth()
	{
		super::width(Dim::Expand);
		return *static_cast<FinalWidget*>(this);
	}

	/** Expands the widget height to all available height inside its parent. */
	FinalWidget& expandHeight()
	{
		super::height(Dim::Expand);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::visibility(Visibility) */
	FinalWidget& visibility(Visibility value)
	{
		super::visibility(value);
		return *static_cast<FinalWidget*>(this);
	}

	/// This helper method sets the visibility state of the widget depending on the boolean
	/// value.
	/// @param visible If true, sets the visibility state to Visibility::Visible, and to 
	/// Visibility::Collapsed otherwise.
	FinalWidget& visible(bool visible)
	{
		super::visibility(visible ? Visibility::Visible : Visibility::Collapsed);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::enabled(bool) */
	FinalWidget& enabled(bool enabled)
	{
		super::enabled(enabled);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget to left. */
	FinalWidget& alignLeft()
	{
		super::horizontalAlign(HAlign::Left);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget to right. */
	FinalWidget& alignRight()
	{
		super::horizontalAlign(HAlign::Right);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget at center. */
	FinalWidget& alignCenter()
	{
		super::horizontalAlign(HAlign::Center);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget to top. */
	FinalWidget& alignTop()
	{
		super::verticalAlign(VAlign::Top);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget at vertical center. */
	FinalWidget& alignVCenter()
	{
		super::verticalAlign(VAlign::Center);
		return *static_cast<FinalWidget*>(this);
	}

	/**  Aligns the widget to bottom. */
	FinalWidget& alignBottom()
	{
		super::verticalAlign(VAlign::Bottom);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::background(const Brush&) */
	FinalWidget& background(const Brush& bg)
	{
		super::background(bg);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::borderBrush(const Brush&) */
	FinalWidget& borderBrush(const Brush& br)
	{
		super::borderBrush(br);
		return *static_cast<FinalWidget*>(this);
	}

	/** Sets the border.
	 * @param width Width in pixels.
	 * @param color A color.
	 * @param radius Radius of corners.
	 */
	FinalWidget& border(float width, const Color& color, const CornerRadius& radius)
	{
		super::borderWidth(width);
		super::borderBrush(color);
		super::cornerRadius(radius);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::borderWidth(float) */
	FinalWidget& borderWidth(float width)
	{
		super::borderWidth(width);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::cornerRadius(const CornerRadius&) */
	FinalWidget& cornerRadius(const CornerRadius& radius)
	{
		super::cornerRadius(radius);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::margin(const Margin&) */
	FinalWidget& margin(const Margin& margin)
	{
		super::margin(margin);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::minWidth(float) */
	FinalWidget& minWidth(float width)
	{
		super::minWidth(width);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::maxWidth(float) */
	FinalWidget& maxWidth(float width)
	{
		super::maxWidth(width);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::minHeight(float) */
	FinalWidget& minHeight(float height)
	{
		super::minHeight(height);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::maxHeight(float) */
	FinalWidget& maxHeight(float height)
	{
		super::maxHeight(height);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::padding(const Padding&) */
	FinalWidget& padding(const Padding& padding)
	{
		super::padding(padding);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::shadowColor(const Color&) */
	FinalWidget& shadowColor(const Color& color)
	{
		super::shadowColor(color);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::shadowSize(float) */
	FinalWidget& shadowSize(float size)
	{
		super::shadowSize(size);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::shadowOffset(const Point&) */
	FinalWidget& shadowOffset(const Point& offset)
	{
		super::shadowOffset(offset);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::horizontalAlign(HAlign) */
	FinalWidget& horizontalAlign(HAlign align)
	{
		super::horizontalAlign(align);
		return *static_cast<FinalWidget*>(this);
	}

	/**  @copydoc Widget::verticalAlign(VAlign) */
	FinalWidget& verticalAlign(VAlign align)
	{
		super::verticalAlign(align);
		return *static_cast<FinalWidget*>(this);
	}
};

#define UIWIDGET(__widgetClass) \
operator ui::rc<__widgetClass>() { return new __widgetClass(std::move(*this)); } \
operator ui::rc<ui::Widget>() { return new __widgetClass(std::move(*this)); }


}
