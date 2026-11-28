#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <list>
#include <array>
#include <thread>
#include <chrono>
#include <format>
#include <filesystem>
#include <algorithm>
#include <appui/appui.h>
using namespace std;
using namespace ui;
using namespace std::chrono_literals;

class WidgetsApp : public AppWindow
{
public:
	WidgetsApp()
	{
		appName("AppUI Widgets");
		size(1000, 600);
		center();

		menu()
			.visible(true)
			.background(Color(210))
			.items({
			MenuItem("Menu").items({MenuItem("New").
					key(MenuMod().control(),Key::N, "Ctrl+N").onClick([] { messageBox("New"); }),
				MenuItem("Open").onClick([] { messageBox("Open"); }),
				MenuItem("Insert").items({
						MenuItem("Image").onClick([] { messageBox("Image"); }),
						MenuItem("Document").items({
							MenuItem("Word").onClick([] { messageBox("Word"); }),
							MenuItem("Pdf").onClick([] { messageBox("Pdf"); }),
							MenuItem("Html").onClick([] { messageBox("Html"); })
						}),
					}),
				MenuItem("Disabled").enabled(false).onClick([] { messageBox("Disabled"); }),
				MenuItem("Checked").checked(true).onClick([this](MenuItem& item)
					{ item.checked(!item.checked()); showNotification("The checked state has been changed."); }),
				MenuSeparator(),
				MenuItem("Quit").onClick([] { messageBox("Quit"); })}),
			MenuItem("Text").onClick([this] { textWidgets(); }).items({}),
			MenuItem("Buttons").onClick([this] { buttonWidgets(); }),
			MenuItem("Edit").onClick([this] { editWidget(); }),
			MenuItem("Layouts 1").onClick([this] { layoutWidgets(); }),
			MenuItem("Layouts 2").onClick([this] { layoutWidgets2(); }),
			MenuItem("Layouts 3").onClick([this] { layoutWidgets3(); }),
			MenuItem("Lists").onClick([this] { listWidgets();  }),
			MenuItem("ComboBox").onClick([this] { comboBox();  }),
			MenuItem("Table").onClick([this] { tableWidget(); }),
			MenuItem("Binding").onClick([this] { binding(); }),
			MenuItem("Dialogs").onClick([this] { dialogWidgets(); }),
			MenuItem("Misc").onClick([this] { miscWidgets(); }),
			MenuItem("Custom").onClick([this] { customWidget(); })
				});

		textWidgets();
	}

	// TEXT =============================================================================
	void textWidgets()
	{
		content(Column({
			hr("Text"),
			Text("Wrapable text: Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."),
			Text("Multi-line text (\\n): \nLorem ipsum dolor sit amet,\nconsectetur adipiscing elit,\nsed do eiusmod tempor incididunt ut labore."),
			Text("Text border and background")
				.margin(4)
				.borderWidth(2).borderBrush(Color::Orange)
				.background(Color::White),
			Text("Text with gradient background and shadow")
				.margin(6).cornerRadius(4).height(40).textAlignVCenter()
				.textColor(Color::White)
				.background(Brush::linearGradient({0,0},{0,1},Color::DodgerBlue, Color::RoyalBlue))
				.shadowSize(8),
			Text("Bold font text").font(Font::Bold).fontSize(20),
			Text("Italic font text").font(Font::Italic).fontSize(19),
			Text("Light font text").font(Font::Light).fontSize(18),
			Text("Colored text").textColor(Color::Red).fontSize(17),
			Text("Text alignment (center)")
				.expandWidth()
				.textAlignCenter(),
			Text("Text alignment (right)")
				.expandWidth()
				.textAlignRight(),
			hr("Label","Single-line text widget"),
			Label("Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."),
			hr("Label", "Text widget specialization for icons"),
			Row({
				Label(Icons::ArrowLeft), Label(Icons::ArrowRight), Label(Icons::ArrowAll)
				})
			}));
	}

	// BUTTONS ========================================================================
	rc<Text> radioInt;
	rc<Text> knobText;
	rc<Knob> knob;
	rc<Text> selToggle;

