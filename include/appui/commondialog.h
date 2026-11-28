/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <bitset>
#include <appui/dialog.h>
#include <appui/filelist.h>
#include <appui/textedit.h>
#include <appui/combobox.h>
#include <appui/slider.h>
#include <appui/progress.h>

namespace ui
{

/// Specifies identifiers for MessageBox buttons.
enum class MButton
{
	Ok, Cancel, Yes, No, Retry, Continue
};

/// Specifies icons for MessageBox.
enum class MBIcon
{
	None, Info, Warning, Error, Question, Exclamation
};


/// MessageBox dialog builder.
/// @copydetails messagebox
class MessageBox
{
public:
	/// Creates a message box with the given message.
	/// @param message Message text to display.
	MessageBox(const std::string& message);
	/// Creates a message box with the given message and title.
	/// @param message Message text to display.
	/// @param title Window title.
	MessageBox(const std::string& message, const std::string& title);
	/// Displays the dialog to show an OK option.
	void ok();
	/// Displays the dialog and show an OK/Cancel option.
	/// @param defaultButton Which button should be focused by default.
	MButton okCancel(MButton defaultButton = MButton::Ok);
	/// Displays the dialog and show a Yes/No option.
	/// @param defaultButton Which button should be focused by default.
	MButton yesNo(MButton defaultButton = MButton::Yes);
	/// Displays the dialog and show a Yes/No/Cancel option.
	/// @param defaultButton Which button should be focused by default.
	MButton yesNoCancel(MButton defaultButton = MButton::Yes);
	/// Displays the dialog and show a Retry/Cancel option.
	/// @param defaultButton Which button should be focused by default.
	MButton retryCancel(MButton defaultButton = MButton::Retry);
	/// Displays the dialog and show a Cancel/Retry/Continue option.
	/// @param defaultButton Which button should be focused by default.
	MButton cancelRetryContinue(MButton defaultButton = MButton::Retry);
	/// Adds a button for the dialog.
	/// @param button Button to configure.
	MessageBox& button(MButton button);
	/// Sets the dialog width.
	/// @param value Desired width.
	MessageBox& width(float value);
	/// Adds a button with the given title and associated code.
	/// @param title Button text.
	/// @param code Value associated with the button.
	MessageBox& button(const std::string& title, int code);
	/// Specifies an icon.
	/// @param icon An icon.
	/// @param iconColor The icon color.
	MessageBox& icon(const Icon& icon, const Color& iconColor = Color::DodgerBlue);
	/// Specifies an icon.
	/// @param icon An icon.
	MessageBox& icon(MBIcon icon);
	
	/// Displays the message box.
	/// @param defaultButton Button to focus by default (if supported).
	int show(int defaultButton = -1);

private:
	MessageBox(const MessageBox& other) {}
	void set(MButton button);
	rc<Widget> buildButtons(int defaultButton);
	void setIcon(MBIcon ic);
	std::string getButtonStr(MButton b);
	std::string m_message, m_title;
	struct NC { std::string name; int code; };
	std::vector<NC> m_buttons;
	rc<Dialog> m_dialog;
	int m_defButton = -1;
	float m_width = 0;
	Icon m_icon;
	Color m_iconColor = Color::DodgerBlue;
	int m_result = (int)MButton::Cancel;
};

/// Shows an OK-only message box.
/// @param message Message text to display.
/// @param icon Message box icon.
inline void messageBox(const std::string& message, 
	MBIcon icon = MBIcon::Info) { MessageBox(message).icon(icon).ok(); }

/// Shows a Yes/No message box.
/// @param message Message text to display.
/// @param icon Message box icon.
/// @return Selected button/result.
inline MButton messageBoxYesNo(const std::string& message,
	MBIcon icon = MBIcon::Info) { return MessageBox(message).icon(icon).yesNo(); }

/// Shows a Yes/No/Cancel message box.
/// @param message Message text to display.
/// @param icon Message box icon.
/// @return Selected button/result.
inline MButton messageBoxYesNoCancel(const std::string& message,
	MBIcon icon = MBIcon::Info) { return MessageBox(message).icon(icon).yesNoCancel(); }

/// Shows an OK-only message box with a title.
/// @param message Message text to display.
/// @param icon Message box icon.
/// @param title Window title.
inline void messageBox(const std::string& message, const std::string& title,
	MBIcon icon = MBIcon::Info) { MessageBox(message, title).icon(icon).ok(); }


/// File dialog builder.
/// @copydetails filedialog
class FileDialog
{
public:
	/// Creates an empty file dialog.
	FileDialog() {}
	/// Creates a file dialog with a title.
	/// @param title Window title.
	FileDialog(const std::string& title);
	/// Sets the dialog width.
	/// @param value Desired width.
	FileDialog& width(float value);
	/// Sets the dialog height.
	/// @param value Desired height.
	FileDialog& height(float value);
	/// Sets the initial directory.
	/// @param dir Initial directory.
	FileDialog& startDirectory(const std::filesystem::path& dir);
	/// Enables/disables overwrite prompting.
	/// @param allow If true, allow overwrite prompt.
	FileDialog& overwritePrompt(bool allow);
	/// Sets the default file extension.
	/// @param extension Default extension (e.g., ".txt").
	FileDialog& defaultExtension(const std::string& extension);

	/// Sets a filter with a description and rvalue extensions list.
	/// @param description Filter description.
	/// @param extensions Extensions list (moved into the dialog).
	FileDialog& filter(const std::string& description,
		std::vector<std::string>&& extensions);

	/// Returns the selected file path.
	std::filesystem::path result() { return m_selectedFile; }

	/// Opens an "open file" dialog.
	bool openFile();

