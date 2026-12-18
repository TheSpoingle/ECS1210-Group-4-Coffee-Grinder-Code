#include <Arduino.h>

#include "Device.h"
#include "Renderer.h"

using namespace Device;

void setup() {
	// Initialize device
	setupDevice();
	Renderer::setScreen(ScreenType::GRIND);
}

void loop() {
	// Poll input
	Touch *touch = getTouch();
	if(touch != nullptr) {
		Renderer::processInput(*touch);
	}
	delete touch;

	// Update current screen
	Renderer::update();
}
