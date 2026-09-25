#ifndef INPUT_XBOX_HPP
#define INPUT_XBOX_HPP

#include "PAL/IO/FloraInput.h"
#include "Keyboard_XBOX.hpp"

class Input_Xbox : public FloraInput {
public:

	Input_Xbox(Keyboard_Xbox* keyboard) : FloraInput(keyboard) {
		m_keyboard = keyboard;
		m_keyboard->initialize();
	}

	void setupInput(Windows::UI::Core::CoreWindow^ window) {
		window->KeyDown += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::KeyEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::KeyEventArgs^ args) {
				Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, true, args->KeyStatus.WasKeyDown);
			}
		);

		window->KeyUp += ref new Windows::Foundation::TypedEventHandler<Windows::UI::Core::CoreWindow^, Windows::UI::Core::KeyEventArgs^>(
			[](Windows::UI::Core::CoreWindow^ window, Windows::UI::Core::KeyEventArgs^ args) {
				Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, false, true);
			}
		);
	}

	Keyboard_Xbox* getKeyboard() const { return m_keyboard; }

private:
	Keyboard_Xbox* m_keyboard;
};

#endif // !INPUT_XBOX_HPP

