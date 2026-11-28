/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <cassert>
#include <functional>
#include <atomic>
#include <mutex>
#include <queue>
#include <appui/rcobject.h>
#include <appui/color.h>
#include <appui/system.h>
#include <appui/graphics.h>
#include <appui/events.h>
#include <appui/common.h>

namespace ui {

class TableView;
class Widget;

// internal
namespace inner
{

template<typename T> constexpr bool isEnumeration() { return std::is_enum_v<T>; }

template <typename T>
concept TypeHasEqual = requires(const T & a, const T & b) {
    a == b;
};

bool isWidgetFocusable(const rc<Widget>& w, FocusReason reason);

class Root
{
public:
	virtual TextInfo& getTextInfo() = 0;
	virtual IntervalHandle setInterval(int intervalMs, std::function<void()> intervalFunc) = 0;
	virtual void setTimeout(int timeoutMs, std::function<void()> timeoutFunc) = 0;
	virtual void setCursor(Cursor cursor) = 0;
	virtual MouseState getMouseState() = 0;
	virtual bool isFocused(const rc<Widget>& widget) const = 0;
    virtual FocusReason focusReason() const = 0;
	virtual void setFocus(const rc<Widget>& widget) = 0;
	virtual void clearFocus(const rc<Widget>& widget) = 0;
	virtual void startDrag(const rc<Widget>& widget) = 0;
	virtual void showPopup(const rc<Widget>& popupParent, const rc<Widget>& popup, 
        const Point& pos = Point::null) = 0;
	virtual bool isPopupVisible(const rc<Widget>& popupParent) const = 0;
	virtual rc<Widget> getParent(const rc<Widget>& widget) = 0;
	virtual void hidePopup() = 0;
	virtual Size size() = 0;
	virtual void renderTooltip(const rc<Widget>& widget, const std::string& text,
        bool renderOnce) = 0;
    virtual void invokeOnUiThread(std::function<void()> func) = 0;
    virtual ~Root() = default;
};

template<typename F>
Size limitChildSize(TextInfo& info, const LayoutArgs& args,
    bool layoutLimitChildWidth, bool layoutLimitChildHeight,
    F&& desiredContentSizeFunc)
{
    bool limitWidth = layoutLimitChildWidth || args.limitChildWidth;
    bool limitHeight = layoutLimitChildHeight || args.limitChildHeight;

    if (!limitWidth && !limitHeight)
        return desiredContentSizeFunc(info, args);

    LayoutArgs measure(args.available, limitWidth, limitHeight);

    // 1st pass
    Size measuredSize = desiredContentSizeFunc(info, measure);

    // 2st pass - layout
    return desiredContentSizeFunc(info, LayoutArgs(measuredSize));
}

std::string doubleToFullMantissa(double value, int decimalPlaces = -1);
std::string floatToFullMantissa(float value, int decimalPlaces = -1);

class TState {
public:
	float columnDividerWidth = 1;
	Color columnDividerColor = Color::LightGray;
	bool  showColumnDivider = true;
	TableView* table = nullptr;
};

struct LockEventCall {
	LockEventCall(bool& flag) : m_flag(flag) {
		assert(flag == false);
		m_flag = true;
	}
	~LockEventCall() { 
		assert(m_flag);
		m_flag = false;
	}
private:
	bool& m_flag;
};

#define LOCK_CALL_(__flag, __returnVal) if (__flag) return (__returnVal); \
    inner::LockEventCall l(__flag) 
#define LOCK_CALL(__flag) LOCK_CALL_(__flag, (void)0)

class Timer
{
    using clock = std::chrono::system_clock;
public:
    Timer(int msec, std::function<void()> func, bool isInterval) {
        construct(msec, isInterval);
        this->m_func = func;
        restart();
    }
    void fire() {
        if (m_timeoutMs < 0) return;

        if (clock::now() >= m_endTime) {
            if (m_isInterval) {
                m_func();
                restart();
            }
            else {
                m_timeoutMs = -1;
                m_func();
            }
        }
    }
    bool canRemove() const { return m_timeoutMs < 0; }
    size_t id() const { return m_timerId; }
    void clear() { m_timeoutMs = -1; }
private:
    void construct(int msec, bool isInterval) {
        if (msec <= 0) throw std::invalid_argument("msec argument is non-positive.");
        m_timerId = ++m_nextId;
        m_isInterval = isInterval;
        m_timeoutMs = msec;
    }
    void restart() { m_endTime = clock::now() + std::chrono::milliseconds(m_timeoutMs); }
    int m_timeoutMs;
    clock::time_point m_endTime;
    std::function<void()> m_func;
    bool m_isInterval;
    size_t m_timerId;
    static std::atomic_size_t m_nextId;
};

class CallbackQueue {
public:
    void addCallback(std::function<void()> cb);
    void runQueuedCallbacks();
private:
    std::mutex m_mutex;
    std::queue<std::function<void()>> m_queue;
};


template <typename T>
std::string toString(const T& value) {
    if constexpr (std::is_same_v<T, std::string>) {
        return value;
    } else if constexpr (std::is_convertible_v<T, std::string>) {
        return std::string(value);
    } else if constexpr (std::is_arithmetic_v<T>) {
        return doubleToFullMantissa(static_cast<double>(value));
    }     
    return {};
}

class TabTrack {
public:

    TabTrack(size_t maxNodes);
    rc<Widget> nextTabWidget(const rc<Widget>& current, const rc<Widget>& root, bool shiftTab);

private:
    struct NodeInfo {
        rc<Widget> w;
        Point abs;
        std::size_t order;
    };
    std::vector<NodeInfo> m_nodes;
    size_t m_order = 0;
    const size_t m_maxNodes;
    static constexpr float rowEps = 1.0f;
    static bool sameRow(float a, float b);
    void buildIndex(const rc<Widget>& w, float parentAbsX, float parentAbsY,
        const Rect& parentViewportAbs);
    static bool lessReadingOrder(const NodeInfo& a, const NodeInfo& b);
};

}}
