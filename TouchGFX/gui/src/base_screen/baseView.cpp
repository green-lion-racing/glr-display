#include <gui/base_screen/baseView.hpp>
#include <touchgfx/Color.hpp>

baseView::baseView()
{

}

void baseView::setupScreen()
{
    baseViewBase::setupScreen();
}

void baseView::tearDownScreen()
{
    baseViewBase::tearDownScreen();
}

void baseView::handleTickEvent()
{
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
}
