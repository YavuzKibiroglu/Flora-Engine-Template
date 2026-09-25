#include <iostream>
#include <string>
#include <stack>

#include "graphics/Model.h"
#include "PAL/Window/FloraWindowFactory.hpp"
#include "PAL/IO/FloraInputFactory.hpp"

#include "src/IO/Keyboard_PC.hpp"
#include "src/IO/Mouse_PC.hpp"

Scene scene;

Window_PC* window;
Keyboard_PC* keyboard;
Mouse_PC* mouse;

Camera cam;

int main() {
	std::cout << "Hello World" << std::endl;
	scene = Scene(FloraWindowFactory::createWindow(1200, 720),
		new FloraInput(FloraInputFactory::createKeyboard(),FloraInputFactory::createMouse()),
		"Flora Engine");
	
	window = static_cast<Window_PC*>(scene.getWindow());
	keyboard = static_cast<Keyboard_PC*>(scene.getInput()->getKeyboard());
	mouse = static_cast<Mouse_PC*>(scene.getInput()->getMouse());

	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		if (scene.getWindow() != nullptr) {
			scene.getWindow()->cleanup();
		}
		return -1;
	}

	if (scene.getWindow() != nullptr) {
		glfwSetKeyCallback(window->windowPC, Keyboard_PC::keyCallBack);
		glfwSetCursorPosCallback(window->windowPC, Mouse_PC::cursorPosCallback);
		glfwSetMouseButtonCallback(window->windowPC, Mouse_PC::mouseButtonCallback);
		glfwSetScrollCallback(window->windowPC, Mouse_PC::mouseWheelCallback);
	}
	if (keyboard != nullptr) {
		keyboard->initialize();
	}

	std::cout << "entering loop" << std::endl;
	while (!scene.shouldClose()) {
		scene.update();

		if (keyboard != nullptr) {
			if (keyboard->keyWentDown(FloraKey::Space)) {
				std::cout << "Space key pressed!" << std::endl;
			}
			if (keyboard->keyWentDown(FloraKey::Escape)) {
				window->setShouldCloseWindow(true);
			}
			if (keyboard->keyWentDown(FloraKey::A))
			{
				std::cout << "A key pressed!" << std::endl;
			}
		}

		if (mouse != nullptr) {
			if (mouse->buttonWentDown(FloraMouseButton::LEFT)) {
				std::cout << "Left mouse button clicked!" << std::endl;
			}
			if (mouse->buttonWentDown(FloraMouseButton::RIGHT)) {
				std::cout << "Right mouse button clicked!" << std::endl;
			}
			if (mouse->buttonWentDown(FloraMouseButton::MIDDLE)) {
				std::cout << "Middle mouse button clicked!" << std::endl;
			}

			double dx = mouse->getDX();
			double dy = mouse->getDY();
			if (dx != 0 || dy != 0) {
				std::cout << "Mouse moved - Pos: (" << mouse->getMouseX() << ", " << mouse->getMouseY()
					<< ") Delta: (" << dx << ", " << dy << ")" << std::endl;
			}

			double scrollDy = mouse->getScrollDY();
			if (scrollDy != 0) {
				std::cout << "Mouse wheel scrolled: " << scrollDy << std::endl;
			}
		}

		scene.newFrame();
		scene.clearDeadInstances();
	}

	scene.cleanup();
	return 0;
}