#ifndef FLORAINPUTFACTORY_HPP
#define FLORAINPUTFACTORY_HPP

#include "FloraKeyboard.h"

#ifdef FLORA_PLATFORM_PC
#include "src/IO/Keyboard_PC.hpp"
#endif
#ifdef FLORA_PLATFORM_XBOX
// #include "Keyboard_Xbox.hpp"
#endif

static class FloraInputFactory {
public:
	static FloraKeyboard* createKeyboard()
	{
#ifdef FLORA_PLATFORM_PC
		return new Keyboard_PC();
#endif

#ifdef FLORA_PLATFORM_XBOX
		return nullptr;
#endif
	}
};

#endif // !FLORAINPUTFACTORY_HPP

