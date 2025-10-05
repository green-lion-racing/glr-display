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

// ---- Aggregate only ----
static touchgfx::Box maxVoltageBox;
static touchgfx::TextAreaWithOneWildcard maxVoltageTA;
static touchgfx::Unicode::UnicodeChar maxVoltageBuf[16];

static touchgfx::Box maxTempBox;
static touchgfx::TextAreaWithOneWildcard maxTempTA;
static touchgfx::Unicode::UnicodeChar maxTempBuf[16];


static touchgfx::Box minVoltageBox;
static touchgfx::TextAreaWithOneWildcard minVoltageTA;
static touchgfx::Unicode::UnicodeChar minVoltageBuf[16];

// --- Gesamtspannung ---
static touchgfx::Box packVoltageBox;
static touchgfx::TextAreaWithOneWildcard packVoltageTA;
static touchgfx::Unicode::UnicodeChar packVoltageBuf[16];

static touchgfx::Box screenBgBox;

constexpr int BOX_WIDTH = 48;
constexpr int BOX_HEIGHT = 20;
constexpr int COLUMNS = 10;
constexpr int NUM_VOLTAGE_CELLS = 120;
constexpr int NUM_TEMPERATURE_CELLS = 100;

// === NEU: Alarm-Schwellen, Basis-/Warnfarben, Textfarben ===
namespace {
	constexpr int VOLT_RED_LOW_MV  = 3000;  // < 3.0 V -> rot
	constexpr int VOLT_RED_HIGH_MV = 4200;  // > 4.2 V -> rot
	constexpr int TEMP_RED_HIGH_DC      = 550;   // >= 55.0 °C -> rot (dC)
	constexpr int TEMP_RED_LOW_DC      = 50;   // >= 5.0 °C -> rot (dC)

	static inline bool isVoltageAlarm(int mv) {
		return (mv < VOLT_RED_LOW_MV) || (mv > VOLT_RED_HIGH_MV);
	}
	static inline bool isTempAlarm(int dC) {
		return (dC >= TEMP_RED_DC) || (dC <= TEMP_RED_LOW_DC);
	}

	static const touchgfx::colortype BASE_BG      = touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD); // grau
	static const touchgfx::colortype WARN_BG      = touchgfx::Color::getColorFromRGB(0xFF,0x00,0x00); // rot
	static const touchgfx::colortype TEXT_COL_NRM = touchgfx::Color::getColorFromRGB(0x00,0x00,0x00); // schwarz
	static const touchgfx::colortype TEXT_COL_WRN = touchgfx::Color::getColorFromRGB(0xFF,0xFF,0xFF); // weiß
	static const touchgfx::colortype SCREEN_BG_NRM = touchgfx::Color::getColorFromRGB(0x00,0x80,0x00); // grün
	static const touchgfx::colortype WARN_BG_YELLOW = touchgfx::Color::getColorFromRGB(0xFF,0xD7,0x00); // Gelb
	static const uint8_t OVERLAY_ALPHA_ALARM = 160; // 0..255 – Deckkraft der roten Alarm-Lasche


}

/*
Box voltageBoxes[NUM_VOLTAGE_CELLS];
TextAreaWithOneWildcard voltageTextAreas[NUM_VOLTAGE_CELLS];
Unicode::UnicodeChar voltageBuffers[NUM_VOLTAGE_CELLS][10];

Box temperatureBoxes[NUM_TEMPERATURE_CELLS];
TextAreaWithOneWildcard temperatureTextAreas[NUM_TEMPERATURE_CELLS];
Unicode::UnicodeChar temperatureBuffers[NUM_TEMPERATURE_CELLS][10];
*/
batteryView::batteryView()
{

}

