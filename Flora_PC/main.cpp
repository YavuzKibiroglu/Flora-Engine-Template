#include <iostream>

#include <string>
#include <stack>

#include "graphics/Model.h"
#include "PAL/Window/FloraWindowFactory.hpp"

Scene scene;

Camera cam;

int main() {
	std::cout << "Hello World" << std::endl;
	scene = Scene(FloraWindowFactory::createWindow(1200, 720), "Flora Engine");

	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		if (scene.getWindow() != nullptr) {
			scene.getWindow()->cleanup();
		}
		return -1;
	}

	std::cout << "entering loop" << std::endl;
	while (!scene.shouldClose()) {
		std::cout << "update" << std::endl;
		scene.update();

		scene.newFrame();
		scene.clearDeadInstances();
	}

	scene.cleanup();
	return 0;
}