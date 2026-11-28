#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <vector>
#include <appui/appui.h>
#include "iconentries.h"

using namespace ui;

const int TOTAL = sizeof(icons) / sizeof(IconEntry);

class App : public AppWindow
{
	rc<TextEdit>	search;
	rc<Grid>	grid;
	rc<Text> filtered;
public:
	App()
	{
		appName("AppUI Icons");
		size(900, 600);
		center();

		content(
			Column({
				Row({
					search = TextEdit()
						.width(Dim::Expand)
						.hint("search")
						.onChange([this](const std::string& text) { 
							reload(text);
						}),
					ToolButton(Icons::Close).toolTip("Clear").onClick([this] {
						search->clear();
						reload();
					})
				}),

				grid = Grid(3).width(Dim::Expand).height(Dim::Expand)
					.background(Color::White),

				Row({
					Text("Click on an icon to copy its name").textColor(Color::Blue),
					Spacer(),
					filtered = Text(TOTAL),
					Text("/"),
					Text(TOTAL)
				})
			})
		);
	}

	void onLoad() override {
		reload();
	}

	void reload(const std::string& text = std::string()) {
		std::vector<rc<Widget>> list;

		for (int i = 0; i < TOTAL; i++) 
		{
			if (!text.empty() && !utf::find_nocase(icons[i].name, text))
				continue;
			
			list.push_back(
				Column().borderWidth(0.5).borderBrush(Color(230))
				.children({
					ToolButton(icons[i].icon).fontSize(50)
					.onClick([this, i]{ 
						setClipboard("Icons::" + std::string(icons[i].name));
						showNotification("Copied", 1000, VAlign::Bottom);
					}),
					Text(icons[i].name)
				}).centerChildren()
			);
		}

		filtered->text(list.size());
		filtered->background(list.size() < TOTAL ? Color::Gold : Brush());
		grid->rows(list);
	}
};

int main()
{
	App app;
	app.run();
	return 0;
}


