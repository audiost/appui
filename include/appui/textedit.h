/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <functional>
#include <memory>
#include <appui/validator.h>
#include <appui/list.h>

namespace ui
{

/// TextEdit widget for editable text with validation and change events.
/// @copydetails textedit
class TextEdit : public CustomWidget<TextEdit, Widget>,
	public Bindable<TextEdit, std::string>
{
	using super = CustomWidget<TextEdit, Widget>;
public:
	/// Constructs a TextEdit with default settings.
	TextEdit();
	/// Constructs a TextEdit with default settings.
	TextEdit(const std::string& text);
	/// Constructs a TextEdit with the given style.
	/// @param style TextEdit style configuration.
	TextEdit(const TextEditStyle& style);
	/// Sets the selected text color.
	/// @param color Selected color.
	TextEdit& selectedColor(const Color& color);
	/// Sets the font.
	/// @param fontName Font name.
	TextEdit& font(const std::string& fontName);
	/// Sets the font size.
	/// @param size Font size.
	TextEdit& fontSize(float size);
	/// Sets the text color.
	/// @param color Text color.
	TextEdit& textColor(const Color& color);
	/// Sets the cursor color.
	/// @param color Cursor color.
	TextEdit& cursorColor(const Color& color);
	/// Sets the text.
	/// @param text Text edit content.
	TextEdit& text(const std::string& text);
	/// Sets the hint text.
	/// @param hint Hint content.
	TextEdit& hint(const std::string& hint);

	/// Enables the focus frame.
	/// @param show Pass true if the focus frame must be displayed.
	TextEdit& showFocus(bool show);

	/// Returns whether the widget is read-only.
	/// @return True if read-only; otherwise false.
	TextEdit& readOnly(bool value);
	/// Returns whether the widget is read-only.
	/// @return True if read-only; otherwise false.
	bool readOnly();
	/// Sets the validator.
	/// @param validator Validator instance.
	TextEdit& validator(const std::shared_ptr<Validator>& validator);
	/// Validates the current text using the validator.
	/// @return True if valid; otherwise false.
	bool validate() override;
	/// Returns whether the current text is empty.
	/// @return True if empty; otherwise false.
	bool empty() const;
	/// Returns whether the current text is empty or contains only whitespace characters.
	bool whitespace() const;
	/// Clears the text.
	void clear();
	/// Gets the current text.
	/// @return Current text.
	std::string text();
	/// Sets an event handler invoked when the user changes the text.
	/// @param func Event handler invoked with the updated text.
	TextEdit& onChange(std::function<void(const std::string& text)> func);
	/// Sets an event handler invoked when the user presses the Enter key.
	/// @param func Event handler invoked with the submitted text.
	TextEdit& onSubmit(std::function<void(const std::string& text)> func);
	int			textLength() const;
	char32_t	textChar(int index);
	/// Selects all text.
	void selectAll();
	/// Moves the cursor to the end.
	void moveCursorToEnd();
	/// Hide entered letters and displays '*' instead.
	TextEdit& password();
	UIWIDGET(TextEdit)
protected:
	// binding
	void onBoundToValue(const Binding::TypeInfo& type) override;
	void onUnbound() override;
	void onBoundValueChange() override;
	// widget
	void onInit() override;
	void render(Graphics& g) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	bool onKeyPress(uint32_t codePoint) override;
	void onKeyDown(KeyEvent& e) override;
	void onMouseDown(MouseEvent& e) override;
	void onMouseDoubleClick(MouseEvent& e) override;
	void onDragMove(const DragEvent& e) override;
	void onMouseEnter() override;
	void onGotFocus() override;
	void onLostFocus() override;
	void onMouseLeave() override;
	bool isFocusable(FocusReason) const override;
	virtual float desiredWidth(float calculatedWidth, float availableWidth);
	void setTextInfo(TextInfo& ti);
	virtual bool drawSelectionAlways() { return false; }
	void drawFocusFrame(Graphics&, Rect&, FocusReason) override {}
private:
    bool m_showFocusFrame = true;
    bool m_cursorVisible = true;
    Color m_cursorColor = Color::Black;
    Color m_textColor = Color::Black;
    Color m_selectedColor = Color::AliceBlue;
    float m_fontSize = 16;
    bool m_isPassword = false;
    bool m_isHover = false;
    bool m_isReadOnly = false;
    std::string m_font = Font::Regular;
    std::vector<float> m_textCursorPos;
    float m_viewOffset = 0.f; // offset from left to view box
    float m_textWidth = 0.f; // total text width in pixels
    std::string m_hint;
    std::shared_ptr<Validator> m_validator;
    bool	m_hasValidationError = false;
    bool m_isBindingValidator = false;
    float m_startDragPosX;
    bool m_eventCall = false;
    
    enum class  Notify { Yes, No };
	void _renderContent(Graphics& g, const Size& contentSize);
	void construct(const TextEditStyle& style);
	void applyStyle(const TextEditStyle& style);
	void updateTextLayout();
	void raiseOnUserChange();
	bool submitAndNotify();
    bool	needValidate() { return m_validator != nullptr; }
    enum class Validate { NoDefValue, SetDefValue };
    bool	validateVisual(Validate option);
    bool	validateSilent(Validate option);
    bool	validateSilent(const std::string& utf8, Validate option);
    void    setTextProg(const std::string& text);
	std::function<void(const std::string& text)> m_onChange;
	std::function<void(const std::string& text)> m_onSubmit;
	struct TextView { std::string text; float textX=0.f; float cursorX=0.f; };
	TextView getTextView(float viewWidth);
	IntervalHandle m_interval;
	void startCursorBlink();
	void stopCursorBlink();
	void showCursor() { m_cursorVisible = true; }
	void renderErrorBackground(Graphics& g, const Color& color);
	void renderEnabled(Graphics& g);
    
	// text buffer ///////////////////////////////////////////////////
	std::u32string m_text;
	void		textInit(bool singleLine = true);
	void		textClick(float x, float y);
	bool		textDblClick(float x, float y);
	bool		textDrag(float x, float y);
	void		textCut();
	void		textCopy();
	void		textSelect(int start, int end);
	void		textSelectAll();
	void		textUnselect();
	void		textPaste();
	void		textKeyPress(uint32_t codePoint);
	void		textKeyDown(KeyEvent& e);
	std::string textGet();
	std::string textGet(int start, int end);	
	void		textSet(const std::string& str);
	bool		textIsEmpty() const;
	int			textCursor() const;
	int			textSelStart();
	int			textSelEnd();
	void		textSetCursor(int cursor);
	void		textCursorStart();
	void		textCursorEnd();
	bool		textIsSelected();
	bool		textIsAllSelected();
	bool		textErase(int pos, int count);
	bool		textInsert(int pos, char32_t* chars, int count);
	Size		textSize();
	float		textGetWidth(int start, int index);
	void		textAppend(const std::string& str);
	char		m_state[2450];
	friend void layout_func(void* r, TextEdit* edit, int start_i);
	friend int delete_chars(TextEdit* edit, int pos, int num);
	friend int insert_chars(TextEdit* edit, int pos,
		char32_t* newtext, int num);
	friend float get_width(TextEdit* edit, int start, int i);
	friend class MTextEdit;
	//////////////////////////////////////////////////////////
};

/// Provides multiline editable text with change callbacks.
/// @copydetails mtextedit
class MTextEdit : public CustomWidget<MTextEdit, ListBase>,
	public Bindable<MTextEdit, std::string>
{
	using bindable = Bindable<MTextEdit, std::string>;
	using super = CustomWidget<MTextEdit, ListBase>;
public:
	/// Constructs a MTextEdit with default settings.
	MTextEdit();
	/// Constructs a TextEdit with the given style.
	/// @param style A style configuration.
	MTextEdit(const TextEditStyle& style);
	/// Sets the font.
	/// @param fontName Font name.
	MTextEdit& font(const std::string& fontName);
	/// Sets the font size.
	/// @param size Font size.
	MTextEdit& fontSize(float size);
	/// Sets the text color.
	/// @param color Text color.
	MTextEdit& textColor(Color color);
	/// Sets the text.
	/// @param text Text content.
	MTextEdit& text(const std::string& text);
	/// Enables or disables read-only mode.
	/// @param value True for read-only; otherwise false.
	MTextEdit& readOnly(bool value);
	/// Returns whether the widget is read-only.
	bool readOnly();
	/// Returns whether the current text is empty.
	bool empty() const;	
	/// Clears the text.
	void clear();
	/// Gets the current text.
	/// @return Current text.
	std::string text() const;
	/// Sets an event handler invoked when the user changes the text.
	/// @param func Event handler invoked with the updated text.
	MTextEdit& onChange(std::function<void(const MTextEdit& edit)> func);
	/// Sets an event handler invoked when the user presses the Ctrl(Command)-Enter key.
	/// @param func Event handler invoked with the submitted text.
	MTextEdit& onSubmit(std::function<void(const MTextEdit& edit)> func);
    /// @copydoc Bindable::bind
    template <auto Getter, auto Setter = nullptr, typename ObjectT>
    MTextEdit& bind(ObjectT* object)
    {
        bindable::bind<Getter,Setter>(object);
        return *this;
    }
    /// @copydoc Bindable::removeBinding
    void removeBinding() { bindable::removeBinding(); }

	UIWIDGET(MTextEdit)
protected:
	void notifySelectionChange(const Selection& selection) override;
	void onInit() override;
	void render(Graphics& g) override;
	void onBoundValueChange() override;
	void onMouseEnter() override;
	void onMouseLeave() override;
	void onMouseDown(MouseEvent& e) override;
	void onKeyDown(KeyEvent& e, int prevCursor);
	void onGotFocus() override;
	bool isFocusable(FocusReason reason) const override;
	virtual size_t itemCount() const override;
	virtual rc<Widget> getItem(size_t index) override;
private:
	class SingleEdit : public TextEdit {
		using super = TextEdit;
	public:
		using TextEdit::TextEdit;
		float desiredWidth(float calculatedWidth, float availableWidth) override;
		void setMultiEdit(MTextEdit* medit);
		void onKeyDown(KeyEvent& e) override;
		bool onKeyPress(uint32_t codePoint) override;
		void onMouseDown(MouseEvent& e) override;
		void onDragMove(const DragEvent& e) override;
		bool isFocusable(FocusReason reason) const override;
		bool focused() const override;
		bool focusedSuper() const;
		float textCursorRenderOffset();
		bool drawSelectionAlways() override { return true; }
		void drawFocusFrame(Graphics&, Rect&, FocusReason) override {}
	private:
		MTextEdit* m_multiEdit = nullptr;
		friend class MTextEdit;
	};
	struct TrackCursor {
		const SingleEdit* m_edit; const int prevCursor;
		TrackCursor(SingleEdit* edit); ~TrackCursor(); };

	std::vector<rc<SingleEdit>> m_lines;
	std::function<void(const MTextEdit& edit)> m_onChange;
	std::function<void(const MTextEdit& edit)> m_onSubmit;
	bool m_isHover = false;
	bool m_isAllSelected = false;
	bool m_cursorPositionChanged = false;
	bool m_isReadOnly = false;
	bool m_eventCall = false;
	bool isEditSelected(const SingleEdit* edit) const;
	void ensureCursorVisible();
	rc<SingleEdit> newLine(const std::string& line);
	void addLine(const std::string& line);
	void insertLine(size_t pos, const std::string& line);
	void construct(const TextEditStyle& style);
	void applyStyle(const TextEditStyle& style);
	void setText(const std::string& text);
	void updateBoundValue();
	void onLineChange();
	void goPrevLine();
	void goNextLine();
	void backspacePressedAtStart();
	void delPressedAtEnd();
	void enterPressed();
	void handleAllSelected(KeyEvent& e);
	void selectAll();
	void checkAllSelectedOnClick();
	void checkAllSelectedOnChange();
	void unSelectAll(SingleEdit* besideThis = nullptr);
	MTextEdit::SingleEdit* getFocused();
	MTextEdit::SingleEdit* getSelected() const;
	void updateBoundAndNotify();
	void raiseOnChange();
	void fireTextSubmit();
	TextEditStyle m_editStyle;
	using super::selectFirst;
	using super::selectNearest;
	using super::selectLast;
	using super::hasSelected;
    using super::onKeyDown;
};
}
