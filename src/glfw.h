/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/appui.h>
#include <appui/backend.h>
#include "glad.h"
#include "glfw/include/GLFW/glfw3.h"
#define NANOVG_GL3_IMPLEMENTATION
#include "nanovg/nanovg.h"
#include "nanovg/nanovg_gl.h"
#include "graphicsNVG.h"
#include "mix.h"

using namespace ui;

class GLoader
{
    bool glfwInited = false;
    bool gladInited = false;
public:
    GLoader();
    bool initGLAD();
    bool isGLFWInited() { return glfwInited; }
    ~GLoader();
};

class GLFW : public Backend
{
public:
	GLFW(const BackendParams& p);
    virtual ~GLFW();

    void run(int timeoutMs = 0) override; // ex
    void runModal(CanClose* closeI) override;
	void renderAndPollEvents() override;
    void showWindow() override;
    void hideWindow() override;
    void setWindowSize(int width, int height) override;
    Size windowSize() override;
    Point mousePosition();
    void setWindowFocus();
    Graphics& getGraphics() override;

    void setWindowPosition(int x, int y) override;
    Point getWindowPosition() override;
    void setWindowLimits(int minWidth, int minHeight, int maxWidth, int maxHeight) override;
    void setWindowTitle(const std::string& title) override;
    std::string getWindowTitle() override;
    bool isWindowMinimized() override;
    void maximizeWindow() override;
    void minimizeWindow() override;
    void restoreWindow() override;
    bool setWindowIcon(const std::string& filePath) override; // ex
    bool setWindowIcon(const unsigned char iconData[], int dataSize) override; // ex
    bool registerFont(const std::string& fontName, const std::string& filePath) override;
    bool registerFont(const std::string& fontName, const unsigned char fontData[], int dataSize) override;
    void setClearColor(const Color& clearColor) override { m_clearColor = clearColor; }
    void centerWindow() override;
    void setClipboard(const std::string& text) override;
    std::string getClipboard() override;
    void setCursor(Cursor cursor) override;
    void getMouseState(Point& position, MouseButton& pressed) override;
    bool isWindowFocused() override;
	void postEmptyEvent() override;
private:
    GLoader m_gloader;
	cptr<GLFWwindow, glfwDestroyWindow> m_glfw;
	cptr<NVGcontext, nvgDeleteGL3> m_vg;
	cptr<GLFWcursor, glfwDestroyCursor> m_arrow;
	cptr<GLFWcursor, glfwDestroyCursor> m_ibeam;
	cptr<GLFWcursor, glfwDestroyCursor> m_crosshair;
	cptr<GLFWcursor, glfwDestroyCursor> m_hand;
	cptr<GLFWcursor, glfwDestroyCursor> m_hresize;
	cptr<GLFWcursor, glfwDestroyCursor> m_vresize;
	GraphicsImpl m_graphics;
	static GLFWwindow* mainWindow;
	bool m_isRunState = false;
	Color m_clearColor;
	float m_pixelRatio = 1;
	SysEventListener* m_listener = nullptr;
	bool m_isModal = false;

	void initGlAD(); // ex
	void initNVG(); // ex
    void loadGLFWResources();
	void updatePixelRatio();
	void render();
	void clearFramebuffer();
	void registerCallbacks(GLFWwindow* pWin);
	Point scalePoint(float x, float y);
    Point scalePoint(const Point p) { return scalePoint(p.x, p.y); }
	int dipToPix(int dp);
	float pixToDip(int pixel);
	MouseButton getPressedMouseButton();
    void traceState();

	// libGLFW callbacks
	friend void cbCursorPos(GLFWwindow*, double, double);
	friend void cbMouseButton(GLFWwindow*, int, int, int);
	friend void cbChar(GLFWwindow*, unsigned int);
	friend void cbDrop(GLFWwindow*, int, const char* []);
	friend void cbScroll(GLFWwindow*, double, double);
	friend void cbFramebufferSize(GLFWwindow*, int, int);
	friend void cbWindowFocus(GLFWwindow*, int);
	friend void cbWindowContentScale(GLFWwindow*, float, float);
	friend void cbWindowClose(GLFWwindow* w);
	friend void cbKey(GLFWwindow* w, int key, int scancode, int action, int mods);
	friend void cbIconify(GLFWwindow* w, int minimized);
	friend SysEventListener* listener(GLFWwindow* w);

	// Inherited via Backend
	void closeWindow() override;
};


