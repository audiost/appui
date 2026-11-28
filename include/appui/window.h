/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <thread>
#include <atomic>
#include <chrono>
#include <functional>
#include <appui/geometry.h>
#include <appui/events.h>
#include <appui/backend.h>
#include <appui/menu.h>
#include <appui/dialog.h>
#include <appui/inner.h>
#include <appui/resources.h>

namespace ui
{

/// Window implementation that manages size, state, and UI elements.
class Window : private SysEventListener, private inner::Root
{
public:
	virtual ~Window();

	/// Sets the window size.
	/// @param width Window width in pixels.
	/// @param height Window height in pixels.
	void size(int width, int height);
	/// Gets the current window size.
	/// @return Current size.
	Size size() override;
	/// Sets minimum/maximum size limits.
	/// @param minWidth Minimum width in pixels.
	/// @param minHeight Minimum height in pixels.
	/// @param maxWidth Maximum width in pixels.
	/// @param maxHeight Maximum height in pixels.
	void sizeLimits(int minWidth, int minHeight = -1, int maxWidth = -1, int maxHeight = -1);
	/// Maximizes the window.
	void maximize();
	/// Minimizes the window.
	void minimize();
	/// Restores the window.
	void restore();
	/// Centers the window on the screen.
	void center();
	/// Checks whether the window is minimized.
	/// @return True if minimized; otherwise false.
	bool isMinimized();
	/// Closes the window. This method calls the Window::onClosing event internally 
	/// and closes the window if `onClosing` returns true.
	void close();
	/// Shows the window.
	void show();
	/// Hides the window.
	void hide();

	/// Sets the content widget.
	/// @param contentWidget Content widget.
	void content(const rc<Widget>& contentWidget);
	/// Returns the content widget or nullptr if a content widget is not set.
	rc<Widget> content();

	/// Returns the window menu.
	/// @return Menu reference.
	Menu& menu() { return *m_menu; }

	/// Sets the window icon from a file.
	/// @param filePath Path to the icon file.
	/// @return True on success; otherwise false.
	bool icon(const std::string& filePath);
	/// Sets the window icon from a binary resource.
	/// @param resource Resource variable.
	/// @return True on success; otherwise false.
	bool icon(const BinRes& resource);
	/// Sets the window background color.
	/// @param color Background color.
	void background(const Color& color);
	/// Sets the window title.
	/// @param title New title text.
	void title(const std::string title);
	/// Gets the window title.
	/// @return Current title.
	std::string title();

	/// Creates a repeating timer.
	/// This method must not be called from a different thread.
	/// @param msec Interval in milliseconds.
	/// @param intervalFunc Callback executed each interval.
	/// @return Timer handle.
	IntervalHandle setInterval(int msec, std::function<void()> intervalFunc) override final;
	
	/// Creates a one-shot timer.
	/// This method must not be called from a different thread.
	/// @param msec Timeout in milliseconds.
	/// @param timeoutFunc Callback executed once after the timeout.
	void setTimeout(int msec, std::function<void()> timeoutFunc) override final;

	/// Invokes a function on the main UI thread.
	/// This method can be called from another thread.
	/// @param func Function to invoke.
	void invokeOnUiThread(std::function<void()> func) override;

	/// Shows a notification inside the window.
	/// @param text The text of the notification.
	/// @param duration The number of milliseconds.
	/// @param alignment The vertical alignment.
	void showNotification(std::string text, int duration = 1500, VAlign alignment = VAlign::Top);

protected:
	Window();
	Window(Window&) = delete;
	void construct(int width, int height, const std::string& title, bool resizable,
		bool modal = false);
	/// Called when the window is loaded.
	virtual void onLoad() {}
	/// Called when the window is about to close.
	/// @return True to allow closing; false to cancel.
	virtual bool onClosing() { return true; }
	/// Called after the window has been closed.
	virtual void onClosed() {}
	/// Called when the window is minimized.
	virtual void onMinimized() {}
	/// Called when the window is maximized.
	virtual void onMaximized() {}
	/// Called when the window is activated (gains focus).
	virtual void onActivated() {}
	/// Called when the window is deactivated (loses focus).
	virtual void onDeactivated() {}
	/// Called when files are dropped onto the window.
	/// @param files Dropped file paths.
	virtual void onDrop(const std::vector<std::string>& files) {}
	/// Runs the window event loop.
	void run();
	/// This method will refresh the window after the current event handling phase is finished.
	/// Usually, widgets refresh themselves automatically if their state was 
	/// changed or if a widget received a data change notification.
	/// 
	/// > Calling this method several times during the event handling phase
	/// will not cause multiple window updates.
	/// 
	/// @see @ref widget_lifecycle "Widget Lifecycle"
	void refresh();
protected:
    Backend* backend() const { return m_backend.get(); }
	/// Hides the currently displayed popup widget.
	void hidePopup() override;
private:
    std::unique_ptr<Backend> m_backend;
    std::vector<inner::Timer> m_timers;
    std::vector<inner::Timer> m_pendingTimers;
    rc<Widget> m_dragWidget;
    rc<Widget> m_focusWidget;
    rc<Widget> m_popupParent;
	rc<Widget> m_popup;
	Point m_popupPos;
    rc<Text> m_callout;
    rc<Column> m_scaffold;
    rc<Menu> m_menu;
    rc<Widget> m_content;
    std::vector<rc<Dialog>> m_dialogs;
    inner::CallbackQueue m_invokeQueue;
    float m_calloutMax = 0;
    bool m_isModal = false;
	inner::TabTrack m_tab;
	rc<Widget> m_tipWidget;

