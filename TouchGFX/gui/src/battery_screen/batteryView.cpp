#include <gui/battery_screen/batteryView.hpp>
#include <touchgfx/widgets/Box.hpp>
#include <touchgfx/widgets/TextAreaWithWildcard.hpp>
#include <texts/TextKeysAndLanguages.hpp>
#include <touchgfx/Color.hpp>

using namespace touchgfx;

/*
 * Holy shit ChatGPT can do things, lol
 * Am i now a vibe coder?
 */

constexpr int BOX_WIDTH = 48;
constexpr int BOX_HEIGHT = 20;
constexpr int COLUMNS = 10;
constexpr int NUM_VOLTAGE_CELLS = 120;
constexpr int NUM_TEMPERATURE_CELLS = 100;

Box voltageBoxes[NUM_VOLTAGE_CELLS];
TextAreaWithOneWildcard voltageTextAreas[NUM_VOLTAGE_CELLS];
Unicode::UnicodeChar voltageBuffers[NUM_VOLTAGE_CELLS][10];

Box temperatureBoxes[NUM_TEMPERATURE_CELLS];
TextAreaWithOneWildcard temperatureTextAreas[NUM_TEMPERATURE_CELLS];
Unicode::UnicodeChar temperatureBuffers[NUM_TEMPERATURE_CELLS][10];

batteryView::batteryView()
{

}

/*
touchgfx dynamically create texta areas
i need 220 text areas and underlying boxes
each box and text area is 48px wide and 20px high
there should be 10 columns of boxes
additionally differentiate between 100 cell temperature and 120 cell voltages boxes/textareas
cell temperature should be placed beneath cell voltages overview
cell temperature should be suffixed with a static °C
cell voltage should be suffixed with a static V
all boxes should have a standard color of FF0000
explitcitly split array for temperature and cell
without spacing between boxws and temperatures
use Color::getColorFromRGB
give both a diffrent starting point
x should always be 0
cell temperature should start at y 180
cell voltage should start at y 460
regenerate whole file keep previous comments
*/
void batteryView::setupScreen()
{
    batteryViewBase::setupScreen();

    colortype boxColor = Color::getColorFromRGB(0xFF, 0x00, 0x00); // Red
    colortype textColor = Color::getColorFromRGB(0, 0, 0); // Black

    const int voltageStartX = 0;
    const int voltageStartY = 460;

    const int tempStartX = 0;
    const int tempStartY = 180;

    // --- Create voltage cells ---
    for (int i = 0; i < NUM_VOLTAGE_CELLS; ++i)
    {
        int col = i % COLUMNS;
        int row = i / COLUMNS;
        int x = voltageStartX + col * BOX_WIDTH;
        int y = voltageStartY + row * BOX_HEIGHT;

        voltageBoxes[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        voltageBoxes[i].setColor(boxColor);
        add(voltageBoxes[i]);

        Unicode::snprintf(voltageBuffers[i], 10, "0.00 V");
        voltageTextAreas[i].setTypedText(TypedText(T_CELL_VOLTAGE_TEXT));
        voltageTextAreas[i].setWildcard(voltageBuffers[i]);
        voltageTextAreas[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        voltageTextAreas[i].setColor(textColor);
        add(voltageTextAreas[i]);
    }

    // --- Create temperature cells ---
    for (int i = 0; i < NUM_TEMPERATURE_CELLS; ++i)
    {
        int col = i % COLUMNS;
        int row = i / COLUMNS;
        int x = tempStartX + col * BOX_WIDTH;
        int y = tempStartY + row * BOX_HEIGHT;

        temperatureBoxes[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        temperatureBoxes[i].setColor(boxColor);
        add(temperatureBoxes[i]);

        Unicode::snprintf(temperatureBuffers[i], 10, "0.0°C");
        temperatureTextAreas[i].setTypedText(TypedText(T_CELL_TEMP_TEXT));
        temperatureTextAreas[i].setWildcard(temperatureBuffers[i]);
        temperatureTextAreas[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        temperatureTextAreas[i].setColor(textColor);
        add(temperatureTextAreas[i]);
    }
}

void batteryView::tearDownScreen()
{
    batteryViewBase::tearDownScreen();
}
