// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <array>
#include <appui/textedit.h>
#include <appui/system.h>
#include <appui/utf.h>
#define STB_TEXTEDIT_CHARTYPE		char32_t
#define STB_TEXTEDIT_STRING			TextEdit
#define STB_TEXTEDIT_KEYTYPE		uint32_t
#define KEYDOWN_BIT					0x80000000
#define STB_TEXTEDIT_K_SHIFT		0x40000000
#define STB_TEXTEDIT_K_CONTROL		0x20000000
#define STB_TEXTEDIT_UNDOSTATECOUNT   100
#define STB_TEXTEDIT_UNDOCHARCOUNT   200
#include "stb_textedit.h"
#include "mix.h"

const float CURSOR_WIDTH = 1;

using namespace std;

namespace ui
{
using namespace inner;

float getCharWidth(ui::TextInfo& ti, char32_t ch);

void TextEdit::construct(const TextEditStyle& style)
{
    width(Dim::WrapContent);
    height(Dim::WrapContent);
    textInit();
    applyStyle(style);
}

TextEdit::TextEdit()
{
    construct(Theme::current().TextEdit);
}

TextEdit::TextEdit(const std::string& text)
{
    construct(Theme::current().TextEdit);
    this->text(text);
}

TextEdit::TextEdit(const TextEditStyle& style)
{
    construct(style);
}

TextEdit& TextEdit::selectedColor(const Color& color)
{
    m_selectedColor = color;
    refresh();
    return *this;
}

TextEdit& TextEdit::font(const std::string& fontName)
{
    if (m_font == fontName) return *this;
    m_font = fontName;
    updateTextLayout();
    refresh();
    return *this;
}

TextEdit& TextEdit::fontSize(float size)
{
    if (size > 0 && size != m_fontSize)
    {
        m_fontSize = size;
        updateTextLayout();
        refresh();
    }
    return *this;
}

TextEdit& TextEdit::textColor(const Color& color)
{
    m_textColor = color;
    refresh();
    return *this;
}

TextEdit& TextEdit::cursorColor(const Color& color)
{
    m_cursorColor = color;
    refresh();
    return *this;
}

TextEdit& TextEdit::text(const std::string& value)
{
    if (text() != value)
    {
        if (needValidate())
        {
            ValidationResult res = m_validator->validate(value);
            if (res)
                setTextProg(value);
            else if (res.hasDefaultValue())
             setTextProg(res.defaultValue());
        }
        else
            setTextProg(value);
        
        refresh();
    }
    return *this;
}

void TextEdit::setTextProg(const std::string& text) {
    textSet(text);
    if (isBoundToValue()) {
        setBoundValue(text);
    }
}

TextEdit& TextEdit::hint(const std::string& hint)
{
    m_hint = hint;
    return *this;
}

TextEdit& TextEdit::showFocus(bool value)
{
    m_showFocusFrame = value;
    return *this;
}

TextEdit& TextEdit::validator(const std::shared_ptr<Validator>& validator)
{
    m_isBindingValidator = false;
    m_validator = validator;
    return *this;
}

bool TextEdit::validate()
{
    return validateVisual(Validate::SetDefValue);
}

bool TextEdit::empty() const
{
    return textIsEmpty();
}

void TextEdit::clear()
{
    text("");
}

std::string TextEdit::text()
{
    return textGet();
}

TextEdit& TextEdit::onChange(std::function<void(const std::string& value)> func)
{
    m_onChange = func;
    return *this;
}

TextEdit& TextEdit::onSubmit(std::function<void(const std::string& text)> func)
{
    m_onSubmit = func;
    return *this;
}

void TextEdit::onInit()
{
    super::onInit();
    updateTextLayout();
    initBinding();
}

void TextEdit::onBoundToValue(const Binding::TypeInfo& info)
{
    if (m_validator) return;

    ASSERT(!m_isBindingValidator);

    switch (info.type)
    {
    case Binding::Type::Float:
        m_validator = make_shared<DoubleValidator>(numeric_limits<float>::min(),
                                                   numeric_limits<float>::max());
        m_isBindingValidator = true;
        break;
    case Binding::Type::Double:
        m_validator = make_shared<DoubleValidator>(numeric_limits<double>::min(),
                                                   numeric_limits<double>::max());
        m_isBindingValidator = true;
        break;
    case Binding::Type::Int:
    case Binding::Type::UInt:
        m_validator = make_shared<IntValidator>(info.min, info.max);
        m_isBindingValidator = true;
        break;
    default: break;
    }
}

void TextEdit::onUnbound()
{
    if (m_isBindingValidator)
    {
        m_validator.reset();
        m_isBindingValidator = false;
    }
}

void TextEdit::onBoundValueChange()
{
    string text = getBoundValue();

    if (validateSilent(text, Validate::NoDefValue))
        textSet(text);
}

void TextEdit::render(Graphics& g)
{
    if (enabled())
    {
        if (m_isHover || focused())
        {
            Brush brush = borderBrush();
            borderBrush(focused() ? focusedColor() : hoveredColor());
            renderEnabled(g);
            borderBrush(brush);
        }
        else
            renderEnabled(g);
    }
    else
    {
        renderErrorBackground(g, disabledColor());
    }
}

void TextEdit::renderErrorBackground(Graphics& g, const Color& color)
{
    Brush old = background();
    background(color);
    super::render(g);
    background(old);
}

void TextEdit::renderEnabled(Graphics& g)
{
    if (m_hasValidationError)
    {
        renderErrorBackground(g, Scheme::current().errorColor);

        if (!m_validator->error().empty() && m_isHover)
            renderTooltip(m_validator->error());
    }
    else
        super::render(g);
}

void TextEdit::setTextInfo(TextInfo& ti)
{
    ti.setFontName(m_font);
    ti.setFontSize(m_fontSize);
    ti.setTextAlign(HAlign::Left, VAlign::Top);
}

void TextEdit::renderContent(Graphics& g, const Size& contentSize)
{
    g.translate(CURSOR_WIDTH, 0);

    _renderContent(g,
                   Size(contentSize.width - CURSOR_WIDTH * 2.f, contentSize.height));

    g.translate(-CURSOR_WIDTH, 0);
}

void TextEdit::_renderContent(Graphics& g, const Size& contentSize)
{
    const bool isActive = focused() && enabled();

    setTextInfo(g);

    TextView view = getTextView(contentSize.width);

    // SELECTION
    if ((isActive || drawSelectionAlways()) && textIsSelected())
    {
        float selStartX = m_textCursorPos[textSelStart()] - m_viewOffset;
        float selEndX = m_textCursorPos[textSelEnd()] - m_viewOffset;

        if (selStartX > selEndX)
            std::swap(selStartX, selEndX);

        g.setFillColor(m_selectedColor);
        g.fillRect(Rect(selStartX, 0, selEndX - selStartX, m_fontSize));
    }

    // TEXT
    Point textPos(view.textX, 0);

    if (isActive)
    {
        g.drawText(textPos, view.text, m_textColor);
    }
    else if (enabled())
    {
        g.drawText(textPos,
                   !view.text.empty() ? view.text : m_hint,
                   !view.text.empty() ? m_textColor : m_textColor.withOpacity(0.5f));
    }
    else
    {
        g.drawText(textPos,
                   !view.text.empty() ? view.text : m_hint,
                   m_textColor.withOpacity((float)Scheme::current().disabledOpacity));
    }

    // CURSOR
    if (isActive && m_cursorVisible)
    {
        g.setStrokeColor(m_cursorColor);
        g.setStrokeWidth(CURSOR_WIDTH);
        g.strokeLine(Point(view.cursorX, 0), Point(view.cursorX, m_fontSize));
    }
}

void TextEdit::raiseOnUserChange()
{
    if (!active()) return;
    LOCK_CALL(m_eventCall);

    if (m_hasValidationError && !validateVisual(Validate::NoDefValue))
        return;
    else if (!validateSilent(Validate::NoDefValue))
        return;

    if (isBoundToValue()) {
        if (setBoundValue(text()) && m_onChange)
            m_onChange(text());
    }
    else if (m_onChange)
        m_onChange(text());
}

bool TextEdit::submitAndNotify()
{
    LOCK_CALL_(m_eventCall, false);

    if (validate())
    {
        if (isBoundToValue())
            setBoundValue(text());

        if (m_onSubmit)
            m_onSubmit(text());

        return true;
    }

    return false;
}

Size TextEdit::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
    if (empty())
        return Size(m_fontSize*2, m_fontSize);

