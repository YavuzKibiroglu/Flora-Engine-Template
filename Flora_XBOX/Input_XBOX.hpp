#ifndef INPUT_XBOX_HPP
#define INPUT_XBOX_HPP

#include "PAL/IO/FloraInput.h"
#include "Keyboard_XBOX.hpp"
#include "Mouse_Xbox.hpp"
#include "Gamepad_Xbox.hpp"

class Input_Xbox : public FloraInput {
public:

	Input_Xbox(Keyboard_Xbox* keyboard,Mouse_Xbox* mouse,Gamepad_Xbox* gamepad) : FloraInput(keyboard,mouse,gamepad) {
		m_keyboard = keyboard;
		m_keyboard->initialize();

		m_mouse = mouse;
		m_gamepad = gamepad;
	}

	void setupInput(Windows::UI::Core::CoreWindow^ window) {

#pragma region Keyboard Input
		window->Dispatcher->AcceleratorKeyActivated += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreDispatcher^, Windows::UI::Core::AcceleratorKeyEventArgs^>(
			[](Windows::UI::Core::CoreDispatcher^ sender, Windows::UI::Core::AcceleratorKeyEventArgs^ args) {
				using namespace Windows::UI::Core;
				if (args->EventType == CoreAcceleratorKeyEventType::KeyDown ||
					args->EventType == CoreAcceleratorKeyEventType::SystemKeyDown) {
					Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, true, args->KeyStatus.WasKeyDown);
				}
				else if (args->EventType == CoreAcceleratorKeyEventType::KeyUp ||
					args->EventType == CoreAcceleratorKeyEventType::SystemKeyUp) {
					Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, false, true);
				}
			}
		);
#pragma endregion


#pragma region Mouse Input
		using namespace Windows::Devices::Input;

		window->PointerPressed += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::PointerEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::PointerEventArgs^ args) {
				Mouse_Xbox::processMouseButton(args->CurrentPoint->Properties->PointerUpdateKind);
			}
		);

		window->PointerReleased += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::PointerEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::PointerEventArgs^ args) {
				Mouse_Xbox::processMouseButton(args->CurrentPoint->Properties->PointerUpdateKind);
			}
		);

		//Absolute Screen Coordinates, ui menu etc..
		window->PointerMoved += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::PointerEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::PointerEventArgs^ args) {
				Mouse_Xbox::cursorPosCallback(args->CurrentPoint->Position.X, args->CurrentPoint->Position.Y);
			}
		);

		//Raw Mouse Delta, 3d camera or fps or etc..
		MouseDevice::GetForCurrentView()->MouseMoved += ref new Windows::Foundation::TypedEventHandler<MouseDevice^, MouseEventArgs^>(
			[](MouseDevice^ sender, MouseEventArgs^ args) {
				Mouse_Xbox::mouseDeltaCallback(args->MouseDelta.X, args->MouseDelta.Y);
			}
		);

		window->PointerWheelChanged += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::PointerEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::PointerEventArgs^ args) {
				double delta = args->CurrentPoint->Properties->MouseWheelDelta;
				bool isHorizontal = args->CurrentPoint->Properties->IsHorizontalMouseWheel;
				Mouse_Xbox::mouseWheelCallback(delta, isHorizontal);
			}
		);
#pragma endregion
	}

	Keyboard_Xbox* getKeyboard() const { return m_keyboard; }
	Mouse_Xbox* getMouse() const { return m_mouse; }
	Gamepad_Xbox* getGamepad() const { return m_gamepad; }

private:
	Keyboard_Xbox* m_keyboard;
	Mouse_Xbox* m_mouse;
	Gamepad_Xbox* m_gamepad;
};

#endif // !INPUT_XBOX_HPP

