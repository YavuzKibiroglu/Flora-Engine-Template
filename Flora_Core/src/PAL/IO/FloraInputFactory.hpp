#ifndef FLORAINPUTFACTORY_HPP
#define FLORAINPUTFACTORY_HPP

#include "FloraKeyboard.h"
#include "FloraMouse.h"

#ifdef FLORA_PLATFORM_PC
#include "src/IO/Keyboard_PC.hpp"
#include "src/IO/Mouse_PC.hpp"
#include "src/IO/Gamepad_PC.hpp"
#endif
#ifdef FLORA_PLATFORM_XBOX
#include "Keyboard_Xbox.hpp"
#include "Mouse_Xbox.hpp"
#include "Gamepad_Xbox.hpp"
#endif

class FloraInputFactory {
public:
	static FloraKeyboard* createKeyboard()
	{
#ifdef FLORA_PLATFORM_PC
		return new Keyboard_PC();
#endif

#ifdef FLORA_PLATFORM_XBOX
		return new Keyboard_Xbox();
#endif
	}

	static FloraMouse* createMouse() {
#ifdef FLORA_PLATFORM_PC
		return new Mouse_PC();
#endif

#ifdef FLORA_PLATFORM_XBOX
		return new Mouse_Xbox();
#endif
	}

	static FloraGamepad* createGamepad() {
#ifdef FLORA_PLATFORM_PC
		return new Gamepad_PC(1);
#endif

#ifdef FLORA_PLATFORM_XBOX
		return new Gamepad_Xbox(1);
#endif
	}
};

#endif // !FLORAINPUTFACTORY_HPP

