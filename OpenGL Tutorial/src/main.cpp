#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>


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

#include "graphics/Shader.h"
#include "graphics/Texture.h"



void framebuffer_size_callback(GLFWwindow* window, int width, int height);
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

glm::mat4 transform = glm::mat4(1.0f);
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
	glEnable(GL_DEPTH_TEST);


	float vertices[] = {

	//Position            TexCoords
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f, 1.0f
	};

	
#pragma region buffers

	unsigned int VAOs[2], VBOs[2];
	
	glGenVertexArrays(2,VAOs);
	glGenBuffers(2, VBOs);



	glBindVertexArray(VAOs[0]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Texture coordinate
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);




#pragma endregion

#pragma region textures

	Texture texture1("resources/textures/container.jpg", "texture1");
	texture1.load(true);

	Texture texture2("resources/textures/awesomeface.png", "texture2");
	texture2.load(true);


#pragma endregion

	Shader ourShader("Assets/object.vs", "Assets/object.fs");

	ourShader.use();
	ourShader.setInt("texture1", texture1.id);
	ourShader.setInt("texture2", texture2.id);

	mainJ.update();


	while (!screen.shouldClose())
	{
		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;



		//Process Input
		processInput(deltaTime);

		ourShader.setFloat("visiblty", mixValue);

		//Render New Color
		screen.update();


		texture1.bind();
		texture2.bind();

		//Create transformation for screen
		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		model = glm::rotate(model, (float)glfwGetTime() * glm::radians(-55.0f), glm::vec3(0.5f));
		view = cameras[activeCam].getViewMatrix();
		projection = glm::perspective(glm::radians(cameras[activeCam].getZoom()), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

		//shader
		ourShader.use();

		ourShader.SetMat4("model", model);
		ourShader.SetMat4("view", view);
		ourShader.SetMat4("projection", projection);
		ourShader.setFloat("visiblty", mixValue);


		//draw triangle
		glBindVertexArray(VAOs[0]);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		texture2.bind();

		//Send New Frame To Window
		screen.newFrame();
	}

	glDeleteVertexArrays(2, VAOs);
	glDeleteBuffers(2, VBOs);
	//glDeleteProgram(shaderProgram);

	glfwTerminate();

	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
	SCR_WIDTH = width;
	SCR_HEIGHT = height;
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

