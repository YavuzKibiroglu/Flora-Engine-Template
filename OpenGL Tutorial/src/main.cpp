#include <iostream>



#include<string>
#include<stack>

#include "io/Joystick.h"


#include "graphics/Texture.h"
#include "graphics/Model.h"
#include "graphics/Cubemap.h"
#include "graphics/FrameMemory.hpp"

#include "graphics/models/Cube.hpp"
#include "graphics/models/Box.hpp"
#include "graphics/models/Lamp.hpp"
#include "graphics/models/Sphere.hpp"
#include "graphics/models/Plane.hpp"


#include "physics/environment.h"

#include "algorithms/States.hpp"

#include <ft2build.h>

Scene scene;


void processInput(double dt);
void launchItem();


unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;


Camera cam;

float deltaTime = 0.0f;
float lastFrame = 0.0f;


Sphere sphere(50);


float mixValue = 0.2f;

//Joystick mainJ(0);


int main()
{
	std::cout <<"Hello World" << std::endl;
	std::cout << sizeof(BoundTypes::AABB) << std::endl;

	scene = Scene(3, 3, "Yavuz Selim Kibiroğlu", 800, 600);
	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		glfwTerminate();
		return -1;
	}

	scene.cameras.push_back(&cam);
	scene.activeCamera = 0;

#pragma endregion

	//shaders
	//Shader shader("Assets/vertex.vs", "Assets/fragment.fs");
	Shader lampShader("Assets/instanced/instanced.vs", "Assets/lamp.fs");
	Shader shader("Assets/instanced/instanced.vs", "Assets/fragment.fs");
	Shader boxShader("Assets/instanced/box.vs", "Assets/instanced/box.fs"); 
	Shader textShader("Assets/text.vs", "assets/text.fs");
	Shader outlineShader("Assets/outline.vs", "Assets/outline.fs");
	Shader bufferShader("Assets/buffer.vs", "Assets/buffer.fs");
	//Shader skyboxShader("Assets/skybox/skybox.vs", "Assets/skybox/sky.fs");
	//skyboxShader.use();
	//skyboxShader.set3Float("min", 0.047f, 0.016f, 0.239f);
	//skyboxShader.set3Float("max", 0.945f, 1.00f, 0.682f);


	//skybox
	//Cubemap skybox;
	//skybox.init();
	//skybox.loadTextures("resources/skybox");

	//models
	Lamp lamp(4);
	scene.registerModel(&lamp);

	scene.registerModel(&sphere);

	Box box;
	box.init();

	Cube cube(10);
	scene.registerModel(&cube);


