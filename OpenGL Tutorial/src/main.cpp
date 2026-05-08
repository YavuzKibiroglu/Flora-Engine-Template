#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>


#include<stb/stb_image.h>

#include<fstream>
#include<sstream>
#include<streambuf>
#include<string>

#include "io/Keyboard.h"
#include "io/Mouse.h"
#include "io/Joystick.h"
#include "io/Camera.h"
#include "io/Screen.h"

#include "graphics/Shader.hpp"
#include "graphics/Texture.h"
#include "graphics/Light.h"

#include "graphics/models/Cube.hpp"
#include "graphics/models/Lamb.hpp"



void processInput(double dt);


unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;

Screen screen;

Camera cameras[2]{
	Camera(glm::vec3(0.0f,0.0f,3.0f)),
	Camera(glm::vec3(3.0f,0.0f,6.0f))
};

Camera Camera::defaultCamera = cameras[0];

int activeCam = 0;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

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

	Shader ourShader("Assets/object.vs", "Assets/object.fs");
	Shader lampShader("Assets/object.vs", "Assets/lamp.fs");

	glm::vec3 cubePositions[] = {
		glm::vec3(0.0f,  0.0f,  0.0f),
		glm::vec3(2.0f,  5.0f, -15.0f),
		glm::vec3(-1.5f, -2.2f, -2.5f),
		glm::vec3(-3.8f, -2.0f, -12.3f),
		glm::vec3(2.4f, -0.4f, -3.5f),
		glm::vec3(-1.7f,  3.0f, -7.5f),
		glm::vec3(1.3f, -2.0f, -2.5f),
		glm::vec3(1.5f,  2.0f, -2.5f),
		glm::vec3(1.5f,  0.2f, -1.5f),
		glm::vec3(-1.3f,  1.0f, -1.5f)
	};

	Cube cubes[10];
	for (unsigned int i = 0; i < 10; i++) {
		cubes[i] = Cube(Material::gold,cubePositions[i], glm::vec3(1.0f));
		cubes[i].init();
	}

	// LIGHTS
	DirLight dirLight = { glm::vec3(-0.2f, -1.0f, -0.3f), glm::vec3(0.1f), glm::vec3(0.4f), glm::vec3(0.5f) };

	glm::vec3 pointLightPositions[] = {
		glm::vec3(0.7f,  0.2f,  2.0f),
		glm::vec3(2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3(0.0f,  0.0f, -3.0f)
	};
	Lamp lamps[4];
	for (unsigned int i = 0; i < 4; i++) {
		lamps[i] = Lamp(glm::vec3(1.0f),
			glm::vec3(0.05f), glm::vec3(0.8f), glm::vec3(1.0f),
			1.0f, 0.07f, 0.032f,
			pointLightPositions[i], glm::vec3(0.25f));
		lamps[i].init();
	}

	SpotLight spotLight = {
		cameras[activeCam].cameraPos, cameras[activeCam].cameraFront,
		glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(20.0f)),
		1.0f, 0.07f, 0.032f,
		glm::vec3(0.0f), glm::vec3(1.0f), glm::vec3(1.0f)
	};

	mainJ.update();


	while (!screen.shouldClose())
	{
		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;



		//Process Input
		processInput(deltaTime);

		//Render New Color
		screen.update();

		ourShader.use();
		ourShader.set3Float("viewPos", cameras[activeCam].cameraPos);

		/*
		dirLight.direction = glm::vec3(glm::rotate(glm::mat4(1.0f), glm::radians(0.02f), glm::vec3(1.0f, 0.0f, 0.0f)) 
			* glm::vec4(dirLight.direction,1.0f));
		dirLight.render(ourShader);
		*/



		//lamp.pointLight.render(ourShader);

		for (int i = 0; i < 4; i++)
		{
			lamps[i].pointLight.render(i,ourShader);
		}
		ourShader.setInt("noPointLights", 4);

		spotLight.position = cameras[activeCam].cameraPos;
		spotLight.direction = cameras[activeCam].cameraFront;
		spotLight.render(0,ourShader);
		ourShader.setInt("noSpotLights", 1);

		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		view = cameras[activeCam].getViewMatrix();
		projection = glm::perspective(glm::radians(cameras[activeCam].getZoom()), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

		ourShader.SetMat4("view", view);
		ourShader.SetMat4("projection", projection);

		for (int i = 0; i < 10; i++)
		{
			cubes[i].render(ourShader);
		}

		lampShader.use();
		lampShader.SetMat4("view", view);
		lampShader.SetMat4("projection", projection);
		
		for (int i = 0; i < 4; i++)
		{
			lamps[i].render(lampShader);
		}

		screen.newFrame();
	}

	for (int i = 0; i < 10; i++)
	{
		cubes[i].cleanup();
	}
	
	for (int i = 0; i < 4; i++)
	{
		lamps[i].cleanup();
	}

	glfwTerminate();

	return 0;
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

