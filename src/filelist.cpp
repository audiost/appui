// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/filelist.h>
#include <appui/system.h>
#include <appui/icons.h>
#include <appui/spacer.h>
#include <appui/utf.h>
#include "mix.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#elif defined(__linux__) || defined(__APPLE__)
#include <sys/stat.h>
#endif

using namespace filesystem;
using namespace std;
bool hasDrives();
vector<path> getDrives();
bool isDotDot(const string& value) { return value == ".."; }

namespace ui
{

bool isRootPath(const path& p)
{
	return (p.empty() || p == "/");
}

void makeRootPath(path& p)
{
	p = "/";
}

FileList::FileList() : FileList(Theme::current().FileList)
{}

FileList::FileList(const FileListStyle& style)
{
	applyStyle(style);
	m_folder = homeDirectory();
}

FileList& FileList::selectPath(const path& path)
{
	m_history.clear();
	changeLocation(path);
	return *this;
}

path FileList::selectedPath()
{
	if (!hasSelected()) return path();
	return getItemPath((int64_t)selected());
}

std::filesystem::path FileList::currentDirectory()
{
	return m_folder;
}

FileList& FileList::showFiles(bool value)
{
	m_showFiles = value;
	refresh();
	return *this;
}

FileList& FileList::showHidden(bool value)
{
	m_showHidden = value;
	refresh();
	return *this;
}

FileList& FileList::onDirectoryChange(std::function<void(const std::filesystem::path& path)> func)
{
	m_onDirChange = func;
	return *this;
}

FileList& FileList::onSelectionChange(std::function<void(const path& location)> func)
{
	m_onSelChange = func;
	return *this;
}

FileList& FileList::onSubmit(std::function<void(const path& location)> func)
{
	m_onSubmit = func;
	return *this;
}

FileList& FileList::onFilter(std::function<bool(const std::filesystem::path& path)> func)
{
	m_onFilter = func;
	return *this;
}

void FileList::reload()
{
	updateFileList();
}

void FileList::onInit()
{
	super::onInit();
	super::onSelectionChange([this](const Selection& selection)
		{
			raiseOnSelectionChange(selection[0]);
		});
	super::onSubmit([this](int64_t index)
		{
			selectionSubmitted(index);
		});
	updateFileList();
}

bool FileList::isFiltered(const std::filesystem::path& path)
{
	if (!active()) return false;
	LOCK_CALL_(m_eventCall, false);

	if (m_onFilter)
		return m_onFilter(path);
	return true;
}

bool FileList::isDotDot(int64_t index)
{
	const string& text = m_items[index]->child(1).st_cast<Label>()->text();
	return ::isDotDot(text);
}

path FileList::getItemPathForEnter(int64_t itemIndex)
{
	auto file = getFileIndex(itemIndex);
	if (file < 0) // dotdot
		return m_folder.parent_path();
	return m_files[file];
}

path FileList::getItemPath(int64_t itemIndex)
{
	auto file = getFileIndex(itemIndex);
	if (file < 0) // dotdot
		return m_folder;
	return m_files[file];
}

int64_t FileList::getFileIndex(int64_t itemIndex)
{
	if (isDotDot(itemIndex))
		return -1;
	return m_files.size() < m_items.size() ? itemIndex - 1 : itemIndex;
}

void FileList::raiseOnSelectionChange(size_t index)
{
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onSelChange)
	{
		auto file = getFileIndex(index);
		if (file >= 0) m_onSelChange(m_files[file]);
	}
}

void FileList::selectionSubmitted(int64_t itemIndex)
{
	path selection = getItemPathForEnter(itemIndex);

	if (is_directory(selection))
	{
		if (selection == m_folder)
			makeRootPath(selection);

		int prevFolderIndex = -1;

		if (isDotDot(itemIndex) && m_history.find(hash_value(m_folder)) != m_history.end())
			prevFolderIndex = m_history[hash_value(m_folder)];

		m_folder = selection;
		updateFileList();

		if (prevFolderIndex >= 0)
			select(prevFolderIndex);
		else
		{
			if (m_showDotDot) select(0);
			m_history[hash_value(selection)] = (int)itemIndex;
		}

		return;
	}

	raiseOnSubmit(selection);
}

void FileList::raiseOnSubmit(const path& p) {
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onSubmit && is_regular_file(p))
		m_onSubmit(p);
}

size_t FileList::itemCount() const
{
	return m_items.size();
}

rc<Widget> FileList::getItem(size_t index)
{
	return m_items.at(index);
}

void FileList::onKeyDown(KeyEvent& e)
{
	super::onKeyDown(e);
	if (e.handled()) return;

	if (e.key == Key::Backspace)
	{
		e.handled();
		goBack();
	}
}

