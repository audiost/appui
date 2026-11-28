// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/commondialog.h>
#include <appui/appwindow.h>
#include <appui/spacer.h>
#include <appui/slider.h>
#include <appui/system.h>
#include <appui/utf.h>
#include <algorithm>
#include "mix.h"

#define BUTTON_MIN_WIDTH 60

using namespace std::filesystem;
using namespace utf;

namespace ui
{

////////////////////////////////////////////////////////////////////////////////
// MESSAGE BOX
////////////////////////////////////////////////////////////////////////////////

MessageBox::MessageBox(const std::string& message, const std::string& title)
{
	m_message = message;
	m_title = title;
}

MessageBox::MessageBox(const std::string& message)
{
	m_message = message;
}

void MessageBox::ok()
{
	vclear(m_buttons);
	set(MButton::Ok);
	show((int)MButton::Ok);
}

MButton MessageBox::okCancel(MButton defaultButton)
{
	vclear(m_buttons);
	set(MButton::Ok);
	set(MButton::Cancel);
	return (MButton)show((int)defaultButton);
}

MButton MessageBox::retryCancel(MButton defaultButton)
{
	vclear(m_buttons);
	set(MButton::Retry);
	set(MButton::Cancel);
	return (MButton)show((int)defaultButton);
}

MButton MessageBox::yesNo(MButton defaultButton)
{
	vclear(m_buttons);
	set(MButton::Yes);
	set(MButton::No);
	return (MButton)show((int)defaultButton);
}

MButton MessageBox::yesNoCancel(MButton defaultButton)
{
	vclear(m_buttons);
	set(MButton::Yes);
	set(MButton::No);
	set(MButton::Cancel);
	return (MButton)show((int)defaultButton);
}

MButton MessageBox::cancelRetryContinue(MButton defaultButton)
{
	vclear(m_buttons);
	set(MButton::Cancel);
	set(MButton::Retry);
	set(MButton::Continue);
	return (MButton)show((int)defaultButton);
}

void MessageBox::set(MButton button)
{
	m_buttons.push_back({ getButtonStr(button), (int)button });
}

MessageBox& MessageBox::button(MButton code)
{
	set(code);
	return *this;
}

MessageBox& MessageBox::width(float value)
{
	if (value > 0)
		m_width = value;
	return *this;
}

MessageBox& MessageBox::button(const std::string& title, int code)
{
	m_buttons.push_back({ title, code });
	return *this;
}

MessageBox& MessageBox::icon(const Icon& icon, const Color& iconColor)
{
	m_icon = icon;
	m_iconColor = iconColor;
	return *this;
}

MessageBox& MessageBox::icon(MBIcon icon)
{
	setIcon(icon);
	return *this;
}

int MessageBox::show(int defaultButton)
{
	try
	{
		DialogStyle& style = Theme::current().MessageBox;

		m_title = m_title.empty() ? appWindow()->appName() : m_title;
		m_title = m_title.empty() ? " " : m_title;

		m_dialog = new Dialog(m_title, style);

		if (m_width > 0)
			m_dialog->width(m_width);

		m_dialog->content(
			Column({
				Row({
					Text(m_icon).fontSize(Scheme::current().fontSize * 2).textColor(m_iconColor)
					.visible(!m_icon.empty()).alignTop(),
					Text(m_message).margin(4).padding(4)
				}).alignCenter(),

				buildButtons(defaultButton)
				})
			.alignCenter()
		);

		m_dialog->showModal();
	}
	catch (exception&) {}

	return m_result;
}

rc<Widget> MessageBox::buildButtons(int defButton)
{
	rc<Row> row(new Row());
	row->alignCenter();

	for (auto b : m_buttons)
	{
		rc<Button> btn(new Button(b.name));

		if (b.code == defButton) m_dialog->defaultButton(btn);

		btn->margin({ 4,8 });
		btn->minWidth(BUTTON_MIN_WIDTH);
		btn->onClick([this, b]() {
			m_result = b.code;
			m_dialog->close();
			});

		row->addChild(btn);
	}

	return row;
}

void MessageBox::setIcon(MBIcon ic)
{
	if (ic == MBIcon::None) return;

	Color color = Color::DodgerBlue;
	Icon icon;

	switch (ic)
	{
	case MBIcon::Warning:
		icon = Icons::AlertCircle;
		color = Color::Orange;
		break;
	case MBIcon::Error:
		icon = Icons::CloseCircle;
		color = Color::Red;
		break;
	case MBIcon::Question:
		icon = Icons::ChatQuestion;
		break;
	case MBIcon::Exclamation:
		icon = Icons::AlertCircle;
		break;
	default:
		icon = Icons::Information;
		break;
	}

	this->icon(icon, color);
}

string MessageBox::getButtonStr(MButton b)
{
	switch (b)
	{
	case MButton::Ok: return Globals::getString(StringId::Ok);
	case MButton::Cancel: return Globals::getString(StringId::Cancel);
	case MButton::Yes: return Globals::getString(StringId::Yes);
	case MButton::No: return Globals::getString(StringId::No);
	case MButton::Retry: return Globals::getString(StringId::Retry);
	case MButton::Continue: return Globals::getString(StringId::Continue);
	default: return "";
	}
}

////////////////////////////////////////////////////////////////////////////////
// FILE DIALOG
////////////////////////////////////////////////////////////////////////////////
FileDialog::FileDialog(const std::string& title)
{
	m_title = title;
}

FileDialog& FileDialog::width(float value)
{
	if (value > 0)
		m_size.width = value;
	return *this;
}

FileDialog& FileDialog::height(float value)
{
	if (value > 0)
		m_size.height = value;
	return *this;
}

FileDialog& FileDialog::startDirectory(const std::filesystem::path& dir)
{
	m_startDir = dir;
	return *this;
}

bool FileDialog::makeDialog(const std::string& filePath)
{
	try
	{
		DialogStyle& style = Theme::current().FileDialog;

		m_dialog = new InnerDialog(getDialogTitle(), style);
		m_dialog->m_fileDialog = this;

		if (m_size.width > 0) m_dialog->width(m_size.width);
		if (m_size.height > 0) m_dialog->height(m_size.height);
		path startDir = is_directory(m_startDir) ? m_startDir : homeDirectory();

		rc<Button> okButton;

		m_dialog->content(
			Column()
			.padding(4)
			.alignCenter()
			.width(Dim::Expand)
			.children({
				Row({
					OutlinedButton(Icons::Home)
						.font(Font::Icons)
						.onClick([this]() {
							m_files->goHome();
						}),
					m_dirText = DirText()
						.width(Dim::Expand),
					OutlinedButton(Icons::ArrowUp)
						.font(Font::Icons)
						.onClick([this]() {
							m_files->goBack();
						}),
					}),
				m_files = FileList()
					.selectPath(startDir)
					.width(Dim::Expand)
					.height(Dim::Expand)
					.showDotDot(false)
					.showFiles(m_action != Action::Directory)
					.onDirectoryChange([this](const path& p) {
							clear();
							m_dirText->text(makeDirText(p));
						})
					.onSelectionChange([this](const path& p)
						{
							setResultFromFileList(p);
						})
					.onSubmit([this](const path& p)
						{
							setResultFromFileList(p);
							accept();
						})
					.onFilter([this](const path& p)
						{
							return matchesExtFilter(p);
						}),
				m_edit = TextEdit()
					.visibility(m_action == Action::Save ? Visibility::Visible : Visibility::Collapsed)
					.width(Dim::Expand)
					.text(filePath),
				m_ext = ComboBox(bulidFilterList())
					.width(Dim::Expand)
					.visibility(m_action != Action::Directory ? Visibility::Visible : Visibility::Collapsed)
					.onChange([this](size_t index)
						{
							m_files->reload();
							changeExtension(index);
						}),
				Row()
					.alignCenter()
					.children({
					okButton = Button(getButtonTitle())
						.onClick([this]()
							{
								accept();
							})
						.minWidth(BUTTON_MIN_WIDTH),
					Button(Globals::getString(StringId::Cancel))
						.minWidth(BUTTON_MIN_WIDTH)
						.onClick([this]()
							{
								m_dialog->cancel();
							})
					})
				})
		);

		m_dialog->defaultButton(okButton);

		return m_dialog->showModal() == Dialog::Ok;
	}
	catch (exception&) {}

	return false;
}

std::string FileDialog::makeDirText(const filesystem::path& p) {
	string str = to_utf8(p.generic_u16string());
	if (!str.empty() && str.front() == '/') str.erase(0, 1);
	return replaceAll(std::move(str), "/", " > ");
}

void FileDialog::actionOpen()
{
	if (exists(m_selectedFile))
	{
		m_dialog->accept();
		return;
	}

	if (!m_selectedFile.empty())
		messageBox(Globals::getString(StringId::FileNotFound) +
			": " + to_utf8(m_selectedFile));
}

void FileDialog::actionSave()
{
	if (m_files->isRoot()) return;

	// filter filename
	string editName = m_edit->text();
	trim(editName);
	if (editName.empty())
	{
		m_edit->focus();
		return;
	}

	// add extension
	path filePath(to_path(editName));

	if (filePath.stem() == to_path("." + m_defExt))
		return;

	if (!filePath.has_extension() && !m_defExt.empty())
		filePath.replace_extension(m_defExt);

	// construct full path to the file
	path fullPath = m_files->currentDirectory();
	if (!exists(fullPath)) return;
	fullPath /= filePath;

	if (!exists(fullPath.parent_path()))
	{
		messageBox(Globals::getString(StringId::PathNotFound) + ": " +
			to_utf8(fullPath.parent_path()));
		return;
	}

	// ask overwrite if exists
	if (exists(fullPath) &&
		m_overwrite &&
		messageBoxYesNo(Globals::getString(StringId::OverwriteFile)
			+ "\n\n" + to_utf8(fullPath), MBIcon::Question) != MButton::Yes)
		return;

	m_selectedFile = fullPath;
	m_dialog->accept();
}

void FileDialog::actionDirectory()
{
	if (m_files->isDotDot()) return;

	if (exists(m_selectedFile))
	{
		m_dialog->accept();
		return;
	}
}

void FileDialog::accept()
{
	if (m_action == Action::Open)
	{
		actionOpen();
	}
	else if (m_action == Action::Save)
	{
		actionSave();
	}
	else
	{
		actionDirectory();
	}
}

rc<ListBase> FileDialog::bulidFilterList()
{
	if (m_filters.empty())
		m_filters.push_back(Filter({ "All Files" }, { {"*"} }));

	rc<ListView> list(ListView()
		.builder([this](int64_t index) {
			string str(m_filters[index].descr);
			str.append(" (");
			for (auto& ext : m_filters[index].extensions)
			{
				str.append("*.");
				str.append(ext);
				str.append(",");
			}
			str.pop_back();
			str.append(")");
			return rc<Widget>(new Label(str));
			})
		.itemCount(m_filters.size())
		.select(0)
	);

	return static_cast<ListBase*>(list);
}

bool FileDialog::openFile()
{
	clear();
	m_action = Action::Open;
	return makeDialog();
}

bool FileDialog::saveFileAs(const std::filesystem::path& fileName)
{
	if (fileName.empty()) return false;

	clear();
	m_action = Action::Save;

	if (fileName.has_parent_path() && is_directory(fileName.parent_path()))
	{
		startDirectory(fileName.parent_path());
		return makeDialog(to_utf8(fileName.filename()));
	}
	else if (fileName.has_filename() || fileName.has_extension())
	{
		return makeDialog(to_utf8(fileName.filename()));
	}

	return false;
}

bool FileDialog::selectDirectory()
{
	clear();
	m_action = Action::Directory;
	return makeDialog();
}

std::string FileDialog::getDialogTitle()
{
	if (!m_title.empty()) return m_title;
	switch (m_action)
	{
	case FileDialog::Action::Open: return getStr(StringId::OpenFile);
	case FileDialog::Action::Save:  return getStr(StringId::SaveFileAs);
	case FileDialog::Action::Directory: return  getStr(StringId::SelectDirectory);
	}
	return "";
}

std::string FileDialog::getButtonTitle()
{
	switch (m_action)
	{
	case FileDialog::Action::Open: return getStr(StringId::Open);
	case FileDialog::Action::Save:  return getStr(StringId::Save);
	case FileDialog::Action::Directory: return  getStr(StringId::Select);
	}
	return "";
}

void FileDialog::clear()
{
	m_selectedFile.clear();
}

void FileDialog::setResultFromFileList(const std::filesystem::path& p)
{
	clear();

	if (m_action == Action::Directory)
	{
		if (exists(p))
			m_selectedFile = p;
	}
	else if (is_regular_file(p))
	{
		m_edit->text(to_utf8(p.filename()));
		m_selectedFile = p;
	}
}

FileDialog& FileDialog::filter(const std::string& description,
	std::vector<std::string>&& extensions)
{
	if (extensions.size() == 0) return *this;
	m_filters.push_back(Filter{ description, extensions });
	return *this;
}

FileDialog& FileDialog::defaultExtension(const std::string& extension)
{
	m_defExt = extension;
	return *this;
}

FileDialog& FileDialog::overwritePrompt(bool value)
{
	m_overwrite = value;
	return *this;
}

string FileDialog::getStr(StringId id)
{
	return Globals::getString(id);
}

bool FileDialog::matchesExtFilter(const path& p)
{
	if (m_action == Action::Directory) return true;

	if (!p.has_extension()) return false;
	auto fileExt = to_utf8(p.extension()).substr(1);

	auto& filter = m_filters[m_ext->selected()];
	for (auto& ext : filter.extensions)
	{
		if (!ext.empty() && ext.back() == '*') return true;
		if (compare_nocase(fileExt, ext) == 0)
			return true;
	}

	return false;
}

bool isAllFiles(const string& ext)
{
	return ext.empty() || ext.back() == '*';
}

void FileDialog::changeExtension(size_t extIndex)
{
	string filename = m_edit->text();
	if (filename.empty()) return;

	path filePath(to_path(filename));
	if (filePath.has_extension() && !isAllFiles(m_filters[extIndex].extensions[0]))
	{
		filePath.replace_extension(m_filters[extIndex].extensions[0]);
		m_edit->text(to_utf8(filePath));
	}
}

void FileDialog::DirText::renderSingleLine(Graphics& g, const Size& contentSize,
	const Point& pos, const std::string& text)
{
	Size textSize = g.getTextSize(text);
	if (textSize.width < contentSize.width)
		Text::renderSingleLine(g, contentSize, pos, text);
	else
	{
		g.setTextHAlign(HAlign::Right);
		g.drawText(Point(contentSize.width, pos.y), text);
	}
}


void FileDialog::onShowModal()
{
	if (m_action == Action::Save) {
		m_edit->focus();
		m_edit->moveCursorToEnd();
		m_edit->selectAll();
	}
}

void FileDialog::InnerDialog::onInit()
{
	Dialog::onInit();
	ASSERT(m_fileDialog);
	m_fileDialog->onShowModal();
}

//////////////////////////////////////////////////////////////////////////////
// ProgressDialog


ProgressDialog::ProgressDialog(ProgressType type, const std::string& message, size_t maxValue) :
	ProgressDialog(type, Dim::WrapContent, "", message, maxValue) {}

ProgressDialog::ProgressDialog(ProgressType type, const std::string& title, const std::string& message, size_t maxValue)
	: ProgressDialog(type, Dim::WrapContent, title, message, maxValue) {}

ProgressDialog::ProgressDialog(ProgressType type, Dim width, const std::string& title,
	const std::string& message, size_t maxValue)
{
	m_style = Theme::current().ProgressDialog;

	m_dlg = new InnerDialog(title);
	m_dlg->maxWidth(width.isWrapContent() ? m_style.maxWidth : width);
	m_dlg->minWidth(100);
	m_dlg->showCloseButton(false);

	m_type = type;
	m_message = message;
	m_max = maxValue > 0 ? maxValue : m_max;
}

void ProgressDialog::style(const ProgressDialogStyle& style)
{
	m_style = style;
}

void ProgressDialog::show(std::function<void(ProgressDialog& dialog)> handler)
{
	if (!handler) return;
	LOCK_CALL(m_isShowCall);

	start();
	m_cancelled = false;
	m_dlg->show([this, &handler]() {
		handler(*this);
		});
}

std::string ProgressDialog::showModal()
{
	LOCK_CALL_(m_isModalCall, std::string());

	start();
	m_cancelled = false;
	m_dlg->showModal();
	return m_modalMessage;
}

void ProgressDialog::closeModal(const std::string& message)
{
	if (!m_isModalCall) return;

	m_modalMessage = message;

	m_dlg->invokeOnUiThread([this] {
		if (started())
			m_dlg->close();
		});
}

void ProgressDialog::updateProgress(size_t currentValue,
	const std::string& message)
{
	m_dlg->invokeOnUiThread([this, currentValue, message] {
		if (!started()) return;

		if (!message.empty()) m_text->text(message);

		if (!m_progress->isInfinite()) {
			size_t val = std::clamp(currentValue, (size_t)0, m_max);
			double perc = (long double)val / (long double)m_max * 100.0;
			m_progress->value(perc);
		}
		});

	if (!m_isModalCall)
		m_dlg->pollEvents();
}

void ProgressDialog::hideCancelButton()
{
	m_hideCancel = true;
}

void ProgressDialog::showTitle(bool show)
{
	m_dlg->showTitle(show);
}

bool ProgressDialog::cancelled()
{
	return m_cancelled;
}

void ProgressDialog::maximum(size_t maxValue)
{
	m_dlg->invokeOnUiThread([this, maxValue] {
		m_max = maxValue > 0 ? maxValue : 100;
		});
}

void ProgressDialog::start()
{
	if (started()) return;

	const bool linear = (m_type == ProgressType::Linear ||
		m_type == ProgressType::LinearInfinite);

	m_dlg->content(Column({
		iif(linear, Column({
			m_text = Text(m_message, m_style.messageStyle).alignCenter(),
			m_progress = Progress(m_type, m_style.linearStyle)
					.maximum(100).expandWidth()
		}), Row({
			m_progress = Progress(m_type, m_style.circularStyle).maximum(100),
			m_text = Text(m_message, m_style.messageStyle)
		}).alignCenter()),

		Button(Globals::getString(StringId::Cancel))
			.alignCenter()
			.visibility(m_hideCancel ? Visibility::Collapsed : Visibility::Visible)
			.onClick([this] { cancelPressed(); })
		}).padding(m_style.padding).expandWidth()
			);

}

void ProgressDialog::cancelPressed()
{
	m_cancelled = true;
	m_text->text(Globals::getString(StringId::Cancelling));
}

}
