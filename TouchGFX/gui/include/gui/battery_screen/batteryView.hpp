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
protected:
};

#endif // BATTERYVIEW_HPP
