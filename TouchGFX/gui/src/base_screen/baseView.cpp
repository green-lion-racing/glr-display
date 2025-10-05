#include <gui/base_screen/baseView.hpp>
#include <touchgfx/widgets/Box.hpp>
#include <touchgfx/widgets/TextAreaWithWildcard.hpp>
#include <texts/TextKeysAndLanguages.hpp>
#include <touchgfx/Color.hpp>
#include "global.h"
#include <touchgfx/hal/HAL.hpp>

using namespace touchgfx;

// ---- Aggregate only ----
static touchgfx::Box errorBannerBox;
static touchgfx::TextAreaWithOneWildcard errorBannerTA;
static touchgfx::Unicode::UnicodeChar errorBannerBuf[64];

static touchgfx::Box maxVoltageBox;
static touchgfx::TextAreaWithOneWildcard maxVoltageTA;
static touchgfx::Unicode::UnicodeChar maxVoltageBuf[16];

static touchgfx::Box minVoltageBox;
static touchgfx::TextAreaWithOneWildcard minVoltageTA;
static touchgfx::Unicode::UnicodeChar minVoltageBuf[16];

static touchgfx::Box maxTempBox;
static touchgfx::TextAreaWithOneWildcard maxTempTA;
static touchgfx::Unicode::UnicodeChar maxTempBuf[16];

static touchgfx::Box minTempBox;
static touchgfx::TextAreaWithOneWildcard minTempTA;
static touchgfx::Unicode::UnicodeChar minTempBuf[16];


// --- Gesamtspannung ---
static touchgfx::Box packVoltageBox;
static touchgfx::TextAreaWithOneWildcard packVoltageTA;
static touchgfx::Unicode::UnicodeChar packVoltageBuf[16];

static touchgfx::Box screenBgBox;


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
		return (dC >= TEMP_RED_HIGH_DC) || (dC <= TEMP_RED_LOW_DC);
	}

	static const touchgfx::colortype BASE_BG      = touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD); // grau
	static const touchgfx::colortype WARN_BG      = touchgfx::Color::getColorFromRGB(0xFF,0x00,0x00); // rot
	static const touchgfx::colortype TEXT_COL_NRM = touchgfx::Color::getColorFromRGB(0x00,0x00,0x00); // schwarz
	static const touchgfx::colortype TEXT_COL_WRN = touchgfx::Color::getColorFromRGB(0xFF,0xFF,0xFF); // weiß
	static const touchgfx::colortype SCREEN_BG_NRM = touchgfx::Color::getColorFromRGB(0x00,0x80,0x00); // grün
	static const touchgfx::colortype WARN_BG_YELLOW = touchgfx::Color::getColorFromRGB(0xFF,0xD7,0x00); // Gelb
	static const uint8_t OVERLAY_ALPHA_ALARM = 160; // 0..255 – Deckkraft der roten Alarm-Lasche
	static const uint8_t OVERLAY_ALPHA_WARN  = 120;

}



baseView::baseView()
{

}

