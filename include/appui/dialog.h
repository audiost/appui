/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/layout.h>
#include <appui/text.h>
#include <appui/button.h>
#include <appui/backend.h>

namespace ui
{

/// A dialog widget with modal behavior.
/// @copydetails dialog
class Dialog : public CustomWidget<Dialog, Linear>, 
	private CanClose
{
	using super = CustomWidget<Dialog, Linear>;
public:
	/// Button code for accepting/confirming.
	static const int Ok = 1;
	/// Button code for cancelling/dismissing.
	static const int Cancel = 0;
	/// Creates a dialog without a title bar.
	Dialog();
	/// Creates a dialog with a title bar.
	/// @param title Dialog title.
	Dialog(const std::string& title);
	/// Creates a dialog with a title and style.
	/// @param title Dialog title.
	/// @param style Dialog style.
	Dialog(const std::string& title, const DialogStyle& style);
	/// Sets the dialog content widget.
	/// @param content Content widget.
	Dialog& content(const rc<Widget>& content);
	/// Sets the default button.
	/// @param button Button widget.
	Dialog& defaultButton(const rc<Button>& button);
	/// Shows the dialog modally and returns the result code.
	int showModal();
	/// Specifies whether to show the close button.
	/// @param show Show/hide value.
	Dialog& showCloseButton(bool show);
	/// Specifies whether to show the title bar.
	/// @param show Show/hide value.
	Dialog& showTitle(bool show);
	/// Sets the dialog result code.
	/// @param code Result code.
	void result(int code);
	/// Gets the current dialog result code.
	int result() { return m_result; }
	/// Marks the dialog as accepted and sets Ok as the result.
	void accept();
	/// Marks the dialog as cancelled and sets Cancel as the result.
	void cancel();
	/// Closes the dialog.
	void close();
	UIWIDGET(Dialog)
protected:
	void applyStyle(const DialogStyle& style);
	void onInit() override;
	virtual bool onClosing() { return true; }
	virtual void onClosed() { }
	void onKeyDown(KeyEvent& e) override;
	void onMouseDown(MouseEvent& e) override;
	void onDragMove(const DragEvent& e) override;
	/// Shows the dialog and passes the execution flow to a worker function.
	/// When the worker quits, the dialog window will be closed.
	/// This function can be useful for progress dialogs etc.
	/// @param worker A worker function.
	void show(std::function<void()> worker);
	/// This method re-renders the dialog box and processes only those events that 
	/// are already in the event queue and then returns immediately.
	/// This method can be used to construct specific dialog boxes.
	void pollEvents();
private:
	bool canClose() override { return m_canClose; }	
	void closeClicked();
	rc<Button> m_defButton;
	ButtonStyle m_defButtonStyle;
	Point m_dragStart;
	Point m_posStart;
	rc<Text> m_title;
	rc<Row> m_header;
	rc<Button> m_closeBtn;
	bool m_showClose = true;
	bool m_canClose = false;
	bool m_initialLayoutDone = false;
	int m_result = Dialog::Cancel;
	friend class Window;
};

}