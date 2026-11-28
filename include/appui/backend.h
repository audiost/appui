/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <memory>
#include <vector>
#include <string>
#include <appui/geometry.h>
#include <appui/graphics.h>
#include <appui/system.h>

namespace ui
{

class CanClose
{
public: virtual bool canClose() = 0;
    virtual ~CanClose() = default;
};

class SysEventListener
{
public:
	virtual void windowSizeChanged() {}
	virtual void mouseMove(float x, float y, const ModKeys& mods) {}
	virtual void mouseClick(MouseButton b, bool isPressed, const ModKeys& keys) {}
	virtual void keyClick(Key key, bool isPressed, int scancode, const ModKeys& keys) {}
	virtual void keyChar(uint32_t codePoint) {}
	virtual void scroll(float offsX, float offsY) {}
	virtual void windowFocusChanged(bool focused) {}
	virtual bool windowCloseRequested() { return true; }
	virtual void dropFiles(const std::vector<std::string>& files) {}
	virtual bool preRender() { return true; } // return false if drawing is not necessary
	virtual void render(Graphics& g) = 0;
	virtual void windowMaxMin(bool minimized) = 0;
    virtual ~SysEventListener() = default;
};

struct BackendParams
{
	int width = 800;
	int height = 500; 
	std::string title;
	bool resizable = true;
    SysEventListener* listener = nullptr;
	bool modal = false;
};

class Backend
{
public:
	// window
	virtual void showWindow() = 0;
	virtual void hideWindow() = 0;
	virtual void setWindowPosition(int x, int y) = 0;
	virtual Point getWindowPosition() = 0;
	virtual void setWindowSize(int width, int height) = 0;
	virtual Size windowSize() = 0;
	virtual void setWindowLimits(int minWidth, int minHeight, int maxWidth, int maxHeight) = 0;
	virtual void setWindowTitle(const std::string& title) = 0;
	virtual std::string  getWindowTitle() = 0;
	virtual bool isWindowMinimized() = 0;
	virtual void maximizeWindow() = 0;
	virtual void minimizeWindow() = 0;
	virtual void restoreWindow() = 0;
	virtual void centerWindow() = 0;
	virtual void closeWindow() = 0;
    virtual bool isWindowFocused() = 0;
	// app
	virtual void setCursor(Cursor cursor) = 0;
	virtual bool setWindowIcon(const std::string& filePath) = 0;
	virtual bool setWindowIcon(const unsigned char imageData[], int dataSize) = 0;
	virtual bool registerFont(const std::string& fontName, const std::string& filePath) = 0;
	virtual bool registerFont(const std::string& fontName, const unsigned char fontData[], int dataSize) = 0;
	virtual void run(int timeoutMs = 0) = 0;
    virtual void runModal(CanClose* closeI) = 0;
	virtual void renderAndPollEvents() = 0;
	// styles
	virtual void setClearColor(const Color& clearColor) = 0;
	virtual Graphics& getGraphics() = 0;
	// clipboard
	virtual void setClipboard(const std::string& text) = 0;
	virtual std::string getClipboard() = 0;
	// mouse
	virtual void getMouseState(Point& position, MouseButton& pressed) = 0;
    virtual ~Backend() = default;
	// event loop
	virtual void postEmptyEvent() = 0;
};

}
