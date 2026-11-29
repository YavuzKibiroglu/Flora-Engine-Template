#include "FloraMouse.h"

double FloraMouse::x = 0;
double FloraMouse::y = 0;
double FloraMouse::lastX = 0;
double FloraMouse::lastY = 0;
double FloraMouse::dx = 0;
double FloraMouse::dy = 0;
double FloraMouse::scrollDX = 0;
double FloraMouse::scrollDY = 0;
bool FloraMouse::firstMouse = true;

bool FloraMouse::buttons[static_cast<unsigned int>(FloraMouseButton::COUNT)] = { false };
bool FloraMouse::buttonsChanged[static_cast<unsigned int>(FloraMouseButton::COUNT)] = { false };

double FloraMouse::getMouseX()
{
	return x;
}

double FloraMouse::getMouseY()
{
	return y;
}

double FloraMouse::getDX()
{
	double _dx = dx;
	dx = 0;
	return _dx;
}

double FloraMouse::getDY()
{
	double _dy = dy;
	dy = 0;
	return _dy;
}

double FloraMouse::getScrollDX()
{
	double  _dx = scrollDX;
	scrollDX = 0;
	return _dx;
}

double FloraMouse::getScrollDY()
{
	double _dy = scrollDY;
	scrollDY = 0;
	return _dy;
}

bool FloraMouse::button(FloraMouseButton button)
{
	return buttons[static_cast<unsigned int>(button)];
}

bool FloraMouse::buttonChanged(FloraMouseButton button)
{
	unsigned int index = static_cast<unsigned int>(button);
	bool ret = buttonsChanged[index];
	buttonsChanged[index] = false;
	return ret;
}

bool FloraMouse::buttonWentUp(FloraMouseButton button)
{
	unsigned int index = static_cast<unsigned int>(button);
	return !buttons[index] && buttonChanged(button);
}

bool FloraMouse::buttonWentDown(FloraMouseButton button)
{
	unsigned int index = static_cast<unsigned int>(button);
	return buttons[index] && buttonChanged(button);
}
