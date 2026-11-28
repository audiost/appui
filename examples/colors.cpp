#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <vector>
#include <appui/appui.h>
#include "colorentries.h"

const int TOTAL = sizeof(colors) / sizeof(ColorEntry);

using namespace ui;

class App : public AppWindow
{
	rc<TextEdit>	search;
	rc<Grid>	grid;
	rc<Text> filtered;
	std::vector<ColorEntry> sorted;
public:
	App()
	{
		appName("AppUI Colors");
		size(900, 600);
		center();

		content(
			Column({
				Row({
					search = TextEdit().expandWidth().hint("Search")
						.onChange([this](const std::string& text) {
							reload(text);
						}),
					ToolButton(Icons::Close).toolTip("Clear Selection").onClick([this] {
						search->clear();
						reload();
					}),

					Row({
						ColorBox(Color::Red).onClick([this](auto&) { reload("red"); }),
						ColorBox(Color::Orange).onClick([this](auto&) { reload("orange"); }),
						ColorBox(Color::Green).onClick([this](auto&) { reload("green"); }),
						ColorBox(Color::Blue).onClick([this](auto&) { reload("blue"); }),
						ColorBox(Color::Yellow).onClick([this](auto&) { reload("yellow"); }),
						ColorBox(Color::Purple).onClick([this](auto&) { reload("purple"); }),
						ColorBox(Color::Pink).onClick([this](auto&) { reload("pink"); }),
						ColorBox(Color::Violet).onClick([this](auto&) { reload("violet"); }),
						ColorBox(Color::Brown).onClick([this](auto&) { reload("brown"); }),
						ColorBox(Color::Gray).onClick([this](auto&) { reload("gray"); }),
						ColorBox(Color::White).onClick([this](auto&) { reload("white"); }),
						ToolButton("Light").onClick([this] { reload("light"); }),
						ToolButton("Dark").onClick([this] { reload("dark"); })
					})
				}).centerChildren(),

				Divider().margin(0).color(Color(230)),

				grid = Grid(5).width(Dim::Expand).height(Dim::Expand).background(Color::White),

				Row({
					Text("Click on a color to copy its name").textColor(Color::Blue),
					Spacer(),
					filtered = Text(TOTAL),
					Text("/"),
					Text(TOTAL)
				})
			}).expandWidth()
		);
	}

	void onLoad() override {
		reload();
	}

	void reload(const std::string& text = std::string()) {
		std::vector<rc<Widget>> list;

		for (int i = 0; i < TOTAL; i++)
		{
			if (!text.empty() && !utf::find_nocase(colors[i].name, text))
				continue;
			
			list.push_back(
				Column({
					ColorBox(colors[i].color).width(70).height(70).borderBrush(Color(248))
					.onClick([this, i] (auto&) { 
						setClipboard("Color::" + std::string(sorted[i].name));
						showNotification("Copied", 1000, VAlign::Bottom);
					}),
					Text(colors[i].name)
				}).centerChildren().margin(4)
			);
		}

		search->text(text);
		filtered->text(list.size());
		filtered->background(list.size() < sorted.size() ? Color::Gold : Brush());
		grid->rows(list);
	}
};

int main()
{
	Theme::current().Notification.background = Color::LightGreen;

	App app;
	app.run();
	return 0;
}


