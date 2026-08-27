#ifndef WINDOW_PC
#define WINDOW_PC

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include "../../Flora_Core/src/PAL/FloraWindow.h"

class Window_PC : public FloraWindow {
public:

	Window_PC();
	~Window_PC() override;

	GLFWwindow* window;

	static void frameBufferSizeCallback(GLFWwindow* window,int width,int height) {
		glViewport(0, 0, width, height);
		FloraWindow::scrWidth = width;
		FloraWindow::scrHeight = height;
	}


	bool Initialize(unsigned int width, unsigned int height) override {
		glfwInit();

		glfwWindowHint(GLFW_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

		window = glfwCreateWindow(width, height, "Flora Engine", NULL, NULL);
		glfwMakeContextCurrent(window);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			std::cout << "Failed to initialize GLAD" << std::endl;
			return false;
		}

		glViewport(0, 0, width, height);
		glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

		// depth testing
		glEnable(GL_DEPTH_TEST);

		//Text Rendering
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		//stencil testing
		glEnable(GL_STENCIL_TEST);
		glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	}

	void update() override {
		glClearColor(bg[0], bg[1], bg[2], bg[3]);
		glfwSwapBuffers(window);
	}

	void cleanup() override {
		glfwTerminate();
	}

	bool shouldClose() override {
		return glfwWindowShouldClose(window);
	}

	void setShouldClose(bool shouldClose) override {
		glfwSetWindowShouldClose(window, shouldClose);
	}

	void setWindowColor(float r, float g, float b, float a) {
		bg[0] = r;
		bg[1] = g;
		bg[2] = b;
		bg[3] = a;
	}

};


#endif // !WINDOW_PC