	void buttonWidgets()
	{
		Style style; style.margin = 4;

		content(Column({
			hr("Button"),
			Row(style).children({
				Button("Push button").onClick([] { messageBox("Hi!"); }),
				OutlinedButton("Outlined button"),
				TextButton("Text button"),
				Button(Icons::Star),
				Button(Icons::Play).width(40).height(40).cornerRadius(20) // circle
					.borderWidth(0).fontSize(20)
					.hoveredBrush(Brush::radialGradient(Color::Salmon.withOpacity(0.3),
							Color::Salmon.withBrightness(0.35)))
					.pressedBrush(Brush::radialGradient(Color::Salmon.withOpacity(0.3),
							Color::Salmon.withBrightness(0.7)))
					.background(Brush::radialGradient(Color::Salmon.withOpacity(0.3),
							Color::Salmon)),
			}),

			hr("ToggleButton"),
			Row(style).children({
				ToggleButton("Preview"),
				ToggleButton("Details").pressed(true),
				ToggleButton(Icons::Wifi)
			}),

			hr("ToggleBox", "Single-choice box of toggle buttons"),
			ToggleBox({ToggleButton(Icons::AlignHorizontalLeft).toolTip("Left"),
					ToggleButton(Icons::AlignHorizontalCenter).toolTip("Center"),
					ToggleButton(Icons::AlignHorizontalRight).toolTip("Right")})
					.select(1)
					.onChange([this](size_t index) {
						selToggle->text("selected: " + to_string(index));
					}),
			selToggle = Text(),

			hr("CheckBox"),
			Row(style).children({
				CheckBox("CheckBox 1").checked(true),
				CheckBox("CheckBox 2"),
				CheckBox("CheckBox 3")
			}),

			hr("Switch"),
			Row(style).children({
				Switch().isOn(true),
			}),

			hr("Knob"),
			Column(style)
				.children({
				knob = Knob(0, 10).value(1).size(40).alignCenter()
					.onChange([this](double val) {
						knobText->text(std::format("{:.1f}",val));
					}),
				knobText = Label(1)
					.text(std::format("{:.1f}",knob->value()))
					.alignCenter()
			}),

			hr("RadioBox"),
			Column(style).children({
				RadioBox<int>({{"One",1}, {"Two",2}, {"Three",3}})
					.orientation(Orientation::Horizontal)
					.onChange([this](int val) {
						radioInt->text(std::to_string(val));
					}),
				radioInt = Label("none selected")
				})
			})
		);
	}

	// TEXTEDIT ========================================================================
	void editWidget()
	{
		rc<TextEdit> edit;

		content(Column({
			hr("TextEdit"),
			TextEdit().width(300).text("Text edit widget"),
			Text(),

			hr("MTextEdit", "Multi-line text edit"),
			MTextEdit().width(350).height(80).text(
R"(A C++ program is a sequence of text files that contain
declarations.
They undergo translation to become an
executable program, which is executed when the
C++ implementation calls its main function.)"),

			hr("SpinBox"),
			SpinBox(0, 30).value(10),

			hr("TextEdit",  "Integer type validation"),
			Row({
				edit = TextEdit()
				.width(300)
				.hint("Type a number (1 - 100)")
				.validator(IntValidator(1,100)
					.error("A number is required (1 - 100)")
					.enableDefault(false)
				),
				Button("Validate and submit").onClick([edit] {
					if (!edit->validate())
						messageBox("Cannot submit, check the value.");
					else
						messageBox("Valid, submitted.");
				})
			}),

			hr("TextEdit", "Double type validation, type a number and press Enter"),
			TextEdit()
			.width(300).toolTip("Double")
			.hint("Type a number (0 - 1)")
			.validator(DoubleValidator(0,1)
				.error("A number is required(0 - 1)")
				.enableDefault(false)
			),

			hr("TextEdit", "String validation"),
			TextEdit()
			.width(300)
			.hint("Type a string (8 - 15 characters)")
			.validator(StringValidator(8,15)
				.error("A string of 8 to 15 characters is required")
			),

			hr("TextEdit", "Email with regex validation"),
			TextEdit()
			.width(300)
			.hint("Type an email")
			.validator(RegexValidator(R"(^[\w\-\.]+@([\w-]+\.)+[\w-]{2,}$)")
				.error("A valid email is required")
			)
			})
		);
	}

