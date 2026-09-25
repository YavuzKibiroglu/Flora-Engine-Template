#ifndef MOUSE_PC_HPP
#define MOUSE_PC_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "PAL/IO/FloraMouse.h"

class Mouse_PC : public FloraMouse {
public:
	static void cursorPosCallback(GLFWwindow* window, double _x, double _y) {
		x = _x;
		y = _y;
		if (firstMouse)
		{
			lastX = x;
			lastY = y;
			firstMouse = false;
		}
		dx = x - lastX;
		dy = lastY - y; // inverted
		lastX = x;
		lastY = y;
	}


	static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
		if (button < static_cast<int>(FloraMouseButton::COUNT)) {
			if (action != GLFW_RELEASE)
			{
				if (!buttons[button])
				{
					buttons[button] = true;
				}
			}
			else
			{
				buttons[button] = false;
			}
			buttonsChanged[button] = action != GLFW_REPEAT;
		}
	}

	static void mouseWheelCallback(GLFWwindow* window, double dx, double dy) {
		scrollDX = dx;
		scrollDY = dy;
	}
	
};

#endif // !MOUSE_PC_HPP