void baseView::setupScreen()
{
    baseViewBase::setupScreen();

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
    constexpr int Y_MINT   = Y_MAXT + ROW_STEP; 	// =
    constexpr int Y_PACK   = Y_MAXT + ROW_STEP + ROW_STEP;

    errorBannerBox.setPosition(0, 0, SCREEN_W, 36);
    errorBannerBox.setColor(WARN_BG_YELLOW);
    errorBannerBox.setAlpha(0);
    add(errorBannerBox);

    touchgfx::Unicode::snprintf(errorBannerBuf, 64, "");
    errorBannerTA.setTypedText(TypedText(T_BANNER_TEXT));
    errorBannerTA.setWildcard(errorBannerBuf);
    errorBannerTA.setColor(TEXT_COL_NRM);
    errorBannerTA.setPosition(MARGIN_X, 0, SCREEN_W - 2*MARGIN_X, 36);
    errorBannerTA.setAlpha(0);
    add(errorBannerTA);

    // --- Höchste Zellspannung (oben) ---
    maxVoltageBox.setPosition(0, 60, SCREEN_W, BIG_HEIGHT);
    maxVoltageBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
    add(maxVoltageBox);

    touchgfx::Unicode::snprintf(maxVoltageBuf, 16, "--.--");
    maxVoltageTA.setTypedText(TypedText(T_VOLTAGE_TEXT)); // <value>, große Typo
    maxVoltageTA.setWildcard(maxVoltageBuf);
    maxVoltageTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
    maxVoltageTA.setPosition(MARGIN_X, 60, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(maxVoltageTA);

    // --- Niedrigste Zellspannung (mittig) ---
	minVoltageBox.setPosition(0, 210, SCREEN_W, BIG_HEIGHT);
	minVoltageBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
	add(minVoltageBox);

	touchgfx::Unicode::snprintf(minVoltageBuf, 16, "--.--");
	minVoltageTA.setTypedText(TypedText(T_VOLTAGE_TEXT)); // <value>, große Typo
	minVoltageTA.setWildcard(minVoltageBuf);
	minVoltageTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
	minVoltageTA.setPosition(MARGIN_X, 210, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
	add(minVoltageTA);

	// --- Höchste Temperatur (darunter) ---
	maxTempBox.setPosition(0, 360, SCREEN_W, BIG_HEIGHT);
	maxTempBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
	add(maxTempBox);

	touchgfx::Unicode::snprintf(maxTempBuf, 16, "--.-");
	maxTempTA.setTypedText(TypedText(T_TEMP_TEXT));
	maxTempTA.setWildcard(maxTempBuf);
	maxTempTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
	maxTempTA.setPosition(MARGIN_X, 360, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
	add(maxTempTA);                       // <<< FIX: hinzufügen

	// --- Niedrigste Temperatur ---
	minTempBox.setPosition(0, Y_MINT, SCREEN_W, BIG_HEIGHT);    // <<< FIX: Y_PACK -> Y_MINT
	minTempBox.setColor(touchgfx::Color::getColorFromRGB(0xDD,0xDD,0xDD));
	add(minTempBox);

	touchgfx::Unicode::snprintf(minTempBuf, 16, "--.-");        // <<< FIX: minTempBuf statt maxTempBuf
	minTempTA.setTypedText(TypedText(T_TEMP_TEXT));
	minTempTA.setWildcard(minTempBuf);
	minTempTA.setColor(touchgfx::Color::getColorFromRGB(0,0,0));
	minTempTA.setPosition(MARGIN_X, Y_MINT, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);  // <<< FIX: Y_PACK -> Y_MINT
	add(minTempTA);


    // --- Gesamtspannung (unter „höchste Temperatur“, gleicher Abstand) ---
    packVoltageBox.setPosition(0, Y_PACK, SCREEN_W, BIG_HEIGHT);
    packVoltageBox.setColor(BASE_BG);
    add(packVoltageBox);

    touchgfx::Unicode::snprintf(packVoltageBuf, 16, "--.--");
    packVoltageTA.setTypedText(TypedText(T_VOLTAGE_TEXT)); // nur Zahl, keine Einheit
    packVoltageTA.setWildcard(packVoltageBuf);
    packVoltageTA.setColor(TEXT_COL_NRM);
    packVoltageTA.setPosition(MARGIN_X, Y_PACK, SCREEN_W - 2*MARGIN_X, BIG_HEIGHT);
    add(packVoltageTA);



}

void baseView::tearDownScreen()
{
    baseViewBase::tearDownScreen();
}

void baseView::handleTickEvent()
{
	// Change screen on button press
	if (globalButton4) {
		switchToBatteryScreen();
	}

	tickCounter++;

	if (globalButton1) {
		button1.setColor(touchgfx::Color::getColorFromRGB(33, 197, 80));
	} else {
		button1.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	}
	button1.invalidate();

	if (globalButton2) {
		button2.setColor(touchgfx::Color::getColorFromRGB(33, 197, 80));
	} else {
		button2.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	}
	button2.invalidate();

	if (globalButton3) {
		button3.setColor(touchgfx::Color::getColorFromRGB(33, 197, 80));
	} else {
		button3.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	}
	button3.invalidate();

	if (globalButton4) {
		button4.setColor(touchgfx::Color::getColorFromRGB(33, 197, 80));
	} else {
		button4.setColor(touchgfx::Color::getColorFromRGB(255, 255, 255));
	}
	button4.invalidate();

	Unicode::snprintf(speedBuffer, SPEED_SIZE, "%i", globalSpeed);
	speed.invalidate();

	if (tickCounter > 60) // 60 ticks = 1 second
		tickCounter = 0;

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
    for (int i = 0; i < DISPLAY_TEMP_COUNT; ++i) {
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
    // -- niedrigste Temperatur über alle (in dC) ---
    int minT = 0x7FFFFFFF;
    for (int i = 0; i < DISPLAY_TEMP_COUNT; ++i) {
        const int t = g_temperature_dC[i];
        if (t < minT) minT = t;
    }

    if (minT < 0x7FFFFFFF) {
        // dC -> "[-]d.d" (ohne Einheit)
        if (minT < 0) {
            const int absT = -minT;
            touchgfx::Unicode::snprintf(minTempBuf, 16, "-%d.%d", absT/10, absT%10);
        } else {
            touchgfx::Unicode::snprintf(minTempBuf, 16, "%d.%d", minT/10, minT%10);
        }
        minTempTA.invalidate();

        const auto bg = isTempAlarm(minT) ? WARN_BG : BASE_BG;
        if (minTempBox.getColor() != bg) {
            minTempBox.setColor(bg);
            minTempBox.invalidate();
        }
        const auto tc = (bg == WARN_BG) ? TEXT_COL_WRN : TEXT_COL_NRM;
        if (minTempTA.getColor() != tc) {
            minTempTA.setColor(tc);
            minTempTA.invalidate();
        	}
        }
    // --- Screen-Overlay: bei Alarm halbtransparent Rot, sonst unsichtbar ---
    bool alarmRed = false;
    if (maxV > -0x7FFFFFFF && isVoltageAlarm(maxV)) alarmRed = true;
    if (minV <  0x7FFFFFFF && isVoltageAlarm(minV)) alarmRed = true;
    if (maxT > -0x7FFFFFFF && isTempAlarm(maxT))    alarmRed = true;
    if (minT <  0x7FFFFFFF && isTempAlarm(minT))    alarmRed = true;    // minT mitprüfen

    const bool canWarn = (g_can_error != 0);  //

    // Priorität: Rot > Orange
    if (alarmRed) {
        bool changed = false;
        if (screenBgBox.getColor() != WARN_BG)           { screenBgBox.setColor(WARN_BG); changed = true; }
        if (screenBgBox.getAlpha() != OVERLAY_ALPHA_ALARM) { screenBgBox.setAlpha(OVERLAY_ALPHA_ALARM); changed = true; }
        if (changed) screenBgBox.invalidate();
    }
    else if (canWarn) {
        bool changed = false;
        if (screenBgBox.getColor() != WARN_BG_YELLOW)      { screenBgBox.setColor(WARN_BG_YELLOW); changed = true; }
        if (screenBgBox.getAlpha() != OVERLAY_ALPHA_WARN)  { screenBgBox.setAlpha(OVERLAY_ALPHA_WARN); changed = true; }
        if (changed) screenBgBox.invalidate();
    }
    else {
        if (screenBgBox.getAlpha() != 0) { screenBgBox.setAlpha(0); screenBgBox.invalidate(); }
    }

    // CAN-Error-Banner-Text
    uint8_t cm = g_can_comm_err_mask;
    uint8_t fm = g_can_fault_err_mask;
    uint8_t combined = (uint8_t)(cm | fm);
    if (combined != 0u) {
        // Ersten Modulindex mit Fehler finden
        int first = 0;
        while (first < 8 && ((combined & (1 << first)) == 0)) ++first;

        bool comm  = (cm & (1 << first)) != 0;
        bool fault = (fm & (1 << first)) != 0;

        // Anzahl fehlerhafter Module zählen
        int count = 0;
        for (int i = 0; i < 8; ++i) if (combined & (1 << i)) ++count;

        if (comm && fault) {
            if (count > 1)
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d COMM+FAULT (+%d)", first+1, count-1);
            else
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d COMM+FAULT", first+1);
        } else if (comm) {
            if (count > 1)
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d COMM (+%d)", first+1, count-1);
            else
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d COMM", first+1);
        } else { // nur FAULT
            if (count > 1)
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d FAULT (+%d)", first+1, count-1);
            else
                touchgfx::Unicode::snprintf(errorBannerBuf, 64, "CAN: M%d FAULT", first+1);
        }

        // Banner einblenden
        bool chg = false;
        if (errorBannerBox.getAlpha() != 255) { errorBannerBox.setAlpha(255); chg = true; }
        if (errorBannerTA.getAlpha()  != 255) { errorBannerTA.setAlpha(255);  chg = true; }
        if (chg) { errorBannerBox.invalidate(); errorBannerTA.invalidate(); }
        else     { errorBannerTA.invalidate(); } // nur Text neu
    } else {
        // Banner ausblenden
        bool chg = false;
        if (errorBannerBox.getAlpha() != 0) { errorBannerBox.setAlpha(0); chg = true; }
        if (errorBannerTA.getAlpha()  != 0) { errorBannerTA.setAlpha(0);  chg = true; }
        if (chg) { errorBannerBox.invalidate(); errorBannerTA.invalidate(); }
    }

}
