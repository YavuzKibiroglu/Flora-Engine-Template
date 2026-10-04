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
#include "camera/FloraCamera.h"
#include <cmath>

Scene scene;

Window_PC* window;
Input_PC* input;

Renderer_GL* renderer;

FloraCamera camera(glm::vec3(0.0f, 0.0f, 3.0f));

FLORA_CONSTANT_BUFFER_STRUCT TransformData {
	glm::mat4 mvp = glm::mat4(1.0f);
	glm::mat4 model = glm::mat4(1.0f);
};

FLORA_CONSTANT_BUFFER_STRUCT LightData{
glm::vec3 lightDir = glm::normalize(glm::vec3(-0.3f,-1.0f,-0.5f));
float ambientStrength = 0.2f;
glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);
float specularStrength = 0.6f;
glm::vec3 cameraPos = glm::vec3(0.0f);
float shininess = 32.0f;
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

#pragma region VerticesData

	float triangleVertices[] = {
		//   X,     Y,    Z,       R,    G,    B
		 0.0f,  0.5f, 0.0f,    1.0f, 0.0f, 0.0f, // Top vertex (Red)
		 0.5f, -0.5f, 0.0f,    0.0f, 1.0f, 0.0f, // Bottom-right vertex (Green)
		-0.5f, -0.5f, 0.0f,    0.0f, 0.0f, 1.0f  // Bottom-left vertex (Blue)
	};

	float cubeVertices[] = {
		//  Position (X,Y,Z)        Normal (X,Y,Z)          UV (U,V)
		// Front Face (Facing +Z)
		-0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 0.0f, // 0
		 0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 0.0f, // 1
		 0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 1.0f, // 2
		-0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 1.0f, // 3
		// Back Face (Facing -Z)
		 0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 0.0f, // 4
		-0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 0.0f, // 5
		-0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 1.0f, // 6
		 0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 1.0f, // 7
		 // Left Face (Facing -X)
		 -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 0.0f, // 8
		 -0.5f, -0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 0.0f, // 9
		 -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 1.0f, // 10
		 -0.5f,  0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 1.0f, // 11
		 // Right Face (Facing +X)
		  0.5f, -0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 0.0f, // 12
		  0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 0.0f, // 13
		  0.5f,  0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 1.0f, // 14
		  0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 1.0f, // 15
		  // Top Face (Facing +Y)
		  -0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 0.0f, // 16
		   0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 0.0f, // 17
		   0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 1.0f, // 18
		  -0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 1.0f, // 19
		  // Bottom Face (Facing -Y)
		  -0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 0.0f, // 20
		   0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 0.0f, // 21
		   0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 1.0f, // 22
		  -0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 1.0f  // 23
	};

	// 12 triangles (36 indices):
	uint32_t cubeIndices[] = {
	 0,  1,  2,   0,  2,  3, // Front
	 4,  5,  6,   4,  6,  7, // Back
	 8,  9, 10,   8, 10, 11, // Left
	12, 13, 14,  12, 14, 15, // Right
	16, 17, 18,  16, 18, 19, // Top
	20, 21, 22,  20, 22, 23  // Bottom
	};

#pragma endregion

#pragma region ShaderAndBuffers
	Shader_GL triangleShader("Triangle", "assets/shaders/triangle.vert", "assets/shaders/triangle.frag");


	FloraVertexLayout layout = {
	{ "POSITION", FloraVertexAttributeType::FLOAT3 },
	{ "NORMAL",    FloraVertexAttributeType::FLOAT3 },
	{ "TEXCOORD",  FloraVertexAttributeType::FLOAT2 }
	};

	GLMemory vertexBuffer(FloraBufferType::VERTEX, sizeof(cubeVertices), cubeVertices, FloraBufferUsage::STATIC);
	renderer->bindVertexBuffer(&vertexBuffer, layout);

	GLMemory indexBuffer(FloraBufferType::INDEX, sizeof(cubeIndices), cubeIndices, FloraBufferUsage::STATIC);
	


	TransformData transformData;
	GLMemory constantBuffer(FloraBufferType::CONSTANT, sizeof(TransformData),
		&transformData, FloraBufferUsage::DYNAMIC);

	LightData lightData;
	GLMemory lightBuffer(FloraBufferType::CONSTANT, sizeof(LightData), &lightData, FloraBufferUsage::DYNAMIC);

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

	Texture_GL texture(texDesc,image.getData());
	FloraSamplerDesc samplerDesc;

	samplerDesc.filter = FloraSamplerFilter::LINEAR;
	Sampler_GL sampler(samplerDesc);
#pragma endregion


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
		camera.move(forward, strafe, up, dt);

		if (input->getMouse() != nullptr) {
			float dx = (float)input->getMouse()->getDX();
			float dy = (float)input->getMouse()->getDY();
			if (dx != 0.0f || dy != 0.0f) {
				camera.rotate(dx, dy);
			}

			float scrollDy = (float)input->getMouse()->getScrollDY();
			if (scrollDy != 0.0f) {
				camera.zoom(scrollDy);
			}
		}




		int width = window->getWidth();
		int height = window->getHeight();
		if (height == 0) height = 1;
		float aspect = (float)width / (float)height;

		glm::mat4 model = glm::rotate(glm::mat4(1.0f), time * 0.5f, glm::vec3(0.5f, 1.0f, 0.0f));
		glm::mat4 view = camera.getViewMatrix();
		glm::mat4 proj = camera.getProjectionMatrix(aspect);

		transformData.mvp = proj * view * model;
		transformData.model = model;
		constantBuffer.updateStruct(transformData);

		lightData.cameraPos = camera.getPosition();
		lightBuffer.updateStruct(lightData);
#pragma endregion

		renderer->bindShader(&triangleShader);
		renderer->bindConstantBuffer(&constantBuffer, 0);
		renderer->bindConstantBuffer(&lightBuffer, 1);
		renderer->bindTexture(0, &texture);
		renderer->bindSampler(0, &sampler);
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