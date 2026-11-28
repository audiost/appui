// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/colorwidgets.h>
#include <appui/button.h>

using namespace std;

namespace ui {

////////////////////////////////////////////////////////////////////////////////
// COLOR BOX
////////////////////////////////////////////////////////////////////////////////
const int MIN_CB_SIZE = 20;

ColorBox::ColorBox(const Color& color)
{
	applyStyle(Theme::current().ColorBox);
	value(color);
}

ColorBox& ColorBox::value(const Color& color)
{
	if (setBoundValue(color))
		updateBackground(getBoundValue());
	return *this;
}

Color ColorBox::value()
{
	return getBoundValue();
}

Size ColorBox::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return { MIN_CB_SIZE, MIN_CB_SIZE };
}

void ColorBox::renderContent(Graphics& g, const Size& contentSize)
{}

void ColorBox::onBoundValueChange()
{
	updateBackground(getBoundValue());
}

void ColorBox::updateBackground(const Color& value)
{
	background(value);
	refresh();
}

ColorBox& ColorBox::onClick(std::function<void(const Color& value)> func)
{
	m_onClick = func;
	return *this;
}

void ColorBox::onInit()
{
	super::onInit();
	initBinding();
}

void ColorBox::onMouseDown(MouseEvent& e)
{
	if (e.button != MouseButton::Left) return;
	e.setHandled();

	if (m_onClick)
		m_onClick(getBoundValue());
}

// COLOR CHOOSER ===============================================================
ColorChooser::ColorChooser() : ColorChooser(Color::LightGray) {}

ColorChooser::ColorChooser(const Color& color)
{
	applyStyle(Theme::current().ColorBox);
	value(color);
}

void ColorChooser::onInit()
{
	super::onInit();
	initBinding();
}

ColorChooser& ColorChooser::value(const Color& color)
{
	changeValue(color);
	return *this;
}

Color ColorChooser::value()
{
	return getBoundValue();
}

Size ColorChooser::desiredContentSize(TextInfo& info, const LayoutArgs& args)
{
	return { MIN_CB_SIZE, MIN_CB_SIZE };
}

void ColorChooser::onBoundValueChange()
{
	Color color = getBoundValue();
	updateUI(color);
	updateSlider(color);
}

void ColorChooser::updateUI(const Color& color)
{
	background(color);
	if (m_colorVal)
		m_colorVal->value(color);
	syncColors();
	refresh();
}

void ColorChooser::updateSlider(const Color& newColor)
{
	m_sliderColor = newColor;
	resetSlider();
}

void ColorChooser::changeValueAndNotify(const Color& newColor)
{
	if (changeValue(newColor))
		raiseOnChange(newColor);
}

bool ColorChooser::changeValue(const Color& newColor)
{
	if (setBoundValue(newColor)) {
		updateUI(newColor);
		updateSlider(newColor);
		return true;
	}

	return false;
}

void ColorChooser::syncColors() {
	Color::rgba rgb = value().rgb();

	if (m_popup) {
		m_red->text(std::to_string(rgb.r));
		m_green->text(std::to_string(rgb.g));
		m_blue->text(std::to_string(rgb.b));
		m_alpha->text(std::to_string(rgb.a));
		m_colorVal->value(value());
		return;
	}
}

void ColorChooser::moveSlider(int step)
{
	m_slider->value(m_slider->value() + (double)step);
	sliderChanged(m_slider->value());
}

ColorChooser& ColorChooser::onChange(std::function<void(const Color& value)> func)
{
	m_onChange = func;
	return *this;
}

void ColorChooser::onMouseDown(MouseEvent& e)
{
	if (e.button != MouseButton::Left) return;
	e.setHandled();
	buildPopup();

	if (isPopupVisible())
		hidePopup();
	else
		showPopup(m_popup);
}

