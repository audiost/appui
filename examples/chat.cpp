#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
#endif
#include <array>
#include <appui/appui.h>
using namespace ui;

class ChatApp : public AppWindow
{
rc<ListBox> list;
rc<TextEdit> message;
public:
    ChatApp()
    {      
        appName("Chat"); 
        size(300, 400);
        content(            
            Column({ // application content widget
                
                list = ListBox().expandWidth().expandHeight().showSelection(false), 
                
                Row({
                    message = TextEdit().expandWidth()
                        .onSubmit([this] (auto) {  sendMessage();  }), // Enter key is pressed
                    Button(Icons::Send)
                        .onClick([this] {  sendMessage();  })
                })
                
            }).padding(2) // content
        );
        
        message->focus();
        sendBotMessage("Hi!");
    }
        
    void sendMessage() {
        if (message->whitespace()) return;
        list->add(Text(message->text()).textColor(Color::Green).expandWidth().textAlignRight());
        message->clear();
        list->selectLast();
        
        // imitates a bot answer
        setTimeout(500, [this] { sendBotMessage(std::array<std::string,3>{"Thank you!","Sure","Very good"}[rand()%3]); });        
    }
    
    void sendBotMessage(const std::string& msg) {
        list->add(Text("Bot: " + msg));
        list->selectLast();
    }
};

int main(){ 
    ChatApp app;     
    app.run(); 
    return 0; 
}


