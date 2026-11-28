#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <memory>
#include <compare>
#include <array>
#include <filesystem>
#include <algorithm>

#include <appui/appui.h>
using namespace ui;

using namespace std;
using namespace std::filesystem;

class SchemeEditor : public AppWindow
{
	const char* DEF_NAME = "AppScheme";
	const char* DEF_PATH = "NewScheme.scheme";

	struct State : public ChangeNotifier {	
		string schemeName;
		bool setSchemeName(const string& name) {
			schemeName = name;
			notify<&State::schemeName>();
			return true;
		}
	};

	Scheme& scheme;
	State state;
	path schemePath = DEF_PATH;
	bool isEdited = false;
public:
	SchemeEditor() : scheme(Scheme::current())
	{
		appName("AppUI Scheme Editor");
		size(1100, 600);
		center();

		menu()
			.background(Color(210))
			.items({
			MenuItem("Open Scheme...").onClick([this] { openScheme(); }),
			MenuItem("Save Scheme...").onClick([this] { saveScheme(); })
				});

		state.setSchemeName(DEF_NAME);
		updateTitle();
		init();
	}

	void openScheme() {

		if (!onClosing()) return;

		FileDialog fd("Open Scheme");
		fd.defaultExtension("scheme");
		fd.filter("Scheme", { "scheme" });
		if (fd.openFile()) {
			Settings s;
			if (s.load(fd.result())) {
				forEachVar([&s](const string& name, string& val) {
					val = s.get(name, "");
					return !val.empty();
					});
				state.setSchemeName(s.get("schemeName", DEF_NAME));
				schemePath = fd.result();
				reloadTheme();
				updateTitle();
				isEdited = false;
			}
		}
	}

	bool saveScheme() {
		FileDialog fd("Save Scheme As...");
		fd.startDirectory(schemePath);
		fd.defaultExtension("scheme");
		fd.filter("Scheme", { "scheme" });
		if (fd.saveFileAs(schemePath)) {
			Settings s;
			forEachVar([&s](const string& name, string& val) {
				s.set(name, val); return false;
				});
			s.set("schemeName", state.schemeName);
			s.save(fd.result());
			schemePath = fd.result();
			updateTitle();
			isEdited = false;
			return true;
		}
		return false;
	}

	bool onClosing() override {
		if (isEdited) {
			auto res = messageBoxYesNoCancel("The scheme has been changed.\nWould you like to save it?");
			return ((res == MButton::Yes && saveScheme()) || res == MButton::No);
		}
		return true;
	}

	void updateTitle()
	{
		title(appName() + " - " + utf::to_utf8(schemePath.stem()));
	}

