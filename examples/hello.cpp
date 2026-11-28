#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <appui/appui.h>
using namespace ui;

// the simplest AppUI application
int main()
{
    AppWindow app;
    
    app.title("My app");    
    app.content(
        Text("Hello, world!")
    );    
    app.run();
    
    return 0;
}
