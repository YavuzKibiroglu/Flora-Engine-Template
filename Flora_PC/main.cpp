#include <iostream>
#include <string>
#include <stack>

#include "graphics/Model.h"
#include "PAL/Window/FloraWindowFactory.hpp"
#include "PAL/IO/FloraInputFactory.hpp"

#include "src/IO/Keyboard_PC.hpp"

Scene scene;

Window_PC* window;
Keyboard_PC* keyboard;

Camera cam;

int main() {
	std::cout << "Hello World" << std::endl;
	scene = Scene(FloraWindowFactory::createWindow(1200, 720),
		new FloraInput(FloraInputFactory::createKeyboard()),
		"Flora Engine");
	
	window = static_cast<Window_PC*>(scene.getWindow());
	keyboard = static_cast<Keyboard_PC*>(scene.getInput()->getKeyboard());

	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		if (scene.getWindow() != nullptr) {
			scene.getWindow()->cleanup();
		}
		return -1;
	}

	if (scene.getWindow() != nullptr) {
		glfwSetKeyCallback(window->windowPC, Keyboard_PC::keyCallBack);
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

		scene.newFrame();
		scene.clearDeadInstances();
	}

	scene.cleanup();
	return 0;
}