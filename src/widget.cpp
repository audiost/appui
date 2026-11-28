// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <algorithm>
#include <chrono>
#include <appui/widget.h>
#include <appui/appwindow.h>
#include "mix.h"

using namespace std::chrono;

namespace ui
{

bool Widget::g_needRefresh = true;

Widget::Widget() : m_width(Dim::WrapContent), m_height(Dim::WrapContent)
{
	m_border = Brush(Color::Black);
	m_valign = VAlign::Top;
	m_halign = HAlign::Left;
	m_shadow = Color::LightGray.withOpacity(0.6f);
}

void Widget::applyStyle(const Style& style)
{
	width(style.width);
	height(style.height);
	background(style.background);
	margin(style.margin);
	padding(style.padding);
	constraints(style.constraints);
	borderBrush(style.borderBrush);
	borderWidth(style.borderWidth);
	cornerRadius(style.cornerRadius);
	shadowColor(style.shadowColor);
	shadowOffset(style.shadowOffset);
	shadowSize(style.shadowSize);
	verticalAlign(style.verticalAlign);
	horizontalAlign(style.horizontalAlign);
}

bool Widget::active() { return m_inited; }

void Widget::unfocus()
{
	if (getRoot()) getRoot()->clearFocus(this);
}

void Widget::refresh()
{
	Widget::needGlobalRefresh(true);
}

void Widget::width(Dim width)
{
	if (width.isSet())
	{
		m_width = width;
		refresh();
	}
}

void Widget::height(Dim height)
{
	if (height.isSet())
	{
		m_height = height;
		refresh();
	}
}

void Widget::background(const Brush& bg)
{
	m_backgr = bg;
	refresh();
}

void Widget::constraints(const Constraints& c)
{
	m_constraints = c;
	refresh();
}

void Widget::margin(const Margin& m)
{
	m_margin = m;
	m_margin.fix();
	refresh();
}

void Widget::padding(const Padding& p)
{
	m_padding = p;
	m_padding.fix();
	refresh();
}

void Widget::minWidth(float val)
{
	m_constraints.minWidth(val);
	refresh();
}

void Widget::maxWidth(float val)
{
	m_constraints.maxWidth(val);
	refresh();
}

void Widget::minHeight(float val)
{
	m_constraints.minHeight(val);
	refresh();
}

void Widget::maxHeight(float val)
{
	m_constraints.maxHeight(val);
	refresh();
}

void Widget::borderBrush(const Brush& br)
{
	m_border = br;
	refresh();
}

void Widget::borderWidth(float width)
{
	if (width >= 0)
	{
		m_borderWidth = width;
		refresh();
	}
}

void Widget::cornerRadius(const CornerRadius& radius)
{
	m_cornerRadius = radius;
	refresh();
}

void Widget::horizontalAlign(HAlign align)
{
	m_halign = align;
	refresh();
}

void Widget::verticalAlign(VAlign align)
{
	m_valign = align;
	refresh();
}


void Widget::visibility(Visibility value)
{
	if (m_visibility == value) return;
	m_visibility = value;
	refresh();
}

const Color& Widget::disabledColor() const
{
	return Scheme::current().disabledColor;
}

const Color& Widget::focusedColor() const
{
	return Scheme::current().focusedColor;
}

const Color& Widget::hoveredColor() const
{
	return Scheme::current().hoveredColor;
}

void Widget::shadowColor(const Color& color)
{
	m_shadow = color;
	refresh();
}

void Widget::shadowSize(float size)
{
	if (size >= 0)
	{
		m_shadowSize = size;
		refresh();
	}
}

void Widget::shadowOffset(const Point& offset)
{
	m_shadowOffset = offset;
	refresh();
}


void Widget::renderPosition(const Point& leftTop)
{
	m_renderPos = leftTop;
}

void Widget::renderSize(const Size& size)
{
	if (m_renderSize != size)
	{
		m_renderSize = size;
		onResize();
	}
}

rc<Widget> Widget::child(size_t index)
{
	assert(false);
	throw std::out_of_range("Index is out of range.");
}

bool Widget::validateChildren()
{
	for (size_t i = 0; i < childCount(); i++)
	{
		auto w = child(i);
		if (!w->enabled() || w->collapsed() || w->hidden()) continue;

		if (!w->validate()) return false;
		
		if (!w->validateChildren())
			return false;
	}
	return true;
}

void Widget::toolTip(const std::string& text)
{
	m_toolTip = text;
}

const std::string& Widget::toolTip()
{
	return m_toolTip;
}

void Widget::enabled(bool enabled)
{
	if (m_enabled == enabled) return;
	m_enabled = enabled;
	refresh();

	for (size_t i = 0; i < childCount(); i++)
		child(i)->enabled(enabled);
}

bool Widget::enabled() const { 
	return m_enabled; 
}

inline Point Widget::parentToContentBox(const Point& parentPoint)
{
	return parentPoint - m_renderPos -
		m_margin.leftTop() -
		Point(m_borderWidth, m_borderWidth) -
		m_padding.leftTop();
}

bool Widget::isPointInBorderBox(const Point& parentPoint)
{
	Point bbPoint = parentPoint - m_renderPos - m_margin.leftTop();
	Size bb = calcBorderBox(m_renderSize);
	return bb.contains(bbPoint);
}

bool Widget::isPointInContentBox(const Point& parentPoint)
{
	Point cbp = parentToContentBox(parentPoint);
	Size cb = calcContentBox(m_renderSize);
	return cb.contains(cbp);
}

FindResult Widget::findWidgetAtPoint(const Point& point)
{
	m_bottomWidget = nullptr;

	if (!visible() || !enabled()) return FindResult();

	if (!isPointInBorderBox(point))
		return FindResult();

	Point outPoint;
	Point contentPoint = parentToContentBox(point);

    for (size_t i = 0; i < childCount(); i++)
	{
		FindResult res = child(i)->findWidgetAtPoint(contentPoint);
		if (res)
		{
			res.top()->setBottomWidget(this, contentPoint);
			return res;
		}
	}

	return FindResult(this, contentPoint);
}

rc<Widget> Widget::findWidget(std::function<bool(const rc<Widget>& widget)> filter)
{
	if (filter(this))
		return this;

    for (size_t i = 0; i < childCount(); i++)
	{
		auto childW = child(i);
		if (filter(childW))
			return childW;
		
		auto foundW = childW->findWidget(filter);
		if (foundW)
			return foundW;
	}
	
	return nullptr;
}

void Widget::needGlobalRefresh(bool val)
{
	g_needRefresh = val;
}

bool Widget::needGlobalRefresh()
{
	bool now = Widget::g_needRefresh;
	Widget::g_needRefresh = false;
	return now;
}

void Widget::onMouseDown(MouseEvent& e)
{
	if (e.button != MouseButton::Left) return;

	int ms = m_doubleClickTime.press(Globals::doubleClickTimeout());
	if (ms >= Globals::minDoubleClickTimeout() && ms < Globals::doubleClickTimeout())
	{
		Rect test(m_doubleClickPrev);
		test.inflate(2, 2);
		if (test.contains(e.localPos))
			onMouseDoubleClick(e);
	}
	else
		m_doubleClickPrev = e.localPos;
}

void Widget::render(Graphics& g)
{
	if (visible()) {

		Size box = renderSize();

		box = m_margin.deflate(box);  // margin

		if (!box.empty())
		{
			g.translate(m_margin.leftTop());

			drawDropShadow(g, box);
			drawBackground(g, box);

			box.deflate(m_borderWidth, m_borderWidth); // border
			box = m_padding.deflate(box); // padding

			if (!box.empty())
			{
				g.save();

				g.translate(m_borderWidth, m_borderWidth);
				g.translate(m_padding.leftTop());
				g.clip(Rect(box));
				renderContent(g, box);

				g.restore();
			}

			box = m_padding.inflate(box);
			box.inflate(m_borderWidth, m_borderWidth);
			drawBorder(g, box);

			g.translate(-m_margin.leftTop());
		}

		if (focused())
		{
			Rect borderBox(m_margin.leftTop(), m_margin.deflate(renderSize()));
			drawFocusFrame(g, borderBox, focusReason());
		}
	}
}

void Widget::renderTooltip(const std::string& text)
{
	if (getRoot())
		getRoot()->renderTooltip(this, text, true);
}

void Widget::drawDropShadow(Graphics& g, const Size& box)
{
	if (m_shadowSize <= 0) return;

	Paint p;
	p.createBoxGradient(m_shadowOffset, box, m_cornerRadius.max(), m_shadowSize,
		m_shadow, Color::Transparent);

	g.save();
	g.beginPath();
	g.roundRect(Rect(Point(-m_shadowSize + m_shadowOffset.x, -m_shadowSize + m_shadowOffset.y),
		Size(box.width + m_shadowSize * 2, box.height + m_shadowSize * 2)), m_cornerRadius);
	g.roundRect(Rect(box), m_cornerRadius);
	g.pathSolidity(Solidity::Hole);
	g.setFillPaint(p);
	g.fillPath();
	g.restore();
}

MouseState Widget::mouseState()
{
	if (getRoot()) return getRoot()->getMouseState();
	return MouseState();
}

void Widget::drawBackground(Graphics& g, const Size& box)
{
	if (!m_backgr.isSet()) return;

	Rect rect(box);

	if (m_borderWidth > 0.f)
		rect.deflate(m_borderWidth / 2.f, m_borderWidth / 2.f);

	m_backgr.applyAsFill(g, box);
	g.fillRoundRect(rect, m_cornerRadius);
}

void Widget::drawBorder(Graphics& g, const Size& box)
{
	if (!isBorderSet()) return;

	Rect rect(box);
	rect.deflate(m_borderWidth / 2.f, m_borderWidth / 2.f);

	m_border.applyAsStroke(g, box);
	g.setStrokeWidth(m_borderWidth);
	g.strokeRoundRect(rect, m_cornerRadius);
}

Size Widget::calcProjectedSize(const WSize& user, const Size& available)
{
	Size size;

	if (user.width.isExpand() || user.width.isWrapContent())
		size.width = available.width;
	else // fixed size
		size.width = user.width;

	if (user.height.isExpand() || user.height.isWrapContent())
		size.height = available.height;
	else // fixed size
		size.height = user.height;

	return size;
}

float calcSideSize(Dim userSet, float projectedSize, float contentSize, bool limitChild)
{
	float size = 0.f;

	if (userSet.isExpand())
		size = limitChild ? contentSize : projectedSize;
	else if (userSet.isWrapContent())
		size = contentSize;
	else // fixed size
		size = projectedSize;

	return size;
}

Size Widget::calcFinalSize(const WSize& user, const Size& projected, 
	const Size& content, const LayoutArgs& args)
{
	return { calcSideSize(user.width, projected.width, content.width, args.limitChildWidth),
		calcSideSize(user.height, projected.height, content.height, args.limitChildHeight) };
}

void Widget::drawFocusFrame(ui::Graphics& g, Rect& borderBox, FocusReason reason)
{
	if (reason != FocusReason::TabKey) return;

	float border = m_borderWidth > 0 ? m_borderWidth : 1;
	g.setStrokeWidth(border);
	g.setStrokeColor(focusedColor());
	if (m_borderWidth > 0)
		borderBox.deflate(border / 2.f, border / 2.f);
	else
		borderBox.inflate(border / 2.f, border / 2.f);
	g.strokeRoundRect(borderBox, m_cornerRadius);
}

void Widget::renderPopup(Graphics& g, const PopupArgs& args)
{
	if (args.windowSize.empty()) return;

	Size popupSize = args.popup->performLayout(g, LayoutArgs(args.windowSize), true);
	
	Point lt = LayoutTools::popupPosition(args.windowSize, 
				args.popupPos == Point::null ? args.parentRect : Rect(args.popupPos),
				popupSize);

	lt -= args.popup->margin().leftTop();
	if (lt.x < 0) lt.x = 0;

	args.popup->renderPosition(lt);

	g.translate(lt);
	args.popup->render(g);
	g.translate(-lt);
}

void Widget::showPopup(const rc<Widget>& popup, const Point& pos)
{
	if (getRoot()) 
		getRoot()->showPopup(this, popup, pos);
}

bool Widget::isPopupVisible() const
{
	if (getRoot()) return getRoot()->isPopupVisible(const_cast<Widget*>(this));
	return false;
}

void Widget::hidePopup()
{
	if (getRoot()) getRoot()->hidePopup();
}

Size Widget::windowSize()
{
	if (getRoot()) return getRoot()->size();
	return Size::null;
}

TextInfo& Widget::textInfo()
{
	if (getRoot()) return getRoot()->getTextInfo();
	throw ui_error("The widget is not loaded into the visual tree.");
}

Size Widget::performLayout(TextInfo& info, const LayoutArgs& args, bool clamp)
{
	raiseOnInit();
	beforeLayout();
	
	Size newSize = desiredSize(info, args);
	if (clamp) newSize.clamp(args.available);
	
	renderSize(newSize);

	afterLayout();
	
	return m_renderSize;
}

Size Widget::desiredSize(TextInfo& info, const LayoutArgs& args)
{
	if (args.available.empty()) return Size::null;

	// without margin
	Size boxSize = m_margin.deflate(args.available);

	// get estimated size depending on user-set size
	boxSize = calcProjectedSize(size(), boxSize);
	boxSize = m_constraints.clamp(boxSize);

	// minus border
	boxSize.deflate(m_borderWidth, m_borderWidth);

	// minus padding
	boxSize = m_padding.deflate(boxSize);

	// layout this widget content or child widgets
	Size contentSize = this->desiredContentSize(info, args.with(boxSize));

	// get final size
	boxSize = calcFinalSize(size(), boxSize, contentSize, args);

	// plus padding
	boxSize = m_padding.inflate(boxSize);

	// plus border
	boxSize.inflate(m_borderWidth, m_borderWidth);
	boxSize = m_constraints.clamp(boxSize);

	// plus margin
	boxSize = m_margin.inflate(boxSize);

	return boxSize;
}

void Widget::raiseOnInit()
{
    for (size_t i = 0; i < childCount(); i++)
		child(i)->raiseOnInit();

	if (!m_inited)
	{
		m_inited = true;
		onInit();
	}
}

inline inner::Root* Widget::getRoot() const
{
    return static_cast<inner::Root*>(appWindow());
}

void Widget::invokeOnUiThread(std::function<void()> func)
{
	if (getRoot())
		getRoot()->invokeOnUiThread(func);
}

Size Widget::contentSize()
{
	return calcContentBox(m_renderSize);
}

Size Widget::calcContentBox(const Size& renderSize)
{
	Size contentSize = m_margin.deflate(renderSize);
	contentSize.deflate(m_borderWidth, m_borderWidth);
	contentSize = m_padding.deflate(contentSize);
	return contentSize;
}

inline Size Widget::calcBorderBox(const Size& renderSize)
{
	return m_margin.deflate(renderSize);
}

Size Widget::getBorderBox()
{
	return calcBorderBox(m_renderSize);
}

Point Widget::getBorderBoxLeftTop(const Point& screenPoint)
{
	return screenPoint + m_margin.leftTop();
}

Point Widget::contentPosition()
{
	return m_renderPos + decorationOffset().leftTop();
}

Point Widget::borderPosition()
{
	return m_renderPos + m_margin.leftTop();
}

inline bool Widget::isBorderSet()
{
	return (m_borderWidth > 0.f);
}

Offset Widget::decorationOffset()
{
	return Offset(m_margin.left + m_borderWidth + m_padding.left,
		m_margin.top + m_borderWidth + m_padding.top,
		m_margin.right + m_borderWidth + m_padding.right,
		m_margin.bottom + m_borderWidth + m_padding.bottom);
}

FocusReason Widget::focusReason() const
{
	return getRoot() ? getRoot()->focusReason() : FocusReason::MouseClick;
}

bool Widget::containsWidget(const rc<Widget>& widget)
{
	if (this == widget) return true;

    for (size_t i = 0; i < childCount(); i++)
		if (child(i) == widget)
			return true;

	return false;
}

void Widget::startDrag(const MouseEvent& start)
{
	if (getRoot())
	{
		getRoot()->startDrag(this);
		m_startDrag = start;
	}
}

void Widget::dragMouseMove(const Point& screen, const ModKeys& keys)
{
	Size box = calcContentBox(m_renderSize);

	DragEvent drag;
	drag.modifiers = keys;
	drag.start = m_startDrag.localPos;

	drag.end.x = m_startDrag.localPos.x + (screen.x - m_startDrag.windowPos.x);
	drag.end.x = std::clamp(drag.end.x, 0.f, box.width);

	drag.end.y = m_startDrag.localPos.y + (screen.y - m_startDrag.windowPos.y);
	drag.end.y = std::clamp(drag.end.y, 0.f, box.height);

	drag.offsetX = screen.x - m_startDrag.windowPos.x;
	drag.offsetY = screen.y - m_startDrag.windowPos.y;

	onDragMove(drag);
}

IntervalHandle Widget::setInterval(int intervalMs, std::function<void()> intervalFunc)
{
	if (getRoot())
		return getRoot()->setInterval(intervalMs, intervalFunc);
	return IntervalHandle();
}

void Widget::setTimeout(int timeoutMs, std::function<void()> timeoutFunc)
{
	if (getRoot())
		getRoot()->setTimeout(timeoutMs, timeoutFunc);
}

rc<Widget> Widget::getBottomWidget(Point& contentPoint)
{
	contentPoint = m_bottomWidgetPoint; 
	return m_bottomWidget;
}

void Widget::setBottomWidget(const rc<Widget>& w, const Point& contentPoint)
{
	if (!m_bottomWidget)
	{
		m_bottomWidget = w;
		m_bottomWidgetPoint = contentPoint;
		return;
	}

	m_bottomWidget->setBottomWidget(w, contentPoint);
}

void Widget::resetBottomWidget()
{
	if (m_bottomWidget) {
		m_bottomWidget->resetBottomWidget();
		m_bottomWidget.reset();
	}
}

void Widget::focus()
{
	if (getRoot())
		getRoot()->setFocus(this);
}

bool Widget::focused() const
{
	if (getRoot())
		return getRoot()->isFocused(const_cast<Widget*>(this));
	return false;
}

void Widget::cursor(Cursor cursor)
{
	if (getRoot())
		getRoot()->setCursor(cursor);
}

int Widget::Chronometer::press(int msLimit)
{
	auto now = high_resolution_clock::now();

	if (is_running && 
		duration_cast<milliseconds>(now - start_time).count() > (long long)msLimit)
		is_running = false;

	if (!is_running)
	{
		start_time = now;
		is_running = true;
		return -1;
	}
	else
	{
		is_running = false;
		return (int)duration_cast<milliseconds>(now - start_time).count();
	}
}

void Widget::debugDrawMargin(Graphics& g, const Size& box)
{
	g.save();
	g.setShapeAntialias(false);
	g.setFillColor(Color::Red);
	g.beginPath();
	g.rect(Rect(box));
	g.translate(m_margin.leftTop());
	g.rect(m_margin.deflate(box));
	g.pathSolidity(Solidity::Hole);
	g.fillPath();
	g.restore();
}

void Widget::debugDrawPadding(Graphics& g, const Size& box)
{
	g.save();
	g.setShapeAntialias(false);
	g.setFillColor(Color::Green);
	g.beginPath();
	g.rect(Rect(box));
	g.translate(m_padding.leftTop());
	g.rect(m_padding.deflate(box));
	g.pathSolidity(Solidity::Hole);
	g.fillPath();
	g.restore();
}

rc<Widget> Widget::parent()
{
	if (!getRoot()) return nullptr;
	return getRoot()->getParent(this);
}

rc<Widget> Widget::getParent(const rc<Widget>& widget)
{
	if (this == widget) {
		return nullptr;
	}

    for (size_t i = 0; i < childCount(); i++)
	{
		auto childW = child(i);
		if (childW == widget)
			return this;

		auto foundW = childW->getParent(widget);
		if (foundW)
			return foundW;
	}

	return nullptr;
}

IntervalHandle::IntervalHandle(size_t id) : id(id) {}

IntervalHandle::IntervalHandle(IntervalHandle&& other) noexcept
{
	*this = std::move(other);
}

IntervalHandle& IntervalHandle::operator=(IntervalHandle&& other) noexcept
{
	if (other.id)
	{
		this->id = other.id;
		other.id = 0;
	}
	return *this;
}

void IntervalHandle::clear()
{
	if (id && appWindow()) 
		appWindow()->clearInterval(id);
}

IntervalHandle::~IntervalHandle()
{
	clear();
}

/////////////////////////////////////////////////////////////////////////
// FindResult

FindResult::FindResult(const rc<Widget>& topWidget, const Point& point)
{
	m_topWidget = topWidget;
	m_topPoint = point;
}

FindResult::~FindResult()
{
	if (m_topWidget)
		m_topWidget->resetBottomWidget();
}

bool FindResult::empty()
{
	return !m_topWidget;
}

rc<Widget> FindResult::top(Point& point)
{
	m_next = m_topWidget;
	point = m_topPoint;
	return m_topWidget;
}

rc<Widget> FindResult::top()
{
	Point p;
	return top(p);
}

const Point& FindResult::topPoint()
{
	return m_topPoint;
}

rc<Widget> FindResult::next(Point& point)
{
	if (m_next) 
		m_next = m_next->getBottomWidget(point);
	return m_next;
}

FindResult::operator bool()
{
	return m_topWidget;
}


}
