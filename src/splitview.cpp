// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/splitview.h>
#include "mix.h"

namespace ui
{

SplitView::SplitView(Orientation orientation)
{
	width(Dim::Expand);
	height(Dim::Expand);
	m_orientation = orientation;
	applyStyle(Theme::current().SplitView);
}

void SplitView::applyStyle(const SplitViewStyle& style)
{
	super::applyStyle(style);
	handleWidth(style.handleWidth);
	minPaneSize(style.minPaneSize);
	initMinSize();
}

void SplitView::setPane(rc<Widget>& dest, const rc<Widget>& src,  short pane, float defaultSize)
{
	if (src)
	{
		if (defaultSize > 0)
		{
			m_mainPane = pane;
			m_mainSize = defaultSize;
		}
		dest = src;
		if (active()) layoutAll();
		refresh();
	}
}

SplitView& SplitView::pane1(rc<Widget> pane, float defaultSize)
{
	setPane(m_pane1, pane, 1, defaultSize);
	return *this;
}

SplitView& SplitView::pane2(rc<Widget> pane, float defaultSize)
{
	setPane(m_pane2, pane, 2, defaultSize);
	return *this;
}

inline float SplitView::minimalSize()
{
	return m_minPaneSize * 2.f + m_handleWidth;
}

void SplitView::initMinSize()
{
	float minSize = minimalSize();
	if (isHorizontal())
		minWidth(std::max(minWidth(), 
			minSize + padding().horizontalSpace() + borderWidth() * 2.0f));
	else
		minHeight(std::max(minHeight(), 
			minSize + padding().verticalSpace() + borderWidth() * 2.0f));
}

inline float SplitView::calcRange()
{
	float minSize = minimalSize();
	return isHorizontal() ? 
		std::max(contentSize().width, minSize) :
		std::max(contentSize().height, minSize);
}

SplitView& SplitView::handleWidth(float width)
{
	if (width > 0)
	{
		m_handleWidth = width;
		initMinSize();
		refresh();
	}
	return *this;
}

Size SplitView::calcContentSize()
{
	if (isHorizontal())
		return Size(calcRange(), contentSize().height);
	else
		return Size(contentSize().width, calcRange());
}

void SplitView::layoutAll()
{
	updateHandlePos();

	Size contentSize = calcContentSize();
	Rect pane1, pane2;

	if (isHorizontal())
	{
		pane1.set(0, 0, m_handlePos, contentSize.height);
		pane2.set(m_handlePos + m_handleWidth, 0,
			contentSize.width - m_handlePos - m_handleWidth,
			contentSize.height);
	}
	else
	{
		pane1.set(0, 0, contentSize.width, m_handlePos);
		pane2.set(0, m_handlePos + m_handleWidth,
			contentSize.width,
			contentSize.height - m_handlePos - m_handleWidth);
	}

	m_handle = calcHandleRect();

	if (m_pane1)
	{
		m_pane1->performLayout(textInfo(), LayoutArgs(pane1.size()), true);
		m_pane1->renderPosition(pane1.leftTop());
	}

	if (m_pane2)
	{
		m_pane2->performLayout(textInfo(), LayoutArgs(pane2.size()), true);
		m_pane2->renderPosition(pane2.leftTop());
	}
}

Rect SplitView::calcHandleRect()
{
	Size content = contentSize();
	Rect handle;

	if (isHorizontal())
		handle.set(m_handlePos, 0, m_handleWidth, content.height);
	else
		handle.set(0, m_handlePos, content.width, m_handleWidth);

	return handle;
}

void SplitView::renderContent(ui::Graphics& g, const Size& contentSize)
{
	if (m_pane1 && m_pane1->visible())
	{
		Point lt = m_pane1->renderPosition();
		g.translate(lt);
		m_pane1->render(g);
		g.translate(-lt);
	}

	if (m_pane2 && m_pane2->visible())
	{
		Point lt = m_pane2->renderPosition();
		g.translate(lt);
		m_pane2->render(g);
		g.translate(-lt);
	}
}

void SplitView::updateHandlePos()
{
	float range = calcRange();

	if (m_handlePos < 0)
	{
		m_handlePos = std::min(m_minPaneSize, range / 2.f);
		return;
	}

	if (range > m_minPaneSize * 2.f + m_handleWidth)
		m_handlePos = std::clamp(m_handlePos, m_minPaneSize,
			range - m_minPaneSize - m_handleWidth);
	else
		m_handlePos = range / 2.f;
}

void SplitView::onMouseMove(MouseEvent& e)
{
	if (m_handle.contains(e.localPos))
	{
		e.setHandled();
		isHorizontal() ? cursor(Cursor::HResize) : cursor(Cursor::VResize);
	}
	else
		cursor(Cursor::Arrow);
}

void SplitView::onMouseDown(MouseEvent& e)
{
	if (m_handle.contains(e.localPos))
	{
		e.setHandled();
		m_startHandlePos = m_handlePos;
		startDrag(e);
	}
}

void SplitView::onDragMove(const DragEvent& e)
{
	if (isHorizontal())
		m_handlePos = m_startHandlePos + e.offsetX;
	else
		m_handlePos = m_startHandlePos + e.offsetY;

	if (m_mainPane == 1)
		m_mainSize = m_handlePos;
	else if (m_mainPane == 2)
		m_mainSize = calcRange() - m_handlePos - m_handleWidth;

	layoutAll();
	refresh();
}

void SplitView::onResize()
{
	if (m_handlePos < 0)
	{
		float range = calcRange();

		if (m_mainSize > 0)
		{
			float minSize = std::min(m_mainSize, range - m_minPaneSize - m_handleWidth);
			if (m_mainPane == 1)
				m_handlePos = minSize;
			else if (m_mainPane == 2)
				m_handlePos = range - m_mainSize;
		}
		else
		{
			m_handlePos = range / 2.f;
		}
	}
	else
	{
		float range = calcRange();

		if (m_mainSize > 0)
		{
			float minSize = std::min(m_mainSize, range - m_minPaneSize - m_handleWidth);
			if (m_mainPane == 1)
				m_handlePos = minSize;
			else if (m_mainPane == 2)
				m_handlePos = range - m_mainSize;
		}
	}

	layoutAll();
}

SplitView& SplitView::minPaneSize(float size)
{
	if (size >= 0)
	{
		m_minPaneSize = size;
		initMinSize();
		refresh();
	}
	return *this;
}

size_t SplitView::childCount() const
{
	size_t c = 0;
	if (m_pane1) c++;
	if (m_pane2) c++;
	return c;
}

rc<Widget> SplitView::child(size_t index)
{
	if (index == 0) return m_pane1;
	if (index == 1) return m_pane2;
	throw std::out_of_range("Index is out of range");
}

Size SplitView::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return args.available;
}

}