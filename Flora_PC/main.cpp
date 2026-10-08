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
#include "PAL/IO/FloraImage.h"
#include "scene/FloraScene.h"
#include "scene/FloraMesh.h"
#include "scene/FloraMaterial.h"
#include <cmath>

Scene scene;

Window_PC* window;
Input_PC* input;

Renderer_GL* renderer;


int main() {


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

	auto camera = std::make_shared<FloraCamera>(glm::vec3(0.0f, 0.0f, 3.0f));

	FloraScene floraScene(renderer);
	floraScene.setCamera(camera);

	
	input->setupInput(window->windowPC);



#pragma region VerticesData


#pragma endregion

#pragma region ShaderAndBuffers
	Shader_GL triangleShader("Triangle", "assets/shaders/triangle.vert", "assets/shaders/triangle.frag");
	triangleShader.bindUniformBlock("type_TransformBuffer", 0);
	triangleShader.bindUniformBlock("type_LightBuffer", 1);
#pragma endregion

#pragma region Texture

	FloraImage image("assets/textures/container.jpg");

	FloraTextureDesc texDesc;
	texDesc.width = image.getWidth();
	texDesc.height = image.getHeight();
	texDesc.format = FloraTextureFormat::RGBA8_UNORM;
	texDesc.generateMipmaps = true;

	Texture_GL texture(texDesc, image.getData());
	FloraSamplerDesc samplerDesc;

	samplerDesc.filter = FloraSamplerFilter::LINEAR;
	Sampler_GL sampler(samplerDesc);
#pragma endregion

	auto cubeMesh = FloraMesh::createCube(renderer);
	auto cubeMaterial = std::make_shared<FloraMaterial>(&texture, &sampler);

	FloraEntity cubeEntity = floraScene.createEntity("Crate");
	cubeEntity.addComponent<MeshRendererComponent>(cubeMesh, cubeMaterial);

	FloraEntity sunEntity = floraScene.createEntity("Sun");
	sunEntity.addComponent<DirectionalLightComponent>();


	float lastFrame = 0.0f;
	
	while (!scene.shouldClose()) {
		scene.update();

#pragma region TemporaryCamera
		float time = (float)glfwGetTime();
		float dt = time - lastFrame;
		lastFrame = time;

		float forward = 0.0f;
		float strafe = 0.0f;
		float up = 0.0f;

		if (input->getKeyboard() != nullptr) {
			if (input->getKeyboard()->key(FloraKey::W)) forward += 1.0f;
			if (input->getKeyboard()->key(FloraKey::S)) forward -= 1.0f;
			if (input->getKeyboard()->key(FloraKey::D)) strafe += 1.0f;
			if (input->getKeyboard()->key(FloraKey::A)) strafe -= 1.0f;
			if (input->getKeyboard()->key(FloraKey::Space)) up += 1.0f;
			if (input->getKeyboard()->key(FloraKey::Shift)) up -= 1.0f;
		}
		camera->move(forward, strafe, up, dt);

		if (input->getMouse() != nullptr) {
			float dx = (float)input->getMouse()->getDX();
			float dy = (float)input->getMouse()->getDY();
			if (dx != 0.0f || dy != 0.0f) {
				camera->rotate(dx, dy);
			}

			float scrollDy = (float)input->getMouse()->getScrollDY();
			if (scrollDy != 0.0f) {
				camera->zoom(scrollDy);
			}
		}

		int width = window->getWidth();
		int height = window->getHeight();
		if (height == 0) height = 1;
		float aspect = (float)width / (float)height;

#pragma endregion

		cubeEntity.getTransform().rotation.y += 30.0f * dt;

		floraScene.render(renderer, &triangleShader, aspect);
		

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