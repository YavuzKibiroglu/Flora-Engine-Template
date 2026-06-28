#include <iostream>


#include<glm/gtc/matrix_transform.hpp>


#include<stb/stb_image.h>

#include<string>
#include<stack>

#include "io/Joystick.h"

#include "Scene.h"

#include "graphics/Texture.h"
#include "graphics/Model.h"
#include "graphics/models/Box.hpp"

#include "graphics/models/Cube.hpp"
#include "graphics/models/Lamp.hpp"
#include "graphics/models/Sphere.hpp"


#include "physics/environment.h"

#include "algorithms/States.hpp"

Scene scene;


void processInput(double dt);


unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;


Camera cam;




float deltaTime = 0.0f;
float lastFrame = 0.0f;

SphereArray launchObjects;


Model trollModel(BoundTypes::AABB,glm::vec3(0.0f),glm::vec3(0.05f),false);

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

	Shader ourShader("Assets/vertex.vs", "Assets/fragment.fs");
	Shader lampShader("Assets/instanced/instanced.vs", "Assets/lamp.fs");
	Shader launchShader("Assets/instanced/instanced.vs", "Assets/fragment.fs");
	Shader boxShader("Assets/instanced/box.vs", "Assets/instanced/box.fs"); 

	launchObjects.init();

	Box box;
	box.init();

	trollModel.loadModel("resources/models/lotr_troll/scene.gltf");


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

	/*Lamp lamps[4];
	for (unsigned int i = 0; i < 4; i++) {
		lamps[i] = Lamp(glm::vec3(1.0f),
			ambient,diffuse,specular,
			k0,k1,k2,
			pointLightPositions[i], glm::vec3(0.25f));
		lamps[i].init();
	}*/

	PointLight pointLights[4];

	LampArray lamps;
	lamps.init();
	for (unsigned int i = 0;i < 4;i++) {
		pointLights[i] = {
			pointLightPositions[i],
			k0,k1,k2,
			ambient,diffuse,specular
		};

		lamps.lightInstances.push_back(pointLights[i]);
		scene.pointLights.push_back(&pointLights[i]);
		State::activate(&scene.activePointLights, i);
	}



	SpotLight spotLight = {
		cam.cameraPos, cam.cameraFront,
		glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(20.0f)),
		1.0f, 0.07f, 0.032f,
		glm::vec4(0.0f,0.0f,0.0f,1.0f), glm::vec4(1.0f), glm::vec4(1.0f)
	};

	scene.spotLights.push_back(&spotLight);
	scene.activeSpotLights = 1;

	while (!scene.shouldClose())
	{
		box.positions.clear();
		box.sizes.clear();

		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;


		//Process Input
		processInput(deltaTime);

		//Render New Color
		scene.update();

		scene.render(ourShader);
		trollModel.render(ourShader, deltaTime,&box);

		std::stack<int> removedObjects;
		for (int i = 0; i < launchObjects.instances.size();i++) {
			if (glm::length(scene.getActiveCamera()->cameraPos - launchObjects.instances[i].pos) > 20.0f) {
				removedObjects.push(i);
				continue;
			}
		}

		for (int i = 0; i < removedObjects.size();i++) {
			launchObjects.instances.erase(launchObjects.instances.begin() + removedObjects.top());
			removedObjects.pop();
		}

		// use the instanced shader for instanced models
		if (launchObjects.instances.size() > 0) {
			scene.render(launchShader);
			launchObjects.render(launchShader, deltaTime,&box);
		}

		scene.render(lampShader, false);
		lamps.render(lampShader, deltaTime,&box);

		if (box.positions.size() > 0) {
			scene.render(boxShader, false);
			box.render(boxShader);
		}


		scene.newFrame();
	}
	

	launchObjects.cleanup();
	lamps.cleanup();
	box.cleanup();

	scene.cleanup();
	return 0;
}

void launchItem() {
	RigidBody rb(1.0f, scene.getActiveCamera()->cameraPos);
	rb.transferEnergy(100.0f, scene.getActiveCamera()->cameraFront);
	rb.applyAcceleration(Environment::gravitationalAcceleration);
	launchObjects.instances.push_back(rb);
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

	for (int i = 0; i < 4;i++) {
		if (Keyboard::keyWentDown(GLFW_KEY_1 + i)) {
			State::toggleIndex(&scene.activePointLights, i);
		}
	}
	

}

