// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/dialog.h>
#include <appui/appwindow.h>
#include <appui/spacer.h>
#include <appui/inner.h>
#include "mix.h"

namespace ui
{
Dialog::Dialog() : Dialog("") {}

Dialog::Dialog(const std::string& title) : Dialog(title, Theme::current().Dialog) {}

Dialog::Dialog(const std::string& title, const DialogStyle& style)
{
	setOrientation(Orientation::Vertical);
	applyStyle(style);
	m_title = new Text(title, style.title);
	m_title->width(Dim::Expand);

	m_closeBtn = new Button(Icons::Close);
	m_closeBtn->borderWidth(0);
	m_closeBtn->textColor(m_title->textColor());
	m_closeBtn->fontSize(m_title->fontSize());
	m_closeBtn->font(Font::Icons);
	m_closeBtn->background(Color::Transparent);
	m_closeBtn->hoveredBrush(m_title->textColor().withOpacity((float)Scheme::current().disabledOpacity));
	m_closeBtn->pressedBrush(Color::Transparent);
	m_closeBtn->padding(2);
	m_closeBtn->margin(Margin(0, 0, 2, 0));
	m_closeBtn->cornerRadius(style.cornerRadius);
	m_closeBtn->focusable(false);

	m_header = new Row();
	m_header->cornerRadius(CornerRadius(style.cornerRadius.topLeft, 
		style.cornerRadius.topRight, 0, 0));
	m_header->background(style.titleBackground);
	m_header->addChild(m_title);
	m_header->addChild(m_closeBtn);
	addChild(m_header);
}

Dialog& Dialog::content(const rc<Widget>& content)
{
	if (childCount() == 2)
		removeChild(1);
	addChild(content);
	refresh();
	return *this;
}

Dialog& Dialog::defaultButton(const rc<Button>& button)
{
	assert(button);
	m_defButton = button;
	m_defButton->applyStyle(m_defButtonStyle);
	return *this;
}

int Dialog::showModal()
{
	Window* wnd = appWindow();
	if (!wnd) return Dialog::Cancel;
	wnd->modalDialog(this);
	return m_result;
}

void Dialog::show(std::function<void()> handler)
{
	Window* wnd = appWindow();
	if (!wnd) return;
	wnd->modalDialog(this, [this, &handler] { handler(); });
}

void Dialog::pollEvents()
{
	Window* wnd = appWindow();
	if (!wnd) return;
	wnd->pollEvents();
}

Dialog& Dialog::showCloseButton(bool show)
{
	m_showClose = show;
	return *this;
}

Dialog& Dialog::showTitle(bool show)
{
	m_header->visibility(show ? Visibility::Visible : Visibility::Collapsed);
	return *this;
}

void Dialog::result(int code)
{
	m_result = code;
}

void Dialog::close()
{
	m_canClose = true;
	refresh();
}

void Dialog::applyStyle(const DialogStyle& style)
{
	super::applyStyle(style);
	m_defButtonStyle = style.defaultButton;
}

void Dialog::onInit()
{
	super::onInit();

	m_closeBtn->onClick([this]() {
		closeClicked();
		});

	if (!m_showClose)
		m_closeBtn->visibility(Visibility::Collapsed);
}

void Dialog::closeClicked()
{
	if (onClosing())
	{
		close();
	}
}

inline Rect renderRect(const rc<Widget>& w)
{
	return Rect(w->renderPosition(), w->renderSize());
}

void Dialog::onKeyDown(KeyEvent& e)
{
	if (e.key == Key::Escape)
	{
		e.setHandled();
		closeClicked();
	}
	else if (e.key == Key::Enter && m_defButton)
	{
		m_defButton->onKeyDown(e);
	}
}

void Dialog::onMouseDown(MouseEvent& e)
{
	e.setHandled();

	if (e.button != MouseButton::Left) return;

	if (m_header && renderRect(m_header).contains(e.localPos))
	{
		startDrag(e);
		m_dragStart = e.windowPos;
		m_posStart = renderPosition();
	}
}

void Dialog::onDragMove(const DragEvent& e)
{
	Point winPos = m_dragStart;
	winPos.move(e.offsetX, e.offsetY);

	if (windowSize().contains(winPos))
	{
		renderPosition(m_posStart + Point(e.offsetX, e.offsetY));
		refresh();
	}
}

void Dialog::accept()
{
	result(Dialog::Ok);
	close();
}

void Dialog::cancel()
{
	result(Dialog::Cancel);
	close();
}

}