    setTextInfo(info);

    Size result = info.getTextSize(textGet());

    result.inflate(CURSOR_WIDTH * 2.f, 0);

    result.width = desiredWidth(result.width, args.available.width);

    return result;
}

float TextEdit::desiredWidth(float calculatedWidth, float availableWidth)
{
    return calculatedWidth > availableWidth ? availableWidth : calculatedWidth;
}

TextEdit& TextEdit::readOnly(bool value)
{
    m_isReadOnly = value;
    return *this;
}

bool TextEdit::readOnly()
{
    return m_isReadOnly;
}

bool TextEdit::onKeyPress(uint32_t codePoint)
{
    if (readOnly()) return false;

    if (needValidate() &&
        !m_validator->filter((char32_t)codePoint))
        return false;

    textKeyPress(codePoint);
    showCursor();
    refresh();
    return true;
}

void TextEdit::onKeyDown(KeyEvent& e)
{
    if (readOnly()) return;

    showCursor();

    bool ctrl = e.modifiers.Control || e.modifiers.Command;

    if (e.key == Key::C && ctrl)
    {
        e.setHandled();
        textCopy();
    }
    if (e.key == Key::A && ctrl)
    {
        e.setHandled();
        textSelectAll();
        refresh();
    }
    else if (e.key == Key::X && ctrl)
    {
        e.setHandled();
        textCut();
        refresh();
    }
    else if (e.key == Key::V && ctrl)
    {
        e.setHandled();
        textPaste();
        refresh();
    }
    else if (e.key == Key::Enter)
    {
        if (!submitAndNotify())
            e.setHandled(); // mark as handled to stop propagation to dialog default button.
    }
    else
    {
        textKeyDown(e);
        refresh();
    }
}

void TextEdit::onMouseDown(MouseEvent& e)
{
    super::onMouseDown(e);
    if (e.handled()) return;

    if (readOnly()) return;
    if (e.button != MouseButton::Left) return;

    if (focused())
    {
        textClick(e.localPos.x + m_viewOffset, e.localPos.y);
        startDrag(e);
        m_startDragPosX = renderPosition().x;
        showCursor();
        refresh();
    }
}

void TextEdit::onDragMove(const DragEvent& e)
{
    if (readOnly()) return;

    if (focused() && e.offsetX != 0)
    {
        // if edit X position has been changed after start drag
        float offsetX = e.offsetX + (m_startDragPosX - renderPosition().x);

        if (textDrag(e.start.x + m_viewOffset + offsetX, e.end.y))
        {
            showCursor();
            refresh();
        }
    }
}

