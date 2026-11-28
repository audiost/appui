// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/inner.h>
#include <appui/widget.h>
#include "mix.h"

namespace ui {

/// @internal
namespace inner
{

std::atomic_size_t inner::Timer::m_nextId = 0;

bool isWidgetFocusable(const rc<Widget>& w, FocusReason reason)
{
    return w->isFocusable(reason) && w->enabled() && w->visible();
}

std::string doubleToFullMantissa(double value, int decimalPlaces) {
	std::ostringstream out;
	out << std::fixed 
		<< (decimalPlaces < 0 ? std::setprecision(15) : std::setprecision(decimalPlaces)) 
		<< value;
	std::string result = out.str();
	result.erase(result.find_last_not_of('0') + 1, std::string::npos);
	if (result.back() == '.')
		result.pop_back();
	return result;
}

std::string floatToFullMantissa(float value, int decimalPlaces) {
	std::ostringstream out;
	out << std::fixed 
		<< (decimalPlaces < 0 ? std::setprecision(7) : std::setprecision(decimalPlaces)) 
		<< value;
	std::string result = out.str();
	result.erase(result.find_last_not_of('0') + 1, std::string::npos);
	if (result.back() == '.')
		result.pop_back();
	return result;
}

void CallbackQueue::addCallback(std::function<void()> cb) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_queue.push(std::move(cb));
}

void CallbackQueue::runQueuedCallbacks() {
    std::queue<std::function<void()>> local;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queue.empty()) return;
        
        std::swap(local, m_queue);
    }
    
    while (!local.empty()) {
        auto cb = std::move(local.front());
        local.pop();
        if (cb) cb();
    }
}

// TabTrack
TabTrack::TabTrack(size_t maxNodes)
    : m_maxNodes(maxNodes) {
    m_nodes.reserve(m_maxNodes);
}

rc<Widget> TabTrack::nextTabWidget(const rc<Widget>& current, const rc<Widget>& root, bool shiftTab) {
    m_nodes.clear();
    m_order = 0;

    if (!root) return nullptr;

    Rect rootViewport(root->renderPosition(), root->renderSize());
    buildIndex(root, 0.f, 0.f, rootViewport);

    if (m_nodes.empty()) return nullptr;

    std::sort(m_nodes.begin(), m_nodes.end(),
        [](const NodeInfo& a, const NodeInfo& b) {
            return lessReadingOrder(a, b);
        });

    if (!current) {
        return shiftTab ? m_nodes.back().w : m_nodes.front().w;
    }

    auto it = std::find_if(m_nodes.begin(), m_nodes.end(),
        [&](const NodeInfo& n) { return n.w == current; });

    if (it == m_nodes.end()) {
        return shiftTab ? m_nodes.back().w : m_nodes.front().w;
    }

    if (!shiftTab) {
        ++it;
        if (it == m_nodes.end()) it = m_nodes.begin();
    }
    else {
        if (it == m_nodes.begin()) it = m_nodes.end();
        --it;
    }

    return it->w;
}

bool TabTrack::lessReadingOrder(const NodeInfo& a, const NodeInfo& b) {
    if (!sameRow(a.abs.y, b.abs.y)) return a.abs.y < b.abs.y;
    if (std::fabs(a.abs.x - b.abs.x) > rowEps) return a.abs.x < b.abs.x;
    return a.order < b.order;
}

bool TabTrack::sameRow(float y1, float y2) {
    return std::fabs(y1 - y2) <= rowEps;
}

void TabTrack::buildIndex(const rc<Widget>& w, float parentAbsX, float parentAbsY, 
    const Rect& parentViewportAbs) {
    if (!w || m_nodes.size() >= m_maxNodes) return;

    const Point& localPos = w->renderPosition();
    float absX = parentAbsX + localPos.x;
    float absY = parentAbsY + localPos.y;

    Rect selfBoundsAbs{ absX, absY, w->renderSize() };

    if (!selfBoundsAbs.intersects(parentViewportAbs)) {
        return; // skip invisible subtree
    }

    if (isWidgetFocusable(w, FocusReason::TabKey)) {
        m_nodes.push_back(NodeInfo{ w, selfBoundsAbs.center(), m_order++ });
        if (m_nodes.size() >= m_maxNodes) return;
    }

    Rect childViewportAbs{ absX, absY, w->renderSize() };

    for (std::size_t i = 0; i < w->childCount(); ++i) {
        buildIndex(w->child(i), absX, absY, childViewportAbs);
        if (m_nodes.size() >= m_maxNodes) return;
    }
}

}
}