	Window(int width, int height, const std::string& title, bool resizable = true);
	void modalDialog(const rc<Dialog>& dialog, std::function<void()> handler = nullptr);
	void pollEvents();
	rc<Widget> scaffold();
	rc<Widget> content() const;

	// mouse & keys
	Point m_mouse;
	std::vector<rc<Widget>> m_enteredWidgets;
	void handleMouseEnterExit(const rc<Widget>& topWiget);
	void handleTab(KeyEvent& e);
	bool findWidgetFromTop(const rc<Widget>& topWidget, const rc<Widget>& toFind);
	void clearMouseEnter();

	// preview events
	void previewMouseClick(const rc<Widget>& widget, MouseEvent& e, bool isPressed);

	// SysEventListener
	void mouseMove(float x, float y, const ModKeys& mods) override;
	void mouseClick(MouseButton b, bool isPressed, const ModKeys& keys) override;
	bool windowCloseRequested() override;
	void windowFocusChanged(bool focused) override;
	void scroll(float offsX, float offsY) override;
	void keyClick(Key key, bool isPressed, int scancode, const ModKeys& keys) override;
	void keyChar(uint32_t codePoint) override;
	void dropFiles(const std::vector<std::string>& files) override;
	bool preRender() override;
	void render(Graphics& g) override;
	void windowSizeChanged() override;
	void windowMaxMin(bool minimized) override;

	// drag	
	void startDrag(const rc<Widget>& widget) override;
	bool dragMoveHandled(const Point& screen, const ModKeys& keys);
	bool isDragEnd(MouseButton b, bool isPressed, const rc<Widget>& widgetAtMouse);
	void cancelDrag();

	// focus
	FocusReason  m_focusReason = FocusReason::MouseClick;
	void clearFocus();
	void clearFocus(const rc<Widget>& widget) override;
	bool setFocusWidget(const rc<Widget>& widget, FocusReason reason = FocusReason::MouseClick);
	bool isFocused(const rc<Widget>& widget) const override;
	FocusReason focusReason() const override;
	void setFocus(const rc<Widget>& widget) override;

	// popup
	void showPopup(const rc<Widget>& popupParent, const rc<Widget>& popup, 
		const Point& pos) override;
	void clearPopup();
	bool isPopupVisible(const rc<Widget>& popupParent) const override;
	bool hasPopup();
	FindResult findPopupWidget(const Point& windowPoint, Point& outPoint);
	void renderPopup(Graphics& g);

	// tree
	void syncTree(const rc<Widget>& widget); // if widget is not in tree clear its refs
	bool findWidgetPosition(const rc<Widget>& toFind, Rect& position);
	bool findWidgetPosition(const rc<Widget>& parent, const rc<Widget>& toFind, Rect& position);
	struct WRect { Point lt; Size size; void translate(const Point& p); };
	bool findWidgetBorderBox(const rc<Widget>& parent, const rc<Widget>& toFind, WRect& result);
	FindResult findWidgetAtPoint(const Point& windowPoint, Point& outPoint, bool isPressed = false);

	// menu	
	void handleMenuShortcuts(KeyEvent& e);
	bool isMenuWidget(const rc<Widget>& w);
	bool isMenuActive();
	bool isMenuActiveWidget(const rc<Widget>& w);

	// dialog	
	void renderDialogs(Graphics& g);
	Point recenterDialog(Dialog* d, const Size& screen, const Size& renderSize);
	void handleDialogKeyClick(KeyEvent& e);
	bool noDialogs() { return m_dialogs.empty(); }

	// tooltips
	bool m_renderToolTipOnce = false;
	void renderTooltip(Graphics& g);
	void renderTooltip(const rc<Widget>& widget, const std::string& text,
		bool renderOnce) override;
	void handleToolTip(const rc<Widget>& atWidget);
	void clearToolTip();

	// notification
	rc<Text> m_notification;
	void renderNotification(Graphics& g);

	// progress 
	class InnerProgress : public Dialog {
	public:
		using Dialog::Dialog;
		using Dialog::pollEvents;
	};
	rc<InnerProgress> m_progress;

	// mix
	TextInfo& getTextInfo() override;
	void setCursor(Cursor cursor) override;
	MouseState getMouseState() override;
	rc<Widget> getParent(const rc<Widget>& widget) override;

	friend void setClipboard(const std::string& text);
	friend std::string getClipboard();
	friend class Widget;
	friend class Dialog;
	friend struct IntervalHandle;

	void renderScaffold(Graphics& g);

	// TIMERS
	void clearInterval(size_t timerId);	
	void fireTimers();
	void ensureTickThread();
	void disposeTimers();
};
}

