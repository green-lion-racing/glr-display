#ifndef BATTERYVIEW_HPP
#define BATTERYVIEW_HPP

#include <gui_generated/battery_screen/batteryViewBase.hpp>
#include <gui/battery_screen/batteryPresenter.hpp>

class batteryView : public batteryViewBase
{
public:
    batteryView();
    virtual ~batteryView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();


    // Wird von TouchGFX in jedem Frame aufgerufen
    virtual void handleTickEvent() override;

    void updateVoltageCell(int index, int voltage_mV);
    void updateTemperatureCell(int index, int temperature_dC);

    // Test function to fill all voltage and temperature cells with random values
    void testFillRandomValues();
protected:
};

#endif // BATTERYVIEW_HPP

