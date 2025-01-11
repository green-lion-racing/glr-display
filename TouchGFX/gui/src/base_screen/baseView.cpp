#include <gui/base_screen/baseView.hpp>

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

	Unicode::snprintf(speedBuffer, SPEED_SIZE, "%i", speedSpeedSpeed);
	speed.invalidate();

	if (tickCounter > 60) // 60 ticks = 1 second
		tickCounter = 0;
}