	// LAYOUT ==========================================================================
	void layoutWidgets()
	{
		content(Column({
			hr("Row", "Horizontal layout"),
			Row({
				Text("Type a string: "),
				TextEdit().width(200),
				Button("Search"),
				Divider(),
				Button("Options"),
				Spacer(100),
				Button("?")
			})
			.margin(8)
			.background(Color(230))
			.cornerRadius(4),

			hr("Column", "Vertical layout"),
			Column({
				Text("Type a string: "),
				TextEdit().width(200),
				Divider(),
				Button("Search").alignRight()
			})
			.margin(8)
			.background(Color(230))
			.cornerRadius(4),

			hr("SplitView", "Splits two widgets vertically or horizontally with a handle grip between"),
			SplitView(Orientation::Horizontal)
			.margin(4)
			.pane1(
				ListBox()
				.items({"List item 1", "List item 2", "List item 3"})
				.expandWidth().expandHeight(),
				300
			)
			.pane2(
				Text("Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.")
				.expandWidth().expandHeight()
			),

			hr("Container", "Wraps a single widget"),
			Container(Button("Button in\na container."))
			.margin(4)
			.padding(4)
			.background(Color::LightGreen)
			})
		);
	}

	void layoutWidgets2()
	{
		content(Column({
			hr("Grid"),
			Grid({ 200, 200, Dim::Expand }).rows({
				Button("1"), Button("2"), Button("3"),
				Button("4"), Button("5"), Button("6"),
				Button("7"), Button("8"), Button("8"),
				Button("9")
			}),
			Spacer(10),
			hr("Form", "Two-column layout"),
			Form(100).width(300)
			.row("Name", TextEdit().expandWidth())
			.row("Avatar", ComboBox(ListBox({ "Warrior","Dragon","King" })).select(0))
			.row("Subscribe", Switch())
			.row("Id", Label("100001").font(Font::Bold))
			.row(TextButton("View the terms of usage").alignCenter())
			.divider()
			.row({ Button("Save"), Button("Cancel") }, HAlign::Center)
		}));
	}

	rc<TabView> tv;
	void layoutWidgets3()
	{
		content(Column({

			hr("TabView", "Horizontal orientation"),
			tv = TabView().canClose().height(100).width(400)
			.add("Tab 1", ListBox({ "List item 1", "List item 2", "List item 3" }))
			.add("Tab 2", Text("Tab 2 content"))
			.add("Tab 3", TextEdit().text("text edit").width(150)),

			Row({
				Button("Add tab").onClick([this] {
					std::string name = "Tab " + std::string(1, 64 + rand() % 26);
					tv->add(name, Text(name + " content"));
					tv->select(tv->count() - 1);
				}),
				Button("Clear tabs").onClick([this] {
					tv->clear();
				}),
			}),

			Spacer(10),
			hr("TabView", "Vertical orientation"),
			TabView(Orientation::Vertical)
			.add(Text(Icons::Star), "Tab 1", ListBox({ "List item 1", "List item 2", "List item 3" }))
			.add(Text(Icons::Apps), "Tab 2", Text("Tab 2 content"))
			.add(Text(Icons::Beer), "Tab 3", TextEdit().text("text edit").width(150)),

			Spacer(10),
			hr("Panel", "Anchors widgets to edges"),
			Panel()
			.top(Button("top"))
			.left(Button("left "))
			.center(Button("center"))
			.right(Button("right"))
			.bottom(Button("bottom"))
			})
		);
	}

	// LISTS ==========================================================================
	std::vector<std::string> strings = { "List item 1", "List item 2", "List item 3",
		"List item 4", "List item 5", "List item 6", "List item 7", "List item 8" };
	std::list<int> numbers = { 1,2,3,4,5,6,7,8,9,10 };
	struct NameValue { std::string name; int value; };
	shared_ptr<VectorModel<NameValue>> nvModel{ new VectorModel<NameValue>{
				NameValue{"Apples", 30},
				NameValue{"Oranges", 40},
				NameValue{"Mangoes", 20} } };
	rc<Text> selected, submitted;
	rc<Image> image;
	rc<ListModelView> listMV;
	