/*
TouchGFX dynamically create text areas
i need 220 text areas and underlying boxes
each box and text area is 48px wide and 20px high
there should be 10 columns of boxes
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

    screenBgBox.setPosition(0, 0,
        touchgfx::HAL::getInstance()->getDisplayWidth(),
        touchgfx::HAL::getInstance()->getDisplayHeight());
    screenBgBox.setColor(SCREEN_BG_NRM); // Start: grün
    add(screenBgBox);
    screenBgBox.setAlpha(0); // vollständig transparent -> Logos sind sichtbar


    constexpr int SCREEN_W   = 480;   // Portrait
    constexpr int MARGIN_X   = 24;
    constexpr int BIG_HEIGHT = 96;

    constexpr int Y_MAXV   = 60;
    constexpr int Y_MINV   = 210;
    constexpr int Y_MAXT   = 360;
    constexpr int ROW_STEP = Y_MINV - Y_MAXV;       // = 150
    constexpr int Y_PACK   = Y_MAXT + ROW_STEP;     // = 510



    // --- Höchste Zellspannung (oben) ---
    maxVoltageBox.setPosition(0, 60, SCREEN_W, BIG_HEIGHT);
    maxVoltageBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
    add(maxVoltageBox);

    touchgfx::Unicode::snprintf(maxVoltageBuf, 16, "--.--");
    maxVoltageTA.setTypedText(TypedText(T_CELL_VOLTAGE_TEXT)); // <value>, große Typo
    maxVoltageTA.setWildcard(maxVoltageBuf);
    maxVoltageTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
    maxVoltageTA.setPosition(MARGIN_X, 60, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(maxVoltageTA);

    // --- Höchste Temperatur (darunter) ---
    maxTempBox.setPosition(0, 360, SCREEN_W, BIG_HEIGHT);
    maxTempBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
    add(maxTempBox);

    touchgfx::Unicode::snprintf(maxTempBuf, 16, "--.-");
    maxTempTA.setTypedText(TypedText(T_CELL_TEMP_TEXT));       // <value>, große Typo
    maxTempTA.setWildcard(maxTempBuf);
    maxTempTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
    maxTempTA.setPosition(MARGIN_X, 360, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(maxTempTA);

    // --- Gesamtspannung (unter „höchste Temperatur“, gleicher Abstand) ---
    packVoltageBox.setPosition(0, Y_PACK, SCREEN_W, BIG_HEIGHT);
    packVoltageBox.setColor(BASE_BG);
    add(packVoltageBox);

    touchgfx::Unicode::snprintf(packVoltageBuf, 16, "--.--");
    packVoltageTA.setTypedText(TypedText(T_CELL_VOLTAGE_TEXT)); // nur Zahl, keine Einheit
    packVoltageTA.setWildcard(packVoltageBuf);
    packVoltageTA.setColor(TEXT_COL_NRM);
    packVoltageTA.setPosition(MARGIN_X, Y_PACK, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(packVoltageTA);


    // --- Niedrigste Zellspannung (mittig) ---
    minVoltageBox.setPosition(0, 210, SCREEN_W, BIG_HEIGHT);
    minVoltageBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
    add(minVoltageBox);

    touchgfx::Unicode::snprintf(minVoltageBuf, 16, "--.--");
    minVoltageTA.setTypedText(TypedText(T_CELL_VOLTAGE_TEXT)); // <value>, große Typo
    minVoltageTA.setWildcard(minVoltageBuf);
    minVoltageTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
    minVoltageTA.setPosition(MARGIN_X, 210, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(minVoltageTA);




/*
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

        Unicode::snprintf(voltageBuffers[i], 10, "0.00");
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

        Unicode::snprintf(temperatureBuffers[i], 10, "0.0");
        temperatureTextAreas[i].setTypedText(TypedText(T_CELL_TEMP_TEXT));
        temperatureTextAreas[i].setWildcard(temperatureBuffers[i]);
        temperatureTextAreas[i].setPosition(x, y, BOX_WIDTH, BOX_HEIGHT);
        temperatureTextAreas[i].setColor(textColor);
        add(temperatureTextAreas[i]);
    }
    */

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

