// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <exception>
#include <string>
#include <cmath>
#include "glfw.h"
#include "imagedata.h"
#include "mix.h"
#include "res/binary_res.h"

#define ICON_FONT_ID 0

using namespace std;

void glfwErrorCallback(int error, const char* desc);

extern unique_ptr<Backend> createBackend(const BackendParams& p)
{
    auto bk = unique_ptr<Backend>(new GLFW(p));
	return bk;
}
extern void postEmptyEvent() { glfwPostEmptyEvent(); }

GLFW::GLFW(const BackendParams& p)
{
	ASSERT(p.listener);

    if (!m_gloader.isGLFWInited())
		throw ui_error("GLFW backend initialization error.");
	if (m_glfw)
		throw ui_error("The window is already initialized.");
	if (!p.listener)
		throw invalid_argument("The listener parameter is null.");

	try
	{
		glfwWindowHint(GLFW_RESIZABLE, p.resizable ? GLFW_TRUE : GLFW_FALSE);
		glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
        glfwWindowHint(GLFW_SCALE_FRAMEBUFFER, GLFW_TRUE);
		glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_TRUE);

		m_glfw = glfwCreateWindow(p.width, p.height, (const char*)p.title.c_str(), nullptr, nullptr);
		if (!m_glfw)
			throw ui_error("Could not create an OpenGL context.");

        m_listener = p.listener;
        m_isModal = p.modal;
        glfwMakeContextCurrent(m_glfw);
        glfwSwapInterval(0);
        initGlAD();
        loadGLFWResources();
		initNVG();
        registerCallbacks(m_glfw);
        updatePixelRatio();
	}
	catch (exception& ex)
	{
		m_glfw.dispose();
		throw ex;
	}
}

GLFW::~GLFW() {}

void GLFW::run(int timeoutMs)
{
	VRF_ARG(!m_isRunState);
    VRF_ARG(m_glfw);
	
    double waitEventsTimeout = timeoutMs > 0 ? ((double)timeoutMs / 1000.0) : 0;
	m_isRunState = true;
    
    showWindow();
    glfwSwapBuffers(m_glfw); // let GLFW init its state
    
	while (!glfwWindowShouldClose(m_glfw))
	{
		glfwMakeContextCurrent(m_glfw);
                
        if (m_listener->preRender())
			render();
        
        if (waitEventsTimeout > 0)
            glfwWaitEventsTimeout(waitEventsTimeout);
        else
            glfwWaitEvents();
	}

	m_isRunState = false;
}

void GLFW::runModal(CanClose* closeI)
{
	if (!m_isRunState) return;

	while (!closeI->canClose())
	{
		glfwMakeContextCurrent(m_glfw);

		if (m_listener->preRender())
		{
			render();
		}

		if (closeI->canClose()) return;

		glfwWaitEvents();
	}
}

void GLFW::renderAndPollEvents()
{
	if (!m_isRunState) return;

	glfwMakeContextCurrent(m_glfw);

	if (m_listener->preRender())
	{
		render();
	}

	glfwPollEvents();
}

void GLFW::render()
{
	clearFramebuffer();
    
    //traceState();

    Size window = windowSize();

    nvgBeginFrame(m_vg, window.width, window.height, m_pixelRatio);

    m_listener->render(m_graphics);

	nvgEndFrame(m_vg);
	glfwSwapBuffers(m_glfw);
}

void GLFW::showWindow()
{
	VRF_ARG(m_glfw);
	glfwShowWindow(m_glfw);
}

void GLFW::hideWindow()
{
	VRF_ARG(m_glfw);
	glfwHideWindow(m_glfw);
}

void GLFW::setWindowSize(int width, int height)
{
	VRF_ARG(m_glfw);
	glfwSetWindowSize(m_glfw, dipToPix(width), dipToPix(height));
}

void GLFW::initGlAD()
{
    if (!m_gloader.initGLAD())
		throw ui_error("GLAD is not initialized.");
}

