// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/text.h>
#include <appui/layout.h>
#include <appui/theme.h>
#include "mix.h"

using namespace std;

namespace ui
{

Point applyTextAlign(Graphics& g, const Size& box, HAlign halign, VAlign valign);

Text::Text(themed th)
{
	width(Dim::WrapContent);
	height(Dim::WrapContent);
	font(Font::Regular);
	textAlignLeft();
	textAlignTop();

	if (themed::yes == th)
		applyStyle(Theme::current().Text);
}

Text::Text(const Icon& icon) : Text()
{
	setBoundValue(icon.str());
	font(icon.font());
}

Text::Text(const std::string& text) : Text()
{
	setBoundValue(text);
}

Text::Text(const TextStyle& style) : Text(themed::no)
{
	applyStyle(style);
}

Text::Text(const std::string& text, const TextStyle& style) : Text(themed::no)
{
	setBoundValue(text);
	applyStyle(style);
}

Text::Text(const Icon& icon, const TextStyle& style) : Text(themed::no)
{
	setBoundValue(icon.str());
	font(icon.font());
	applyStyle(style);
}

void Text::onInit()
{
	super::onInit();
	initBinding();
}

void Text::onBoundValueChange()
{
	refresh();
}

void Text::applyStyle(const TextStyle& style)
{
	Widget::applyStyle(style);
	fontSize(style.fontSize);
	textColor(style.textColor);
	font(style.font);
}

Text& Text::text(const std::string& text)
{
	setBoundValue(text);
	refresh();
	return *this;
}

void Text::clear() {
	text("");
}

std::string Text::text()
{
	return getBoundValue();
}

Text& Text::font(const std::string& name)
{
	m_font = name;
	refresh();
	return *this;
}

Text& Text::fontSize(float size)
{
	m_fontSize = size;
	refresh();
	return *this;
}

Text& Text::textColor(Color color)
{
	m_fontColor = color;
	refresh();
	return *this;
}

Text& Text::textAlignLeft()
{
	setTextHAlign(HAlign::Left);
	return *this;
}

Text& Text::textAlignCenter()
{
	setTextHAlign(HAlign::Center);
	return *this;
}

Text& Text::textAlignRight()
{
	setTextHAlign(HAlign::Right);
	return *this;
}

Text& Text::textAlignTop()
{
	setTextVAlign(VAlign::Top);
	return *this;
}

Text& Text::textAlignVCenter()
{
	setTextVAlign(VAlign::Center);
	return *this;
}

Text& Text::textAlignBottom()
{
	setTextVAlign(VAlign::Bottom);
	return *this;
}

Size Text::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	std::string text = getFormatted();

	if (text.empty())
		return Size(0, m_fontSize);

	info.setFontName(m_font);
	info.setFontSize(m_fontSize);
	info.setTextAlign(HAlign::Left, VAlign::Top);

	if (m_singleLine)
	{
		return info.getTextSize(text);
	}	 

	return info.getTextBoxSize(text, args.available.width);
}

void Text::renderSingleLine(ui::Graphics& g, const Size& contentSize, 
	const Point& pos, const std::string& text)
{
	g.drawText(pos, text);
}

void Text::renderContent(ui::Graphics& g, const Size& contentSize)
{
	g.setFontName(m_font);
	g.setFontSize(m_fontSize);
	g.setFillColor(enabled() ? m_fontColor : m_fontColor.withOpacity(Scheme::current().disabledOpacity));
	Point p = applyTextAlign(g, contentSize, m_textHAlign, m_textVAlign);

	std::string text = getFormatted();

	if (m_singleLine)
	{
		renderSingleLine(g, contentSize, p, text);
	}
	else
	{
		if (m_textVAlign == VAlign::Top && (
			m_textHAlign == HAlign::Left ||
			m_textHAlign == HAlign::Center ||
			m_textHAlign == HAlign::Right))
		{
			g.drawTextBox(Point(0, 0), contentSize.width, text);
		}
		else
		{
			Size box = g.getTextBoxSize(text, contentSize.width);
			Point p = LayoutTools::alignBox(contentSize, box, m_textHAlign, m_textVAlign);
			g.setTextVAlign(VAlign::Top);
			g.drawTextBox(p, box.width, text);
		}
	}	
}


Text& Text::singleLine(bool val)
{
	m_singleLine = val;
	refresh();
	return *this;
}

void Text::setTextHAlign(HAlign align)
{
	m_textHAlign = align;
	refresh();
}

void Text::setTextVAlign(VAlign align)
{
	m_textVAlign = align;
	refresh();
}

Text& Text::format(std::function<std::string(TextValue& value)> formatFunc)
{
	m_formatFunc = formatFunc;
	refresh();
	return *this;
}

std::string Text::getFormatted() 
{
	if (m_formatFunc)
		return m_formatFunc(*this);
	return getBoundValue();
}

std::string Text::string(int decimalPlaces)
{
	return getBoundValue(decimalPlaces);
}

std::any Text::bound()
{
	return nativeValue();
}

Point applyTextAlign(Graphics& g, const Size& box, HAlign h, VAlign v)
{
	Point p;

	switch (h)
	{
	case HAlign::Left:
		p.x = 0;
		break;
	case HAlign::Center:
		p.x = box.width / 2.f;
		break;
	case HAlign::Right:
		p.x = box.width;
		break;
	}

	switch (v)
	{
	case VAlign::Top:
		p.y = 0;
		break;
	case VAlign::Center:
		p.y = box.height / 2.f;
		break;
	case VAlign::Bottom:
		p.y = box.height;
		break;
	}

	g.setTextAlign(h, v);

	return p;
}

Label::Label(themed th) : Text(th)
{
	singleLine(true);
}

Label::Label(const std::string& text) : Text(text)
{
	singleLine(true);
}

Label::Label(const TextStyle& style) : Text(style)
{
	singleLine(true);
}

Label::Label(const Icon& icon, const TextStyle& style) : Text(icon, style)
{
	singleLine(true);
}

Label::Label(const Icon& icon) : Text(icon)
{
	singleLine(true);
}

Label::Label(const std::string& text, const TextStyle& style) : Text(text, style)
{
	singleLine(true);
}

//////////////////////////////////////////////////////////////////////////////////////
// TextInfo
//////////////////////////////////////////////////////////////////////////////////////
TextDrawer::TextDrawer()
{}

void TextDrawer::applyStyle(const TextStyle& style)
{
	m_font = style.font;
	m_fontSize = style.fontSize;
	m_textColor = style.textColor;
}

Size TextDrawer::labelSize(TextInfo& info, const std::string& text)
{
	setFont(info);
	return info.getTextSize(text);
}

void TextDrawer::drawLabel(Graphics& g, const Point& p, const std::string& text)
{
	setFont(g);
	g.setFillColor(m_textColor);
	g.drawText(p, text);
}

TextDrawer& TextDrawer::align(HAlign hAlign, VAlign vAlign)
{
	this->m_hAlign = hAlign;
	this->m_vAlign = vAlign;
	return *this;
}

void TextDrawer::setFont(TextInfo& info)
{
	info.setFontName(m_font);
	info.setFontSize(m_fontSize);
	info.setTextAlign(m_hAlign, m_vAlign);
}

}
