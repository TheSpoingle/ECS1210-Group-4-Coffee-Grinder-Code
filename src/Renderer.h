#pragma once

#include "Screens/Screen.h"
#include "Device.h"

class Renderer {
    private:
    static Screen *curScreen;
    static ScreenType curScreenType;

    public:
    static void setScreen(ScreenType newScreenType);
    static void processInput(Device::Touch p);
    static void update();
};