void TextEdit::onMouseDoubleClick(MouseEvent& e)
{
    if (readOnly()) return;
    if (e.button != MouseButton::Left) return;

    if (focused() && textDblClick(e.localPos.x + m_viewOffset, e.localPos.y))
    {
        showCursor();
        refresh();
        e.setHandled();
    }
}

void TextEdit::onMouseEnter()
{
    if (readOnly()) return;

    cursor(Cursor::IBeam);
    m_isHover = true;
    refresh();
}

void TextEdit::onMouseLeave()
{
    if (readOnly()) return;

    cursor(Cursor::Arrow);

    if (m_isHover)
    {
        m_isHover = false;
        refresh();
    }
}

bool TextEdit::isFocusable(FocusReason reason) const
{
    return !m_isReadOnly;
}

void TextEdit::onGotFocus()
{
    if (readOnly()) return;
    startCursorBlink();
    refresh();
}

void TextEdit::onLostFocus()
{
    if (readOnly()) return;

    validate();
    refresh();
    stopCursorBlink();
}

void TextEdit::applyStyle(const TextEditStyle& style)
{
    super::applyStyle(style);
    cursorColor(style.cursorColor);
    fontSize(style.fontSize);
    textColor(style.textColor);
    selectedColor(style.selectedColor);
    font(style.font);
}

// |------------textWidth with cursor positions-----------------|
//           ^cursorX
// |-viewOffset-|----viewWidth----|

TextEdit::TextView TextEdit::getTextView(float viewWidth)
{
    TextView view;
    if (textIsEmpty()) return view;

    ASSERT_INDEX((size_t)textCursor(), m_textCursorPos.size());

    float textCursorX = m_textCursorPos[textCursor()];

    // calc offset to view
    if (viewWidth >= m_textWidth) // text is fully inside the view
        m_viewOffset = 0.f;
    else if (m_viewOffset + viewWidth > m_textWidth) // blank space at end of view
        m_viewOffset -= (m_viewOffset + viewWidth) - m_textWidth;

    ASSERT(m_viewOffset >= 0);

    if (textCursorX > m_viewOffset + viewWidth) // cursor at right of view
        m_viewOffset += textCursorX - (m_viewOffset + viewWidth);
    else if (textCursorX < m_viewOffset) // cursor at left of view
        m_viewOffset -= m_viewOffset - textCursorX;

    ASSERT(m_viewOffset >= 0);

    view.cursorX = textCursorX - m_viewOffset;

    // calc view text ranges
    size_t start = 0, end = 0;

    for (size_t i = 0; i < m_textCursorPos.size(); i++)
    {
        if (m_viewOffset >= m_textCursorPos[i])
        {
            start = i;
            view.textX = m_textCursorPos[i] - m_viewOffset;
        }

        if (m_viewOffset + viewWidth >= m_textCursorPos[i])
        {
            end = i;
            if (m_textCursorPos.size() - end > 0) end++;
        }
    }

    ASSERT(end > start);

    if (end > start) {
        if (m_isPassword)
            view.text = string(end-start-1, '*');
        else
            view.text = textGet((int)start, (int)end);
    }

    return view;
}

void TextEdit::updateTextLayout()
{
    m_textWidth = 0.f;
    m_textCursorPos.resize(textLength() + 1);
    m_textCursorPos[0] = 0.f;

    if (!active() || textIsEmpty()) return;

    TextInfo& ti = textInfo();
    setTextInfo(ti);

    for (size_t i = 0; i < m_textCursorPos.size() - 1; i++)
    {
        float charWidth = getCharWidth(ti, m_isPassword ? '*' : textChar((int)i));
        m_textCursorPos[i + 1] = m_textCursorPos[i] + charWidth;
        m_textWidth += charWidth;
    }
}

void TextEdit::startCursorBlink()
{
    stopCursorBlink();
    m_cursorVisible = true;
    m_interval = setInterval(600,
                             [this]() {
                                 m_cursorVisible = !m_cursorVisible;
                                 refresh();
                             });
}

void TextEdit::stopCursorBlink()
{
    m_interval.clear();
}

void TextEdit::selectAll()
{
    textSelectAll();
    refresh();
}

////////////////////////////////////////////////////////////////////////////////////
// text buffer
////////////////////////////////////////////////////////////////////////////////////
using ste = STB_TexteditState;

void layout_func(void* r, STB_TEXTEDIT_STRING* edit, int start_i)
{
    StbTexteditRow* row = (StbTexteditRow*)r;
    Size textSize = edit->textSize();
    row->num_chars = edit->textLength();
    row->x0 = 0.f;
    row->x1 = textSize.width; // need to account for actual size of characters
    row->baseline_y_delta = textSize.height;
    row->ymin = 0.f;
    row->ymax = textSize.height;
}

int delete_chars(STB_TEXTEDIT_STRING* edit, int pos, int num)
{
    return edit->textErase(pos, num) ? 1 : 0;
}

int insert_chars(STB_TEXTEDIT_STRING* edit, int pos, STB_TEXTEDIT_CHARTYPE* newtext, int num)
{
    return edit->textInsert(pos, newtext, num) ? 1 : 0;
}

float get_width(STB_TEXTEDIT_STRING* edit, int start, int i)
{
    return edit->textGetWidth(start, i);
}

