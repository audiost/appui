/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <filesystem>
#include <map>
#include <appui/text.h>
#include <appui/layout.h>
#include <appui/list.h>
#include <appui/utf.h>

namespace ui
{

/// File system list widget with navigation and selection.
/// @copydetails filelist
class FileList : public CustomList<FileList>
{
	using super = CustomList<FileList>;
public:
	/// Creates a file list.
	FileList();
	/// Creates a file list with the given style.
	/// @param style File list style.
	FileList(const FileListStyle& style);
	/// Selects a path in the list.
	/// @param path Path to select.
	FileList& selectPath(const std::filesystem::path& path);
	/// Returns the selected path.
	std::filesystem::path selectedPath();
	/// Returns the current directory.
	std::filesystem::path currentDirectory();
	/// Returns whether the current directory is root.
	bool isRoot();
	/// Navigates to the home directory.
	void goHome();
	/// Navigates to the root directory.
	void goRoot();
	/// Navigates to the parent directory.
	void goBack();
	/// Enables/disables showing the ".." entry.
	/// @param value Whether to show "..".
	FileList& showDotDot(bool value);
	/// Returns whether the ".." entry is currently selected.
	/// @return true if the currently selected item is "..".
	bool isDotDot(); // return true if the currently selected item is ".."
	/// Enables/disables showing non-directory files.
	/// @param value Whether to show files.
	FileList& showFiles(bool value);
	/// Returns whether files are shown.
	bool showFiles() const { return m_showFiles; }
	/// Enables/disables showing hidden items.
	/// @param value Whether to show hidden items.
	FileList& showHidden(bool value);
	/// Returns whether hidden items are shown.
	bool showHidden() const { return m_showHidden; }
	/// Registers an event handler invoked when the directory changes.
	/// @param func Event handler receiving the new directory path.
	FileList& onDirectoryChange(std::function<void(const std::filesystem::path& path)> func);
	/// Registers an event handler invoked when the selection changes.
	/// @param func Event handler receiving the new selection path.
	FileList& onSelectionChange(std::function<void(const std::filesystem::path& path)> func);
	/// Registers an event handler invoked on submit/confirm.
	/// @param func Event handler receiving the submitted path.
	FileList& onSubmit(std::function<void(const std::filesystem::path& path)> func);
	/// Registers a filter predicate for items.
	/// @param func Predicate receiving an item path.
	FileList& onFilter(std::function<bool(const std::filesystem::path& path)> func);
	/// Reloads the list contents for the current directory.
	void reload();

	UIWIDGET(FileList)
protected:
	void onInit() override;
	size_t itemCount() const override;
	rc<Widget> getItem(size_t index) override;
	void onKeyDown(KeyEvent& e) override;
private:
	using super::onSelectionChange;
	using super::onSubmit;
	using super::select;
	using super::selected;
	using super::itemsChanged;

	bool isFiltered(const std::filesystem::path& path);
	bool isDotDot(int64_t index);
	std::filesystem::path getItemPathForEnter(int64_t itemIndex);
	std::filesystem::path getItemPath(int64_t itemIndex);
	int64_t getFileIndex(int64_t itemIndex); // returns -1 if dotdot
	void raiseOnSelectionChange(size_t index);
	void selectionSubmitted(int64_t itemIndex);
	void raiseOnSubmit(const std::filesystem::path& p);
	enum class FType { Dir, File, DotDot };
	std::vector<std::filesystem::path> getDirectoryItems(const std::filesystem::path& dirPath);
	void addItem(const std::string& name, FType type);
	void updateFileList();
	void raiseOnDirChange(const std::filesystem::path& p);
	void changeLocation(const std::filesystem::path& path);
	void applyStyle(const FileListStyle& style);
	std::function<void(const std::filesystem::path& path)> m_onSelChange, m_onSubmit, m_onDirChange;
	std::function<bool(const std::filesystem::path& path)>	m_onFilter;
	std::filesystem::path m_folder;
	std::vector<rc<Widget>> m_items;
	std::vector<std::filesystem::path> m_files;
	bool m_showHidden = false, m_showFiles = true, m_showDotDot = true;
	FileListStyle m_style;
	std::map<size_t, int> m_history;
	bool m_eventCall = false;
};

}
