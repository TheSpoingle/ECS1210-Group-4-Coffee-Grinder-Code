#pragma once

#include "Device.h"

class Screen {
    public:
    virtual void setupScreen() = 0;
    virtual void input(Device::Touch t) = 0;
    virtual void update() = 0;
};

enum ScreenType {
    TEST,
    GRIND,
    GRIND_ADVANCED,
    GRINDING,
    COMPLETE,
    LID_ERROR
};