	/// Opens a "save as" dialog.
	/// @param filePath Default file path (including name/extension).
	bool saveFileAs(const std::filesystem::path& filePath);

	/// Opens a directory selection dialog.
	bool selectDirectory();
private:
	std::string getDialogTitle();
	std::string getButtonTitle();
	void clear();
	void setResultFromFileList(const std::filesystem::path& p);
	FileDialog(const FileDialog& other) {}
	rc<ListBase> bulidFilterList();
	void actionSave();
	void actionDirectory();
	void accept();
	bool makeDialog(const std::string& filePath = "");
	void actionOpen();
	std::string getStr(StringId id);
	bool matchesExtFilter(const std::filesystem::path& p);
	void changeExtension(size_t extIndex);
	void onShowModal();
	std::string m_title;
	bool m_overwrite = true;
	std::string m_defExt;
	std::filesystem::path m_startDir;
	struct Filter { std::string descr; std::vector<std::string> extensions; };
	std::vector<Filter> m_filters;
	std::filesystem::path m_selectedFile;

	class InnerDialog : public Dialog {	public:
		using Dialog::Dialog;
		void onInit() override;
		FileDialog* m_fileDialog = nullptr;
	};

	friend class InnerDialog;
	rc<InnerDialog> m_dialog;
	rc<FileList> m_files;
	rc<TextEdit> m_edit;
	rc<ComboBox> m_ext;
	Size m_size;
	enum class Action { Open, Save, Directory };
	Action m_action = Action::Open;

	class DirText : public Label
	{
	public:
		using Label::Label;
		DirText& width(Dim w) { Label::width(w); return *this; }
		void renderSingleLine(ui::Graphics& g, const Size& contentSize,
			const Point& pos, const std::string& text) override;
		UIWIDGET(DirText)
	};
	rc<DirText> m_dirText;
    std::string makeDirText(const std::filesystem::path &p);
};

/// The @ref ui::ProgressDialog box is used to give the user an indication 
/// of how long an operation is going to take.
/// 
/// The class allows to call some of its methods from other threads, such the
/// methods are marked as thread-safe.
/// 
/// @copydetails progressdialog
class ProgressDialog {
public:
	/// Creates a title-less dialog with the specified width and message text.
	/// @param type The type of the progress indicator.
	/// @param message The message that will be displayed at the center of the dialog
	/// box.
	/// @param maxValue The maximum value (100 by default).
	ProgressDialog(ProgressType type, const std::string& message, size_t maxValue = 100);

	/// Creates a dialog with the specified title and message text.
	/// @param type The type of the progress indicator.
	/// @param title The title of the dialog box.
	/// @param message The message that will be displayed at the center of the dialog
	/// box.
	/// @param maxValue The maximum value (100 by default).
	ProgressDialog(ProgressType type, const std::string& title, const std::string& message,
		size_t maxValue = 100);
	/// Creates a dialog with the specified width, title and message text.
	/// @param type The type of the progress indicator.
	/// @param width The width of the dialog box.
	/// @param title The title of the dialog box.
	/// @param message The message that will be displayed at the center of the dialog
	/// box.
	/// @param maxValue The maximum value (100 by default).
	ProgressDialog(ProgressType type, Dim width, const std::string& title, const std::string& message,
		size_t maxValue = 100);
	/// Sets the style of the ProgressDialog.
	/// @param style The style.
	void style(const ProgressDialogStyle& style);
	/// Shows the dialog and runs a function which performs some work and updates
	/// the progress indicator. The function will be executed synchronously 
	/// in the UI thread context (the same as AppWindow).
	/// @param worker A worker function. The function must call the 
	/// ProgressDialog::updateProgress method periodically.
	void show(std::function<void(ProgressDialog& dialog)> worker);
	/// Shows a @ref modalprogress "modal progress dialog". Call ProgressDialog::closeModal
	/// to close the dialog.
	/// @returns A text message from the @ref ProgressDialog::closeModal method.
	std::string showModal();
	/// Closes the modal dialog. Must be called always to close the dialog.
	/// @param message A text message which will be returned by the ProgressDialog::showModal
	/// method. This may be an error message if the string is not empty (it is up to the 
	/// developer on how to interpret this parameter).
	/// @remarks This method is thread-safe.
	void closeModal(const std::string& message = std::string());
	/// Updates the progress indicator. 
	/// This method polls queued events to handle clicks on the Cancel button.
	/// @remarks This method is thread-safe.
	/// @param newValue The new value. If the type of the indicator is infinite, 
	/// pass 0.
	/// @param newMessage The new message. If the message is empty, the current 
	/// message will not be updated.
	void updateProgress(size_t newValue, const std::string& newMessage = std::string());
	/// Hides the cancel button.
	void hideCancelButton();
	/// Specifies whether to show the title bar.
	/// @param show Show/hide value.
	void showTitle(bool show);
	/// Returns true if the user clicked on the 'Cancel' button.
	bool cancelled();
	/// Sets the maximum value.
	/// @param maxValue The maximum value.
	void maximum(size_t maxValue);
private:
	class InnerDialog : public Dialog {
	public:
		using Dialog::Dialog;
		using Dialog::pollEvents;
		using Dialog::show;
		using Dialog::invokeOnUiThread;
	};
	ProgressType m_type;
	rc<Progress> m_progress;
	rc<Text> m_text;
	rc<InnerDialog> m_dlg;
	rc<Button> m_cancel;
	ProgressDialogStyle m_style;
	size_t m_max = 100;
	bool m_isShowCall = false, m_isModalCall = false;
	bool m_hideCancel = false; 
	std::atomic<bool> m_cancelled = false;
	std::string m_message, m_modalMessage;
	bool started() { return m_progress; }
	void start();
	void cancelPressed();
};

}