	void listWidgets()
	{
		content(Row({ Column().width(500).children({

			hr("ListBox"),
			ListBox()
				.items(strings)
				.height(80)
				.onSelectionChange([this](const Selection& sel) {
					selected->text("Selected item: " + strings[sel.index()]);
				}),
			selected = Text(),

			hr("ListView", "Double click or press Enter to submit an item"),
			ListView()
				.builder([this](size_t item) -> rc<Widget> {
					return Text(strings[item]);
				})
				.height(90)
				.itemCount(strings.size())
				.onSubmit([this](size_t item) {
					submitted->text("Submitted item: " + strings[item]);
				}),
			submitted = Text().textColor(Color::Green),

			hr("ListModelView", "List view with a data model"),
			listMV = ListModelView()
				.model(nvModel)
				.height(130).minWidth(100)
				.builder([this](size_t item) -> rc<Widget> {
					return Row({
						Label(nvModel->at(item).name),
						Label("(" + std::to_string(nvModel->at(item).value) + ")")
						});
				}).select(0),
			Row({
				Button("Add item").onClick([this] {
						nvModel->push_back({"New item", rand() % 100});
					}),
				Button("Change item").onClick([this] {
						if (listMV->hasSelected())
							nvModel->set(listMV->selected(),
								{"Changed item", rand() % 100});
					}),
				Button("Remove item").textColor(Color::DarkRed).onClick([this] {
						if (listMV->hasSelected()) {
							size_t sel = listMV->selected();
							nvModel->erase(listMV->selected());
							listMV->selectNearest(sel);
						}
					}),
				Button("Remove all").textColor(Color::DarkRed)
						.onClick([this] { nvModel->clear(); })
			})}),
			Column({Row({
					ListBox(Orientation::Horizontal)
					.items({
						Text("Horizontal\nlist"),
						Label(Icons::TelevisionBox).fontSize(40), Label(Icons::TelevisionClassic).fontSize(40),
						Label(Icons::Phone).fontSize(40), Label(Icons::RobotVacuum).fontSize(40),
						Label(Icons::Car).fontSize(40), Label(Icons::Bus).fontSize(40)
					}).width(300),
					ListBox().showSelection(false).items({
						Text("List without selection\nwith variable sized items"),
						Label(Icons::TelevisionBox).fontSize(40), Label(Icons::TelevisionClassic).fontSize(50),
						Label(Icons::Phone).fontSize(60), Label(Icons::RobotVacuum).fontSize(70),
						Label(Icons::Car).fontSize(80), Label(Icons::Bus).fontSize(90)
					}).height(100).dividerWidth(1)
				}),

				hr("FileList"),
				FileList().expandWidth().expandHeight()
			}).margin(Margin().fromLeft(5))
			})
		);
	}

	// COMBO BOX ========================================================================
	rc<Text> cbSel;
	void comboBox()
	{
		content(Column({
			hr("ComboBox"),
			ComboBox({
					"ComboBox item 1",
					"ComboBox item 2",
					"ComboBox item 3"
                }).select(0),

			hr("ComboBox", "Uses ListModelView as a source of items"),
			ComboBox(ListModelView()
				.model(nvModel)
				.builder([this](size_t item) -> rc<Widget> {
					return Row({
						Label(nvModel->at(item).name),
						Label("(" + std::to_string(nvModel->at(item).value) + ")")
						});
				}))
				.select(0)
			}));
	}

	// TABLE VIEW =======================================================================
	struct Album {
		std::string album;
		std::string artist;
		int year;
		// for sorting by ui::VectorModel
		int compare(const ColumnId& columnId, const Album& a) const {
			int column = std::get<int>(columnId);
			switch (column) {
			case 0: return utf::compare_nocase(album, a.album);
			case 1: return utf::compare_nocase(artist, a.artist);
			case 2: return (year == a.year) ? 0 : (year < a.year ? -1 : 1);
			}
			return false;
		}
	};

