#ifndef INPUT_PC_HPP
#define INPUT_PC_HPP

#include  "PAL/IO/FloraInput.h"
#include "Keyboard_PC.hpp"
#include "Mouse_PC.hpp"
#include "Gamepad_PC.hpp"

class Input_PC : public FloraInput {

public:

	Input_PC(Keyboard_PC* keyboard, Mouse_PC* mouse,Gamepad_PC* gamepad) : 
		FloraInput(keyboard, mouse,gamepad),
		keyboard(keyboard),
		mouse(mouse),
		gamepad(gamepad)
	{
		keyboard->initialize();
	}

	void setupInput(GLFWwindow* window) {
		glfwSetKeyCallback(window, Keyboard_PC::keyCallBack);
		glfwSetCursorPosCallback(window, Mouse_PC::cursorPosCallback);
		glfwSetMouseButtonCallback(window, Mouse_PC::mouseButtonCallback);
		glfwSetScrollCallback(window, Mouse_PC::mouseWheelCallback);
	}

	Keyboard_PC* getKeyboard() const { return keyboard; }
	Mouse_PC* getMouse() const { return mouse; }
	Gamepad_PC* getGamepad() const { return gamepad; }


private:
	Keyboard_PC* keyboard;
	Mouse_PC* mouse;
	Gamepad_PC* gamepad;

};

#endif // !INPUT_PC_HPP