void ColorChooser::buildPopup()
{
	if (m_popup) {
		return;
	}

	SliderStyle sliderStyle; sliderStyle.trackFillBrush = Color::Transparent;
	Color::rgba rgb = value().rgb();
	const int EDIT = 40;
	IntValidator v(0, 255);

	m_popup = new Column(Theme::current().ColorChooser);
	m_popup->children({ Column().maxWidth(265).children({
		Row({
			m_colorVal = ColorBox(Color::White).width(Dim::Expand).height(25)
			.onClick([this](const auto& c) {
				setClipboard("Color(" + to_string(c.rgb().r) + "," +
					to_string(c.rgb().g) + "," +
					to_string(c.rgb().b) +
					(c.rgb().a != 255 ? ("," + to_string(c.rgb().a)) : "") +
					")");
			}),
			Button(Icons::ContentCopy)
				.onClick([this] { copy(); }).toolTip(Globals::getString(StringId::Copy)),
			Button(Icons::ContentPaste)
				.onClick([this] { paste(); }).toolTip(Globals::getString(StringId::Paste))
		}),
		Row({
			ToolButton(Icons::WeatherSunny).textColor(Color::DarkGray)
				.onClick([this] { moveSlider(-1); }),
			m_slider = Slider(Orientation::Horizontal, sliderStyle)
				.range(0,100,1).width(Dim::Expand)
				.onChange([this](double val) { sliderChanged((int)val); }),
			ToolButton(Icons::WeatherSunny).onClick([this] { moveSlider(1); }),
		}),
		Row({
			ColorBox(Color::White).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::WhiteSmoke).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightGray).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Gray).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::DarkGray).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightSlateGray).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Black).onClick([this](auto& c) { setColor(c); })
		}).alignCenter(),
		Row({
			ColorBox(Color::AliceBlue).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightBlue).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightSkyBlue).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::DeepSkyBlue).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color(47, 132, 247)).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Blue).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::MidnightBlue).onClick([this](auto& c) { setColor(c); })
		}).alignCenter(),
		Row({
			ColorBox(Color::GreenYellow).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LawnGreen).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightGreen).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::DarkSeaGreen).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightSeaGreen).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LimeGreen).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Green).onClick([this](auto& c) { setColor(c); })
		}).alignCenter(),
		Row({
			ColorBox(Color::Pink).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::LightCoral).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Coral).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::PaleVioletRed).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::IndianRed).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Red).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::DarkRed).onClick([this](auto& c) { setColor(c); })
		}).alignCenter(),
		Row({
			ColorBox(Color::LightYellow).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Beige).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Yellow).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Gold).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Orange).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Purple).onClick([this](auto& c) { setColor(c); }),
			ColorBox(Color::Indigo).onClick([this](auto& c) { setColor(c); })
		}).alignCenter(),
		Row({
			Label("R"),
			m_red = TextEdit().width(EDIT).text(std::to_string(rgb.r)).validator(v)
				.onSubmit([this](const std::string& text) {
					setR(std::stoi(text));
				}),
			Label("G"),
			m_green = TextEdit().width(EDIT).text(std::to_string(rgb.g)).validator(v)
				.onSubmit([this](const std::string& text) {
					setG(std::stoi(text));
				}),
			Label("B"),
			m_blue = TextEdit().width(EDIT).text(std::to_string(rgb.b)).validator(v)
				.onSubmit([this](const std::string& text) {
					setB(std::stoi(text));
				}),
			Label("A"),
			m_alpha = TextEdit().width(EDIT).text(std::to_string(rgb.a)).validator(v)
				.onSubmit([this](const std::string& text) {
					setA(std::stoi(text));
				})
		}).alignCenter()
	}) });

	resetSlider();
	syncColors();
}

void ColorChooser::setR(int val) {
	Color color = value();
	changeValueAndNotify(Color(val, color.rgb().g, color.rgb().b));
}
void ColorChooser::setG(int val) {
	Color color = value();
	changeValueAndNotify(Color(color.rgb().r, val, color.rgb().b));
}
void ColorChooser::setB(int val) {
	Color color = value();
	changeValueAndNotify(Color(color.rgb().r, color.rgb().g, val));
}
void ColorChooser::setA(int val) {
	Color color = value();
	changeValueAndNotify(Color(color.rgb().r, color.rgb().g, color.rgb().b, val));
}
void ColorChooser::setColor(const Color& color) {
	changeValueAndNotify(color);
}

void ColorChooser::copy() {
	setClipboard(value().toHex());
}
void ColorChooser::paste() {
	std::string hex = getClipboard();
	if (!hex.empty()) {
		Color color = Color::fromHex(hex, value());
		changeValueAndNotify(color);
	}
}

void ColorChooser::sliderChanged(int val)
{
	Color newColor = m_sliderColor.withBrightness(val / 100.f);

	if (setBoundValue(newColor)) {
		updateUI(newColor);
		raiseOnChange(newColor);
	}
}

void ColorChooser::resetSlider()
{
	if (m_slider)
		m_slider->value(50);
}

void ColorChooser::raiseOnChange(const Color& color)
{
	if (!active()) return;
	if (!m_onChange) return;

	LOCK_CALL(m_eventCall);
	m_onChange(color);
}

}
