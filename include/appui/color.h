/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <cstdint>
#include <cstring>
#include <string>

namespace ui
{

/// Represents an RGBA color.
struct Color
{
	/// Represents a packed RGBA color value.
	struct rgba
	{
		/// Red channel (0..255).
		unsigned char r;
		/// Green channel (0..255).
		unsigned char g;
		/// Blue channel (0..255).
		unsigned char b;
		/// Alpha channel.
		short a;
	};

	/// Constructs an "empty" or unassigned color.
	/// Use Color::empty to determine, if the color object has a value.
	/// Empty color is represented internally as alpha = -1.
	constexpr Color() : Color(0, 0, 0, -1) {} 

	/// Constructs a color from RGBA components.
	/// @param red Red channel (0..255)
	/// @param green Green channel (0..255)
	/// @param blue Blue channel (0..255)
	/// @param alpha Alpha channel (defaults to 255)
	constexpr Color(unsigned char red, unsigned char green, unsigned char blue, short alpha = 255)
	{
		c.r = red; c.g = green; c.b = blue; c.a = alpha;
	}

	/// Constructs a grayscale color from a gray level and alpha.
	/// @param gray Gray channel value (0..255). Red, green, and blue are set to this value.
	/// @param alpha Alpha channel (defaults to 255)
	constexpr Color(unsigned char gray, short alpha = 255)
	{
		c.r = gray; c.g = gray; c.b = gray; c.a = alpha;
	}

	/// Creates a color from ARGB components.
	/// @param alpha Alpha channel (0..255)
	/// @param red Red channel (0..255)
	/// @param green Green channel (0..255)
	/// @param blue Blue channel (0..255)
	/// @return Newly created Color instance.
	static constexpr Color argb(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue)
	{
		return Color(red, green, blue, alpha);
	}

	/// Creates a color from RGB components and an opacity value.
	/// @param red Red channel (0..255)
	/// @param green Green channel (0..255)
	/// @param blue Blue channel (0..255)
	/// @param opacity Opacity in range [0..1] (converted internally via toAlpha()).
	/// @return Newly created Color instance.
	static constexpr Color rgbo(unsigned char red, unsigned char green, unsigned char blue, float opacity)
	{
		return Color(red, green, blue, Color::toAlpha(opacity));
	}

	/// Returns a copy of this color with a replaced opacity.
	/// @param opacity Opacity in range [0..1] (converted internally via toAlpha()).
	/// @return Color with the same RGB but updated alpha.
	Color withOpacity(float opacity) const { return Color(c.r, c.g, c.b, Color::toAlpha(opacity)); }

	/// Checks whether this color is the special "empty" color.
	/// @return True if alpha < 0, otherwise false.
	bool empty() { return c.a < 0; }

