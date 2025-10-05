#include <gui/battery_screen/batteryView.hpp>
#include <touchgfx/widgets/Box.hpp>
#include <touchgfx/widgets/TextAreaWithWildcard.hpp>
#include <texts/TextKeysAndLanguages.hpp>
#include <touchgfx/Color.hpp>
#include "global.h"
#include <touchgfx/hal/HAL.hpp>

#include <cstdlib>  // for rand()
#include <ctime>    // for time()

using namespace touchgfx;

/*
 * Holy shit ChatGPT can do things, lol
 * Am i now a vibe coder?
 */

constexpr int BOX_WIDTH = 48;
constexpr int BOX_HEIGHT = 20;

Box voltageBoxes[DISPLAY_CELL_COUNT];
TextAreaWithOneWildcard voltageTextAreas[DISPLAY_CELL_COUNT];
Unicode::UnicodeChar voltageBuffers[DISPLAY_CELL_COUNT][10];

Box temperatureBoxes[DISPLAY_TEMP_COUNT];
TextAreaWithOneWildcard temperatureTextAreas[DISPLAY_TEMP_COUNT];
Unicode::UnicodeChar temperatureBuffers[DISPLAY_TEMP_COUNT][10];

batteryView::batteryView()
{

}

/*
TouchGFX dynamically create text areas
i need 220 text areas and underlying boxes
each box and text area is 48px wide and 20px high
there should be 10 AD6830_COUNT of boxes
additionally differentiate between 100 cell temperature and 120 cell voltages boxes/text areas
cell temperature should be placed beneath cell voltages overview
cell temperature should be suffixed with a static °C
cell voltage should be suffixed with a static V
all boxes should have a standard color of FF0000
explicitly split array for temperature and cell
without spacing between boxes and temperatures
use Color::getColorFromRGB
give both a different starting point
x should always be 0
cell temperature should start at y 460
cell voltage should start at y 180
regenerate whole file keep previous comments
*/
void batteryView::setupScreen()
{
    batteryViewBase::setupScreen();

    colortype boxColor = Color::getColorFromRGB(0xFF, 0x00, 0x00); // Red
    colortype textColor = Color::getColorFromRGB(0, 0, 0); // Black

    const int voltageStartX = 0;
    const int voltageStartY = 180;

    const int tempStartX = 0;
    const int tempStartY = 460;

	// --- Create voltage cells ---
	for (int i = 0; i < DISPLAY_CELL_COUNT; ++i)
	{
		int col = i % AD6830_COUNT;
		int row = i / AD6830_COUNT;
		int x = voltageStartX + col * BOX_WIDTH;
		int y = voltageStartY + row * BOX_HEIGHT;

		voltageBoxes[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
		voltageBoxes[i].setColor(boxColor);
		add(voltageBoxes[i]);

        Unicode::snprintf(voltageBuffers[i], 10, "0.00");
        voltageTextAreas[i].setTypedText(TypedText(T_CELL_VOLTAGE_TEXT));
        voltageTextAreas[i].setWildcard(voltageBuffers[i]);
        voltageTextAreas[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        voltageTextAreas[i].setColor(textColor);
        add(voltageTextAreas[i]);
    }

    // --- Create temperature cells ---
    for (int i = 0; i < DISPLAY_TEMP_COUNT; ++i)
    {
        int col = i % AD6830_COUNT;
        int row = i / AD6830_COUNT;
        int x = tempStartX + col * BOX_WIDTH;
        int y = tempStartY + row * BOX_HEIGHT;

        temperatureBoxes[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        temperatureBoxes[i].setColor(boxColor);
        add(temperatureBoxes[i]);

        Unicode::snprintf(temperatureBuffers[i], 10, "0.0");
        temperatureTextAreas[i].setTypedText(TypedText(T_CELL_TEMP_TEXT));
        temperatureTextAreas[i].setWildcard(temperatureBuffers[i]);
        temperatureTextAreas[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        temperatureTextAreas[i].setColor(textColor);
        add(temperatureTextAreas[i]);
    }

    //updateTemperatureCell(90, 434);
    //updateVoltageCell(12, 1234);
    //testFillRandomValues();
}

/*
 * there should be functions to allow to update box color and text area
 * color should be updated based on the provided color
 * the function should not accept a color as variable
 * only invalidate if value changes
 * use linear color gradients
 */

// Helper to interpolate between two colors based on t [0.0 - 1.0]
static colortype interpolateColor(colortype c1, colortype c2, float t)
{
    uint8_t r1 = (c1 >> 16) & 0xFF;
    uint8_t g1 = (c1 >> 8) & 0xFF;
    uint8_t b1 = c1 & 0xFF;

    uint8_t r2 = (c2 >> 16) & 0xFF;
    uint8_t g2 = (c2 >> 8) & 0xFF;
    uint8_t b2 = c2 & 0xFF;

    uint8_t r = r1 + static_cast<int>((r2 - r1) * t);
    uint8_t g = g1 + static_cast<int>((g2 - g1) * t);
    uint8_t b = b1 + static_cast<int>((b2 - b1) * t);

    return Color::getColorFromRGB(r, g, b);
}

void batteryView::updateVoltageCell(int index, int voltage_mV)
{
    if (index < 0 || index >= DISPLAY_CELL_COUNT)
        return;

    // Format voltage as "X.XX V" (e.g. 3450 mV -> "3.45 V")
    Unicode::UnicodeChar newText[10];
    float volts = voltage_mV / 1000.0;

    Unicode::snprintfFloat(newText, 10, "%.2f", volts);

    // Dynamic color gradient based on voltage:
    // voltage range: 2500mV (red) to 4200mV (green)
    constexpr int VOLTAGE_MIN = 2500;
    constexpr int VOLTAGE_MAX = 4200;

    float norm = (voltage_mV - VOLTAGE_MIN) / float(VOLTAGE_MAX - VOLTAGE_MIN);
    if (norm < 0.f) norm = 0.f;
    if (norm > 1.f) norm = 1.f;

    // Gradient: Red (low) to Green (high)
    colortype red = Color::getColorFromRGB(0xFF, 0x00, 0x00);
    colortype green = Color::getColorFromRGB(0x00, 0xFF, 0x00);
    colortype newBoxColor = interpolateColor(red, green, norm);

    // Text color: use white text on darker colors, black text on lighter colors
    // Let's define threshold by luminance of box color
    auto luminance = [](colortype c) -> float {
        uint8_t r = (c >> 16) & 0xFF;
        uint8_t g = (c >> 8) & 0xFF;
        uint8_t b = c & 0xFF;
        return 0.2126f * r + 0.7152f * g + 0.0722f * b;
    };

    colortype newTextColor = (luminance(newBoxColor) < 128.f) ? Color::getColorFromRGB(0xFF, 0xFF, 0xFF) : Color::getColorFromRGB(0, 0, 0);

    // Update text if different
    if (Unicode::strncmp(voltageBuffers[index], newText, 10) != 0)
    {
        Unicode::snprintf(voltageBuffers[index], 10, "%s", newText);
        voltageTextAreas[index].invalidate();
    }

    // Update box color if changed
    if (voltageBoxes[index].getColor() != newBoxColor)
    {
        voltageBoxes[index].setColor(newBoxColor);
        voltageBoxes[index].invalidate();
    }

    // Update text color if changed
    if (voltageTextAreas[index].getColor() != newTextColor)
    {
        voltageTextAreas[index].setColor(newTextColor);
        voltageTextAreas[index].invalidate();
    }
}

void batteryView::updateTemperatureCell(int index, int temperature_dC)
{
    if (index < 0 || index >= DISPLAY_TEMP_COUNT)
        return;

    // Format temperature as "X.X°C" (e.g. 235 -> "23.5°C")
    Unicode::UnicodeChar newText[10];
    int degrees = temperature_dC / 10;

    Unicode::snprintf(newText, 10, "%d", degrees);

    // Dynamic color gradient based on temperature (in dC)
    // Define ranges and colors:
    // Below 0°C (blue), 0°C to 50°C (green), 50°C to 60°C (orange), above 60°C (red)

    colortype newBoxColor;
    colortype newTextColor;

    if (temperature_dC < 0)
    {
        // Gradient from dark blue (cold) to light blue (0°C)
        constexpr int TEMP_MIN = -300; // -30.0°C
        constexpr int TEMP_MAX = 0;

        float norm = (temperature_dC - TEMP_MIN) / float(TEMP_MAX - TEMP_MIN);
        if (norm < 0.f) norm = 0.f;
        if (norm > 1.f) norm = 1.f;

        colortype darkBlue = Color::getColorFromRGB(0x00, 0x00, 0x80);
        colortype lightBlue = Color::getColorFromRGB(0xAD, 0xD8, 0xE6);
        newBoxColor = interpolateColor(darkBlue, lightBlue, norm);
        newTextColor = Color::getColorFromRGB(0xFF, 0xFF, 0xFF); // white text for blue
    }
    else if (temperature_dC <= 500) // 0°C to 50°C
    {
        // Gradient green from light green to dark green
        constexpr int TEMP_MIN = 0;
        constexpr int TEMP_MAX = 500;

        float norm = (temperature_dC - TEMP_MIN) / float(TEMP_MAX - TEMP_MIN);
        if (norm < 0.f) norm = 0.f;
        if (norm > 1.f) norm = 1.f;

        colortype lightGreen = Color::getColorFromRGB(0x90, 0xEE, 0x90);
        colortype darkGreen = Color::getColorFromRGB(0x00, 0x64, 0x00);
        newBoxColor = interpolateColor(lightGreen, darkGreen, norm);
        newTextColor = Color::getColorFromRGB(0, 0, 0); // black text for green
    }
    else if (temperature_dC <= 600) // 50°C to 60°C
    {
        // Gradient orange from light orange to dark orange
        constexpr int TEMP_MIN = 500;
        constexpr int TEMP_MAX = 600;

        float norm = (temperature_dC - TEMP_MIN) / float(TEMP_MAX - TEMP_MIN);
        if (norm < 0.f) norm = 0.f;
        if (norm > 1.f) norm = 1.f;

        colortype lightOrange = Color::getColorFromRGB(0xFF, 0xA5, 0x00);
        colortype darkOrange = Color::getColorFromRGB(0xFF, 0x45, 0x00);
        newBoxColor = interpolateColor(lightOrange, darkOrange, norm);
        newTextColor = Color::getColorFromRGB(0, 0, 0); // black text
    }
    else
    {
        // Above 60°C solid red box with white text
        newBoxColor = Color::getColorFromRGB(0xFF, 0x00, 0x00);
        newTextColor = Color::getColorFromRGB(0xFF, 0xFF, 0xFF);
    }

    // Update text if changed
    if (Unicode::strncmp(temperatureBuffers[index], newText, 10) != 0)
    {
        Unicode::snprintf(temperatureBuffers[index], 10, "%s", newText);
        temperatureTextAreas[index].invalidate();
    }

    // Update box color if changed
    if (temperatureBoxes[index].getColor() != newBoxColor)
    {
        temperatureBoxes[index].setColor(newBoxColor);
        temperatureBoxes[index].invalidate();
    }

    // Update text color if changed
    if (temperatureTextAreas[index].getColor() != newTextColor)
    {
        temperatureTextAreas[index].setColor(newTextColor);
        temperatureTextAreas[index].invalidate();
    }
}


void batteryView::testFillRandomValues()
{
    // Seed rand once (you can do this once globally if preferred)
    static bool seeded = false;
    if (!seeded)
    {
        srand(time(nullptr));
        seeded = true;
    }

    // Fill voltages randomly between 2500mV and 4200mV (same range as gradient)
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i)
    {
        int randomVoltage = 2500 + (rand() % (4200 - 2500 + 1));
        updateVoltageCell(i, randomVoltage);
    }

    // Fill temperatures randomly between -30.0°C (-300 dC) and 70.0°C (700 dC)
    for (int i = 0; i < DISPLAY_TEMP_COUNT; ++i)
    {
        int randomTemp = -300 + (rand() % (700 + 300 + 1)); // range -300 to +700 dC
        updateTemperatureCell(i, randomTemp);
    }
}

void batteryView::tearDownScreen()
{
    batteryViewBase::tearDownScreen();
}

void batteryView::handleTickEvent()
{
	// Change screen on button press
	if (globalButton3) {
		switchToBaseScreen();
	}

    // Fill voltages
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i)
    {
    	updateVoltageCell(i, g_voltage_mV[i]);
    }

    // Fill temperatures
    for (int i = 0; i < DISPLAY_TEMP_COUNT; ++i)
    {
        updateTemperatureCell(i, g_temperature_dC[i]);
    }
}