void GLFW::initNVG()
{
#ifdef DEBUG
	m_vg = nvgCreateGL3(NVG_ANTIALIAS | NVG_STENCIL_STROKES | NVG_DEBUG);
#else
	m_vg = nvgCreateGL3(NVG_ANTIALIAS | NVG_STENCIL_STROKES);
#endif
	if (!m_vg)
		throw ui_error("Could not initialize the graphics library.");

	m_graphics.setContext(m_vg);

	nvgCreateFontMem(m_vg, (const char*)Font::Icons, 
		(unsigned char*)materialdesignicons_webfont_ttf.data(),
		materialdesignicons_webfont_ttf.size(), false);

    int id = nvgCreateFontMem(m_vg, (const char*)Font::Regular,
		(unsigned char*)roboto_regular_ttf.data(),
		roboto_regular_ttf.size(), false);
    nvgAddFallbackFontId(m_vg, id, ICON_FONT_ID);

    id = nvgCreateFontMem(m_vg, (const char*)Font::Bold,
		(unsigned char*)roboto_bold_ttf.data(),
		roboto_bold_ttf.size(), false);
    nvgAddFallbackFontId(m_vg, id, ICON_FONT_ID);

    id = nvgCreateFontMem(m_vg, (const char*)Font::Light,
		(unsigned char*)roboto_light_ttf.data(),
		roboto_light_ttf.size(), false);
    nvgAddFallbackFontId(m_vg, id, ICON_FONT_ID);

    id = nvgCreateFontMem(m_vg, (const char*)Font::Italic,
		(unsigned char*)roboto_italic_ttf.data(),
		roboto_italic_ttf.size(), false);
    nvgAddFallbackFontId(m_vg, id, ICON_FONT_ID);

    id = nvgCreateFontMem(m_vg, (const char*)Font::Mono,
		(unsigned char*)fragmentmono_regular_ttf.data(),
		fragmentmono_regular_ttf.size(), false);
    nvgAddFallbackFontId(m_vg, id, ICON_FONT_ID);
}

void GLFW::loadGLFWResources()
{
	m_arrow = glfwCreateStandardCursor(GLFW_ARROW_CURSOR);
	m_ibeam = glfwCreateStandardCursor(GLFW_IBEAM_CURSOR);
	m_crosshair = glfwCreateStandardCursor(GLFW_CROSSHAIR_CURSOR);
	m_hand = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
	m_hresize = glfwCreateStandardCursor(GLFW_HRESIZE_CURSOR);
	m_vresize = glfwCreateStandardCursor(GLFW_VRESIZE_CURSOR);
}

// px = dp * (dpi / 160)

void GLFW::updatePixelRatio()
{
	VRF_ARG(m_glfw);
    
	float xscale, yscale;
	glfwGetWindowContentScale(m_glfw, &xscale, &yscale);    
    m_pixelRatio = xscale;
}

Point GLFW::scalePoint(float x, float y)
{
	return Point{ ceil(x / m_pixelRatio), ceil(y / m_pixelRatio) };
}

int GLFW::dipToPix(int dip)
{
	return (int)std::round((float)dip * m_pixelRatio);
}

float GLFW::pixToDip(int pixel)
{
	return round((float)pixel / m_pixelRatio);
}