#define STB_TEXTEDIT_STRINGLEN(tc)     ((tc)->textLength())
#define STB_TEXTEDIT_LAYOUTROW         layout_func
#define STB_TEXTEDIT_GETWIDTH			get_width
#define STB_TEXTEDIT_KEYTOTEXT(key)    (((key) & KEYDOWN_BIT) ? 0 : (key))
#define STB_TEXTEDIT_GETCHAR(tc,i)     ((tc)->textChar(i))
#define STB_TEXTEDIT_NEWLINE           '\n'
#define STB_TEXTEDIT_IS_SPACE(ch)      isspace(ch)
#define STB_TEXTEDIT_DELETECHARS       delete_chars
#define STB_TEXTEDIT_INSERTCHARS       insert_chars

#define STB_TEXTEDIT_K_LEFT            (KEYDOWN_BIT | (uint32_t)Key::Left) 
#define STB_TEXTEDIT_K_RIGHT           (KEYDOWN_BIT | (uint32_t)Key::Right)
#define STB_TEXTEDIT_K_UP              (0)
#define STB_TEXTEDIT_K_DOWN            (1)
#define STB_TEXTEDIT_K_LINESTART       (KEYDOWN_BIT | (uint32_t)Key::Home)
#define STB_TEXTEDIT_K_LINEEND         (KEYDOWN_BIT | (uint32_t)Key::End)
#define STB_TEXTEDIT_K_TEXTSTART       (2)
#define STB_TEXTEDIT_K_TEXTEND         (3)
#define STB_TEXTEDIT_K_DELETE          (KEYDOWN_BIT | (uint32_t)Key::Delete)
#define STB_TEXTEDIT_K_BACKSPACE       (KEYDOWN_BIT | (uint32_t)Key::Backspace)
#define STB_TEXTEDIT_K_UNDO            (KEYDOWN_BIT | STB_TEXTEDIT_K_CONTROL | (uint32_t)Key::Z)
#define STB_TEXTEDIT_K_REDO            (KEYDOWN_BIT | STB_TEXTEDIT_K_CONTROL | (uint32_t)Key::Y)
#define STB_TEXTEDIT_K_INSERT          (KEYDOWN_BIT | (uint32_t)Key::Insert)
#define STB_TEXTEDIT_K_WORDLEFT        (STB_TEXTEDIT_K_LEFT  | STB_TEXTEDIT_K_CONTROL)
#define STB_TEXTEDIT_K_WORDRIGHT       (STB_TEXTEDIT_K_RIGHT | STB_TEXTEDIT_K_CONTROL)
#define STB_TEXTEDIT_K_PGUP            (4)
#define STB_TEXTEDIT_K_PGDOWN          (5)

#define STB_TEXTEDIT_IMPLEMENTATION
#include "stb_textedit.h"

void TextEdit::textInit(bool singleLine)
{
    m_viewOffset = 0;
    updateTextLayout();
    stb_textedit_initialize_state((ste*)m_state, singleLine);
}

void TextEdit::textClick(float x, float y)
{
    stb_textedit_click(this, (ste*)m_state, x, y);
}

inline bool isWhitespace(char32_t c) {
    return utf::is_whitespace(c) || std::ispunct((int)c);
}

bool TextEdit::textDblClick(float x, float y)
{
    if (textIsEmpty()) return false;

    textClick(x, y);
    int cursor = textCursor();
    if (cursor <= 0) return false;
    cursor--;

    int start = cursor, end = cursor;
    for (int i = cursor; i < textLength(); i++) {
        if (!isWhitespace(m_text[i]))
            end++;
        else break;
    }
    for (int i = cursor-1; i >= 0; i--) {
        if (!isWhitespace(m_text[i]))
            start--;
        else break;
    }
    if (start != end) {
        textSelect(start, end);
        return true;
    }

    return false;
}

bool TextEdit::textDrag(float x, float y)
{
    int cursor = textCursor();
    stb_textedit_drag(this, (ste*)m_state, x, y);
    return cursor != textCursor();
}

void TextEdit::textCut()
{
    if (m_isPassword) return;

    textCopy();
    stb_textedit_cut(this, (ste*)m_state);
}

void TextEdit::textCopy()
{
    if (m_isPassword) return;

    if (textIsSelected())
    {
        int start = textSelStart(), end = textSelEnd();
        if (start > end) std::swap(start, end);

        setClipboard(utf::to_utf8(m_text.substr(start, end - start)));
    }
}

void TextEdit::textSelectAll()
{
    if (textIsEmpty() || m_isPassword) return;

    ste* state = (ste*)m_state;
    state->select_start = 0;
    state->select_end = textLength();
}

void TextEdit::textUnselect() {
    ste* state = (ste*)m_state;
    state->select_start = state->select_end = state->cursor;
}

void TextEdit::textSelect(int start, int end)
{
    ASSERT(start >=0 && end >=0 && end > start);
    if (textIsEmpty()) return;

    ste* state = (ste*)m_state;
    state->select_start = start;
    state->select_end = end;
}

void TextEdit::textPaste()
{
    string text = getClipboard();
    if (!text.empty())
    {
        u32string paste = utf::to_u32string(text);

        if (needValidate())
            for (auto& c : paste)
                if (!m_validator->filter(c)) return;

        stb_textedit_paste(this, (ste*)m_state, paste.data(), (int)paste.length());
    }
}

void TextEdit::textKeyPress(uint32_t codePoint)
{
    stb_textedit_key(this, (ste*)m_state, codePoint);
}

