
#ifndef FLORAWINDOWFACTORY_HPP
#define FLORAWINDOWFACTORY_HPP

#ifdef FLORA_PLATFORM_PC
	#include "Window_PC.hpp"
#endif

#include "FloraWindow.h"


FloraWindow* FloraWindow::createWindow(unsigned int width, unsigned int height) {

#ifdef FLORA_PLATFORM_PC
	return new Window_PC(width,height);

#endif
}



#endif // !FLORAWINDOWFACTORY_HPP
