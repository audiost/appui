#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <vector>
#include <appui/appui.h>

// This template implements a scaffold for an application that can
// open and save a file. It demonstrates how to add a menu, toolbar, and application
// content.
//
// For safety, the template only imitates file saving.

using namespace ui;

class App : public AppWindow
{
	// app's state
	std::string documentFilePath;
	const char* documentExt = "txt";
	bool isDocumentEdited = false;
	const char* SETTINGS = "app.settings";
	Settings settings;

	// content widgets
	rc<MTextEdit>	placeholder;
public:
	App() {
		appName("AppUI Template");
		settings.load(ui::appSettingsDirectory().append(appName()).append(SETTINGS));
	}

protected:
	void onLoad()
	{
		size(1000, 600);
		center();
		initMenu();

		// declare the scaffold
		content(Column().expand().background(Color::White).children({
			// toolbar
			Row({
				ToolButton(Icons::FileOutline).textColor(Color::DarkSlateGray)
					.onClick([this] { newFile(); }),
				ToolButton(Icons::FolderOpenOutline).textColor(Color::DarkGoldenrod)
					.onClick([this] { openFile(); }),
				ToolButton(Icons::ContentSaveOutline).textColor(Color::MediumBlue)
					.onClick([this] { saveFile(); })
			}).expandWidth().background(Scheme::current().menuBackColor),
			
			// app's content - replace with your own code
			placeholder = MTextEdit().expand().borderWidth(0)
		}));

		newFile();
	}

	void newDocument() {
		placeholder->focus();
		placeholder->text("Some text");
		showNotification("New document", 1500, VAlign::Bottom);
	}

	bool openDocument(const std::string& filePath) {
		placeholder->text(filePath);
		showNotification("Document opened", 1500, VAlign::Bottom);
		return true;
	}

	bool saveDocument(const std::string& filePath) {
		placeholder->text(filePath);
		settings.set("recent", filePath);
		showNotification("Document saved", 1500, VAlign::Bottom);
		return true;
	}

	void onClosed() override {
		// uncomment to save the application settings
		// settings.save(ui::appSettingsDirectory().append(appName()).append(SETTINGS));
	}

	void initMenu() {
		// add menu items
		menu().items({
			MenuItem("File").items({
				MenuItem("New").key(MenuMod().cmdCtrl(), Key::N, cmdCtrl("N"))
					.onClick([this] { newFile(); }),
				MenuItem("Open").key(MenuMod().cmdCtrl(), Key::O, cmdCtrl("O"))
					.onClick([this] { openFile(); }),
				MenuItem("Save").key(MenuMod().cmdCtrl(), Key::S, cmdCtrl("S"))
					.onClick([this] { saveFile(); }),
				MenuItem("Save As...")
					.onClick([this] { saveFileAs(); }),
				MenuSeparator(),
				MenuItem("Quit").key(MenuMod().cmdCtrl(), Key::Q, cmdCtrl("Q"))
					.onClick([this] { close(); })
			}),
			MenuItem("Help").items({
				MenuItem("About...").onClick([this]() {
					messageBox(appName() + "\nVersion 1.0");
					})
				})
			});
	}

	// change the menu shortcut abbreviation depending on the current operating system
	std::string cmdCtrl(const std::string& keyName) {
		return ui::systemId() == SystemId::MacOS ? "Cmd+" + keyName : "Ctrl+" + keyName;
	}

	/////////////////////////////////////////////////////////////////////
	// Implementation
private:
	bool isNewDocument = false;

	void newFile() {
		if (!saveCurrentFile()) return;

		isNewDocument = true;
		isDocumentEdited = true;
		documentFilePath = "Untitled";
		setTitle(documentFilePath);
		newDocument();
	}

	void openFile() {
		if (!saveCurrentFile()) return;

		FileDialog dialog;
		dialog.startDirectory(ui::homeDirectory().append("Documents"));
		dialog.filter("Document", { documentExt });

		if (dialog.openFile() &&
			openDocument(utf::to_utf8(dialog.result())))
		{
			isNewDocument = false;
			isDocumentEdited = false;
			documentFilePath = utf::to_utf8(dialog.result());
			setTitle(documentFilePath);
		}
	}

	bool saveFile() {
		if (isDocumentEdited && isNewDocument && !saveFileAs()) 
			return false;

		if (saveDocument(documentFilePath)) {
			isDocumentEdited = false;
			isNewDocument = false;
			setTitle(documentFilePath);
			return true;
		}

		return false;
	}

	bool saveFileAs() {
		FileDialog dialog;
		dialog.startDirectory(ui::homeDirectory().append("Documents"));
		dialog.filter("Document", { documentExt });
		dialog.defaultExtension(documentExt);

		if (dialog.saveFileAs(documentFilePath) && 
			saveDocument(utf::to_utf8(dialog.result())))
		{
			isDocumentEdited = false;
			isNewDocument = false;
			documentFilePath = utf::to_utf8(dialog.result());
			return true;
		}
		return false;
	}

	bool onClosing() override {
		return saveCurrentFile();
	}

	void setTitle(const std::string& text) {
		title(appName() + " - " + text);
	}

	bool saveCurrentFile()
	{
		if (!isDocumentEdited) return true;

		switch (messageBoxYesNoCancel("The file has been changed."
			"\nSave the file?", MBIcon::Question))
		{
		case MButton::Yes:
		{
			if (isNewDocument)
				return saveFileAs();
			else
				return saveFile();
		}

		case MButton::Cancel: return false;
		}

		return true;
	}
};

int main()
{
	App app;
	app.run();
	return 0;
}