constexpr array<uint32_t, 7> reserved = { STB_TEXTEDIT_K_LINESTART,
                                          STB_TEXTEDIT_K_LINEEND, STB_TEXTEDIT_K_UNDO, STB_TEXTEDIT_K_REDO, STB_TEXTEDIT_K_INSERT,
                                          STB_TEXTEDIT_K_WORDLEFT, STB_TEXTEDIT_K_WORDRIGHT };

void TextEdit::textKeyDown(KeyEvent& e)
{
    uint32_t key = KEYDOWN_BIT | (uint32_t)e.key;

    if (count(reserved.begin(), reserved.end(), key) > 0)
        e.setHandled();

    if (e.modifiers.Shift)
        key |= STB_TEXTEDIT_K_SHIFT;
    if (e.modifiers.Control || e.modifiers.Command)
        key |= STB_TEXTEDIT_K_CONTROL;

    int cursor = textCursor();
    int length = textLength();

    stb_textedit_key(this, (ste*)m_state, key);

    if (cursor != textCursor() || length != textLength())
        e.setHandled();
}

std::string TextEdit::textGet()
{
    return utf::to_utf8(m_text);
}

std::string TextEdit::textGet(int start, int end)
{
    ASSERT(end >= start);
    return utf::to_utf8(m_text.substr(start, end - start));
}

bool TextEdit::textIsEmpty() const
{
    return m_text.empty();
}

void TextEdit::textAppend(const std::string& str)
{
    if (str.empty()) return;
    m_text.append(utf::to_u32string(str));
    updateTextLayout();
    raiseOnUserChange();
}

bool TextEdit::textErase(int pos, int count)
{
    if (count == 0) return false;
    m_text.erase((size_t)pos, (size_t)count);
    updateTextLayout();
    raiseOnUserChange();
    return true;
}

bool TextEdit::textInsert(int pos, char32_t* chars, int count)
{
    if (count == 0) return false;
    m_text.insert((size_t)pos, chars, (size_t)count);
    updateTextLayout();
    raiseOnUserChange();
    return true;
}

bool TextEdit::validateVisual(Validate option)
{
    if (!needValidate())
        return true;

    const bool hadError = m_hasValidationError;

    m_hasValidationError = false;

    m_hasValidationError = !validateSilent(option);
    if (!m_hasValidationError)
    {
        if (hadError) refresh();
        return true;
    }

    if (!hadError) refresh();
    return false;
}

bool TextEdit::validateSilent(Validate option)
{
    if (!needValidate())
        return true;

    return validateSilent(utf::to_utf8(m_text), option);
}

bool TextEdit::validateSilent(const string& utf8, Validate option)
{
    if (!needValidate())
        return true;

    ValidationResult res = m_validator->validate(utf8);
    if (res) return true;

    if (option == Validate::SetDefValue && res.hasDefaultValue())
    {
        textSet(res.defaultValue());
        textCursorEnd();
        refresh();
        raiseOnUserChange();
        return true;
    }

    return false;
}

void TextEdit::textSet(const std::string& str)
{
    m_text = utf::to_u32string(str);
    textInit();
}

Size TextEdit::textSize()
{
    TextInfo& ti = textInfo();
    setTextInfo(ti);
    return ti.getTextSize(textGet());
}

float TextEdit::textGetWidth(int start, int index)
{
    if (active())
    {
        TextInfo& ti = textInfo();
        setTextInfo(ti);
        return getCharWidth(ti, m_isPassword ? '*' : m_text[start + index]);
    }

    return 0;
}

int TextEdit::textLength() const
{
    return (int)m_text.length();
}

char32_t TextEdit::textChar(int i)
{
    return m_text.at(i);
}

int TextEdit::textCursor() const
{
    return ((ste*)m_state)->cursor;
}

void TextEdit::textSetCursor(int cursor)
{
    ASSERT_INDEX(cursor, textLength() + 1);
    ((ste*)m_state)->cursor = cursor;
}

int TextEdit::textSelStart()
{
    return ((ste*)m_state)->select_start;
}

int TextEdit::textSelEnd()
{
    return ((ste*)m_state)->select_end;
}

void TextEdit::textCursorStart()
{
    stb_textedit_key(this, (ste*)m_state, STB_TEXTEDIT_K_LINESTART);
}

void TextEdit::textCursorEnd()
{
    stb_textedit_key(this, (ste*)m_state, STB_TEXTEDIT_K_LINEEND);
}

bool TextEdit::textIsSelected()
{
    return textSelStart() != textSelEnd();
}

bool TextEdit::textIsAllSelected()
{
    return (textSelEnd() - textSelStart()) == textLength();
}

float getCharWidth(ui::TextInfo& ti, char32_t ch)
{
    char32_t wstr[] = { ch, ' ', '\0' };
    string str = utf::to_utf8(wstr);

    GlyphPos glyph[2];
    if (ti.getTextGlyphPos(Point(), str, glyph, 2) > 0)
        return glyph[1].logX;

    return 0;
}

void TextEdit::moveCursorToEnd()
{
    textCursorEnd();
    refresh();
}

TextEdit& TextEdit::password()
{
    m_isPassword = true;
    return *this;
}

bool TextEdit::whitespace() const
{
    if (empty()) return true;    
    for (char32_t ch : m_text) if (!ui::isWhitespace(ch)) return false;
    return true;
}


//////////////////////////////////////////////////////////////////////////////////////
// MTextEdit
//////////////////////////////////////////////////////////////////////////////////////
template <class F>
void split_lines(const std::string& s, F&& f);

