#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <appui/appui.h>
using namespace ui;

class CounterApp : public AppWindow
{
    int counter = 0;
    rc<Text> counterText;
public:
    CounterApp()
    {
        appName("Counter"); // the global name of the application
        size(350, 300);		// the size of the application window
        center();			// centers the application window
        
        // declare the app layout
        content(
            Column({
                       Text(appName())
                           .expandWidth()
                           .font(Font::Bold)
                           .textColor(Color::White).textAlignCenter()
                           .background(Color::DodgerBlue),
                       
                       Spacer(), // expands to fill empty space
                       
                       Text("You have pressed the button this many times:"),
                       counterText = Text(counter).fontSize(22),
                       
                       Spacer(),
                       
                       Button(" + ").fontSize(22).onClick([this] {
                           counterText->text(++counter);
                       })                       
                   }).centerChildren()
            );
        
        menu().items({
            MenuItem("File").items({
                MenuItem("About").onClick([] { ui::messageBox("Counter App v.1"); }),
                MenuSeparator(),
                MenuItem("Exit").onClick([this] { close(); })
            })
        });
    }
};

int main()
{
    CounterApp app;
    app.run();
    return 0;
}