static touchgfx::colortype colorForVoltage(int mv)
{
    constexpr int MIN=2500, MAX=4200;
    float n = (mv - MIN) / float(MAX - MIN);
    if (n < 0.f) n = 0.f; if (n > 1.f) n = 1.f;
    return interpolateColor(touchgfx::Color::getColorFromRGB(0xFF,0,0),
                            touchgfx::Color::getColorFromRGB(0,0xFF,0), n);
}
static touchgfx::colortype colorForTemperature(int dC)
{
    if (dC < 0) {
        constexpr int MIN=-300, MAX=0;
        float n=(dC - MIN)/float(MAX-MIN);
        return interpolateColor(touchgfx::Color::getColorFromRGB(0,0,0x80),
                                touchgfx::Color::getColorFromRGB(0xAD,0xD8,0xE6), n);
    } else if (dC <= 500) {
        constexpr int MIN=0, MAX=500;
        float n=(dC - MIN)/float(MAX-MIN);
        return interpolateColor(touchgfx::Color::getColorFromRGB(0x90,0xEE,0x90),
                                touchgfx::Color::getColorFromRGB(0,0x64,0), n);
    } else if (dC <= 600) {
        constexpr int MIN=500, MAX=600;
        float n=(dC - MIN)/float(MAX-MIN);
        return interpolateColor(touchgfx::Color::getColorFromRGB(0xFF,0xA5,0),
                                touchgfx::Color::getColorFromRGB(0xFF,0x45,0), n);
    } else {
        return touchgfx::Color::getColorFromRGB(0xFF,0,0);
    }
}
static float luminance(touchgfx::colortype c)
{
    uint8_t r=(c>>16)&0xFF, g=(c>>8)&0xFF, b=c&0xFF;
    return 0.2126f*r + 0.7152f*g + 0.0722f*b;
}

#if 0

void batteryView::updateVoltageCell(int index, int voltage_mV)
{
    if (index < 0 || index >= NUM_VOLTAGE_CELLS)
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
    if (index < 0 || index >= NUM_TEMPERATURE_CELLS)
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
    for (int i = 0; i < NUM_VOLTAGE_CELLS; ++i)
    {
        int randomVoltage = 2500 + (rand() % (4200 - 2500 + 1));
        updateVoltageCell(i, randomVoltage);
    }

    // Fill temperatures randomly between -30.0°C (-300 dC) and 70.0°C (700 dC)
    for (int i = 0; i < NUM_TEMPERATURE_CELLS; ++i)
    {
        int randomTemp = -300 + (rand() % (700 + 300 + 1)); // range -300 to +700 dC
        updateTemperatureCell(i, randomTemp);
    }
}
#endif

void batteryView::tearDownScreen()
{
    batteryViewBase::tearDownScreen();
}

