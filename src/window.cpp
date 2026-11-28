// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <memory>
#include <chrono>
#include <thread>
#include <algorithm>
#include <appui/layout.h>
#include <appui/window.h>
#include <appui/system.h>
#include <appui/color.h>
#include <appui/utf.h>
#include <appui/spacer.h>
#include <appui/inner.h>
#include <appui/resources.h>
#include "mix.h"

using namespace std;
using namespace std::chrono;

const int TOOLTIP_TIMEOUT = 500;

extern std::unique_ptr<ui::Backend> createBackend(const ui::BackendParams& p); // ex
extern void postEmptyEvent();

namespace ui
{

Window::Window() : m_tab(128) {}

Window::Window(int width, int height, const std::string& title, bool resizable) :
	Window()
{
	construct(width, height, title, resizable, true);
}

void Window::construct(int width, int height, const std::string& title,
	bool resizable, bool modal)
{
	ASSERT(!m_backend);

	m_isModal = modal;

	BackendParams p;
	p.width = width;
	p.height = height;
	p.title = title;
	p.resizable = resizable;
	p.listener = this;
	p.modal = modal;

	m_callout = new Text(Theme::current().Callout);
	m_callout->visibility(Visibility::Collapsed);
	m_notification = new Text(Theme::current().Notification);
	m_notification->visibility(Visibility::Collapsed);

	m_backend = createBackend(p); // ex
	m_backend->setClearColor(Color(246, 246, 246));

	m_menu = new Menu();
	m_menu->width(Dim::Expand);
	m_menu->alignTop();
	m_menu->alignLeft();
	m_menu->padding(Padding(0, 0, 0, 0));

	m_scaffold = new Column();
	m_scaffold->width(Dim::Expand);
	m_scaffold->height(Dim::Expand);
	m_scaffold->addChild(m_menu);
}

void Window::run()
{
	onLoad();
	backend()->run();
	hide();
	onClosed();
}

void Window::invokeOnUiThread(std::function<void ()> func)
{
    m_invokeQueue.addCallback(func);
	backend()->postEmptyEvent();
}

void Window::pollEvents()
{
	backend()->renderAndPollEvents();
}

bool Window::preRender()
{
    m_invokeQueue.runQueuedCallbacks();
	fireTimers();
	return Widget::needGlobalRefresh() && !isMinimized();
}

void Window::render(Graphics& g)
{
	g.setFontName(Font::Regular);
	g.setFontSize(16);

	renderScaffold(g);
	renderDialogs(g);
	renderPopup(g);
	renderTooltip(g);
	renderNotification(g);
	Widget::needGlobalRefresh(false);
}

void Window::windowSizeChanged()
{
	clearPopup();
	refresh();
}

void Window::show()
{
	ASSERT(m_backend);
	m_backend->showWindow();
}

void Window::hide()
{
	ASSERT(m_backend);
	m_backend->hideWindow();
}

std::string Window::title()
{
	return m_backend->getWindowTitle();
}

void Window::refresh()
{
	Widget::needGlobalRefresh(true);
}

void Window::size(int width, int height)
{
	ASSERT(m_backend);
	m_backend->setWindowSize(width, height);
}

Size Window::size()
{
	ASSERT(m_backend);
	return m_backend->windowSize();
}

void Window::center()
{
	ASSERT(m_backend);
	m_backend->centerWindow();
}

bool Window::isMinimized()
{
	return m_backend->isWindowMinimized();
}

void Window::close()
{
	if (m_dialogs.size() > 0) return;

	if (onClosing())
		m_backend->closeWindow();
}

void Window::modalDialog(const rc<Dialog>& dialog, std::function<void()> handler)
{
	rc<Widget> focused;

	m_dialogs.push_back(dialog);

	focused = m_focusWidget;
	clearFocus();
	clearMouseEnter();
	clearPopup();
	clearToolTip();
	m_menu->enabled(false);

	if (!handler)
		m_backend->runModal(dialog);
	else {
		m_backend->renderAndPollEvents();
		handler();
	}

	m_menu->enabled(true);
	clearFocus();
	clearMouseEnter();
	clearPopup();
	clearToolTip();
	if (focused) 
		setFocusWidget(focused);

	m_dialogs.back()->onClosed();
	m_dialogs.pop_back();

	refresh();
}

bool Window::icon(const std::string& filePath)
{
	ASSERT(m_backend);
	return m_backend->setWindowIcon(filePath);
}

bool Window::icon(const BinRes& resource)
{
	ASSERT(m_backend);
	return m_backend->setWindowIcon(resource.data(), resource.size());
}

void Window::background(const Color& color)
{
	m_backend->setClearColor(color);
	refresh();
}

void Window::title(const std::string title)
{
	m_backend->setWindowTitle(title);
}

const int MIN_TIMEOUT = 10; // ms
atomic_bool g_tickThreadRan = false;
std::thread g_tickThread;

void tickThread()
{
	milliseconds tick(MIN_TIMEOUT);
	while (g_tickThreadRan)
	{
		this_thread::sleep_for(tick);
		postEmptyEvent();
	}
}

void Window::fireTimers()
{
    // merge newly added timers first
    if (!m_pendingTimers.empty()) {
        m_timers.insert(m_timers.end(),
                        std::make_move_iterator(m_pendingTimers.begin()),
                        std::make_move_iterator(m_pendingTimers.end()));
        m_pendingTimers.clear();
    }

    std::erase_if(m_timers, [](const auto& timer) {
        return timer.canRemove();
    });

    for (auto& timer : m_timers)
        timer.fire();

    if (m_timers.empty() && m_pendingTimers.empty())
        disposeTimers();
}

void Window::disposeTimers()
{
    if (g_tickThreadRan)
    {
        g_tickThreadRan = false;
        g_tickThread.join();
    }
}

void Window::ensureTickThread()
{
	if (!g_tickThreadRan)
	{
		g_tickThreadRan = true;
		g_tickThread = std::thread(tickThread);
	}
}

IntervalHandle Window::setInterval(int timeoutMs, std::function<void()> timerFinc)
{
	ensureTickThread();
    timeoutMs = std::max(timeoutMs, MIN_TIMEOUT);
    m_pendingTimers.emplace_back(timeoutMs, std::move(timerFinc), true);
	return IntervalHandle(m_pendingTimers.back().id());
}

void clearTimer(std::vector<inner::Timer>& vec, size_t id) {
    for (auto& timer : vec) 
        if (timer.id() == id) 
        {
            timer.clear();
            break;
        }
}

void Window::clearInterval(size_t timerId)
{
    clearTimer(m_timers, timerId);
    clearTimer(m_pendingTimers, timerId);
}

void Window::setTimeout(int timeoutMs, std::function<void()> timeoutFunc)
{
	ensureTickThread();
    timeoutMs = std::max(timeoutMs, MIN_TIMEOUT);
    m_pendingTimers.emplace_back(timeoutMs, std::move(timeoutFunc), false);
}

void Window::sizeLimits(int minWidth, int minHeight, int maxWidth, int maxHeight)
{
	m_backend->setWindowLimits(minWidth, minHeight, maxWidth, maxHeight);
}

void Window::maximize()
{
	m_backend->maximizeWindow();
}

void Window::minimize()
{
	m_backend->minimizeWindow();
}

void Window::restore()
{
	m_backend->restoreWindow();
}

void Window::content(const rc<Widget>& widget)
{
	if (!widget) return;

	m_content = widget;

	if (m_scaffold->childCount() == 2)
		m_scaffold->removeChild(1);
	m_scaffold->addChild(m_content);

	refresh();
}

rc<Widget> Window::content()
{
	return m_content;
}

rc<Widget> Window::scaffold()
{
	if (!m_dialogs.empty())
		return m_dialogs[m_dialogs.size() - 1];
	return m_scaffold;
}

rc<Widget> Window::content() const
{
	return m_content;
}

// mouse move
void Window::mouseMove(float x, float y, const ModKeys& mods)
{
	m_mouse = { x,y };

	if (dragMoveHandled(m_mouse, mods))
		return;

	Point contentPoint;
	FindResult result = findWidgetAtPoint(m_mouse, contentPoint);

	if (!result)
	{
		clearToolTip();
		clearMouseEnter();
		return;
	}

	rc<Widget> widget = result.top();

	handleToolTip(widget);

	handleMouseEnterExit(widget);

	MouseEvent e;
	e.localPos = contentPoint;
	e.windowPos = { x,y };
	e.modifiers = mods;

	do
	{
		widget->onMouseMove(e);

		if (e.handled()) break;

    } while ((widget = result.next(e.localPos)));
}

// must be called only from Window::mouseClick
void Window::previewMouseClick(const rc<Widget>& widget, MouseEvent& e, bool isPressed)
{
	if (!widget) return;

	Point local = e.localPos;

	previewMouseClick(widget->getBottomWidget(e.localPos), e, isPressed);

	e.localPos = local;

	if (isPressed)
		widget->onPreviewMouseDown(e);
	else
		widget->onPreviewMouseUp(e);
}

void Window::mouseClick(MouseButton b, bool isPressed, const ModKeys& keys)
{
	clearToolTip();

	Point contentPoint;

	FindResult result = findWidgetAtPoint(m_mouse, contentPoint, isPressed);

	rc<Widget> widget = result.top();

	if (isDragEnd(b, isPressed, widget))
		return;

	if (isMenuWidget(widget))
		clearFocus();

	MouseEvent e;
	e.button = b;
	e.localPos = contentPoint;
	e.windowPos = m_mouse;
	e.modifiers = keys;

	// preview events
	previewMouseClick(widget, e, isPressed);
	if (e.handled()) return;
	// end preview

	// bubble events
	bool newFocusSelected = false;

	do
	{
		if (isPressed) // clear focus or select new focusable widget
			newFocusSelected = setFocusWidget(widget); // was: selectNewFocus();

		if (!widget) return;

		if (isPressed) 
			widget->onMouseDown(e);
		else 
			widget->onMouseUp(e);

		if (e.handled() || newFocusSelected) return;

    } while ((widget = result.next(e.localPos)));
	// end bubble
}

bool Window::windowCloseRequested()
{
	if (!m_dialogs.empty()) return false;

	return onClosing();
}

void Window::windowFocusChanged(bool focused)
{
	if (!focused)
	{
		clearToolTip();
		clearPopup();
		clearMouseEnter();
		cancelDrag();
		onDeactivated();
	}
	else
		onActivated();

    refresh();
}

void Window::scroll(float offsX, float offsY)
{
	Point contentPoint;

	FindResult result = findWidgetAtPoint(m_mouse, contentPoint);
	if (!result) return;

	MouseEvent e;
	e.localPos = contentPoint;
	e.windowPos.x = m_mouse.x;
	e.windowPos.y = m_mouse.y;
	e.scrollX = offsX;
	e.scrollY = offsY;

	rc<Widget> widget = result.top();

	do
	{
		widget->onMouseWheel(e);

		if (e.handled()) break;

    } while ((widget = result.next(e.localPos)));
}

bool Window::findWidgetFromTop(const rc<Widget>& topWidget, const rc<Widget>& toFind)
{
	rc<Widget> widget = topWidget;
	Point p;

	do
	{
		if (widget == toFind)
			return true;

    } while ((widget = widget->getBottomWidget(p)));

	return false;
}

void Window::clearMouseEnter()
{
	for (auto& widget : m_enteredWidgets)
		widget->onMouseLeave();
	vclear(m_enteredWidgets);
}

bool containsWidget(const vector<rc<Widget>>& vec, const rc<Widget>& w)
{
	for (auto& item : vec)
		if (item == w) return true;
	return false;
}

void Window::handleMouseEnterExit(const rc<Widget>& topWidget)
{
	if (!topWidget)
	{
		clearMouseEnter();
		return;
	}

	// handle leave and remove widgets which do not intersect the mouse position
	for (auto it = m_enteredWidgets.begin(); it != m_enteredWidgets.end();)
	{
		if (!findWidgetFromTop(topWidget, *it))
		{
			(*it)->onMouseLeave();
			it = m_enteredWidgets.erase(it);
		}
		else
			++it;
	}

	// handle enter and add widgets which intersect the mouse position
	rc<Widget> widget = topWidget;
	Point p;

	do
	{
		if (!containsWidget(m_enteredWidgets, widget))
		{
			widget->onMouseEnter();
			m_enteredWidgets.push_back(widget);
		}

    } while ((widget = widget->getBottomWidget(p)));
}

/*
Focusing rules:
- when focused with mouse - set focus but don't display the focus frame;
- when focused with Tab - set focus and display the frame.
*/
void Window::handleTab(KeyEvent& e) 
{
	if (e.key != Key::Tab) return;
	e.setHandled();
	
	syncTree(m_focusWidget);

	rc<Widget> next = nullptr;
	
	if (hasPopup())
		next = m_tab.nextTabWidget(m_focusWidget, 
			m_popup, e.modifiers.Shift);
	else
		next = m_tab.nextTabWidget(m_focusWidget, scaffold(), e.modifiers.Shift);

	if (!next) return;

	refresh();
	setFocusWidget(next, FocusReason::TabKey);
}

void Window::keyClick(Key key, bool isPressed, int scancode, const ModKeys& keys)
{
	if (hasPopup() && key == Key::Escape && isPressed)
	{
		clearPopup();
		return;
	}

	KeyEvent e;
	e.key = key;
	e.scancode = scancode;
	e.modifiers = keys;

	if (isPressed) handleTab(e);
	if (e.handled()) return;

	syncTree(m_focusWidget);

	if (m_focusWidget)
	{
		if (isPressed)
			m_focusWidget->onKeyDown(e);
		else
			m_focusWidget->onKeyUp(e);
	}

	if (isPressed)
	{
		if (e.handled()) return;

		handleDialogKeyClick(e);
		if (e.handled()) return;

		handleMenuShortcuts(e);
		if (e.handled()) return;
	}
}

//todo
//void Window::bubbleKeyClick(const rc<Widget>& focused, KeyEvent& e, bool isPressed)
//{
//	ASSERT(focused);
//	
//	focused->forEachParent([this, &e, isPressed](const rc<Widget>& parent) {
//		if (parent->canFocus())
//		{
//			if (isPressed)
//				parent->onKeyDown(e);
//			else
//				parent->onKeyUp(e);
//		}
//
//		return e.handled();
//	});
//}

void Window::keyChar(uint32_t codePoint)
{
	syncTree(m_focusWidget);

	if (m_focusWidget)
	{
		m_focusWidget->onKeyPress(codePoint);
	}
}

void Window::dropFiles(const vector<string>& files)
{
	onDrop(files);
}

void Window::startDrag(const rc<Widget>& w)
{
	ASSERT(w);
	cancelDrag();
	m_dragWidget = w;
}

bool Window::dragMoveHandled(const Point& screen, const ModKeys& keys)
{
	if (!m_dragWidget) return false;

	m_dragWidget->dragMouseMove(screen, keys);
	return true;
}

bool Window::isDragEnd(MouseButton b, bool isPressed, const rc<Widget>& widgetAtMouse)
{
	if (!m_dragWidget || isPressed) return false;

	m_dragWidget->onDragEnd();
	m_dragWidget = nullptr;

	handleMouseEnterExit(widgetAtMouse);

	return true;
}

void Window::cancelDrag()
{
	if (!m_dragWidget) return;
	m_dragWidget->onDragEnd();
	m_dragWidget.reset();
}

void Window::renderTooltip(Graphics& g)
{
	if (!m_callout->visible() || !m_tipWidget) return;

	Rect widgetRect;
	if (!findWidgetPosition(hasPopup() ? m_popup : scaffold(),
			m_tipWidget, widgetRect)) return;

	Size screen = size();

	Size callout = m_callout->performLayout(g, LayoutArgs(screen));

	Point pos = LayoutTools::popupPosition(screen, widgetRect, callout);

	if (callout.width < widgetRect.width())
		pos.x += (widgetRect.width() - callout.width);

	g.resetTransform();
	g.translate(pos);
	m_callout->render(g);

	if (m_renderToolTipOnce) {
		m_callout->visibility(Visibility::Collapsed);
		m_tipWidget.reset();
	}
}

void Window::renderTooltip(const rc<Widget>& w, const std::string& text, bool 
				renderOnce)
{
	if (!w) return;
	m_renderToolTipOnce = renderOnce;
	m_callout->text(text);
	m_tipWidget = w;
	m_callout->visibility(Visibility::Visible); 
}

void Window::handleToolTip(const rc<Widget>& atWidget)
{
	if (!atWidget || atWidget == m_tipWidget || m_focusWidget == atWidget) 
		return;

	if (m_tipWidget) clearToolTip();
	if (atWidget->toolTip().empty()) return;

	m_tipWidget = atWidget;

	setTimeout(TOOLTIP_TIMEOUT, [this] {
		if (!m_tipWidget) return;
		renderTooltip(m_tipWidget, m_tipWidget->toolTip(), false);
	});
}

void Window::clearToolTip()
{
	m_callout->visibility(Visibility::Collapsed);

	if (m_tipWidget) {
		m_tipWidget.reset();
		refresh();
	}
}

void Window::windowMaxMin(bool minimized)
{
	if (minimized)
		onMinimized();
	else
		onMaximized();
}

bool Window::isFocused(const rc<Widget>& w) const
{
    return backend()->isWindowFocused() &&
            m_focusWidget &&
           m_focusWidget == w;
}

FocusReason Window::focusReason() const
{
	return m_focusReason;
}

void Window::setFocus(const rc<Widget>& w)
{
	setFocusWidget(w);
}

TextInfo& Window::getTextInfo()
{
	return m_backend->getGraphics();
}

Window::~Window()
{
	disposeTimers();
}

bool Window::setFocusWidget(const rc<Widget>& widget, FocusReason reason)
{
	if (!widget || !inner::isWidgetFocusable(widget, reason)) return false;
	if (m_focusWidget == widget) return true;

	clearFocus();

	m_focusReason = reason;
	m_focusWidget = widget;
	m_focusWidget->onGotFocus();
	return true;
}

void Window::clearFocus()
{
	if (m_focusWidget)
	{
		m_focusWidget->onLostFocus();
		m_focusWidget.reset();
	}
}

void Window::clearFocus(const rc<Widget>& widget)
{
	if (m_focusWidget == widget)
		clearFocus();
}

//bool Window::selectNewFocus(const rc<Widget>& widgetAtMouse)
//{
//	if (widgetAtMouse == nullptr ||
//		!widgetAtMouse->canFocus()) // user clears focus by clicking somewhere
//	{
//		clearFocus();
//		return false;
//	}
//
//	return setFocusWidget(widgetAtMouse);
//}

void Window::setCursor(Cursor cursor)
{
	m_backend->setCursor(cursor);
}

MouseState Window::getMouseState()
{
	MouseState st;

	m_backend->getMouseState(st.window, st.pressed);
	findWidgetAtPoint(st.window, st.localPos);

	return st;
}

void Window::renderScaffold(Graphics& g)
{
	Size screen = size();

	Size scaffold = m_scaffold->performLayout(g, LayoutArgs(screen));

	if (screen.contains(scaffold))
	{
		Point lt = LayoutTools::alignBox(screen, scaffold,
			m_scaffold->horizontalAlign(), m_scaffold->verticalAlign());
		m_scaffold->renderPosition(lt);
	}
	else
		m_scaffold->renderPosition(Point::null);

	Point lt = m_scaffold->renderPosition();
	g.translate(lt);
	m_scaffold->render(g);
	g.translate(-lt);
}

FindResult Window::findWidgetAtPoint(const Point& windowPoint,
	Point& outPoint, bool isPressed)
{
	// filter popups
	if (hasPopup())
	{
		FindResult res = findPopupWidget(windowPoint, outPoint);
		if (res) return res;

		res = scaffold()->findWidgetAtPoint(windowPoint);
		if (res && res.top() == m_popupParent) {
			outPoint = res.topPoint();
			return res;
		}

		if (isPressed)
			clearPopup();
	}

	FindResult res = scaffold()->findWidgetAtPoint(windowPoint);
	outPoint = res.topPoint();
	return res;
}

FindResult Window::findPopupWidget(const Point& windowPoint, Point& outPoint)
{
	if (!m_popupParent || !m_popup) return FindResult();
	FindResult res = m_popup->findWidgetAtPoint(windowPoint);
	outPoint = res.topPoint();
	return res;
}

void Window::showPopup(const rc<Widget>& popupParent, 
	const rc<Widget>& popup, const Point& pos)
{
	ASSERT(popupParent);
	ASSERT(popup);
	if (m_popupParent == popupParent && m_popup == popup) {
		m_popupPos = pos;
		return;
	}

	clearPopup();
	m_popupParent = popupParent;
	m_popup = popup;
	m_popupPos = pos;
	refresh();
}

void Window::hidePopup() {
	clearPopup();
}

void Window::clearPopup()
{
	if (m_popupParent)
	{
		m_popupParent->onHidePopup();
		m_popupParent.reset();
		m_popup.reset();
		refresh();
	}
}

bool Window::isPopupVisible(const rc<Widget>& popupParent) const
{
	ASSERT(popupParent);
	return (m_popupParent && m_popupParent == popupParent);
}

bool Window::hasPopup()
{
	return m_popupParent;
}

inline void Window::WRect::translate(const Point& p)
{
	lt.x += p.x;
	lt.y += p.y;
}

bool Window::findWidgetBorderBox(const rc<Widget>& parent, const rc<Widget>& toFind, WRect& result)
{
	if (parent == toFind)
	{
		result.lt = result.lt + toFind->borderPosition();
		result.size = toFind->getBorderBox();
		return true;
	}

	result.translate(parent->contentPosition());

	for (size_t i = 0; i < parent->childCount(); i++)
	{
		if (findWidgetBorderBox(parent->child(i), toFind, result))
			return true;
	}

	result.translate(-parent->contentPosition());
	return false;
}

bool Window::findWidgetPosition(const rc<Widget>& toFind, Rect& position)
{
	return findWidgetPosition(scaffold(), toFind, position);
}

bool Window::findWidgetPosition(const rc<Widget>& parent, const rc<Widget>& toFind, Rect& position)
{
	ASSERT(parent);
	ASSERT(toFind);

	WRect rect;

	if (findWidgetBorderBox(parent, toFind, rect))
	{
		position = Rect(rect.lt, rect.size);
		return true;
	}

	return false;
}

void Window::renderPopup(Graphics& g)
{
	if (!m_popupParent) return;

	PopupArgs args;
	if (!findWidgetPosition(m_popupParent, args.parentRect))
		return;

	args.windowSize = size();
	args.popup = m_popup;
	args.popupPos = m_popupPos;

	g.resetTransform();
	m_popupParent->renderPopup(g, args);
}

void Window::handleMenuShortcuts(KeyEvent& e)
{
	if (m_menu->visible() && noDialogs())
		m_menu->handleShortcuts(e);
}

bool Window::isMenuWidget(const rc<Widget>& w)
{
	return m_menu->containsWidget(w);
}

bool Window::isMenuActive()
{
	return m_menu->hasExpanded();
}

bool Window::isMenuActiveWidget(const rc<Widget>& w)
{
	return (isMenuActive() && isMenuWidget(w));
}

void Window::handleDialogKeyClick(KeyEvent& e)
{
	if (m_dialogs.empty()) return;

	m_dialogs.back()->onKeyDown(e);
}

void Window::renderDialogs(Graphics& g)
{
	if (m_dialogs.empty()) return;

	Size screen = size();

	for (auto dialog : m_dialogs)
	{
		Size renderSize = dialog->performLayout(g, LayoutArgs(screen));

		if (!dialog->m_initialLayoutDone)
		{
			recenterDialog(dialog, screen, renderSize);
			dialog->m_initialLayoutDone = true;
		}

		g.resetTransform();

		Point lt = dialog->renderPosition();
		if (!screen.intersects(Rect(lt, dialog->renderSize())))
			lt = recenterDialog(dialog, screen, renderSize);

		g.translate(lt);
		dialog->render(g);
		g.translate(-lt);
	}
}

Point Window::recenterDialog(Dialog* d, const Size& screen, const Size& renderSize)
{
	if (renderSize != screen)
	{
		Point lt = LayoutTools::alignBox(screen, renderSize,
			d->horizontalAlign(), d->verticalAlign());

		if (!screen.contains(lt))
			lt = Point::null;

		d->renderPosition(lt);
		return lt;
	}
	else
	{
		d->renderPosition(Point::null);
		return Point::null;
	}
}

rc<Widget> Window::getParent(const rc<Widget>& widget)
{
	return m_scaffold->getParent(widget);
}

void Window::syncTree(const rc<Widget>& widget)
{
	if (!widget) return;

	auto finder = [widget](auto& w) { return (w == widget); };

	if (scaffold()->findWidget(finder) ||
		(hasPopup() && m_popup->findWidget(finder)))
		return;

	// forget it
	if (widget == m_dragWidget)
		cancelDrag();
	else if (widget == m_focusWidget)
		clearFocus();
	else if (widget == m_popupParent)
		clearPopup();
	else if (widget == m_tipWidget)
		clearToolTip();
}

void Window::showNotification(std::string text, int duration, VAlign alignment)
{
	if (text.empty() || duration < 100) return;
	m_notification->text(text);
	m_notification->verticalAlign(alignment);
	m_notification->visibility(Visibility::Visible);

	setTimeout(duration, [this] {
		m_notification->visibility(Visibility::Collapsed);
	});
}

void Window::renderNotification(Graphics& g)
{
	if (!m_notification->visible()) return;

	Rect screen(size());

	if (menu().visible())
		screen.top += menu().renderSize().height;

	m_notification->performLayout(g, LayoutArgs(screen.size()), true);

	Point pos = LayoutTools::alignBox(screen.size(), m_notification->renderSize(),
		HAlign::Center,
		m_notification->verticalAlign());

	pos.y += screen.top;

	g.resetTransform();
	g.translate(pos);
	m_notification->render(g);
}



}
