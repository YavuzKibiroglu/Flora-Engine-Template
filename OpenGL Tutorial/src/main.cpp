#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>


#include<stb/stb_image.h>

#include<string>
#include<stack>

#include "io/Keyboard.h"
#include "io/Mouse.h"
#include "io/Joystick.h"
#include "io/Camera.h"
#include "io/Screen.h"

#include "graphics/Shader.hpp"
#include "graphics/Texture.h"
#include "graphics/Light.h"
#include "graphics/Model.h"
#include "graphics/models/Box.hpp"

#include "graphics/models/Cube.hpp"
#include "graphics/models/Lamp.hpp"
#include "graphics/models/Sphere.hpp"


#include "physics/environment.h"


void processInput(double dt);


unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;

Screen screen;

Camera cameras[2]{
	Camera(glm::vec3(-1.5f,1.0f,0.0f)),
	Camera(glm::vec3(3.0f,0.0f,6.0f))
};

int activeCam = 0;

Camera* Camera::defaultCamera = &cameras[0];



float deltaTime = 0.0f;
float lastFrame = 0.0f;

SphereArray launchObjects;


Model trollModel(BoundTypes::AABB,glm::vec3(0.0f),glm::vec3(0.05f),false);

float mixValue = 0.2f;

Joystick mainJ(0);


int main()
{
	std::cout <<"Hello World" << std::endl;


	glfwInit();


	//openGL Version 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	if (!screen.init())
	{
		std::cout << "Not Working Try Again :)" << std::endl;
		glfwTerminate();
		return -1;
	}

	

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed To Initialize GLAD" << std::endl;
		glfwTerminate();
		return -1;
	}




	screen.setParameters();
	glEnable(GL_COLOR_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);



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

	LampArray lamps;
	lamps.init();
	for (unsigned int i = 0;i < 4;i++) {
		lamps.lightInstances.push_back({
			pointLightPositions[i],
			k0,k1,k2,
			ambient,diffuse,specular
			});
	}



	SpotLight spotLight = {
		cameras[activeCam].cameraPos, cameras[activeCam].cameraFront,
		glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(20.0f)),
		1.0f, 0.07f, 0.032f,
		glm::vec4(0.0f,0.0f,0.0f,1.0f), glm::vec4(1.0f), glm::vec4(1.0f)
	};

	mainJ.update();


	while (!screen.shouldClose())
	{
		box.offsets.clear();
		box.sizes.clear();

		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;


		//Process Input
		processInput(deltaTime);

		//Render New Color
		screen.update();

		ourShader.use();

		launchShader.use();
		launchShader.set3Float("viewPos", cameras[activeCam].cameraPos);

		ourShader.use();
		ourShader.set3Float("viewPos", cameras[activeCam].cameraPos);

		
		dirLight.direction = glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(0.02f), glm::vec3(1.0f, 0.0f, 0.0f)) 
			* glm::vec4(dirLight.direction,1.0f));
		launchShader.use();
		dirLight.render(launchShader);

		ourShader.use();
		dirLight.render(ourShader);
		



		//lamp.pointLight.render(ourShader);
		for (int i = 0; i < 4; i++)
		{
			launchShader.use();
			lamps.lightInstances[i].render(i, launchShader);

			ourShader.use();
			lamps.lightInstances[i].render(i, ourShader);
		}
		launchShader.use();
		launchShader.setInt("noPointLights", 4);

		ourShader.use();
		ourShader.setInt("noPointLights", 4);

		spotLight.position = cameras[activeCam].cameraPos;
		spotLight.direction = cameras[activeCam].cameraFront;

		launchShader.use();
		spotLight.render(0,launchShader);

		ourShader.use();
		spotLight.render(0,ourShader);

		launchShader.use();
		launchShader.setInt("noSpotLights", 1);

		ourShader.use();
		ourShader.setInt("noSpotLights", 1);

		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		view = cameras[activeCam].getViewMatrix();
		projection = glm::perspective(glm::radians(cameras[activeCam].getZoom()), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

		launchShader.use();
		launchShader.SetMat4("view", view);
		launchShader.SetMat4("projection", projection);

		ourShader.use();
		ourShader.SetMat4("view", view);
		ourShader.SetMat4("projection", projection);

		trollModel.render(ourShader, deltaTime,&box);

		std::stack<int> removedObjects;
		for (int i = 0; i < launchObjects.instances.size();i++) {
			if (glm::length(Camera::defaultCamera->cameraPos - launchObjects.instances[i].pos) > 20.0f) {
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
			launchShader.use();
			launchShader.SetMat4("view", view);
			launchShader.SetMat4("projection", projection);
			launchObjects.render(launchShader, deltaTime,&box);
		}

		lampShader.use();
		lampShader.SetMat4("view", view);
		lampShader.SetMat4("projection", projection);
		
		lamps.render(lampShader, deltaTime,&box);

		if (box.offsets.size() > 0) {
			boxShader.use();
			boxShader.SetMat4("view", view);;
			boxShader.SetMat4("projection", projection);
			box.render(boxShader);
		}


		screen.newFrame();
	}
	

	launchObjects.cleanup();
	
	lamps.cleanup();
	box.cleanup();

	glfwTerminate();


	return 0;
}

void launchItem() {
	RigidBody rb(1.0f, Camera::defaultCamera->cameraPos);
	rb.transferEnergy(100.0f, Camera::defaultCamera->cameraFront);
	rb.applyAcceleration(Environment::gravitationalAcceleration);
	launchObjects.instances.push_back(rb);
}

void processInput(double dt)
{
	if (Keyboard::key(GLFW_KEY_ESCAPE))
	{
		screen.SetShouldClose(true);
	}

	if (Keyboard::key(GLFW_KEY_UP))
	{
		mixValue += 0.001f;
		if (mixValue >= 1.0f)
			mixValue = 1.0f;
	}
	if (Keyboard::key(GLFW_KEY_DOWN))
	{
		mixValue -= 0.001f;
		if (mixValue <= 0.0f)
			mixValue = 0.0f;
	}

	if (Keyboard::keyWentDown(GLFW_KEY_TAB))
	{
		activeCam = activeCam == 0 ? 1 : 0;
	}

	if (Keyboard::key(GLFW_KEY_W)) {
		cameras[activeCam].updateCameraPos(CameraDirection::FORWARD, dt);
	}

	if (Keyboard::key(GLFW_KEY_S)) {
		cameras[activeCam].updateCameraPos(CameraDirection::BACKWARD, dt);
	}

	if (Keyboard::key(GLFW_KEY_A)) {
		cameras[activeCam].updateCameraPos(CameraDirection::LEFT, dt);
	}

	if (Keyboard::key(GLFW_KEY_D)) {
		cameras[activeCam].updateCameraPos(CameraDirection::RIGHT, dt);
	}

	if (Keyboard::key(GLFW_KEY_SPACE)) {
		cameras[activeCam].updateCameraPos(CameraDirection::UP, dt);
	}

	if (Keyboard::key(GLFW_KEY_LEFT_SHIFT)) {
		cameras[activeCam].updateCameraPos(CameraDirection::DOWN, dt);
	}

	if (Keyboard::keyWentDown(GLFW_KEY_F)) {
		launchItem();
	}
	

	double dx = Mouse::getDX();
	double dy = Mouse::getDY();

	if (dx != 0 || dy != 0)
	{
		cameras[activeCam].updateCameraDirection(dx, dy);
	}

	double scrollDy = Mouse::getScrollDY();
	if (scrollDy != 0)
	{
		cameras[activeCam].updateCameraZoom(scrollDy);
	}

}