void batteryView::handleTickEvent()
{
    bool anyDirty = false;
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i) {
        if (g_cell_dirty[i]) { anyDirty = true; g_cell_dirty[i] = 0; }
    }
    if (!anyDirty) return;

    // --- Gesamtspannung über alle Zellen (Summe in mV) ---
    int32_t sum_mV = 0;
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i) {
        sum_mV += g_voltage_mV[i];   // erwartet mV pro Zelle
    }
    float sum_V = sum_mV / 1000.0f;
    // KEINE Einheit im Text, konsistent zu deinen anderen Anzeigen
    touchgfx::Unicode::snprintfFloat(packVoltageBuf, 16, "%.2f", sum_V);
    packVoltageTA.invalidate();

    // Farbe/Text statisch (grau/schwarz) – Alarm-Overlay bleibt separat
    if (packVoltageBox.getColor() != BASE_BG) { packVoltageBox.setColor(BASE_BG); packVoltageBox.invalidate(); }
    if (packVoltageTA.getColor() != TEXT_COL_NRM) { packVoltageTA.setColor(TEXT_COL_NRM); packVoltageTA.invalidate(); }


    // --- höchste Spannung über alle ---
    int maxV = -0x7FFFFFFF;
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i) {
        const int v = g_voltage_mV[i];
        if (v > maxV) maxV = v;
    }
    if (maxV > -0x7FFFFFFF) {
        const float vv = maxV / 1000.0f;
        touchgfx::Unicode::snprintfFloat(maxVoltageBuf, 16, "%.2f", vv);
        maxVoltageTA.invalidate();

        const auto bg = isVoltageAlarm(maxV) ? WARN_BG : BASE_BG;
        if (maxVoltageBox.getColor() != bg) { maxVoltageBox.setColor(bg); maxVoltageBox.invalidate(); }

        const auto tc = (bg == WARN_BG) ? TEXT_COL_WRN : TEXT_COL_NRM;
        if (maxVoltageTA.getColor() != tc) { maxVoltageTA.setColor(tc); maxVoltageTA.invalidate(); }
    }

    // --- niedrigste Spannung über alle ---
    int minV = 0x7FFFFFFF;
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i) {
        const int v = g_voltage_mV[i];
        if (v < minV) minV = v;
    }
    if (minV < 0x7FFFFFFF) {
        const float vv = minV / 1000.0f;
        touchgfx::Unicode::snprintfFloat(minVoltageBuf, 16, "%.2f", vv);
        minVoltageTA.invalidate();

        const auto bg = isVoltageAlarm(minV) ? WARN_BG : BASE_BG;
        if (minVoltageBox.getColor() != bg) { minVoltageBox.setColor(bg); minVoltageBox.invalidate(); }

        const auto tc = (bg == WARN_BG) ? TEXT_COL_WRN : TEXT_COL_NRM;
        if (minVoltageTA.getColor() != tc) { minVoltageTA.setColor(tc); minVoltageTA.invalidate(); }
    }

    // --- höchste Temperatur über alle (in dC) ---
    int maxT = -0x7FFFFFFF;
    for (int i = 0; i < NUM_TEMPERATURE_CELLS; ++i) {
        const int t = g_temperature_dC[i];
        if (t > maxT) maxT = t;
    }
    if (maxT > -0x7FFFFFFF) {
        // dC -> "[-]d.d" (ohne Einheit)
        if (maxT < 0) {
            const int absT = -maxT;
            touchgfx::Unicode::snprintf(maxTempBuf, 16, "-%d.%d", absT/10, absT%10);
        } else {
            touchgfx::Unicode::snprintf(maxTempBuf, 16, "%d.%d", maxT/10, maxT%10);
        }
        maxTempTA.invalidate();

        const auto bg = isTempAlarm(maxT) ? WARN_BG : BASE_BG;
        if (maxTempBox.getColor() != bg) { maxTempBox.setColor(bg); maxTempBox.invalidate(); }

        const auto tc = (bg == WARN_BG) ? TEXT_COL_WRN : TEXT_COL_NRM;
        if (maxTempTA.getColor() != tc) { maxTempTA.setColor(tc); maxTempTA.invalidate(); }
    }
    // --- Screen-Overlay: bei Alarm halbtransparent Rot, sonst unsichtbar ---
    bool alarm = false;
    if (maxV > -0x7FFFFFFF && isVoltageAlarm(maxV)) alarm = true;
    if (minV <  0x7FFFFFFF && isVoltageAlarm(minV)) alarm = true;
    if (maxT > -0x7FFFFFFF && isTempAlarm(maxT))    alarm = true;

    if (alarm) {
        bool changed = false;
        if (screenBgBox.getColor() != WARN_BG) { screenBgBox.setColor(WARN_BG); changed = true; }
        if (screenBgBox.getAlpha() != OVERLAY_ALPHA_ALARM) { screenBgBox.setAlpha(OVERLAY_ALPHA_ALARM); changed = true; }
        if (changed) screenBgBox.invalidate();
    } else {
        if (screenBgBox.getAlpha() != 0) { screenBgBox.setAlpha(0); screenBgBox.invalidate(); }
        // Farbe im Normalfall egal, Alpha=0 macht es unsichtbar
    }


}


/*
void batteryView::handleTickEvent()
{
    // Spannungen 0..11
    for (int i = 0; i < DISPLAY_CELL_COUNT; ++i) {
        if (g_cell_dirty[i]) {
            updateVoltageCell(i, g_voltage_mV[i]);
            if (i < DISPLAY_TEMP_COUNT) {
                updateTemperatureCell(i, g_temperature_dC[i]);
            }
            g_cell_dirty[i] = 0;
        }
    }
}
*/