void MTextEdit::construct(const TextEditStyle& style)
{
    width(Dim::WrapContent);
    height(Dim::WrapContent);
    applyStyle(style);
    setText("");
}

MTextEdit::MTextEdit()
{
    construct(Theme::current().TextEdit);
}

MTextEdit::MTextEdit(const TextEditStyle& style)
{
    construct(style);
}

void MTextEdit::onInit()
{
    super::onInit();
    bindable::initBinding();

    if (m_lines.empty()) {
        addLine("");
        select(0);
    }

    if (focused() && hasSelected())
        getSelected()->focus();

    for (auto& edit : m_lines) {
        edit->setMultiEdit(this);
        edit->onChange(std::bind(&MTextEdit::onLineChange, this));
    }

    readOnly(m_isReadOnly);
}

void MTextEdit::onLineChange() {
    if (m_isReadOnly) return;

    checkAllSelectedOnChange();

    // update the list
    const size_t sel = selected();
    forceItemsChanged(true);
    select(sel);

    updateBoundAndNotify();
}

void MTextEdit::raiseOnChange() {
    if (!active()) return;
    if (!m_onChange) return;

    LOCK_CALL(m_eventCall);
    m_onChange(*this);
}

void MTextEdit::fireTextSubmit() {
    if (empty()) return;

    if (m_onSubmit)
        m_onSubmit(*this);
}

void MTextEdit::onBoundValueChange()
{
    setText(bindable::getBoundValue());
}

MTextEdit& MTextEdit::text(const std::string& text)
{
    if (bindable::isBoundToValue())
        bindable::setBoundValue(text);
    setText(text);
    return *this;
}

void MTextEdit::updateBoundValue()
{
    if (bindable::isBoundToValue())
        bindable::setBoundValue(text());
}

std::string MTextEdit::text() const
{
    ostringstream out;
    try {
        assert(!m_lines.empty());
        for (size_t i = 0; i < m_lines.size() - 1; i++)
            out << m_lines[i]->text() << endl;
        out << m_lines.back()->text();
        return out.str();
    }
    catch (exception&) {}

    return string();
}

void MTextEdit::setText(const std::string& text)
{
    m_lines.clear();

    try {
        if (text.empty())
            addLine("");
        else
            split_lines(text,
                        std::bind(&MTextEdit::addLine, this, placeholders::_1));
    }
    catch (exception&) {}

    if (!m_lines.empty()) {
        // notify the list
        itemsChanged();
        selectItem(0, Notify::Yes);
        refresh();
    }
}

rc<MTextEdit::SingleEdit> MTextEdit::newLine(const std::string& line)
{
    rc<SingleEdit> edit = new SingleEdit(m_editStyle);
    edit->setMultiEdit(this);
    edit->text(line);
    edit->onChange(std::bind(&MTextEdit::onLineChange, this));
    return edit;
}

void MTextEdit::addLine(const std::string& line)
{
    m_lines.push_back(newLine(line));
}

void MTextEdit::insertLine(size_t pos, const std::string& line)
{
    vinsert(m_lines, pos, newLine(line));
}

bool MTextEdit::isEditSelected(const SingleEdit* edit) const
{
    if (!hasSelected()) return false;
    return edit == getSelected();
}

void MTextEdit::ensureCursorVisible()
{
    SingleEdit* edit = getSelected();
    double offs = edit->textCursorRenderOffset();
    if (crossOffset() > offs) offs -= 30;
    ensureCrossOffsetVisible(offs);
}

MTextEdit::SingleEdit* MTextEdit::getSelected() const
{
    ASSERT(hasSelected());
    return m_lines[selected()];
}

void MTextEdit::updateBoundAndNotify()
{
    updateBoundValue();
    raiseOnChange();
}

bool MTextEdit::empty() const
{
    return (m_lines.empty() || (m_lines.size() == 1 && m_lines[0]->empty()));
}

void MTextEdit::notifySelectionChange(const Selection& selection)
{
    if (!active()) return;
    if (selection.empty()) return;

    checkAllSelectedOnClick();

    int cursorPos = 0;
    SingleEdit* lastFocused = getFocused();
    if (lastFocused)
        cursorPos = lastFocused->textCursor();
        
    auto* selected = getSelected();    
    selected->focus();
    
    if (selected != lastFocused)
    {
        if (lastFocused) lastFocused->textUnselect();
        selected->textSetCursor(std::clamp(cursorPos, 0, selected->textLength()));
        m_cursorPositionChanged = true;
    }
}

void MTextEdit::clear()
{
    text("");
}

size_t MTextEdit::itemCount() const 
{
    return m_lines.size();
}

rc<Widget> MTextEdit::getItem(size_t index)
{
    return m_lines[index];
}

void MTextEdit::applyStyle(const TextEditStyle& style)
{
    Widget::applyStyle(style);
    padding(0);
    m_editStyle = style;
    m_editStyle.background = Brush();
    m_editStyle.cornerRadius = 0;
    m_editStyle.margin = Margin(2, 2, 2, 2);
    m_editStyle.padding = 0;
    m_editStyle.width = m_editStyle.height = Dim::WrapContent;
    m_editStyle.shadowSize = 0;
    m_editStyle.borderWidth = 0;
}

MTextEdit& MTextEdit::font(const std::string& fontName)
{
    m_editStyle.font = fontName;
    return *this;
}

MTextEdit& MTextEdit::fontSize(float size)
{
    if (size > 0) m_editStyle.fontSize = size;
    return *this;
}

