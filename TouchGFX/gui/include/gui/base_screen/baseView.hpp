#ifndef BASEVIEW_HPP
#define BASEVIEW_HPP

#include <gui_generated/base_screen/baseViewBase.hpp>
#include <gui/base_screen/basePresenter.hpp>
#include "global.h"

class baseView : public baseViewBase
{
public:
    baseView();
    virtual ~baseView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
    int tickCounter = 0;
protected:
};

#endif // BASEVIEW_HPP
