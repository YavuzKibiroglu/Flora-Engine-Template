#ifndef GAMEPAD_XBOX_HPP
#define GAMEPAD_XBOX_HPP

#include <windows.gaming.input.h>

#include "PAL/IO/FloraGamepad.h"


class Gamepad_Xbox : public FloraGamepad {
public:

	Gamepad_Xbox(int id) {
		this->id = id;
		this->present = false;
		this->name = "Xbox Controller";

		this->axisCount = 6;
		this->buttonCount = 18;

		update();

	}

private:
	Windows::Gaming::Input::GamepadReading currentReading;


public:


	void update() override {
		if (Windows::Gaming::Input::Gamepad::Gamepads->Size > static_cast<unsigned int>(id)) {
			present = true;

			Windows::Gaming::Input::Gamepad^ pad = Windows::Gaming::Input::Gamepad::Gamepads->GetAt(id);
			currentReading = pad->GetCurrentReading();
		}
		else {
			present = false;
		}
	}

	float axisState(int axis) override {
		if (!present) return 0.0f;

		// Matches your GLFW axes macros
		switch (axis) {
		case 0: return (float)currentReading.LeftThumbstickX;
			// Note: UWP Y-axis is positive=UP. GLFW is usually positive=DOWN. 
			// If your camera is inverted, add a negative sign here: -(float)
		case 1: return (float)currentReading.LeftThumbstickY;
		case 2: return (float)currentReading.RightThumbstickX;
		case 3: return (float)currentReading.RightThumbstickY;
		case 4: return (float)currentReading.LeftTrigger;
		case 5: return (float)currentReading.RightTrigger;
		default: return 0.0f;
		}
	}

	float buttonState(int button) override {
		if (!present) return 0; // 0 = GLFW_RELEASE

		using namespace Windows::Gaming::Input;
		bool isDown = false;

		// Matches your GLFW button macros
		switch (button) {
		case 0:  isDown = (currentReading.Buttons & GamepadButtons::X) == GamepadButtons::X; break;
		case 1:  isDown = (currentReading.Buttons & GamepadButtons::A) == GamepadButtons::A; break;
		case 2:  isDown = (currentReading.Buttons & GamepadButtons::B) == GamepadButtons::B; break;
		case 3:  isDown = (currentReading.Buttons & GamepadButtons::Y) == GamepadButtons::Y; break;
		case 4:  isDown = (currentReading.Buttons & GamepadButtons::LeftShoulder) == GamepadButtons::LeftShoulder; break;
		case 5:  isDown = (currentReading.Buttons & GamepadButtons::RightShoulder) == GamepadButtons::RightShoulder; break;

			// UWP treats triggers strictly as Axes, but your GLFW setup checks them as buttons too.
			// We simulate a button press if the trigger is pulled more than halfway.
		case 6:  isDown = currentReading.LeftTrigger > 0.5; break;
		case 7:  isDown = currentReading.RightTrigger > 0.5; break;

		case 8:  isDown = (currentReading.Buttons & GamepadButtons::View) == GamepadButtons::View; break;
		case 9:  isDown = (currentReading.Buttons & GamepadButtons::Menu) == GamepadButtons::Menu; break;
		case 10: isDown = (currentReading.Buttons & GamepadButtons::LeftThumbstick) == GamepadButtons::LeftThumbstick; break;
		case 11: isDown = (currentReading.Buttons & GamepadButtons::RightThumbstick) == GamepadButtons::RightThumbstick; break;

			// 12 is the Xbox Home button. Microsoft OS strictly forbids games from reading this.
		case 12: isDown = false; break;
			// 13 is Touchpad (Playstation only). Not applicable to Xbox.
		case 13: isDown = false; break;

		case 14: isDown = (currentReading.Buttons & GamepadButtons::DPadUp) == GamepadButtons::DPadUp; break;
		case 15: isDown = (currentReading.Buttons & GamepadButtons::DPadRight) == GamepadButtons::DPadRight; break;
		case 16: isDown = (currentReading.Buttons & GamepadButtons::DPadDown) == GamepadButtons::DPadDown; break;
		case 17: isDown = (currentReading.Buttons & GamepadButtons::DPadLeft) == GamepadButtons::DPadLeft; break;
		}

		return isDown ? 1 : 0; // 1 = GLFW_PRESS
	}

};

#endif // !GAMEPAD_XBOX_HPP

