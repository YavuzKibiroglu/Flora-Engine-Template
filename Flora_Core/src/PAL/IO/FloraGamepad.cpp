#include "FloraGamepad.h"

unsigned int FloraGamepad::getButtonCount()
{
	return buttonCount;
}

unsigned int FloraGamepad::getAxesCount()
{
	return axisCount;
}

const char* FloraGamepad::getName()
{
	return name;
}

bool FloraGamepad::getIsPresent()
{
	return present;
}

unsigned int FloraGamepad::getId(int i)
{
	return i;
}