	shared_ptr<VectorModel<Album>> albums{ new VectorModel<Album>{
	{ "Highway 61", "Bob Dylan", 1965 },
	{ "Rubber Soul", "The Beatles", 1965 },
	{ "What's Going On", "Marvin Gaye", 1971 },
	{ "Kind of Blue", "Miles Davis", 1959},
	{ "Exile on Main", "The Rolling Stones", 1972},
	{ "Paranoid", "Black Sabbath", 1970},
	{ "The Dark Side of the Moon", "Pink Floyd", 1973},
	{ "Nevermind", "Nirvana", 1991},
	{ "IV", "Led Zeppelin", 1971},
	{ "Thriller", "David Bowie", 1982},
	{ "Abbey Road", "The Beatles", 1969},
	{ "Are you Experienced", "Jimi Hendrix", 1967} } };

	rc<TableView> table;

	void tableWidget()
	{
		content(Column({
			hr("TableView", "Click on a column header to sort it"),
			table = TableView()
				.model(albums)
				.height(206)
				.columns({
					TableColumn("Album").sortable(true).id(0),
					TableColumn("Artist").sortable(true).id(1),
					TableColumn("Year").sortable(true).id(2)})
				.builder([this](size_t row) {
					auto& model = *albums;
					return TableRow({
						Label(model[row].album),
						Label(model[row].artist),
						Label(std::to_string(model[row].year)),
					});
				})
				.select(0),
			Row({ 
				Button("Add row").onClick([this]{
						albums->push_back({"New album", "Added at " + getDate(), 2027});
					}),
				Button("Change row").onClick([this] {
						if (table->hasSelected())
							albums->set(table->selected(),
								{"Changed album", "Changed at " + getDate(), 2027});
					}),
				Button("Remove row").textColor(Color::DarkRed).onClick([this] {
						if (table->hasSelected()) {
							size_t sel = table->selected();
							albums->erase(table->selected());
							table->selectNearest(sel);
						}
					}),
				Button("Remove all").textColor(Color::DarkRed)
						.onClick([this] { albums->clear(); })
				})
			})
		);
	}

	string getDate() { 
		std::time_t now = std::time(nullptr);
		char buffer[256];
		std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
		return buffer;
	}

	// MISC =========================================================================
	void miscWidgets()
	{
		content(Column({
			hr("ColorBox"),
			ColorBox(Color::Red).onClick([](const Color& c) { messageBox(c.toHex()); }),

			Form(200)
				.row(hr("Slider", "Horizontal orientation"), hr("Slider", "Vertical orientation"))
				.row(
					Slider().range(1,200).value(100),
					Slider(Orientation::Vertical)
						.range(1,60).value(25).height(100)
				),
			Row({
				Column({
					hr("Progress", "Linear"),
					Progress(100).expandWidth().value(70)
				}).expandWidth(),

				Column({
					hr("Progress", "Circular"),
					Progress(100, ProgressType::Circular).value(25)
				}).expandWidth(),

				Column({
					hr("Progress", "Infinite"),
					Progress(ProgressType::LinearInfinite).expandWidth()
				}).expandWidth(),

				Column({
					hr("Progress", "Infinite"),
					Progress(ProgressType::CircularInfinite)
				}).expandWidth()
			}),

			hr("Divider", "Horizontal or vertical line"),
			Row({ Text("Left"), Divider(), Text("Right")}),

			hr("Spacer", "Adds space between widgets"),
			Row({ Text("Left"), Spacer(100), Text("Right")}),

			hr("Scroller"),
			Scroller(Orientation::Horizontal).set(200, 20, 0).width(400).margin(10),

			hr("Image", "Displays images from files, resources, or memory data"),
			Image(ui::logo()).width(100)
			})
		);
	}

	// BINDING ========================================================================
	enum class Genre { Rock, Country, HardRock, Disco };
	std::array<std::string, 4> GenreStr{ "Rock", "Country", "HardRock", "Disco" };

	struct StateSimple {
		std::string album = "Pulse";
		int price = 9;
		Genre genre = Genre::Rock;
	};

	struct StateWithNotify : public ChangeNotifier {
		std::string album = "Pulse";
		Genre genre = Genre::Rock;
		int price = 9;

		bool setPrice(int val) {
			if (val > 0) {
				price = val; 
				// notify all widgets that are bound to 'price'
				notify<&StateWithNotify::price>(); 
				return true;
			}
			return false;
		}
	};

