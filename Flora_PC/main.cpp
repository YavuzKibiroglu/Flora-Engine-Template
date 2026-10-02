#include <iostream>
#include <string>
#include <stack>

#include "graphics/Model.h"
#include "src/IO/Window_PC.hpp"
#include "src/IO/Keyboard_PC.hpp"
#include "src/IO/Mouse_PC.hpp"
#include "src/IO/Gamepad_PC.hpp"
#include "src/IO/Input_PC.hpp"
#include "src/RHI/Shader_GL.hpp"
#include "src/RHI/GLMemory.hpp"
#include "src/IO/FileSystem_PC.hpp"
#include "src/RHI/Renderer_GL.hpp"
#include <cmath>

Scene scene;

Window_PC* window;
Input_PC* input;

Renderer_GL* renderer;

Camera cam;

struct alignas(16) TransformData {
	float offset[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
};


int main() {

	std::cout << sizeof(bool) << std::endl;

	window = new Window_PC(1200, 720);
	input = new Input_PC(new Keyboard_PC(), new Mouse_PC(), new Gamepad_PC(1));

	scene = Scene(window, input, "Flora Engine");


	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		if (scene.getWindow() != nullptr) {
			scene.getWindow()->cleanup();
		}
		return -1;
	}

	renderer = new Renderer_GL();
	
	input->setupInput(window->windowPC);

	float triangleVertices[] = {
		//   X,     Y,    Z,       R,    G,    B
		 0.0f,  0.5f, 0.0f,    1.0f, 0.0f, 0.0f, // Top vertex (Red)
		 0.5f, -0.5f, 0.0f,    0.0f, 1.0f, 0.0f, // Bottom-right vertex (Green)
		-0.5f, -0.5f, 0.0f,    0.0f, 0.0f, 1.0f  // Bottom-left vertex (Blue)
	};

	Shader_GL triangleShader("Triangle", "assets/shaders/triangle.vert", "assets/shaders/triangle.frag");


	FloraVertexLayout layout = {
	{ "POSITION", FloraVertexAttributeType::FLOAT3 },
	{ "COLOR",    FloraVertexAttributeType::FLOAT3 }
		};

	GLMemory vertexBuffer(FloraBufferType::VERTEX, sizeof(triangleVertices), triangleVertices, FloraBufferUsage::STATIC);
	renderer->bindVertexBuffer(&vertexBuffer, layout);
	


	TransformData transformData;

	GLMemory constantBuffer(FloraBufferType::CONSTANT, sizeof(TransformData),
		&transformData, FloraBufferUsage::DYNAMIC);

	triangleShader.bindUniformBlock("type_TransformBuffer", 0);

	while (!scene.shouldClose()) {
		scene.update();

		float time = (float)glfwGetTime();
		transformData.offset[0] = std::sin(time) * 0.5f;

		constantBuffer.updateStruct(transformData);

		constantBuffer.bind(0);


		renderer->bindShader(&triangleShader);
		renderer->bindConstantBuffer(&constantBuffer, 0);
		renderer->draw(3);

#ifdef _DEBUG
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
#endif

		scene.newFrame();
		scene.clearDeadInstances();
	}

	scene.cleanup();
	return 0;
}