
#ifndef FLORA_MOUSE_BUTTON_H
#define  FLORA_MOUSE_BUTTON_H

#include <cstdint>

enum class FloraMouseButton : uint8_t {
	LEFT = 0,
	RIGHT = 1,
	MIDDLE = 2,
	COUNT
};

#endif // !FLORA_MOUSE_BUTTON_H

#ifndef FLORA_MOUSE_H
#define FLORA_MOUSE_H


class FloraMouse {
public:

	static double getMouseX();
	static double getMouseY();

	static double getDX();
	static double getDY();

	static double getScrollDX();
	static double getScrollDY();


	static bool button(FloraMouseButton button);
	static bool buttonChanged(FloraMouseButton button);
	static bool buttonWentUp(FloraMouseButton button);
	static bool buttonWentDown(FloraMouseButton button);

protected:

	static double x;
	static double y;

	static double lastX;
	static double lastY;

	static double dx;
	static double dy;

	static double scrollDX;
	static double scrollDY;

	static bool firstMouse;

	static bool buttons[static_cast<unsigned int>(FloraMouseButton::COUNT)];
	static bool buttonsChanged[static_cast<unsigned int>(FloraMouseButton::COUNT)];
};

#endif // !FLORA_MOUSE_H