#pragma region frame buffer object
	const GLuint BUFFER_WIDTH = 800, BUFFER_HEIGHT = 600;
	
	FramebufferObject fbo(BUFFER_WIDTH, BUFFER_HEIGHT, GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
	fbo.generate();
	fbo.bind();
	
	Texture bufferTex("bufferTex");
	bufferTex.bind();
	bufferTex.allocate(GL_RGBA, BUFFER_WIDTH, BUFFER_HEIGHT, GL_UNSIGNED_BYTE);
	Texture::setParams();


	fbo.attachTexture(GL_COLOR_ATTACHMENT0, bufferTex);
	fbo.allocateAndAttachRBO(GL_DEPTH_STENCIL_ATTACHMENT, GL_DEPTH24_STENCIL8);
	
	GLenum fboStatus = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (fboStatus != GL_FRAMEBUFFER_COMPLETE) {
		std::cout << "FBO incomplete: " << fboStatus << std::endl;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	Plane map;
	map.init(bufferTex);
	scene.registerModel(&map);

	scene.loadModels();

	scene.defaultFBO.bind();

#pragma endregion

	// LIGHTS
	DirLight dirLight = { glm::vec3(-0.2f, -1.0f, -0.3f), glm::vec4(0.1f,0.1f,0.1f,1.0f), 
		glm::vec4(0.4f,0.4f,0.4f,1.0f), glm::vec4(0.5f,0.5f,0.5f,1.0f) };
	scene.dirLight = &dirLight;


	glm::vec3 pointLightPositions[] = {
		glm::vec3(0.7f,  0.2f,  2.0f),
		glm::vec3(2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3(0.0f,  0.0f, -3.0f)
	};

	glm::vec4 ambient = glm::vec4(0.05f, 0.05f, 0.05f, 1.0f);
	glm::vec4 diffuse = glm::vec4(0.8f, 0.8f, 0.8f, 1.0f);
	glm::vec4 specular = glm::vec4(1.0f);
	float k0 = 1.0f;
	float k1 = 0.09f;
	float k2 = 0.032f;


	PointLight pointLights[4];

	for (unsigned int i = 0;i < 4;i++) {
		pointLights[i] = {
			pointLightPositions[i],
			k0,k1,k2,
			ambient,diffuse,specular
		};
		scene.generateInstance(lamp.id, glm::vec3(0.25f), 0.25f, pointLightPositions[i]);
		scene.pointLights.push_back(&pointLights[i]);
		State::activateIndex(&scene.activePointLights, i);
	}



	SpotLight spotLight = {
		cam.cameraPos, cam.cameraFront,
		glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(20.0f)),
		1.0f, 0.14f, 0.032f,
		glm::vec4(0.0f,0.0f,0.0f,1.0f), glm::vec4(1.0f), glm::vec4(1.0f)
	};

	scene.spotLights.push_back(&spotLight);
	scene.activeSpotLights = 1;
	State::activateIndex(&scene.activeSpotLights, 0);

	scene.generateInstance(cube.id, glm::vec3(20.0f, 0.1f, 20.0f), 100.0f, glm::vec3(0.0f, -3.0f, 0.0f));
	glm::vec3 cubePositions[] = {
		{ 1.0f, 3.0f, -5.0f },
		{ -7.25f, 2.1f, 1.5f },
		{ -15.0f, 2.55f, 9.0f },
		{ 4.0f, -3.5f, 5.0f },
		{ 2.8f, 1.9f, -6.2f },
		{ 3.5f, 6.3f, -1.0f },
		{ -3.4f, 10.9f, -5.5f },
		{ 10.0f, -2.0f, 13.2f },
		{ 2.1f, 7.9f, -8.3f },
	};
	for (unsigned int i = 0; i < 9; i++) {
		scene.generateInstance(cube.id, glm::vec3(0.5f), 1.0f, cubePositions[i]);
	}

	scene.generateInstance(map.id, glm::vec3(2.0f, 2.0f, 0.0f), 0.0f, glm::vec3(0.0f));


	scene.initInstances();

	scene.prepare(box);

	scene.variableLog["time"] = (double)0.0f;

	while (!scene.shouldClose())
	{

		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;

		scene.variableLog["time"] += deltaTime;
		scene.variableLog["fps"] = 1 / deltaTime;



		//Process Input
		processInput(deltaTime);

		/*
		 Render scene to the custom frame buffer
		*/

		fbo.activate();

		// Render New Color
		scene.update();

		//skyboxShader.use();
		//skyboxShader.setFloat("time", scene.variableLog["time"].val<float>());
		//skybox.render(skyboxShader, &scene);


		scene.renderShader(lampShader, false);
		scene.renderInstances(lamp.id, lampShader, deltaTime);

		std::stack<unsigned int> removeObjects;
		for (int i = 0; i < sphere.currentNoInstances;i++) {
			if (glm::length(cam.cameraPos - sphere.instances[i]->pos) > 250.0f) {
				scene.markForDeletion(sphere.instances[i]->instanceId);
			}
		}

		if (scene.variableLog["dispOutline"].val<bool>())
		{
			glStencilMask(0x00);
		}

		scene.renderShader(shader);
		if (sphere.currentNoInstances > 0)
		{
			scene.renderInstances(sphere.id, shader, deltaTime);

		}

		if (scene.variableLog["dispOutline"].val<bool>())
		{
			glStencilFunc(GL_ALWAYS, 1, 0XFF);
			glStencilMask(0xFF); // write to buffer
			scene.renderInstances(cube.id, shader, deltaTime);

			glStencilFunc(GL_NOTEQUAL, 1, 0xFF); //render fragments if diffirent than what is stored
			glStencilMask(0x00); // disable writing
			glDisable(GL_DEPTH_TEST);

			scene.renderShader(outlineShader, false);
			scene.renderInstances(cube.id, outlineShader, deltaTime);

			//reset stencil buffer
			glStencilFunc(GL_ALWAYS, 1, 0xFF); //Every  fragment  is written to buffer
			glStencilMask(0xFF); // write always
			glEnable(GL_DEPTH_TEST);

		}
		else {
			scene.renderInstances(cube.id, shader, deltaTime);
		}

		//scene.renderShader(boxShader,false);
		//box.render(boxShader);




		//scene.renderText("comic", textShader, "Hello World!", 50.0f, 50.0f, glm::vec2(1.0f), glm::vec3(0.5f,0.6f,1.0f));

		//scene.renderText("comic", textShader, "Time: " + scene.variableLog["time"].dump(), 50.0f, 550.0f, glm::vec2(1.0f), glm::vec3(0.0f));
		//scene.renderText("comic", textShader, "Fps: " + scene.variableLog["fps"].dump(), 50.0f, 550.0f - 40.0f , glm::vec2(1.0f), glm::vec3(0.0f));


		scene.defaultFBO.activate();

		glDisable(GL_DEPTH_TEST);

		scene.renderShader(bufferShader, false);
		scene.renderInstances(map.id, bufferShader, deltaTime);

		glEnable(GL_DEPTH_TEST);

		scene.newFrame(box);
		scene.clearDeadInstances();
	}
	
	//skybox.cleanup();
	fbo.cleanup();
	scene.cleanup();
	return 0;
}

void launchItem() {
	RigidBody* rb = scene.generateInstance(sphere.id, glm::vec3(0.1f), 1.0f, cam.cameraPos);
	if (rb) {
		rb->transferEnergy(50.0f, cam.cameraFront);
		rb->applyAcceleration(Environment::gravitationalAcceleration);
	}
}

void processInput(double dt)
{
	scene.processInput(dt);

	if (State::isIndexActive(&scene.activeSpotLights, 0)) {
		scene.spotLights[0]->position = scene.getActiveCamera()->cameraPos;
		scene.spotLights[0]->direction = scene.getActiveCamera()->cameraFront;
	}

	if (Keyboard::key(GLFW_KEY_ESCAPE))
	{
		scene.setShouldClose(true);
	}

	if (Keyboard::keyWentDown(GLFW_KEY_L)) {
		State::toggleIndex(&scene.activeSpotLights, 0);
	}

	if (Keyboard::keyWentDown(GLFW_KEY_F)) {
		launchItem();
	}

	if (Keyboard::keyWentDown(GLFW_KEY_P))
	{
		std::cout << scene.variableLog["time"].val<double>() << std::endl;
	}

	for (int i = 0; i < 4;i++) {
		if (Keyboard::keyWentDown(GLFW_KEY_1 + i)) {
			State::toggleIndex(&scene.activePointLights, i);
		}
	}

	

}