	/// Creates a color from a packed 32-bit ARGB value.
	/// @param c Packed ARGB value in format 0xAARRGGBB.
	/// @return Newly created Color instance.
	static constexpr Color argb(uint32_t c)
	{
		return Color::argb(c >> 24, (c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
	}

	/// Checks whether this color is fully transparent.
	/// @return True if alpha == 0, otherwise false.
	bool isTransparent() { return c.a == 0; }

	/// Compares two Color values for equality.
	/// @param other The color to compare against.
	/// @return True if colors compare equal, otherwise false.
	bool operator == (const Color& other) const {
		return memcmp(&c, &other.c, sizeof(rgba)) == 0;
	}

	/// Returns the internal RGBA representation.
	/// @return Reference to the stored rgba value.
	const rgba& rgb() const { return c; }

	/// Converts this color to a hexadecimal string ("#RRGGBB" or "#RRGGBBAA").
	/// @return hexadecimal string representation.
	std::string toHex() const;

	/// Parses a color from a hexadecimal string.
	/// @param str Input string containing a hexadecimal color ("#RRGGBB" or "#RRGGBBAA").
	/// @param defColor Color to return if parsing fails or input is invalid.
	/// @return Parsed Color, or defColor on failure.
	static Color fromHex(std::string_view str, const Color& defColor = Color::Gray);

	/// Returns a copy of this color with adjusted brightness.
	/// @param ratio Brightness adjustment ratio:
	/// - 0.5 = original color
	/// - 0 = brightest
	/// - 1 = darkest
	/// @return Color with modified brightness.
	Color withBrightness(float ratio) const;

	static const Color AliceBlue;
	static const Color AntiqueWhite;
	static const Color Aqua;
	static const Color Aquamarine;
	static const Color Azure;
	static const Color Beige;
	static const Color Bisque;
	static const Color Black;
	static const Color BlanchedAlmond;
	static const Color Blue;
	static const Color BlueViolet;
	static const Color Brown;
	static const Color BurlyWood;
	static const Color CadetBlue;
	static const Color Chartreuse;
	static const Color Chocolate;
	static const Color Coral;
	static const Color CornflowerBlue;
	static const Color Cornsilk;
	static const Color Crimson;
	static const Color Cyan;
	static const Color DarkBlue;
	static const Color DarkCyan;
	static const Color DarkGoldenrod;
	static const Color DarkGray;
	static const Color DarkGreen;
	static const Color DarkKhaki;
	static const Color DarkMagenta;
	static const Color DarkOliveGreen;
	static const Color DarkOrange;
	static const Color DarkOrchid;
	static const Color DarkRed;
	static const Color DarkSalmon;
	static const Color DarkSeaGreen;
	static const Color DarkSlateBlue;
	static const Color DarkSlateGray;
	static const Color DarkTurquoise;
	static const Color DarkViolet;
	static const Color DeepPink;
	static const Color DeepSkyBlue;
	static const Color DimGray;
	static const Color DodgerBlue;
	static const Color Firebrick;
	static const Color FloralWhite;
	static const Color ForestGreen;
	static const Color Fuchsia;
	static const Color Gainsboro;
	static const Color GhostWhite;
	static const Color Gold;
	static const Color Goldenrod;
	static const Color Gray;
	static const Color Green;
	static const Color GreenYellow;
	static const Color Honeydew;
	static const Color HotPink;
	static const Color IndianRed;
	static const Color Indigo;
	static const Color Ivory;
	static const Color Khaki;
	static const Color Lavender;
	static const Color LavenderBlush;
	static const Color LawnGreen;
	static const Color LemonChiffon;
	static const Color LightBlue;
	static const Color LightCoral;
	static const Color LightCyan;
	static const Color LightGoldenrodYellow;
	static const Color LightGreen;
	static const Color LightGray;
	static const Color LightPink;
	static const Color LightSalmon;
	static const Color LightSeaGreen;
	static const Color LightSkyBlue;
	static const Color LightSlateGray;
	static const Color LightSteelBlue;
	static const Color LightYellow;
	static const Color Lime;
	static const Color LimeGreen;
	static const Color Linen;
	static const Color Magenta;
	static const Color Maroon;
	static const Color MediumAquamarine;
	static const Color MediumBlue;
	static const Color MediumOrchid;
	static const Color MediumPurple;
	static const Color MediumSeaGreen;
	static const Color MediumSlateBlue;
	static const Color MediumSpringGreen;
	static const Color MediumTurquoise;
	static const Color MediumVioletRed;
	static const Color MidnightBlue;
	static const Color MintCream;
	static const Color MistyRose;
	static const Color Moccasin;
	static const Color NavajoWhite;
	static const Color Navy;
	static const Color OldLace;
	static const Color Olive;
	static const Color OliveDrab;
	static const Color Orange;
	static const Color OrangeRed;
	static const Color Orchid;
	static const Color PaleGoldenrod;
	static const Color PaleGreen;
	static const Color PaleTurquoise;
	static const Color PaleVioletRed;
	static const Color PapayaWhip;
	static const Color PeachPuff;
	static const Color Peru;
	static const Color Pink;
	static const Color Plum;
	static const Color PowderBlue;
	static const Color Purple;
	static const Color Red;
	static const Color RosyBrown;
	static const Color RoyalBlue;
	static const Color SaddleBrown;
	static const Color Salmon;
	static const Color SandyBrown;
	static const Color SeaGreen;
	static const Color SeaShell;
	static const Color Sienna;
	static const Color Silver;
	static const Color SkyBlue;
	static const Color SlateBlue;
	static const Color SlateGray;
	static const Color Snow;
	static const Color SpringGreen;
	static const Color SteelBlue;
	static const Color Tan;
	static const Color Teal;
	static const Color Thistle;
	static const Color Tomato;
	static const Color Transparent;
	static const Color Turquoise;
	static const Color Violet;
	static const Color Wheat;
	static const Color White;
	static const Color WhiteSmoke;
	static const Color Yellow;
	static const Color YellowGreen;
	
private:
	static constexpr unsigned char toAlpha(float opacity) 
	{ return (unsigned char)((float)255 * opacity); }
	rgba c;
};

inline constexpr const Color Color::AliceBlue = Color::argb(0xFFF0F8FF);
inline constexpr const Color Color::AntiqueWhite = Color::argb(0xFFFAEBD7);
inline constexpr const Color Color::Aqua = Color::argb(0xFF00FFFF);
inline constexpr const Color Color::Aquamarine = Color::argb(0xFF7FFFD4);
inline constexpr const Color Color::Azure = Color::argb(0xFFF0FFFF);
inline constexpr const Color Color::Beige = Color::argb(0xFFF5F5DC);
inline constexpr const Color Color::Bisque = Color::argb(0xFFFFE4C4);
inline constexpr const Color Color::Black = Color::argb(0xFF000000);
inline constexpr const Color Color::BlanchedAlmond = Color::argb(0xFFFFEBCD);
inline constexpr const Color Color::Blue = Color::argb(0xFF0000FF);
inline constexpr const Color Color::BlueViolet = Color::argb(0xFF8A2BE2);
inline constexpr const Color Color::Brown = Color::argb(0xFFA52A2A);
inline constexpr const Color Color::BurlyWood = Color::argb(0xFFDEB887);
inline constexpr const Color Color::CadetBlue = Color::argb(0xFF5F9EA0);
inline constexpr const Color Color::Chartreuse = Color::argb(0xFF7FFF00);
inline constexpr const Color Color::Chocolate = Color::argb(0xFFD2691E);
inline constexpr const Color Color::Coral = Color::argb(0xFFFF7F50);
inline constexpr const Color Color::CornflowerBlue = Color::argb(0xFF6495ED);
inline constexpr const Color Color::Cornsilk = Color::argb(0xFFFFF8DC);
inline constexpr const Color Color::Crimson = Color::argb(0xFFDC143C);
inline constexpr const Color Color::Cyan = Color::argb(0xFF00FFFF);
inline constexpr const Color Color::DarkBlue = Color::argb(0xFF00008B);
inline constexpr const Color Color::DarkCyan = Color::argb(0xFF008B8B);
inline constexpr const Color Color::DarkGoldenrod = Color::argb(0xFFB8860B);
inline constexpr const Color Color::DarkGray = Color::argb(0xFF808080);
inline constexpr const Color Color::DarkGreen = Color::argb(0xFF006400);
inline constexpr const Color Color::DarkKhaki = Color::argb(0xFFBDB76B);
inline constexpr const Color Color::DarkMagenta = Color::argb(0xFF8B008B);
inline constexpr const Color Color::DarkOliveGreen = Color::argb(0xFF556B2F);
inline constexpr const Color Color::DarkOrange = Color::argb(0xFFFF8C00);
inline constexpr const Color Color::DarkOrchid = Color::argb(0xFF9932CC);
inline constexpr const Color Color::DarkRed = Color::argb(0xFF8B0000);
inline constexpr const Color Color::DarkSalmon = Color::argb(0xFFE9967A);
inline constexpr const Color Color::DarkSeaGreen = Color::argb(0xFF8FBC8F);
inline constexpr const Color Color::DarkSlateBlue = Color::argb(0xFF483D8B);
inline constexpr const Color Color::DarkSlateGray = Color::argb(0xFF2F4F4F);
inline constexpr const Color Color::DarkTurquoise = Color::argb(0xFF00CED1);
inline constexpr const Color Color::DarkViolet = Color::argb(0xFF9400D3);
inline constexpr const Color Color::DeepPink = Color::argb(0xFFFF1493);
inline constexpr const Color Color::DeepSkyBlue = Color::argb(0xFF00BFFF);
inline constexpr const Color Color::DimGray = Color::argb(0xFF696969);
inline constexpr const Color Color::DodgerBlue = Color::argb(0xFF1E90FF);
inline constexpr const Color Color::Firebrick = Color::argb(0xFFB22222);
inline constexpr const Color Color::FloralWhite = Color::argb(0xFFFFFAF0);
inline constexpr const Color Color::ForestGreen = Color::argb(0xFF228B22);
inline constexpr const Color Color::Fuchsia = Color::argb(0xFFFF00FF);
inline constexpr const Color Color::Gainsboro = Color::argb(0xFFDCDCDC);
inline constexpr const Color Color::GhostWhite = Color::argb(0xFFF8F8FF);
inline constexpr const Color Color::Gold = Color::argb(0xFFFFD700);
inline constexpr const Color Color::Goldenrod = Color::argb(0xFFDAA520);
inline constexpr const Color Color::Gray = Color::argb(0xFFA9A9A9);
inline constexpr const Color Color::Green = Color::argb(0xFF008000);
inline constexpr const Color Color::GreenYellow = Color::argb(0xFFADFF2F);
inline constexpr const Color Color::Honeydew = Color::argb(0xFFF0FFF0);
inline constexpr const Color Color::HotPink = Color::argb(0xFFFF69B4);
inline constexpr const Color Color::IndianRed = Color::argb(0xFFCD5C5C);
inline constexpr const Color Color::Indigo = Color::argb(0xFF4B0082);
inline constexpr const Color Color::Ivory = Color::argb(0xFFFFFFF0);
inline constexpr const Color Color::Khaki = Color::argb(0xFFF0E68C);
inline constexpr const Color Color::Lavender = Color::argb(0xFFE6E6FA);
inline constexpr const Color Color::LavenderBlush = Color::argb(0xFFFFF0F5);
inline constexpr const Color Color::LawnGreen = Color::argb(0xFF7CFC00);
inline constexpr const Color Color::LemonChiffon = Color::argb(0xFFFFFACD);
inline constexpr const Color Color::LightBlue = Color::argb(0xFFADD8E6);
inline constexpr const Color Color::LightCoral = Color::argb(0xFFF08080);
inline constexpr const Color Color::LightCyan = Color::argb(0xFFE0FFFF);
inline constexpr const Color Color::LightGoldenrodYellow = Color::argb(0xFFFAFAD2);
inline constexpr const Color Color::LightGreen = Color::argb(0xFF90EE90);
inline constexpr const Color Color::LightGray = Color::argb(0xFFD3D3D3);
inline constexpr const Color Color::LightPink = Color::argb(0xFFFFB6C1);
inline constexpr const Color Color::LightSalmon = Color::argb(0xFFFFA07A);
inline constexpr const Color Color::LightSeaGreen = Color::argb(0xFF20B2AA);
inline constexpr const Color Color::LightSkyBlue = Color::argb(0xFF87CEFA);
inline constexpr const Color Color::LightSlateGray = Color::argb(0xFF778899);
inline constexpr const Color Color::LightSteelBlue = Color::argb(0xFFB0C4DE);
inline constexpr const Color Color::LightYellow = Color::argb(0xFFFFFFE0);
inline constexpr const Color Color::Lime = Color::argb(0xFF00FF00);
inline constexpr const Color Color::LimeGreen = Color::argb(0xFF32CD32);
inline constexpr const Color Color::Linen = Color::argb(0xFFFAF0E6);
inline constexpr const Color Color::Magenta = Color::argb(0xFFFF00FF);
inline constexpr const Color Color::Maroon = Color::argb(0xFF800000);
inline constexpr const Color Color::MediumAquamarine = Color::argb(0xFF66CDAA);
inline constexpr const Color Color::MediumBlue = Color::argb(0xFF0000CD);
inline constexpr const Color Color::MediumOrchid = Color::argb(0xFFBA55D3);
inline constexpr const Color Color::MediumPurple = Color::argb(0xFF9370DB);
inline constexpr const Color Color::MediumSeaGreen = Color::argb(0xFF3CB371);
inline constexpr const Color Color::MediumSlateBlue = Color::argb(0xFF7B68EE);
inline constexpr const Color Color::MediumSpringGreen = Color::argb(0xFF00FA9A);
inline constexpr const Color Color::MediumTurquoise = Color::argb(0xFF48D1CC);
inline constexpr const Color Color::MediumVioletRed = Color::argb(0xFFC71585);
inline constexpr const Color Color::MidnightBlue = Color::argb(0xFF191970);
inline constexpr const Color Color::MintCream = Color::argb(0xFFF5FFFA);
inline constexpr const Color Color::MistyRose = Color::argb(0xFFFFE4E1);
inline constexpr const Color Color::Moccasin = Color::argb(0xFFFFE4B5);
inline constexpr const Color Color::NavajoWhite = Color::argb(0xFFFFDEAD);
inline constexpr const Color Color::Navy = Color::argb(0xFF000080);
inline constexpr const Color Color::OldLace = Color::argb(0xFFFDF5E6);
inline constexpr const Color Color::Olive = Color::argb(0xFF808000);
inline constexpr const Color Color::OliveDrab = Color::argb(0xFF6B8E23);
inline constexpr const Color Color::Orange = Color::argb(0xFFFFA500);
inline constexpr const Color Color::OrangeRed = Color::argb(0xFFFF4500);
inline constexpr const Color Color::Orchid = Color::argb(0xFFDA70D6);
inline constexpr const Color Color::PaleGoldenrod = Color::argb(0xFFEEE8AA);
inline constexpr const Color Color::PaleGreen = Color::argb(0xFF98FB98);
inline constexpr const Color Color::PaleTurquoise = Color::argb(0xFFAFEEEE);
inline constexpr const Color Color::PaleVioletRed = Color::argb(0xFFDB7093);
inline constexpr const Color Color::PapayaWhip = Color::argb(0xFFFFEFD5);
inline constexpr const Color Color::PeachPuff = Color::argb(0xFFFFDAB9);
inline constexpr const Color Color::Peru = Color::argb(0xFFCD853F);
inline constexpr const Color Color::Pink = Color::argb(0xFFFFC0CB);
inline constexpr const Color Color::Plum = Color::argb(0xFFDDA0DD);
inline constexpr const Color Color::PowderBlue = Color::argb(0xFFB0E0E6);
inline constexpr const Color Color::Purple = Color::argb(0xFF800080);
inline constexpr const Color Color::Red = Color::argb(0xFFFF0000);
inline constexpr const Color Color::RosyBrown = Color::argb(0xFFBC8F8F);
inline constexpr const Color Color::RoyalBlue = Color::argb(0xFF4169E1);
inline constexpr const Color Color::SaddleBrown = Color::argb(0xFF8B4513);
inline constexpr const Color Color::Salmon = Color::argb(0xFFFA8072);
inline constexpr const Color Color::SandyBrown = Color::argb(0xFFF4A460);
inline constexpr const Color Color::SeaGreen = Color::argb(0xFF2E8B57);
inline constexpr const Color Color::SeaShell = Color::argb(0xFFFFF5EE);
inline constexpr const Color Color::Sienna = Color::argb(0xFFA0522D);
inline constexpr const Color Color::Silver = Color::argb(0xFFC0C0C0);
inline constexpr const Color Color::SkyBlue = Color::argb(0xFF87CEEB);
inline constexpr const Color Color::SlateBlue = Color::argb(0xFF6A5ACD);
inline constexpr const Color Color::SlateGray = Color::argb(0xFF708090);
inline constexpr const Color Color::Snow = Color::argb(0xFFFFFAFA);
inline constexpr const Color Color::SpringGreen = Color::argb(0xFF00FF7F);
inline constexpr const Color Color::SteelBlue = Color::argb(0xFF4682B4);
inline constexpr const Color Color::Tan = Color::argb(0xFFD2B48C);
inline constexpr const Color Color::Teal = Color::argb(0xFF008080);
inline constexpr const Color Color::Thistle = Color::argb(0xFFD8BFD8);
inline constexpr const Color Color::Tomato = Color::argb(0xFFFF6347);
inline constexpr const Color Color::Transparent = Color::argb(0x00FFFFFF);
inline constexpr const Color Color::Turquoise = Color::argb(0xFF40E0D0);
inline constexpr const Color Color::Violet = Color::argb(0xFFEE82EE);
inline constexpr const Color Color::Wheat = Color::argb(0xFFF5DEB3);
inline constexpr const Color Color::White = Color::argb(0xFFFFFFFF);
inline constexpr const Color Color::WhiteSmoke = Color::argb(0xFFF5F5F5);
inline constexpr const Color Color::Yellow = Color::argb(0xFFFFFF00);
inline constexpr const Color Color::YellowGreen = Color::argb(0xFF9ACD32);

}