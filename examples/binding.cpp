#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
//! [counter]
#include <array> 
#include <appui/appui.h>
using namespace ui;

class CounterApp : public AppWindow
{
	//! [state]
	struct State : public ChangeNotifier {
		int counter = 0;

		// optional setter
		bool setCounter(int value) {
			if (value >= 0) {
				counter = value;
				notify<&State::counter>();
				return true;
			}
			return false;
		}
	};

	State state; // application state object
	//! [state]
	
	std::vector<int> numbers {0, 1, 2, 3, 4, 5};
public:
	CounterApp()
	{
		size(300, 600);

		content(
			Column({
				//! [times]
				Text("You have pressed the button this many times:"),

				// attach the getter and setter of State::counter
				Text().bind<&State::counter, &State::setCounter>(&state),
				//! [times]

				//! [button]
				Button(" + ").onClick([this] {
					state.setCounter(state.counter + 1);
				}),
				//! [button]

                // other widgets
				Divider(),
				Row({
                    Column({				
                        Slider(0,10,1).width(80)
                            .bind<&State::counter, &State::setCounter>(&state),
                        Knob(0,10,1)
                            .bind<&State::counter, &State::setCounter>(&state),
                        TextEdit().width(80).
                            bind<&State::counter, &State::setCounter>(&state),
                        SpinBox(0,10.1)
                            .bind<&State::counter, &State::setCounter>(&state),
                        CheckBox("CheckBox")
                            .bind<&State::counter, &State::setCounter>(&state),
                        Switch()
                            .bind<&State::counter, &State::setCounter>(&state),
                        ToggleButton(Icons::Airplane)
                            .bind<&State::counter, &State::setCounter>(&state),
                        ListBox({"Item 0","Item 1", "Item 2", "Item 3", "Item 4", "Item 5"})
                            .bind<&State::counter, &State::setCounter>(&state)
                    }).expandWidth(),

                    Column({
        				RadioBox<int>(numbers)
            				.bind<&State::counter, &State::setCounter>(&state),
						ToggleBox(Orientation::Vertical)
							.buttons({ToggleButton("Toggle 0"), ToggleButton(" Toggle 1"), ToggleButton("Toggle 2"),
								ToggleButton("Toggle 3"), ToggleButton("Toggle 4"), ToggleButton("Toggle 5")})
							.bind<&State::counter, &State::setCounter>(&state)
                	}).width(80)
                })
			}).centerChildren()
		);
	}
};

int main()
{
	CounterApp app;
	app.run();
	return 0;
}
//! [counter]
