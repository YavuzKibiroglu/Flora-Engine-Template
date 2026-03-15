#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<Shader/Shader.h>

#include<fstream>
#include<sstream>
#include<streambuf>
#include<string>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);


const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;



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

	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Yavuz Selim Kibiroglu", NULL, NULL);


	//Window Couldnt Created
	if (window == NULL)
	{
		std::cout << "Not Working Try Again :)" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed To Initialize GLAD" << std::endl;
		glfwTerminate();
		return -1;
	}


	Shader ourShader("Assets/Vertex_Core.glsl", "Assets/Fragment_Core.glsl");

	Shader yellowShader("Assets/Vertex_Core.glsl", "Assets/Fragment_Core_Yellow.glsl");


		
	float vertices[] = {
		
		0.0f,  0.0f, 0.0f,
		 -0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f, 
		0.5f,0.5f,0.0f
		

	};

	float triangle_1[] = {
		//Positions			//Colors
		-0.5f,0.5f,0.0f,   1.0f,0.0f,0.0f,
		-0.5f,0.0f,0.0f,	0.0f,1.0f,0.0f,
		0.0f,0.0f,0.0f,		0.0f,0.0f,1.0f
	};

	float triangle_2[] = {

		0.0f,0.5f,0.0f,
		0.0f,0.0f,0.0f,
		0.5f,0.0f,0.0f
	};
	
	unsigned int indices[] = {
		0,1,2,
		0,3,4
	};

	unsigned int VAOs[2], VBOs[2],EBO;
	
	glGenVertexArrays(2,VAOs);
	glGenBuffers(2, VBOs);
	glGenBuffers(1, &EBO);



	glBindVertexArray(VAOs[0]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_1), triangle_1, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(VAOs[1]);
	glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_2), triangle_2, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


	//glBindBuffer(GL_ARRAY_BUFFER, 0);

	//glBindVertexArray(0);




	glViewport(0,0 ,SCR_WIDTH, SCR_HEIGHT);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	//glPolygonMode(GL_FRONT, GL_LINE);


	glm::mat4 trans = glm::mat4(1.0f);

	while (!glfwWindowShouldClose(window))
	{
		//Process Input
		processInput(window);



		//Render New Color
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		trans = glm::rotate(trans, glm::radians( 0.01f), glm::vec3(0.0f, 0.0f, 1.0f));
		

		ourShader.use();

		ourShader.SetMat4("transform", trans);

		//Change blue color over time
		/*
		float timeValue = glfwGetTime();
		float blueValue = (sin(timeValue) / 2.0f) + 0.5f;
		int fragmentColorLocation = glGetUniformLocation(shaderProgram, "uniformColor");
		glUniform4f(fragmentColorLocation, 0.0f, 0.0f, blueValue, 1.0f);
		*/

		//draw triangle
		glBindVertexArray(VAOs[0]);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		yellowShader.use();
		yellowShader.SetMat4("transform", trans);

		glBindVertexArray(VAOs[1]);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);



		//Send New Frame To Window
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(2, VAOs);
	glDeleteBuffers(2, VBOs);
	glDeleteBuffers(1, &EBO);
	//glDeleteProgram(shaderProgram);

	glfwTerminate();

	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
}