	StateSimple stateSimple;
	StateWithNotify stateNotify;
	rc<Text> notifyChange, simpleChange;

	void binding()
	{
		content(Row({ Column({
			hr("Simple data binding (without change notifications)"),

			Label("Album:").font(Font::Bold),
			TextEdit().width(200).
				bind<&StateSimple::album>(&stateSimple),

			Label("Genre:").font(Font::Bold),
			RadioBox<Genre>({
				{"Rock", Genre::Rock}, {"Country", Genre::Country},
				{"Hard Rock", Genre::HardRock}, {"Disco", Genre::Disco}
				})
				.bind<&StateSimple::genre>(&stateSimple),

			Label("Price:").font(Font::Bold),
			Row({
				Label().width(30)
					.bind<&StateSimple::price>(&stateSimple)
					.format([](auto& value) { return "$" + value.string(); }),

                Slider().range(1, 20, 1).width(100)
					.bind<&StateSimple::price>(&stateSimple)
			}),

			Divider(),
			simpleChange = Text(),
			Button("Refresh").onClick([this] { refreshState(); })
			}).width(500),

			Column({
			hr("Data binding with change notifications"),

			Label("Album:").font(Font::Bold),
			TextEdit().width(200).
				bind<&StateWithNotify::album>(&stateNotify),

			Label("Genre:").font(Font::Bold),
			RadioBox<Genre>({
				{"Rock", Genre::Rock}, {"Country", Genre::Country},
				{"Hard Rock", Genre::HardRock}, {"Disco", Genre::Disco}
				})
				.bind<&StateWithNotify::genre>(&stateNotify),

			Label("Price:").font(Font::Bold),
			Row({
				Label().width(30)
					.bind<&StateWithNotify::price>(&stateNotify)
					.format([](auto& value) { return "$" + value.string(); }),

                Slider().range(1, 20, 1).width(100)
					.bind<&StateWithNotify::price, &StateWithNotify::setPrice>(&stateNotify)
			}),

			Divider(),
			notifyChange = Text()
		}) }));

		stateNotify.onChange([this] {
			notifyChange->text("State:\nAlbum: " + stateNotify.album +
				"\nGenre: " + GenreStr[(int)stateNotify.genre] +
				"\nPrice: " + std::to_string(stateNotify.price));
			});

		refreshState();
	}

	void refreshState() {
		simpleChange->text("State:\nAlbum: " + stateSimple.album +
			"\nGenre: " + GenreStr[(int)stateSimple.genre] +
			"\nPrice: " + std::to_string(stateSimple.price));
	}

	// DIALOGS ========================================================================
	StateSimple albumState;

	void dialogWidgets()
	{
		content(Column({
			hr("FileDialog"),
			Button("Open file").onClick([] {
				FileDialog fd("Open");
				if (fd.openFile())
					messageBox(fd.result().string());
				}),
			Button("Save file").onClick([] {
				FileDialog fd("Save as");
				if (fd.saveFileAs("file.txt"))
					messageBox("Saved");
				}),
			Button("Select directory").onClick([] {
				FileDialog fd("Select");
				if (fd.selectDirectory())
					messageBox(fd.result().string());
				}),

			hr("ProgressDialog"),
			Button("File copy imitation").onClick([] {
				ProgressDialog dlg(ProgressType::Linear, 400, "App", "Copying c:\\video\\movie.mp4 to d:\\archive");
				
				dlg.show([](ProgressDialog& dialog)
				{
					const int FILESIZE = 2000000;
					
					// sets the maximum value
					dialog.maximum(FILESIZE);

					// copy the file in chunks 10000 bytes each
					for (size_t copied = 0; copied < FILESIZE; copied += 10000) {
						std::this_thread::sleep_for(10ms); // "copying"

						// sets the current value
						dialog.updateProgress(copied);

						if (dialog.cancelled())	// stop if cancelled by the user
							return;
					}

					// sets the progress indicator to 100% 
					dialog.updateProgress(FILESIZE);
				});
			}),

			hr("ColorChooser"),
			ColorChooser(Color::Red),

			hr("MessageBox"),
			Button("MessageBox").onClick([] { 
				MessageBox("Save the file?").icon(MBIcon::Question)
				.yesNo(); 
			}),

			hr("Custom Dialog"),
			Row({
				Label("Album:").font(Font::Bold),
				Text().width(200).bind<&StateSimple::album>(&albumState) }),

			Row({
				Label("Genre:").font(Font::Bold),
				Text().bind<&StateSimple::genre>(&albumState)
				.format([this](auto& value) {
					int genre = (int)any_cast<Genre>(value.bound());
					return GenreStr[genre]; }) }),

			Row({
				Label("Price:").font(Font::Bold),
				Text().bind<&StateSimple::price>(&albumState) }),

			Button("Edit").onClick([this] { showDialog(albumState); })
			})
		);
	}

