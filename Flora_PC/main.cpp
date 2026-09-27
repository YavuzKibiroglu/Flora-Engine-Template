#include <iostream>
#include <string>
#include <stack>

#include "graphics/Model.h"
#include "PAL/Window/FloraWindowFactory.hpp"
#include "PAL/IO/FloraInputFactory.hpp"

#include "src/IO/Keyboard_PC.hpp"
#include "src/IO/Mouse_PC.hpp"
#include "src/IO/Input_PC.hpp"

Scene scene;

Window_PC* window;
Input_PC* input;

Camera cam;

int main() {

	input = new Input_PC(static_cast<Keyboard_PC*>(FloraInputFactory::createKeyboard()),
		static_cast<Mouse_PC*>(FloraInputFactory::createMouse()),
		static_cast<Gamepad_PC*>(FloraInputFactory::createGamepad()));

	scene = Scene(FloraWindowFactory::createWindow(1200, 720),
		new FloraInput(input->getKeyboard(), input->getMouse(),input->getGamepad()),
		"Flora Engine");
	
	window = static_cast<Window_PC*>(scene.getWindow());


	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		if (scene.getWindow() != nullptr) {
			scene.getWindow()->cleanup();
		}
		return -1;
	}
	
	input->setupInput(window->windowPC);


	std::cout << "entering loop" << std::endl;
	while (!scene.shouldClose()) {
		scene.update();

		if (input->getKeyboard() != nullptr) {
			if (input->getKeyboard()->keyWentDown(FloraKey::Space)) {
				std::cout << "Space key pressed!" << std::endl;
			}
			if (input->getKeyboard()->keyWentDown(FloraKey::Escape)) {
				window->setShouldCloseWindow(true);
			}
			if (input->getKeyboard()->keyWentDown(FloraKey::A))
			{
				std::cout << "A key pressed!" << std::endl;
			}
		}

		if (input->getMouse() != nullptr) {
			if (input->getMouse()->buttonWentDown(FloraMouseButton::LEFT)) {
				std::cout << "Left mouse button clicked!" << std::endl;
			}
			if (input->getMouse()->buttonWentDown(FloraMouseButton::RIGHT)) {
				std::cout << "Right mouse button clicked!" << std::endl;
			}
			if (input->getMouse()->buttonWentDown(FloraMouseButton::MIDDLE)) {
				std::cout << "Middle mouse button clicked!" << std::endl;
			}

			double dx = input->getMouse()->getDX();
			double dy = input->getMouse()->getDY();
			if (dx != 0 || dy != 0) {
				std::cout << "Mouse moved - Pos: (" << input->getMouse()->getMouseX() << ", " << input->getMouse()->getMouseY()
					<< ") Delta: (" << dx << ", " << dy << ")" << std::endl;
			}

			double scrollDy = input->getMouse()->getScrollDY();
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