MTextEdit& MTextEdit::textColor(Color color)
{
    m_editStyle.textColor = color;
    return *this;
}

void MTextEdit::render(Graphics& g)
{
    if (m_cursorPositionChanged) {
        m_cursorPositionChanged = false;
        ensureCursorVisible();
    }

    if (enabled())
    {
        auto focused = getFocused();
        if (m_isHover || focused)
        {
            Brush old = borderBrush();
            borderBrush(focused ? focusedColor() : hoveredColor());
            super::render(g);
            borderBrush(old);
        }
        else
            super::render(g);
    }
    else
    {
        Brush old = background();
        background(disabledColor());
        super::render(g);
        background(old);
    }
}

void MTextEdit::onMouseDown(MouseEvent& e)
{
    super::onMouseDown(e);
    if (hasSelected()) {
        m_lines[selected()]->textCursorEnd();
        getSelected()->focus();
    }
}

void MTextEdit::onGotFocus()
{
    super::onGotFocus();
    if (hasSelected())
        m_lines[selected()]->focus();
}

bool MTextEdit::isFocusable(FocusReason reason) const
{
    return reason == FocusReason::MouseClick;
}

void MTextEdit::onMouseEnter()
{
    m_isHover = true;
    refresh();
}

void MTextEdit::onMouseLeave()
{
    if (m_isHover)
    {
        m_isHover = false;
        refresh();
    }
}

void MTextEdit::goPrevLine()
{
    if (selected() != 0) {
        select(selected() - 1);
        getSelected()->textCursorEnd();
        m_cursorPositionChanged = true;
    }
}

void MTextEdit::goNextLine()
{
    if (selected() != itemCount() - 1) {
        select(selected() + 1);
        getSelected()->textCursorStart();
        m_cursorPositionChanged = true;
    }
}

void MTextEdit::backspacePressedAtStart()
{
    if (selected() == 0 || m_isReadOnly) return;

    size_t prevLineIndex = selected() - 1;
    auto currLine = getSelected();
    auto& prevLine = m_lines[prevLineIndex];
    int prevCursor = prevLine->textLength();
    string text = currLine->textGet(0, currLine->textLength());

    vremove(m_lines, selected());    
    prevLine->textAppend(text);    
    itemsChanged();
    selectItem(prevLineIndex, Notify::Yes);
    prevLine->textSetCursor(prevCursor);
    m_cursorPositionChanged = true;

    updateBoundAndNotify();
}

void MTextEdit::delPressedAtEnd()
{
    ASSERT(itemCount() > 0);
    if (selected() == itemCount() - 1 || m_isReadOnly) return;

    size_t nextLineIndex = selected() + 1;
    auto& nextLine = m_lines[nextLineIndex];
    string text = nextLine->textGet(0, nextLine->textLength());

    vremove(m_lines, nextLineIndex);
    getSelected()->textAppend(text);
    itemsChanged();
    selectItem(nextLineIndex-1, Notify::Yes);
    m_cursorPositionChanged = true;

    updateBoundAndNotify();
}

void MTextEdit::enterPressed()
{
    ASSERT(itemCount() > 0);
    if (m_isReadOnly) return;

    size_t nextLineIndex = selected() + 1;
    auto currLine = getSelected();
    string text = currLine->textGet(currLine->textCursor(), currLine->textLength());

    insertLine(nextLineIndex, text);
    currLine->textErase(currLine->textCursor(),
                        currLine->textLength() - currLine->textCursor());
    itemsChanged();
    selectItem(nextLineIndex, Notify::Yes);
    getSelected()->textSetCursor(0);
    m_cursorPositionChanged = true;

    updateBoundAndNotify();
}

void MTextEdit::handleAllSelected(KeyEvent& e)
{
    const bool CTRL = e.modifiers.Control || e.modifiers.Command;

    if (e.key == Key::A && CTRL) {
        selectAll();
        e.setHandled();
    }
    else if (e.key == Key::C && CTRL && m_isAllSelected) {
        setClipboard(text());
        unSelectAll();
        e.setHandled();
    }
    else if (e.key == Key::V && CTRL && m_isAllSelected && !m_isReadOnly) {
        unSelectAll();
        string text = getClipboard();
        if (!text.empty()) {
            setText(text);
            e.setHandled();
            updateBoundAndNotify();
        }
    }
    else if (e.key == Key::X && CTRL && m_isAllSelected && !m_isReadOnly) {
        unSelectAll();
        string str = text();
        if (!str.empty()) {
            setClipboard(str);
            setText("");
            e.setHandled();
            updateBoundAndNotify();
        }
    }
    else if ((e.key == Key::Delete || e.key == Key::Backspace)
             && m_isAllSelected && !m_isReadOnly) {
        e.setHandled();
        unSelectAll();
        setText("");
        updateBoundAndNotify();
    }
}

void MTextEdit::selectAll()
{
    for (auto& edit : m_lines) {
        edit->textSelectAll();
    }
    m_isAllSelected = true;
    refresh();
}

void MTextEdit::unSelectAll(SingleEdit* besideIt)
{
    if (!m_isAllSelected) return;

    for (auto& edit : m_lines) {
        if (!edit->textIsSelected()) continue;
        edit->textUnselect();
    }
    m_isAllSelected = false;
    refresh();
}

