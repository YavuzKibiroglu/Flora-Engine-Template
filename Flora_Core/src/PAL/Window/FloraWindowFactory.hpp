
#ifndef FLORAWINDOWFACTORY_HPP
#define FLORAWINDOWFACTORY_HPP

#include "FloraWindow.h"

#ifdef FLORA_PLATFORM_PC
#include "src/Window_PC.hpp"
#endif


static class FloraWindowFactory {
public:
	static FloraWindow* createWindow(unsigned int width, unsigned int height)
	{
#ifdef FLORA_PLATFORM_PC
		return new Window_PC(width, height);

#endif
	}
};



#endif // !FLORAWINDOWFACTORY_HPP