	///////////////////////////////////////////////////////////////////////////////////
	rc<Column> widgets;
	rc<ListBox> schList;
	rc<TextEdit> schNameEdit;
	vector<string> fonts{ "Regular", "Bold", "Mono" };
	vector<string> fontID{Font::Regular, Font::Bold, Font::Mono};
	void init()
	{
		isEdited = false;

		content(Row({
			widgets = Column().expandWidth().expandHeight(),
			Column().width(310).children({
			Row({ Label("Scheme").font(Font::Bold).fontSize(18),
				Button("Copy Code").onClick([this] { copyCode();  })
					.font(Font::Bold)
					.textColor(Color::DodgerBlue),
				CheckBox("Disabled").onChange([this](bool checked) {
						enableWidgets(!checked);
					}),
				Button("Reset").onClick([this] { resetScheme(); })
				}),
			Row({
				Label("Scheme class name:"),
				schNameEdit = TextEdit()
					.bind<&State::schemeName, &State::setSchemeName>(&state)
					.validator(StringValidator(2)
								.error("The name must contain two or more characters.")
								.defaultValue(DEF_NAME))
					.expandWidth()
				}),
			schList = ListBox()
			.expandWidth()
			.expandHeight()
			.background(Color::White)
			.showSelection(false)
			.items({
				nb("Global"),
				sr("windowColor", ColorChooser().bind<&Scheme::windowColor>(&scheme)),
				sr("dialogColor", ColorChooser().bind<&Scheme::dialogColor>(&scheme)),
				sr("popupColor", ColorChooser().bind<&Scheme::popupColor>(&scheme)),
				sr("accentColor", ColorChooser().bind<&Scheme::accentColor>(&scheme)),
				sr("accentForeColor", ColorChooser().bind<&Scheme::accentForeColor>(&scheme)),
				sr("accentBackColor", ColorChooser().bind<&Scheme::accentBackColor>(&scheme)),
				sr("menuBackColor", ColorChooser().bind<&Scheme::menuBackColor>(&scheme)),
				sr("scrollerColor", ColorChooser().bind<&Scheme::scrollerColor>(&scheme)),
				sr("scrollerBackColor", ColorChooser().bind<&Scheme::scrollerBackColor>(&scheme)),
				sr("tooltipColor", ColorChooser().bind<&Scheme::tooltipColor>(&scheme)),
				sr("shadowColor", ColorChooser().bind<&Scheme::shadowColor>(&scheme)),
				sr("shadowSize", SpinBox(0,10).bind<&Scheme::shadowSize>(&scheme)),
				nb("Widget Font"),
				sr("font", ComboBox(fonts).select(0).onChange([this](size_t index) {
							scheme.font = fontID[index];
							scheme.notifyAll();
						})
				),
				sr("fontSize", SpinBox(8,25).bind<&Scheme::fontSize>(&scheme)),
				sr("textColor", ColorChooser().bind<&Scheme::textColor>(&scheme)),
				nb("Widget Colors"),
				sr("backColor", ColorChooser().bind<&Scheme::backColor>(&scheme)),
				sr("cursorColor", ColorChooser().bind<&Scheme::cursorColor>(&scheme)),
				sr("selectedColor", ColorChooser().bind<&Scheme::selectedColor>(&scheme)),
				sr("selectedAltColor", ColorChooser().bind<&Scheme::selectedAltColor>(&scheme)),
				sr("hoveredColor", ColorChooser().bind<&Scheme::hoveredColor>(&scheme)),
				sr("focusedColor", ColorChooser().bind<&Scheme::focusedColor>(&scheme)),
				sr("disabledColor", ColorChooser().bind<&Scheme::disabledColor>(&scheme)),
				sr("disabledOpacity", SpinBox(0,1,0.1).bind<&Scheme::disabledOpacity>(&scheme)),
				sr("errorColor", ColorChooser().bind<&Scheme::errorColor>(&scheme)),
				sr("linkColor", ColorChooser().bind<&Scheme::linkColor>(&scheme)),
				nb("Border"),
				sr("borderColor", ColorChooser().bind<&Scheme::borderColor>(&scheme)),
				sr("borderWidth", SpinBox(0,4).bind<&Scheme::borderWidth>(&scheme)),
				sr("cornerRadius", SpinBox(0,8).bind<&Scheme::cornerRadius>(&scheme)),
				nb("Spacing"),
				sr("margin", SpinBox(0,20).bind<&Scheme::margin>(&scheme)),
				sr("padding", SpinBox(0,20).bind<&Scheme::padding>(&scheme))
			})
			})
		}));

		enableSchemeChangeNotify();
		reloadWidgets();
	}

	void enableSchemeChangeNotify() {
		scheme.onChange([this] {
			reloadTheme();
			isEdited = true;
			});
	}

	void reloadTheme() {
		Theme::reload();
		reloadWidgets();
	}

	std::vector<std::string> strings = { "List item 1", "List item 2", "List item 3",
		"List item 4", "List item 5", "List item 6", "List item 7", "List item 8" };

	struct Album {
		std::string album;
		std::string artist;
		int year;
	};

	shared_ptr<VectorModel<Album>> albums{ new VectorModel<Album> {
	{ "Highway 61", "Bob Dylan", 1965 },
	{ "Rubber Soul", "The Beatles", 1965 },
	{ "What's Going On", "Marvin Gaye", 1971 },
	{ "Kind of Blue", "Miles Davis", 1959},
	{ "Exile on Main", "The Rolling Stones", 1972},
	{ "Paranoid", "Black Sabbath", 1970},
	{ "The Dark Side of the Moon", "Pink Floyd", 1973} } };

