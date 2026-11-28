// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <string_view>
#include <cstddef>
#include <format>
#include <algorithm>
#include <cmath>
#include <appui/color.h>

static bool hex_digit(char c, unsigned char& out)
{
	if (c >= '0' && c <= '9') { out = static_cast<unsigned char>(c - '0'); return true; }
	if (c >= 'a' && c <= 'f') { out = static_cast<unsigned char>(c - 'a' + 10); return true; }
	if (c >= 'A' && c <= 'F') { out = static_cast<unsigned char>(c - 'A' + 10); return true; }
	return false;
}

static bool hex_byte(std::string_view s, size_t pos, unsigned char& out)
{
	unsigned char hi, lo;
	if (!hex_digit(s[pos], hi) || !hex_digit(s[pos + 1], lo))
		return false;

	out = static_cast<unsigned char>((hi << 4) | lo);
	return true;
}

bool parse_hex_rgba(std::string_view s, ui::Color::rgba& out)
{
	if (!s.empty() && s[0] == '#')
		s.remove_prefix(1);

	if (s.size() != 6)
		return false;

	unsigned char r, g, b, a = 255;
	if (!hex_byte(s, 0, r) ||
		!hex_byte(s, 2, g) ||
		!hex_byte(s, 4, b) ||
		(s.size() == 8 && !hex_byte(s, 6, a)))
		return false;

	out.r = r;
	out.g = g;
	out.b = b;
	out.a = static_cast<short>(a);
	return true;
}

ui::Color::rgba adjust_brightness(const ui::Color::rgba& original, float ratio) 
{
	ratio = std::clamp(ratio, 0.f, 1.f);

	ui::Color::rgba out = original;

	if (ratio < 0.5f) {
		float k = 1.0f - ratio * 2.0f;   // 1..0
		out.r = static_cast<unsigned char>(original.r + (255 - original.r) * k);
		out.g = static_cast<unsigned char>(original.g + (255 - original.g) * k);
		out.b = static_cast<unsigned char>(original.b + (255 - original.b) * k);
	}
	else {
		float k = std::pow(ratio, 8.f); // ratio - 0.5f;  // 0..1
		out.r = static_cast<unsigned char>(original.r * (1.0f - k));
		out.g = static_cast<unsigned char>(original.g * (1.0f - k));
		out.b = static_cast<unsigned char>(original.b * (1.0f - k));
	}

	return out;
}

namespace ui
{

std::string Color::toHex() const {
	auto c = rgb();
	if (c.a != 255)
		return std::format("#{:02X}{:02X}{:02X}{:02X}", c.r, c.g, c.b, (unsigned char)c.a);
	else
		return std::format("#{:02X}{:02X}{:02X}", c.r, c.g, c.b);
}

Color Color::fromHex(std::string_view s, const Color& defColor) {
	Color::rgba c;
	if (parse_hex_rgba(s, c)) {
		return Color(c.r, c.g, c.b, c.a);
	}
	return defColor;
}

Color Color::withBrightness(float ratio) const {
	Color::rgba rgba = adjust_brightness(rgb(), ratio);
	return Color(rgba.r, rgba.g, rgba.b, rgba.a);
}

}