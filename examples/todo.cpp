#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <vector>
#include <appui/appui.h>

using namespace ui;

struct TodoItem
{
	bool			completed = false;
	std::string		text;
	TodoItem() {}
	TodoItem(const std::string& text) : text(text) {}
};

class App : public AppWindow
{
	std::vector<TodoItem> items;
	rc<TextEdit>	search;
	rc<ListView>	list;
public:
	App()
	{
		appName("Todo List");
		size(500, 500);
		center();

		// define the app layout
		content(
			Column({
				Row({
					search = TextEdit().width(Dim::Expand)
						.onSubmit([this](const std::string& text) { addItem(); }),

					Button("Add").onClick([this]() { addItem(); }),
					Button("Remove").onClick([this]() { removeItem(); })
					}),

				list = ListView()
					.width(Dim::Expand).height(Dim::Expand)
					.dividerWidth(1)
					.builder([this](size_t item) -> rc<Widget>
					{  // start list item layout
						return Row().children({
							CheckBox()
								.checked(items[item].completed)
								.onChange([this, item](bool checked) {
									items[item].completed = checked;
								}),
							Text()
								.text(items[item].text)
							});
						// end list item layout
					})
				})
		);

		// add menu items
		menu().items({
			MenuItem("Help").items({
				MenuItem("About...").onClick([this]() {
					messageBox(appName() + "\nVersion 1.0");
					})
				})
			});
	}

	void onLoad()
	{
		items.push_back(TodoItem("Apples"));
		items.push_back(TodoItem("Banana chips"));
		items.push_back(TodoItem("Oranges"));
		list->itemCount(items.size());
	}

	void addItem()
	{
		if (!search->text().empty())
		{
			items.push_back(TodoItem(search->text()));
			list->itemCount(items.size());
			list->selectLast();
			search->clear();
		}
	}

	void removeItem()
	{
		if (list->hasSelected())
		{
			//size_t selected = listView->selected();
			items.erase(items.begin() + list->selected());
			list->itemCount(items.size(), true);
			//listView->selectNearest(selected);
		}
	}
};

int main()
{
	App app;
	app.run();
	return 0;
}