	rc<TextEdit> disEdit;

	void reloadWidgets() {
		const float space = 15;
		rc<TextEdit> selEdit, error;
		rc<Button> dialogBtn;
		widgets->background(Scheme::current().windowColor);
		widgets->border(1, Color(120), 3);
		widgets->margin(6);
		widgets->shadowColor(Color::Gray.withOpacity(0.7f));
		widgets->shadowSize(8);
		widgets->minWidth(600);
		widgets->children({
			Row({ Menu().expandWidth().items({
				MenuItem("File").items({
					MenuItem("New"),
					MenuItem("Open").items({
						MenuItem("Image"),
						MenuItem("Document")
					}),
				}),
				MenuItem("View"), 
				MenuItem("Window"), 
				MenuItem("Help")})}),
			Spacer(space),
			Row({
				Label("Text label"), 
				TextEdit().text("TextEdit").width(100),
				selEdit = TextEdit().text("Selected").width(120),
				disEdit = TextEdit().text("Disabled"),
				error = TextEdit().text("Error").readOnly(true).background(CS.errorColor).width(80),
				Text("Long wrapped text string").width(100), Label(Icons::ArrowLeft),
				Label(Icons::ArrowRight), Divider(),
				Label("Color popup:"), ColorChooser(Color::LightGreen)
			}),
			Spacer(space),
			Row({
				Button("Button"),
				OutlinedButton("Outlined Button"),
				TextButton("Text Button"),
				ToggleButton(Icons::Star).pressed(true),
				ToggleButton(Icons::ContentSave).pressed(true),
				Divider(),
				ToggleBox({ToggleButton(Icons::WeatherRainy), 
						ToggleButton(Icons::WeatherCloudy)}).select(0),
				Divider(),
				Switch(), Switch().isOn(true),
				Knob(0, 40).value(20).size(40),
				Divider(),
				CheckBox("CheckBox").checked(true),
				RadioBox<int>({{"Radio1",1}, {"Radio2",2}}).value(1)
			}),
			Spacer(space),
			Row({
				Slider().range(1,200).width(200).value(100),
				Progress(100).width(100).value(50),
				Progress(100, ProgressType::Circular).circleWidth(5).value(25),
				Progress(ProgressType::LinearInfinite).width(140),
				Progress(ProgressType::CircularInfinite),
				Divider(),
				SpinBox(0, 30).value(10)
			}),
			Spacer(space),
			Row({
				MTextEdit().width(300).height(100).text(
R"(A C++ program is a sequence of text files 
that contain declarations.
They undergo translation to become an
executable program, which is executed
when the C++ implementation calls its
main function.)"),
                ListBox().height(130).expandWidth().items(strings).multiSelect().select(0),
				TableView().height(130).width(350).columns({
					TableColumn("Album"),TableColumn("Artist"),TableColumn("Year")})
					.model(albums)
					.builder([this](size_t row) {
						return TableRow({
							Label(albums->at(row).album),
							Label(albums->at(row).artist),
							Label(std::to_string(albums->at(row).year)),
						}); })
                    .select(0)
			}),
			Spacer(space),
			Row({
				Column({
					Label("Popup Window"),
					TextEdit().text("Some text").expandWidth(),
					Slider().range(1,100).value(50).expandWidth()
				}).margin(10).expandWidth().background(Scheme::current().popupColor)
				  .border(Scheme::current().borderWidth, Scheme::current().borderColor, Scheme::current().cornerRadius),
				Dialog("Dialog Window")
					.width(300).margin(8)
					.content(Column({
							Text("/Documents/todo.txt\nSave the file?")
								.textAlignCenter()
								.alignCenter(),
							Row({
								dialogBtn = Button("Yes"), Button("No")
							}).alignCenter()
						}).expandWidth())
					.defaultButton(dialogBtn),
				ComboBox({"ComboBox item 1", 
                        "ComboBox item 2",
                        "ComboBox item 3"}
				).select(0)
			}),
			Button("Open file dialog").onClick([] {
						FileDialog fd("Open");
						if (fd.openFile())
						messageBox(fd.result().string());
					})
		});

		disEdit->enabled(false);
		error->focus();
		selEdit->selectAll(); 
		selEdit->focus();
	}

