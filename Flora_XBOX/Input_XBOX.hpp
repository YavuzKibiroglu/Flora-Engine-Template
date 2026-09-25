#ifndef INPUT_XBOX_HPP
#define INPUT_XBOX_HPP

#include "PAL/IO/FloraInput.h"
#include "Keyboard_XBOX.hpp"

using namespace Windows::UI::Core;
using namespace Windows::Foundation;

class Input_Xbox : public FloraInput {
public:

	Input_Xbox(Keyboard_Xbox* keyboard) : FloraInput(keyboard) {
		m_keyboard = keyboard;
		m_keyboard->initialize();
	}

	void setupInput(CoreWindow^ window) {
		window->KeyDown += ref new TypedEventHandler<CoreWindow^, KeyEventArgs^>(
			[](CoreWindow^ window, KeyEventArgs^ args) {
				Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, true, args->KeyStatus.WasKeyDown);
			}
		);

		window->KeyUp += ref new TypedEventHandler<CoreWindow^, KeyEventArgs^>(
			[](CoreWindow^ window, KeyEventArgs^ args) {
				Keyboard_Xbox::ProcessKeyEvent((int)args->VirtualKey, false, true);
			}
		);
	}

	Keyboard_Xbox* getKeyboard() const { return m_keyboard; }

private:
	Keyboard_Xbox* m_keyboard;
};

#endif // !INPUT_XBOX_HPP