	void showDialog(StateSimple& state) {
		StateSimple temp = state;
		rc<Button> defButton;

		rc<Dialog> dialog = new Dialog("Edit");

		dialog->content(Column({
			Label("Album:").font(Font::Bold),
			TextEdit().expandWidth()
				.bind<&StateSimple::album>(&temp),

			Label("Genre:").font(Font::Bold),
			RadioBox<Genre>({
				{"Rock", Genre::Rock}, {"Country", Genre::Country},
				{"Hard Rock", Genre::HardRock}, {"Disco", Genre::Disco}})
				.bind<&StateSimple::genre>(&temp),

			Label("Price:").font(Font::Bold),
			Row({
				Label().width(30)
					.bind<&StateSimple::price>(&temp)
					.format([](auto& value) { return "$" + value.string(); }),
                Slider().range(1, 20, 1).width(100)
					.bind<&StateSimple::price>(&temp)
			}),
			Spacer(10),
			Row({
				defButton = Button("Save").onClick([&dialog] {
					dialog->accept();
				}),
				Button("Cancel").onClick([&dialog] {
					dialog->cancel();
				}),
				}).alignCenter()
			}).padding(10)
		);

		dialog->width(200);
		dialog->defaultButton(defButton);

		if (dialog->showModal() == Dialog::Ok) {
			state = temp;
		}
	}

	// CUSTOM WIDGETS =============================================================
	class KnobBox : public Column {
		rc<Knob> knob;
		rc<Text> label;
	public:
		KnobBox(const std::string& caption, int min, int max) {
			margin(4);
			children({
				Label(caption).alignCenter().font(Font::Bold),
				knob = Knob(min, max, 1).alignCenter(),
				label = Label().alignCenter()
				});
		}
		KnobBox& knobSize(float size) { knob->size(size);	return *this; }
		KnobBox& labelPrefix(const std::string& pref) {
			label->format([pref](auto& value) { return pref + value.string(0); });
			return *this;
		}

		// make the widget bindable by forwarding binding call to peer widgets
		template <auto Getter, auto Setter = nullptr, typename ObjectT>
		KnobBox& bind(ObjectT* object) {
			knob->bind<Getter, Setter>(object);
			label->bind<Getter>(object);
			return *this;
		}
		// the UIWIDGET macro allows the widget to be used in declarations like:
		// Column({ KnobLabel("Caption",0,10).margin(10), Text("text"), ... })
		UIWIDGET(KnobBox)
	};

	struct ChartItem {
		Icon icon;
		float value;
		Color color;
	};

	class Chart : public Column {
	public:
		Chart& items(std::initializer_list<ChartItem>&& items) {
			float min = 0.f, max = 0.f;
			for (auto& i : items) { min = std::min(min, i.value); max = std::max(max, i.value);  };
			clear();
			for (auto& i : items) 
			{
				const float norm = (i.value - min) / (max - min);
				addChild(Row({ 
					Label(i.icon).width(30),
					ColorBox(i.color).width(150.f * norm).borderWidth(0)
				}));
			}
			return *this;
		}
		UIWIDGET(Chart)
	};

    struct ChartGItem {
        std::string name;
        float value;
        Color color;
    };