	void enableWidgets(bool enable) {
		widgets->enabled(enable);
		disEdit->enabled(false);
	}

	void resetScheme() {
		schemePath = DEF_PATH;
		updateTitle();
		Scheme::current() = Scheme();
		Theme::reload();
		isEdited = false;
		init();
	}

private:
	rc<Text> nb(const std::string& title)
	{
		return Text(title).textColor(Color::Blue).fontSize(15)
			.expandWidth().background(Color(232));
	}
	rc<Row> sr(const char* name, const rc<Widget>& w)
	{
		return Row({ Text(name).expandWidth(), w });
	}

	void copyCode() 
	{
		if (schNameEdit->text().empty())
			state.setSchemeName(DEF_NAME);

		std::ostringstream out;
		out << "// header\n\n";
		out << "#pragma once\n";
		out << "#include <appui/appui.h>\n\n";
		out << "struct " << state.schemeName << " : public Scheme{\n";
		out << "  " << state.schemeName << "() { \n";

		for (size_t i = 0; i < schList->itemCount(); i++) {
			rc<Row> row = schList->item(i).dyn_cast<Row>();
			if (!row) continue;

			rc<Text> text = row->child(0).st_cast<Text>();
			out << "\t" << text->text() << " = ";

			if (rc<ColorChooser> chooser = row->child(1).dyn_cast<ColorChooser>()) {
				Color c = chooser->value();
				out << "Color(" <<
					(unsigned short)c.rgb().r << "," <<
					(unsigned short)c.rgb().g << "," <<
					(unsigned short)c.rgb().b ;
				if (c.rgb().a >= 0 && c.rgb().a != 255)
					out << "," << c.rgb().a << ");\n";
				else 
					out << ");\n";
			}
			else if (rc<SpinBox> spin = row->child(1).dyn_cast<SpinBox>()) {
				out << spin->value() << ";\n";
			}
			else if (rc<ComboBox> cb = row->child(1).dyn_cast<ComboBox>()) {
				out << "Font::" << fonts[cb->selected()] << ";\n";
			}
		}

		out << "  }\n};\n\n";
		out << "// main.cpp\n\n";
		string schemeLC = utf::to_lower(state.schemeName);
		out << state.schemeName << " " << schemeLC << "; \n\n";
		out <<	"void main() { \n" << 
			"\tScheme::setCurrent(" << schemeLC << "); \n" <<
			"\tTheme::reload();\n\n" <<
			"\tAppWindow app;\n" << 
			"\tapp.run();\n}\n";

		ui::setClipboard(out.str());

		showNotification("Copied to the clipboard", 2000);
	}
	
	template <class T>
    size_t indexOf(const std::vector<T>& v, const T& value) {
        auto it = std::find(v.begin(), v.end(), value);
        return static_cast<size_t>(std::distance(v.begin(), it));
    }  

	void forEachVar(const function<bool(const string& name,
		string& val)> func) {

		scheme.onChange(nullptr);
		
		for (size_t i = 0; i < schList->itemCount(); i++) {
			rc<Row> row = schList->item(i).dyn_cast<Row>();
			if (!row) continue;

			rc<Text> text = row->child(0).dyn_cast<Text>();
			assert(text);

			if (rc<ColorChooser> chooser = row->child(1).dyn_cast<ColorChooser>()) {
				string val = chooser->value().toHex();
				if (func(text->text(), val))
					chooser->value(Color::fromHex(val));
			}
			else if (rc<SpinBox> spin = row->child(1).dyn_cast<SpinBox>()) {
				float val = spin->value();
				string str = val < 0 ? to_string(val) + "f" : to_string(val);
				if (func(text->text(), str))
					spin->value(stof(str));
			}
			else if (rc<ComboBox> cb = row->child(1).dyn_cast<ComboBox>()) {
				string val = fonts[cb->selected()];
				if (func(text->text(), val))
					cb->select(indexOf(fonts, val));
			}
		}

		enableSchemeChangeNotify();
	}
};

int main()
{
	SchemeEditor app;
	app.run();
	return 0;
}
