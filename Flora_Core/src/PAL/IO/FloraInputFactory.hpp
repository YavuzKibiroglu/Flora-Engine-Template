#ifndef FLORA_INPUT_FACTORY_HPP
#define FLORA_INPUT_FACTORY_HPP


#ifdef FLORA_PLATFORM_PC
#include "src/IO/Keyboard_PC.hpp"
#endif

#include "src/IO/Keyboard_PC.hpp"

static class FloraInputFactory {
public:
	static FloraKeyboard* createKeyboard() {
		#ifdef FLORA_PLATFORM_PC
		return new Keyboard_PC();
		#endif
	}
};


#endif // !FLORA_INPUT_FACTORY_HPP

