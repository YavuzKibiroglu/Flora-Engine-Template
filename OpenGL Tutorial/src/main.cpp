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

	Cube cube(Material::emerald,glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.75f));
	cube.init();

	Lamp lamp(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(-1.0f, -0.5f, -0.5f), glm::vec3(0.25f));
	lamp.init();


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
		ourShader.set3Float("light.position", lamp.pos);
		ourShader.set3Float("viewPos", cameras[activeCam].cameraPos);

		ourShader.set3Float("light.ambient", lamp.ambient);
		ourShader.set3Float("light.diffuse", lamp.diffuse);
		ourShader.set3Float("light.specular", lamp.specular);

		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		view = cameras[activeCam].getViewMatrix();
		projection = glm::perspective(glm::radians(cameras[activeCam].getZoom()), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

		ourShader.SetMat4("view", view);
		ourShader.SetMat4("projection", projection);

		cube.render(ourShader);

		lampShader.use();
		lampShader.SetMat4("view", view);
		lampShader.SetMat4("projection", projection);
		lamp.render(lampShader);

		screen.newFrame();
	}

	cube.cleanup();
	lamp.cleanup();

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

