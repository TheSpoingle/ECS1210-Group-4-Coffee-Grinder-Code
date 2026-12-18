#include "Renderer.h"

#include "Screens/Test.h"
#include "Screens/Grind.h"
#include "Screens/GrindAdvanced.h"
#include "Screens/Grinding.h"
#include "Screens/Complete.h"

Screen* Renderer::curScreen = nullptr;
ScreenType Renderer::curScreenType = ScreenType::TEST;

void Renderer::setScreen(ScreenType newScreenType) {
    // Cleanup last screen
    if (curScreen != nullptr) {
        delete curScreen;
        Device::clearScreen();
    }

    // Instantiate new screen
    switch (newScreenType) {
        case ScreenType::TEST:
            curScreen = new Test();
            break;
        case ScreenType::GRIND:
            curScreen = new Grind();
            break;
        case ScreenType::GRIND_ADVANCED:
            curScreen = new GrindAdvanced();
            break;
        case ScreenType::GRINDING:
            curScreen = new Grinding();
            break;
        case ScreenType::COMPLETE:
            curScreen = new Complete();
            break;
        default:
            return;
    }

    // Setup new screen
    curScreen->setupScreen();
    curScreenType = newScreenType;
}

// Forward input to screen
void Renderer::processInput(Device::Touch p) {
    if(curScreen == nullptr) return;
    curScreen->input(p);
}

// Forward update to screen
void Renderer::update() {
    if(curScreen == nullptr) return;
    curScreen->update();
}