MouseButton GLFW::getPressedMouseButton()
{
	ASSERT(m_glfw);

	if (glfwGetMouseButton(m_glfw, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		return MouseButton::Left;
	else if (glfwGetMouseButton(m_glfw, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
		return MouseButton::Right;
	else if (glfwGetMouseButton(m_glfw, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS)
		return MouseButton::Middle;

	return MouseButton::None;
}

void GLFW::traceState()
{
#ifdef DEBUG
    int fbWidth, fbHeight;
    glfwGetFramebufferSize(m_glfw, &fbWidth, &fbHeight);
    Size window = windowSize();
    TRACE("render() window size:  (", window.width, window.height,
          ") | framebuffer size: (", fbWidth, fbHeight, ") | ratio:", m_pixelRatio);
#endif
}

void GLFW::closeWindow()
{
    VRF_ARG(m_glfw);
	glfwSetWindowShouldClose(m_glfw, GLFW_TRUE);
	postEmptyEvent();
}

void GLFW::getMouseState(Point& position, MouseButton& pressed)
{
	position = mousePosition();
	pressed = getPressedMouseButton();
}

bool GLFW::isWindowFocused()
{
    VRF_ARG_(m_glfw, false);
    return glfwGetWindowAttrib(m_glfw, GLFW_FOCUSED);
}

void GLFW::postEmptyEvent()
{
	::postEmptyEvent();
}

int getTitleBarSize(GLFWwindow* window)
{
	int left, top, right, bottom;
	glfwGetWindowFrameSize(window, &left, &top, &right, &bottom);
	return top;
}

void GLFW::centerWindow()
{
	VRF_ARG(m_glfw);

    int xpos, ypos, width = 0, height;
	int wwidth, wheight;

	GLFWmonitor* monitor = glfwGetPrimaryMonitor();
	if (!monitor) return;

	glfwGetMonitorWorkarea(monitor, &xpos, &ypos, &width, &height);
	if (width <= 0) return;

	glfwGetWindowSize(m_glfw, &wwidth, &wheight);

	int wx = (width - wwidth) / 2;
	int wy = (height - wheight) / 2 + getTitleBarSize(m_glfw) / 2;
	glfwSetWindowPos(m_glfw, xpos + wx, ypos + wy);
}

void GLFW::setClipboard(const std::string& text)
{
	VRF_ARG(m_glfw);
	glfwSetClipboardString(m_glfw, (const char*)text.c_str());
}

std::string GLFW::getClipboard()
{
	VRF_ARG_(m_glfw, std::string());

	const char* str = (const char*)glfwGetClipboardString(m_glfw);
	if (!str) return string();

	return std::string(str);
}

void GLFW::setCursor(Cursor cursor)
{
	if ((int)cursor < 0 || (int)cursor >= 6) return;

	GLFWcursor* cursors[] = { m_arrow, m_ibeam, m_crosshair, m_hand, m_hresize, m_vresize };

	if (cursors[(int)cursor])
		glfwSetCursor(m_glfw, cursors[(int)cursor]);
}

void GLFW::clearFramebuffer()
{
	ASSERT(m_glfw);

	int fbWidth, fbHeight;
    glfwGetFramebufferSize(m_glfw, &fbWidth, &fbHeight);

    glViewport(0, 0, fbWidth, fbHeight);

	auto& c = m_clearColor.rgb();
	glClearColor((float)c.r / 255.0f, (float)c.g / 255.0f,
		(float)c.b / 255.0f, (float)c.a / 255.0f);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}

Size GLFW::windowSize()
{
	VRF_ARG_(m_glfw, Size::null);

	int width = 0, height = 0;

    //glfwGetWindowSize(m_glfw, &width, &height); // returns framebuffer size on Windows

    glfwGetFramebufferSize(m_glfw, &width, &height);

    return Size{ pixToDip(width), pixToDip(height) };
}

Point GLFW::mousePosition()
{
	VRF_ARG_(m_glfw, Point::null);

	double mx = 0, my = 0;
	glfwGetCursorPos(m_glfw, &mx, &my);

	mx = ceil(mx / m_pixelRatio);
	my = ceil(my / m_pixelRatio);

	return Point((float)mx, (float)my);
}

void GLFW::setWindowFocus()
{
	VRF_ARG(m_glfw);
	glfwMakeContextCurrent(m_glfw);
	glfwFocusWindow(m_glfw);
}

Graphics& GLFW::getGraphics()
{
	return m_graphics;
}

void GLFW::setWindowPosition(int x, int y)
{
	VRF_ARG(m_glfw);
	glfwSetWindowPos(m_glfw, x, y);
}

Point GLFW::getWindowPosition()
{
	VRF_ARG_(m_glfw, Point());

	int x, y;
	glfwGetWindowPos(m_glfw, &x, &y);

	return Point((float)x, (float)y);
}

void GLFW::setWindowLimits(int minWidth, int minHeight, int maxWidth, int maxHeight)
{
	VRF_ARG(m_glfw);

	glfwSetWindowSizeLimits(m_glfw,
		minWidth > 0 ? dipToPix(minWidth) : GLFW_DONT_CARE,
		minHeight > 0 ? dipToPix(minHeight) : GLFW_DONT_CARE,
		maxWidth > 0 ? dipToPix(maxWidth) : GLFW_DONT_CARE,
		maxHeight > 0 ? dipToPix(minWidth) : GLFW_DONT_CARE);
}

void GLFW::setWindowTitle(const std::string& title)
{
	VRF_ARG(m_glfw);
	glfwSetWindowTitle(m_glfw, (const char*)title.c_str());
}

std::string GLFW::getWindowTitle()
{
	return std::string((const char*)glfwGetWindowTitle(m_glfw));
}

bool GLFW::isWindowMinimized()
{
	VRF_ARG_(m_glfw, false);
	int iconified = glfwGetWindowAttrib(m_glfw, GLFW_ICONIFIED);
	return iconified == GLFW_TRUE;
}

void GLFW::maximizeWindow()
{
	VRF_ARG(m_glfw);
	glfwMaximizeWindow(m_glfw);
}

void GLFW::minimizeWindow()
{
	VRF_ARG(m_glfw);
	glfwIconifyWindow(m_glfw);
}

void GLFW::restoreWindow()
{
	VRF_ARG(m_glfw);
	glfwRestoreWindow(m_glfw);
}

bool GLFW::setWindowIcon(const std::string& filePath)
{
	VRF_ARG_(m_glfw, false);

	try
	{
		ImageData icon(filePath);
		if (icon.channels() != 4) return false;

		GLFWimage image{ icon.width(), icon.height(), icon.scanlines() };
		glfwSetWindowIcon(m_glfw, 1, &image);
	}
	catch (exception&)
	{
		return false;
	}
	return true;
}

bool GLFW::setWindowIcon(const unsigned char imageData[], int dataSize)
{
	ASSERT(imageData);
	VRF_ARG_(m_glfw, false);

	try
	{
		ImageData icon(imageData, dataSize);
		if (icon.channels() != 4) return false;

		GLFWimage image{ icon.width(), icon.height(), icon.scanlines() };
		glfwSetWindowIcon(m_glfw, 1, &image);
	}
	catch (exception&)
	{
		return false;
	}
	return true;
}

bool GLFW::registerFont(const std::string& fontName, const std::string& filePath)
{
	VRF_ARG_(m_glfw, false);

    int res = nvgCreateFont(m_vg, (const char*)fontName.c_str(), (const char*)filePath.c_str());
    if (res)
        nvgAddFallbackFontId(m_vg, res, ICON_FONT_ID);
    return (res > 0);
}

bool GLFW::registerFont(const std::string& fontName, const unsigned char fontData[], int dataSize)
{
    ASSERT(fontData);
    VRF_ARG_(m_glfw, false);

    int res = nvgCreateFontMem(m_vg, (const char*)fontName.c_str(),
        (unsigned char*)fontData, dataSize, false);
    if (res)
        nvgAddFallbackFontId(m_vg, res, ICON_FONT_ID);
    return (res > 0);
}

inline GLFW* _this(GLFWwindow* w)
{
	return static_cast<GLFW*>(glfwGetWindowUserPointer(w));
}
inline SysEventListener* listener(GLFWwindow* w)
{
	return _this(w)->m_listener;
}

#define PRESSED(_key) (glfwGetKey(w, _key) == GLFW_PRESS)

void cbCursorPos(GLFWwindow* w, double x, double y)
{
	ModKeys mod;
	mod.Shift = PRESSED(GLFW_KEY_LEFT_SHIFT) || PRESSED(GLFW_KEY_RIGHT_SHIFT);
	mod.Alt = PRESSED(GLFW_KEY_LEFT_ALT) || PRESSED(GLFW_KEY_RIGHT_ALT);
	mod.Control = PRESSED(GLFW_KEY_LEFT_CONTROL) || PRESSED(GLFW_KEY_RIGHT_CONTROL);
#ifdef __APPLE__
	mods.command = PRESSED(GLFW_KEY_LEFT_SUPER) || PRESSED(GLFW_KEY_RIGHT_SUPER);
#endif

Point pos((float)x, (float)y);

#if defined(_WIN32) || defined(__linux__)
if (glfwGetPlatform() != GLFW_PLATFORM_WAYLAND) {
        pos = _this(w)->scalePoint(pos);
}
#endif

	listener(w)->mouseMove(pos.x, pos.y, mod);
}

void cbMouseButton(GLFWwindow* w, int button, int action, int modifiers)
{
	MouseButton b = MouseButton::None;
	if (button == GLFW_MOUSE_BUTTON_LEFT)
		b = MouseButton::Left;
	else if (button == GLFW_MOUSE_BUTTON_RIGHT)
		b = MouseButton::Right;
	else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
		b = MouseButton::Middle;

	bool isPressed = (action == GLFW_PRESS);

	ModKeys mods;
	mods.Alt = (modifiers & GLFW_MOD_ALT) > 0;
	mods.Shift = (modifiers & GLFW_MOD_SHIFT) > 0;
	mods.Control = (modifiers & GLFW_MOD_CONTROL) > 0;
#ifdef __APPLE__
	mods.command = (modifiers & GLFW_MOD_SUPER) > 0;
#endif

	listener(w)->mouseClick(b, isPressed, mods);
}

void cbKey(GLFWwindow* w, int key, int scancode, int action, int modifiers)
{
	ModKeys mods;
	mods.Alt = (modifiers & GLFW_MOD_ALT) > 0;
	mods.Shift = (modifiers & GLFW_MOD_SHIFT) > 0;
	mods.Control = (modifiers & GLFW_MOD_CONTROL) > 0;
#ifdef __APPLE__
	mods.command = (modifiers & GLFW_MOD_SUPER) > 0;
#endif

	listener(w)->keyClick((Key)key, (action == GLFW_PRESS || action == GLFW_REPEAT),
		scancode, mods);
}

void cbChar(GLFWwindow* w, unsigned int codepoint)
{
	listener(w)->keyChar((uint32_t)codepoint);
}

void cbDrop(GLFWwindow* w, int count, const char* filenames[])
{
	vector<string> files;
	try
	{
		for (int i = 0; i < count; i++)
			files.push_back((const char*)filenames[i]);
	}
	catch (exception&) {}

	if (files.size() == 0)
		return;

	listener(w)->dropFiles(files);
}

void cbScroll(GLFWwindow* w, double x, double y)
{
	listener(w)->scroll((float)x, (float)y);
}

void cbWindowSize(GLFWwindow* w, int width, int height)
{
    listener(w)->windowSizeChanged();
}
void cbWindowNeedRefresh(GLFWwindow* w)
{
    listener(w)->windowSizeChanged();
}

void cbFramebufferSize(GLFWwindow* w, int width, int height)
{
    _this(w)->updatePixelRatio();
    listener(w)->windowSizeChanged();
}

void cbWindowContentScale(GLFWwindow* w, float scaleX, float scaleY)
{
    _this(w)->updatePixelRatio();
    listener(w)->windowSizeChanged();
}

void cbWindowFocus(GLFWwindow* w, int focused)
{
	if (_this(w)->m_isModal && !focused)
		_this(w)->setWindowFocus();

	listener(w)->windowFocusChanged(focused == GLFW_TRUE);
}

void cbWindowClose(GLFWwindow* w)
{
	glfwSetWindowShouldClose(w, listener(w)->windowCloseRequested() ? GLFW_TRUE : GLFW_FALSE);
}

void cbIconify(GLFWwindow* w, int iconified)
{
	listener(w)->windowMaxMin(iconified == GLFW_TRUE);
}

void GLFW::registerCallbacks(GLFWwindow* window)
{
	ASSERT(window);
    glfwSetWindowUserPointer(window, this);
	glfwSetCursorPosCallback(window, cbCursorPos);
	glfwSetMouseButtonCallback(window, cbMouseButton);
	glfwSetKeyCallback(window, cbKey);
	glfwSetCharCallback(window, cbChar);
	glfwSetDropCallback(window, cbDrop);
	glfwSetWindowCloseCallback(window, cbWindowClose);
	glfwSetScrollCallback(window, cbScroll);
	glfwSetFramebufferSizeCallback(window, cbFramebufferSize);
	glfwSetWindowContentScaleCallback(window, cbWindowContentScale);
	glfwSetWindowSizeCallback(window, cbWindowSize);
	glfwSetWindowRefreshCallback(window, cbWindowNeedRefresh);
	glfwSetWindowFocusCallback(window, cbWindowFocus);
	glfwSetWindowIconifyCallback(window, cbIconify);
}

GLoader::GLoader()
{
    if (glfwInit() != GLFW_TRUE)
        return;
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    TRACE("GLFW version:", glfwGetVersionString());
    glfwInited = true;
}

bool GLoader::initGLAD()
{
    if (gladInited)
        return true;
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return false;
    gladInited = true;
    return true;
}

GLoader::~GLoader()
{
    if (glfwInited)
        glfwTerminate();
}