vector<path> FileList::getDirectoryItems(const path& dirPath)
{
#ifdef _WIN32
	if (isRootPath(dirPath))
		return getAvailableVolumes();
#endif

	vector<path> items;
	auto iter = directory_iterator(dirPath, directory_options::skip_permission_denied);

	for (const auto& entry : iter) {
		if (!is_directory(entry) && !isFiltered(entry)) continue;
		if (!m_showFiles && entry.is_regular_file()) continue;
		if (!m_showHidden && isHiddenFile(entry)) continue;

		items.push_back(entry.path());
	}

	auto comparator = [](const path& a, const path& b) {
		bool aIsDir = is_directory(a);
		bool bIsDir = is_directory(b);
		if (aIsDir != bIsDir) {
			return aIsDir; // a is directory, b is file
		}
		return utf::compare_nocase(utf::to_utf8(a), utf::to_utf8(b)) < 0;
		};

	std::sort(items.begin(), items.end(), comparator);

	return items;
}

TextStyle getIconStyle(const FileListStyle& style, const Color& c)
{
	TextStyle text;
	text.font = style.folderIcon.font();
	text.fontSize = style.label.fontSize;
	text.textColor = c;
	return text;
}

#define ITEM_PADDING 2

void FileList::addItem(const std::string& name, FType type)
{
	rc<Row> row(new Row());
	rc<Label> label(new Label(m_style.label));
	label->padding(ITEM_PADDING);
	label->alignVCenter();

	switch (type)
	{
	case FType::Dir:
	{
		rc<Label> icon(new Label(m_style.folderIcon, getIconStyle(m_style, m_style.folderIconColor)));
		icon->padding(ITEM_PADDING);
		icon->alignVCenter();
		row->addChild(icon);

		label->text(name);
		row->addChild(label);
		break;
	}
	case FType::File:
	{
		rc<Label> icon(new Label(m_style.fileIcon, getIconStyle(m_style, m_style.fileIconColor)));
		icon->padding(ITEM_PADDING);
		icon->alignVCenter();
		row->addChild(icon);

		label->text(name);
		row->addChild(label);
		break;
	}
	case FType::DotDot:
	{
		row->addChild(new Spacer(ITEM_PADDING));
		label->text(name);
		row->addChild(label);
		break;
	}
	}

	m_items.push_back(row);
}

string getItemName(const path& p)
{
	if (p.has_filename())
		return utf::to_utf8(p.filename());
	return utf::to_utf8(p);
}

bool FileList::isRoot()
{
	return isRootPath(m_folder);
}

void FileList::goHome()
{
	m_history.clear();
	m_folder = homeDirectory();
	updateFileList();
}

void FileList::goRoot()
{
	m_history.clear();
	makeRootPath(m_folder);
	updateFileList();
}

void FileList::goBack()
{
	if (isRoot())
		return;

	int prevFolderIndex = -1;

	if (m_history.find(hash_value(m_folder)) != m_history.end())
		prevFolderIndex = m_history[hash_value(m_folder)];

	m_folder = m_folder.parent_path();
	if (m_folder == m_folder.parent_path())
		makeRootPath(m_folder);

	updateFileList();

	if (prevFolderIndex >= 0)
		select(prevFolderIndex);
}

FileList& FileList::showDotDot(bool value)
{
	m_showDotDot = value;
	updateFileList();
	return *this;
}

bool FileList::isDotDot()
{
	if (!hasSelected()) return false;
	return isDotDot((int64_t)selected());
}

void FileList::updateFileList()
{
	vclear(m_items);
	vclear(m_files);

	if (m_showDotDot && !isRootPath(m_folder))
		addItem("..", FType::DotDot);

	m_files = getDirectoryItems(m_folder);

	for (auto const& file : m_files)
		addItem(getItemName(file), is_directory(file) ? FType::Dir : FType::File);

	itemsChanged();
	refresh();

	raiseOnDirChange(m_folder);
}

void FileList::raiseOnDirChange(const path& p) {
	if (!active()) return;
	LOCK_CALL(m_eventCall);

	if (m_onDirChange) 
		m_onDirChange(p);
}

void FileList::changeLocation(const path& p)
{
	if (isRootPath(p))
	{
		m_folder = path("/");
		updateFileList();
	}
	else if (is_regular_file(p))
	{
		m_folder = p.parent_path();
		updateFileList();
	}
	else if (is_directory(p))
	{
		m_folder = p;
		updateFileList();
	}
}

void FileList::applyStyle(const FileListStyle& style)
{
	super::applyStyle(style);
	m_style = style;
}

}


vector<path> getDrives()
{
#ifdef _WIN32
	vector<path> drives;
	char szDrvMsg[] = "A:\\";
	ULONG uDriveMask = _getdrives();

	if (uDriveMask > 0)
	{
		while (uDriveMask)
		{
			if (uDriveMask & 1)
				drives.push_back(szDrvMsg);

			++szDrvMsg[0];
			uDriveMask >>= 1;
		}
	}
	return drives;
#else
	return vector<path>();
#endif
}

bool hasDrives()
{
#ifdef _WIN32
	return _getdrives() > 0;
#else
	return false;
#endif
}