    // Renders a chart using the Graphics class.
    // This widget does not have its own Style, it uses the current Scheme settings.
    class ChartG : public CustomWidget<ChartG, Widget> {
    public:
        ChartG(std::initializer_list<ChartGItem>&& items) {
            width(Dim::WrapContent); // set default width
            height(Dim::WrapContent); // set default height
            margin(Scheme::current().margin);

            _min = _max = 0.f;
            for (auto& i : items) {
                _min = std::min(_min, i.value);
                _max = std::max(_max, i.value);
            };
            _items = std::move(items);
        }
        // margin between items
        ChartG& itemMargin(float margin) { if (margin > 0) _margin = margin; return *this; }
        UIWIDGET(ChartG)
    protected:
        Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override {
            Size result(120, 0);
            // use the current Scheme font
            info.setFontName(Scheme::current().font);
            info.setFontSize(Scheme::current().fontSize);

            for (auto& i : _items) {
                Size font = info.getTextBoxSize(i.name, args.available.width);
                result.width = std::max(result.width, font.width); // label
                result.height += font.height * 2 + _margin; // bar & label & margin
            }
            return result;
        }
        void renderContent(Graphics& g, const Size& contentSize) override {
            g.setTextAlign(HAlign::Left, VAlign::Top); // draw textbox from its left-top corner
            g.setFontName(Scheme::current().font);
            g.setFontSize(Scheme::current().fontSize);
            g.setStrokeWidth(0); // no frame around bars

            Point pos;
            for (auto& i : _items) {
                // render label
                Size font = g.getTextBoxSize(i.name, contentSize.width);
                g.setFillColor(Scheme::current().textColor);
                g.drawTextBox(pos, contentSize.width, i.name);
                pos.y += font.height;

                // render bar
                const float norm = (i.value - _min) / (_max - _min);
                g.setFillColor(i.color);
                g.drawRoundRect(Rect( pos, contentSize.width * norm, font.height ),
                                Scheme::current().cornerRadius);
                pos.y += font.height;
                pos.y += _margin;
            }
        }
    private:
        float _min, _max, _margin = 2;
        std::vector<ChartGItem> _items;
    };

	struct Knobs : public ChangeNotifier {
		int gain;
		double ratio;
		Knobs(int gain, int ratio, int delay) : gain(gain), ratio(ratio) {}
		bool setGain(int newVal) { gain = newVal; notify<&Knobs::gain>(); return true; }
		bool setRatio(double newVal) { ratio = newVal; notify<&Knobs::ratio>(); return true;}
	};

	Knobs knobs{ 10, 5, 15 };

	void customWidget()
	{
		content(Column({
				hr("Custom Widgets"), Spacer(10),

				hr("KnobBox", "Combines Knob and Text widgets"),
				Row({
					KnobBox("Gain", 0, 80)
						.knobSize(45)
						.bind<&Knobs::gain, &Knobs::setGain>(&knobs),
					KnobBox("Ratio", 1, 20)
						.knobSize(45)
						.labelPrefix("1:")
						.bind<&Knobs::ratio, &Knobs::setRatio>(&knobs),
                }),
                hr("Chart", "Uses standard widgets to display the chart"),
				Chart().items({ {Icons::CurrencyEur, 1.3f, Color::Gold},
						{Icons::CurrencyUsd, 1.5f, Color::OrangeRed},
						{Icons::CurrencyGbp, 1.f, Color::Purple}
                        }),
                hr("ChartG", "Renders the chart using the Graphics class"),
                ChartG({
                        {"Euro", 1.3f, Color::Gold},
                        {"Usd", 1.5f, Color::OrangeRed},
                        {"Gbp", 1.f, Color::Purple}
                    }).itemMargin(2)
			}));
	}

private:
	rc<Widget> hr(const std::string& title, const std::string& mess = string())
	{
		return Row({
			Text(title).textColor(Color::Blue)
				.font(Font::Bold).fontSize(16),
			Text(mess).textColor(Color::Blue).fontSize(16)
				.visibility(!mess.empty() ? Visibility::Visible : Visibility::Collapsed)
			}).margin({ 0,0,4,0 }).expandWidth().background(Color::Lavender);
	}
	rc<Text> nb(const std::string& title)
	{
		return Text(title).textColor(Color::Blue).fontSize(15)
			.expandWidth().background(Color(232));
	}
};

int main()
{
	WidgetsApp app;
	app.run();
	return 0;
}
