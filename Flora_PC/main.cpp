#include <iostream>
#include <string>
#include <cmath>

#include "src/IO/Window_PC.hpp"
#include "src/IO/Keyboard_PC.hpp"
#include "src/IO/Mouse_PC.hpp"
#include "src/IO/Gamepad_PC.hpp"
#include "src/IO/Input_PC.hpp"
#include "src/IO/FileSystem_PC.hpp"

#include "src/RHI/Shader_GL.hpp"
#include "src/RHI/GLMemory.hpp"
#include "src/RHI/Renderer_GL.hpp"

#include "PAL/IO/FloraImage.h"

#include "scene/FloraScene.h"
#include "scene/FloraMesh.h"
#include "scene/FloraMaterial.h"
#include "physics/FloraPhysicsSystem.h"
#include "memory/LinearArena.h"
#include "scene/FloraDebugManager.h"

Window_PC* window = nullptr;
Input_PC* input = nullptr;
Renderer_GL* renderer = nullptr;
FloraDebugManager* debugManager = nullptr;

int main() {
	window = new Window_PC(1200, 720);

	window->setWindowColor(0.0f, 0.0f, 0.0f, 1.0f);

	// Initialize GLFW, OpenGL context, and GLAD:
	if (!window->Initialize()) {
		std::cout << "Could not open window" << std::endl;
		return -1;
	}

	input = new Input_PC(new Keyboard_PC(), new Mouse_PC(), new Gamepad_PC(1));
	input->setupInput(window->windowPC);

	renderer = new Renderer_GL(window);

	auto camera = std::make_shared<FloraCamera>(glm::vec3(0.0f, 0.0f, 3.0f));
	FloraScene floraScene(renderer);
	floraScene.setCamera(camera);

	Shader_GL triangleShader("Triangle", "assets/shaders/triangle.vert", "assets/shaders/triangle.frag");
	triangleShader.bindUniformBlock("type_TransformBuffer", 0);
	triangleShader.bindUniformBlock("type_LightBuffer", 1);

	Shader_GL debugShader("Debug", "assets/shaders/DebugShader.vert", "assets/shaders/DebugShader.frag");

	Shader_GL skyboxShader("Skybox", "assets/shaders/SkyboxShader.vert", "assets/shaders/SkyboxShader.frag");
	skyboxShader.bindUniformBlock("type_TransformBuffer", 0);

	std::unique_ptr<FloraCubemap> skyboxCubemap;
	{
		const std::array<std::string, 6> skyboxPaths = {
			"assets/textures/skybox/right.jpg",
			"assets/textures/skybox/left.jpg",
			"assets/textures/skybox/top.jpg",
			"assets/textures/skybox/bottom.jpg",
			"assets/textures/skybox/front.jpg",
			"assets/textures/skybox/back.jpg"
		};

		std::array<FloraImage, 6> skyboxImages;
		std::array<const void*, 6> skyboxData = {};
		for (size_t i = 0; i < 6; ++i) {
			skyboxImages[i] = FloraImage(skyboxPaths[i]);
			skyboxData[i] = skyboxImages[i].getData();
		}

		if (skyboxImages[0].isValid()) {
			FloraTextureDesc skyboxDesc;
			skyboxDesc.width = skyboxImages[0].getWidth();
			skyboxDesc.height = skyboxImages[0].getHeight();
			skyboxDesc.format = FloraTextureFormat::RGBA8_UNORM;
			skyboxDesc.generateMipmaps = true;
			skyboxCubemap = renderer->createCubemap(skyboxDesc, skyboxData);
		}
	}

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

	cubeEntity.getTransform().position = glm::vec3(-2.5f, 5.0f, 0.0f);
	cubeEntity.addComponent<RigidBodyComponent>(2.0f, 0.1f, true);
	cubeEntity.addComponent<BoxColliderComponent>(glm::vec3(0.5f));

	auto trollModel = FloraModel::loadFromFile(renderer, "assets/models/lotr_troll/scene.gltf");
	auto sphereModel = FloraModel::loadFromFile(renderer, "assets/models/sphere/scene.gltf");
	auto helmetModel = FloraModel::loadFromFile(renderer, "assets/models/damaged_helmet/DamagedHelmet.gltf");

	FloraEntity helmetEntity = floraScene.createEntity("Damaged Helmet");
	helmetEntity.getTransform().position = glm::vec3(1.8f, 0.0f, 0.0f);
	helmetEntity.getTransform().rotation = glm::vec3(90.0f, 0.0f, 0.0f);
	helmetEntity.getTransform().scale = glm::vec3(0.8f);
	helmetEntity.addComponent<MeshRendererComponent>(helmetModel);

	FloraEntity trollEntity = floraScene.createEntity("Troll");
	trollEntity.getTransform().position = glm::vec3(0.0f, -1.5f, 0.0f);
	trollEntity.getTransform().scale = glm::vec3(0.01f);
	trollEntity.addComponent<MeshRendererComponent>(trollModel);

	FloraEntity sunEntity = floraScene.createEntity("Sun");

	sunEntity.addComponent<DirectionalLightComponent>(
		glm::vec3(-0.4f, -1.0f, -0.3f), // Sun shining from camera towards model
		glm::vec3(4.0f, 3.8f, 3.5f),  // Warm HDR sunlight for PBR
		0.03f                          // ambient light
	);

	auto planeMesh = FloraMesh::createPlane(renderer, 20.0f, 20.0f, 10.0f);
	auto planeMaterial = std::make_shared<FloraMaterial>(&texture, &sampler);

	FloraEntity floorEntity = floraScene.createEntity("Floor");
	floorEntity.getTransform().position = glm::vec3(0.0f, -3.5f, 0.0f);
	floorEntity.addComponent<MeshRendererComponent>(planeMesh, planeMaterial);
	floorEntity.addComponent<PlaneColliderComponent>(glm::vec3(0.0f, 1.0f, 0.0f), 0.0f);

	FloraEntity redLamp = floraScene.createEntity("Red Lamp");
	redLamp.getTransform().position = glm::vec3(2.0f, 0.5f, 0.5f);
	redLamp.addComponent<PointLightComponent>(
		glm::vec3(1.0f, 0.1f, 0.1f), // Color: Red
		25.0f,                        // PBR HDR Intensity
		10.0f                         // Range
	);

	FloraEntity spotLight = floraScene.createEntity("Flashlight");
	spotLight.getTransform().position = glm::vec3(0.0f, 2.5f, 0.0f);
	spotLight.addComponent<SpotLightComponent>(
		glm::vec3(0.0f, -1.0f, 0.0f), // Direction: Pointing down
		glm::vec3(0.2f, 0.6f, 1.0f),  // Color: Cyan/Blue
		12.0f,                         // PBR HDR Intensity
		12.0f,                         // Range
		15.0f,                         // Inner angle
		25.0f                          // Outer angle 
	);



	FloraLinearArena frameArena(FLORA_MB(4));
	FloraPhysicsSystem physicsSystem;
	FloraEntity* lastBall = nullptr;

	debugManager = new FloraDebugManager(frameArena, renderer, &debugShader);

	float lastFrame = 0.0f;

	while (!window->isWindowClosed()) {

		if (window->getWidth() == 0 || window->getHeight() == 0) {
			glfwPollEvents();
			continue;
		}

		glfwPollEvents();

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
			if (input->getKeyboard()->keyWentDown(FloraKey::Escape)) {
				window->setShouldCloseWindow(true);
			}


			if (input->getKeyboard()->keyWentDown(FloraKey::F)) {
				static int ballCount = 0;
				FloraEntity ball = floraScene.createEntity("Ball_" + std::to_string(++ballCount));
				lastBall = &ball;
				const float ballRadius = 0.35f;
				ball.getTransform().position = camera->getPosition() + camera->getForward() * 0.8f;
				ball.getTransform().scale = glm::vec3(ballRadius);
				ball.addComponent<MeshRendererComponent>(sphereModel);

				auto& rb = ball.addComponent<RigidBodyComponent>(1.5f, 0.75f, true);
				rb.velocity = camera->getForward() * 20.0f;
				ball.addComponent<SphereColliderComponent>(1.0f);

			}
		}
		camera->move(forward, strafe, up, dt);

		physicsSystem.update(&floraScene, dt, frameArena);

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

		// cubeEntity.getTransform().rotation.x += 30.0f * dt;
		// cubeEntity.getTransform().rotation.y += 30.0f * dt;
		// cubeEntity.getTransform().rotation.z += 30.0f * dt;

		/*AABB worldBox = cubeEntity.getComponent<BoxColliderComponent>().getWorldAABB(cubeEntity.getTransform().position,cubeEntity.getTransform().scale);
		debugManager->addAABB(worldBox.min - glm::vec3(0.01f), worldBox.max + glm::vec3(0.01f),glm::vec3(0.0f,1.0f,0.0f));*/

		if (lastBall) {
			debugManager->addSphere(lastBall->getTransform().position, 0.40f, glm::vec3(1.0f, 0.0f, 0.0f));
		}

		//Frame rendering
		renderer->beginFrame();

		float* bg = window->getWindowColor();
		renderer->clear(bg[0], bg[1], bg[2], bg[3]);

		floraScene.render(renderer, &triangleShader, aspect);
		floraScene.renderSkybox(renderer, &skyboxShader, skyboxCubemap.get(), aspect);

		glm::mat4 viewProj = camera->getProjectionMatrix(aspect) * camera->getViewMatrix();
		debugManager->Flush(viewProj);

		renderer->endFrame();
		window->update();

		frameArena.reset();
	}

	skyboxCubemap.reset();
	delete debugManager;
	delete renderer;
	delete input;
	window->cleanup();
	delete window;

	return 0;
}