/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/geometry.h>

namespace ui
{

// Mouse button constants.
enum class MouseButton
{
	/// No mouse button.
	None,
	/// Left mouse button.
	Left,
	/// Right mouse button.
	Right,
	/// Middle mouse button.
	Middle
};

/// Keyboard modifier key states.
struct ModKeys
{
	bool Alt = false;
	bool Control = false;
	bool Shift = false;
	bool Command = false; // macOS Command key 
};

/// Mouse event data.
struct MouseEvent
{
	Point localPos; ///< Mouse position relative to the widget.
	Point windowPos; ///< Mouse position relative to the window.
	MouseButton button = MouseButton::None; ///< Mouse button pressed.
	float scrollX = 0.f; ///< Horizontal scroll delta.
	float scrollY = 0.f; ///< Vertical scroll delta.
	ModKeys modifiers; ///< Keyboard modifier states.
	/// Returns whether the event was handled.
	bool handled() { return m_handled; }
	/// Marks the event as handled.
	void setHandled() { m_handled = true; }

private:
	bool m_handled = false;
};

/// Mouse state used for tracking pressed buttons and cursor position.
struct MouseState
{
	Point localPos = { -1.f, -1.f }; ///< Local mouse position.
	Point window; ///< Mouse position relative to the window.
	MouseButton pressed = MouseButton::None; ///< Currently pressed mouse button.
};


/// Drag event data.
struct DragEvent
{
	Point start; ///< Drag start position relative to the widget.
	Point end; ///< Drag end position relative to the widget.
	ModKeys modifiers; ///< Keyboard modifier states during the drag.
	float offsetX = 0; ///< Horizontal drag offset.
	float offsetY = 0; ///< Vertical drag offset.
};

/// Keyboard key codes.
enum class Key
{
	None = 0,
	Space = 32,
	Apostrophe = 39,
	Comma = 44,
	Minus = 45,
	Period = 46,
	Slash = 47,
	D0 = 48,
	D1 = 49,
	D2 = 50,
	D3 = 51,
	D4 = 52,
	D5 = 53,
	D6 = 54,
	D7 = 55,
	D8 = 56,
	D9 = 57,
	Semicolon = 59,
	Equal = 61,
	A = 65,
	B = 66,
	C = 67,
	D = 68,
	E = 69,
	F = 70,
	G = 71,
	H = 72,
	I = 73,
	J = 74,
	K = 75,
	L = 76,
	M = 77,
	N = 78,
	O = 79,
	P = 80,
	Q = 81,
	R = 82,
	S = 83,
	T = 84,
	U = 85,
	V = 86,
	W = 87,
	X = 88,
	Y = 89,
	Z = 90,
	LeftBracket = 91,
	Backslash = 92,
	RightBracket = 93,
	GraveAccent = 96,
	World1 = 161,
	World2 = 162,
	Escape = 256,
	Enter = 257,
	Tab = 258,
	Backspace = 259,
	Insert = 260,
	Delete = 261,
	Right = 262,
	Left = 263,
	Down = 264,
	Up = 265,
	PageUp = 266,
	PageDown = 267,
	Home = 268,
	End = 269,
	CapsLock = 280,
	ScrollLock = 281,
	NumLock = 282,
	PrintScreen = 283,
	Pause = 284,
	F1 = 290,
	F2 = 291,
	F3 = 292,
	F4 = 293,
	F5 = 294,
	F6 = 295,
	F7 = 296,
	F8 = 297,
	F9 = 298,
	F10 = 299,
	F11 = 300,
	F12 = 301,
	F13 = 302,
	F14 = 303,
	F15 = 304,
	F16 = 305,
	F17 = 306,
	F18 = 307,
	F19 = 308,
	F20 = 309,
	F21 = 310,
	F22 = 311,
	F23 = 312,
	F24 = 313,
	F25 = 314,
	Kp0 = 320,
	Kp1 = 321,
	Kp2 = 322,
	Kp3 = 323,
	Kp4 = 324,
	Kp5 = 325,
	Kp6 = 326,
	Kp7 = 327,
	Kp8 = 328,
	Kp9 = 329,
	KpDecimal = 330,
	KpDivide = 331,
	KpMultiply = 332,
	KpSubtract = 333,
	KpAdd = 334,
	KpEnter = 335,
	KpEqual = 336,
	LeftShift = 340,
	LeftControl = 341,
	LeftAlt = 342,
	LeftSuper = 343,
	RightShift = 344,
	RightControl = 345,
	RightAlt = 346,
	RightSuper = 347,
	Menu = 348
};

/// Keyboard key event data.
struct KeyEvent
{
	Key key = Key::None; ///< Key code.
	int32_t scancode = 0; ///< Hardware/system scan code.
	ModKeys modifiers; ///< Keyboard modifier states.
	/// Returns whether the event was handled.
	bool handled() { return m_handled; }
	/// Marks the event as handled.
	void setHandled() { m_handled = true; }
private:
	bool m_handled = false;
};

/// Lists possible reasons of focusing.
enum class FocusReason {
	TabKey, ///< The Tab key has been pressed.
	MouseClick	///< The mouse has been clicked inside the widget's area.
};

}