void MTextEdit::onKeyDown(KeyEvent& e, int prevCursor)
{
    auto s = getSelected();

    // inter-line movement, line splitting on Enter, line concatenation on Del/Backspace.
    if (e.key == Key::Left && prevCursor == 0 && s->textCursor() == 0) {
        goPrevLine();
        e.setHandled();
    }
    else if (e.key == Key::Right && prevCursor == s->textLength() &&
             s->textCursor() == s->textLength()) {
        goNextLine();
        e.setHandled();
    }
    else if (e.key == Key::Backspace && s->textCursor() == 0) {
        backspacePressedAtStart();
        e.setHandled();
    }
    else if (e.key == Key::Delete && prevCursor == s->textLength()) {
        delPressedAtEnd();
        e.setHandled();
    }
    else if ((e.key == Key::Enter && (e.modifiers.Control || e.modifiers.Command))) {
        fireTextSubmit();
        e.setHandled();
    }
    else if (e.key == Key::Enter) {
        enterPressed();
        e.setHandled();
    }

    if (e.handled()) {
        checkAllSelectedOnClick();
        return;
    }

    super::onKeyDown(e);

    if (e.handled())
        checkAllSelectedOnClick();
}

MTextEdit& MTextEdit::onChange(std::function<void(const MTextEdit& edit)> func)
{
    m_onChange = func;
    return *this;
}

MTextEdit& MTextEdit::onSubmit(std::function<void(const MTextEdit& edit)> func)
{
    m_onSubmit = func;
    return *this;
}

void MTextEdit::checkAllSelectedOnClick()
{
    if (!m_isAllSelected) return;
    unSelectAll();
}

void MTextEdit::checkAllSelectedOnChange()
{
    if (!m_isAllSelected) return;

    std::erase_if(m_lines, [](auto& edit) {
        return edit->textIsAllSelected();
    });

    m_isAllSelected = false;
    refresh();
}

MTextEdit& MTextEdit::readOnly(bool value)
{
    m_isReadOnly = value;
    for (auto& edit : m_lines)
        edit->readOnly(value);
    return *this;
}

bool MTextEdit::readOnly()
{
    return m_isReadOnly;
}

////////////////////////////////////////////////////////////////////////////////////
// SingleEdit

float MTextEdit::SingleEdit::desiredWidth(float calculatedWidth, float availableWidth)
{
    return calculatedWidth;
}

MTextEdit::TrackCursor::TrackCursor(SingleEdit* edit) : 
    m_edit(edit), prevCursor(edit->textCursor()) {
    ASSERT(prevCursor >= 0);
    ASSERT(m_edit);
    ASSERT(m_edit->m_multiEdit);
    ASSERT(m_edit->m_multiEdit);
}
MTextEdit::TrackCursor::~TrackCursor()
{
    ASSERT(m_edit->textCursor() >= 0);
    m_edit->m_multiEdit->m_cursorPositionChanged = (prevCursor != m_edit->textCursor());
}

MTextEdit::SingleEdit* MTextEdit::getFocused()
{
    for (auto& edit : m_lines)
        if (edit->focusedSuper()) return edit;
    return nullptr;
}

bool MTextEdit::SingleEdit::focused() const
{
    return super::focused() && m_multiEdit->isEditSelected(this);
}

bool MTextEdit::SingleEdit::focusedSuper() const
{
    return super::focused();
}

float MTextEdit::SingleEdit::textCursorRenderOffset()
{
    int cursor = textCursor();
    if (cursor <= 0 || m_textCursorPos.size() == 0) return 0;
    float decor = decorationOffset().left + CURSOR_WIDTH * 2;
    return m_textCursorPos[cursor] + decor;
}

void MTextEdit::SingleEdit::onKeyDown(KeyEvent& e)
{
    ASSERT(m_multiEdit);

    m_multiEdit->handleAllSelected(e);
    if (e.handled()) return;

    int prevCursor;
    {
        TrackCursor tc(this);
        prevCursor = tc.prevCursor;

        super::onKeyDown(e);
    }

    if (!e.handled())
        m_multiEdit->onKeyDown(e, prevCursor);
}

bool MTextEdit::SingleEdit::onKeyPress(uint32_t codePoint)
{
    if (m_multiEdit->readOnly()) return true;

    TrackCursor tc(this);
    return super::onKeyPress(codePoint);
}

void MTextEdit::SingleEdit::onMouseDown(MouseEvent& e)
{
    ASSERT(m_multiEdit);
    m_multiEdit->checkAllSelectedOnClick();
    TrackCursor tc(this);
    super::onMouseDown(e);
}

void MTextEdit::SingleEdit::onDragMove(const DragEvent& e)
{
    TrackCursor tc(this);
    return super::onDragMove(e);
}

bool MTextEdit::SingleEdit::isFocusable(FocusReason) const
{
    return m_multiEdit->isEditSelected(this);
}

void MTextEdit::SingleEdit::setMultiEdit(MTextEdit* medit)
{
    ASSERT(medit);
    m_multiEdit = medit;
}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
template <class F>
void split_lines(const std::string& s, F&& f) {
    const char* p = s.data();
    const char* end = p + s.size();

    const char* line_start = p;

    for (const char* it = p; it != end; ++it) {
        if (*it == '\n') {
            const char* line_end = it;
            if (line_end != line_start && *(line_end - 1) == '\r') {
                --line_end;
            }
            f(std::string(line_start, static_cast<std::size_t>(line_end - line_start)));
            line_start = it + 1;
        }
    }

    const char* line_end = end;
    if (line_end != line_start && *(line_end - 1) == '\r') {
        --line_end;
    }
    if (line_end != line_start)
        f(std::string(line_start, static_cast<std::size_t>(line_end - line_start)));
}


}
