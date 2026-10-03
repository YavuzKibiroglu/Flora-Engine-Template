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
	glm::mat4 mvp = glm::mat4(1.0f);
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

	float cubeVertices[] = {
		//  X,     Y,     Z,       R,    G,    B
		-0.5f, -0.5f, -0.5f,     1.0f, 0.2f, 0.2f, // 0
		 0.5f, -0.5f, -0.5f,     0.2f, 1.0f, 0.2f, // 1
		 0.5f,  0.5f, -0.5f,     0.2f, 0.2f, 1.0f, // 2
		-0.5f,  0.5f, -0.5f,     1.0f, 1.0f, 0.2f, // 3
		-0.5f, -0.5f,  0.5f,     1.0f, 0.2f, 1.0f, // 4
		 0.5f, -0.5f,  0.5f,     0.2f, 1.0f, 1.0f, // 5
		 0.5f,  0.5f,  0.5f,     1.0f, 1.0f, 1.0f, // 6
		-0.5f,  0.5f,  0.5f,     0.3f, 0.3f, 0.3f  // 7
	};

	// 12 triangles (36 indices):
	uint32_t cubeIndices[] = {
		0, 2, 1,  0, 3, 2, // Back
		4, 5, 6,  4, 6, 7, // Front
		0, 4, 7,  0, 7, 3, // Left
		1, 6, 5,  1, 2, 6, // Right
		3, 6, 2,  3, 7, 6, // Top
		0, 1, 5,  0, 5, 4  // Bottom
	};

	Shader_GL triangleShader("Triangle", "assets/shaders/triangle.vert", "assets/shaders/triangle.frag");


	FloraVertexLayout layout = {
	{ "POSITION", FloraVertexAttributeType::FLOAT3 },
	{ "COLOR",    FloraVertexAttributeType::FLOAT3 }
	};

	GLMemory vertexBuffer(FloraBufferType::VERTEX, sizeof(cubeVertices), cubeVertices, FloraBufferUsage::STATIC);
	renderer->bindVertexBuffer(&vertexBuffer, layout);

	GLMemory indexBuffer(FloraBufferType::INDEX, sizeof(cubeIndices), cubeIndices, FloraBufferUsage::STATIC);
	


	TransformData transformData;

	GLMemory constantBuffer(FloraBufferType::CONSTANT, sizeof(TransformData),
		&transformData, FloraBufferUsage::DYNAMIC);

	triangleShader.bindUniformBlock("type_TransformBuffer", 0);

	while (!scene.shouldClose()) {
		scene.update();

		float time = (float)glfwGetTime();
		

		glm::mat4 model = glm::rotate(glm::mat4(1.0f), time * 1.2f, glm::vec3(0.5f, 1.0f, 0.0f));
		glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -2.5f));

		int width = window->getWidth();
		int height = window->getHeight();
		if (height == 0) height = 1;
		float aspect = (float)width / (float)height;
		glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

		transformData.mvp = proj * view * model;
		constantBuffer.updateStruct(transformData);


		renderer->bindShader(&triangleShader);
		renderer->bindConstantBuffer(&constantBuffer, 0);
		renderer->bindVertexBuffer(&vertexBuffer, layout);
		renderer->bindIndexBuffer(&indexBuffer);
		renderer->drawIndexed(36);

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