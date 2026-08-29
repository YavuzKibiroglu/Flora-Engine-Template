#ifndef WINDOW_PC
#define WINDOW_PC

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "../../Flora_Core/src/PAL/Window/FloraWindow.h"

class Window_PC : public FloraWindow {
public:

	GLFWwindow* window;

	Window_PC(unsigned int width, unsigned int height) {
		FloraWindow::scrWidth = width;
		FloraWindow::scrHeight = height;
		window = nullptr;
	}

	~Window_PC() override = default;


	static void frameBufferSizeCallback(GLFWwindow* window,int width,int height) {
		glViewport(0, 0, width, height);
		scrWidth = width;
		scrHeight = height;

	}


bool Initialize() override {
		glfwInit();

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

		window = glfwCreateWindow(scrWidth, scrHeight, "Flora Engine", NULL, NULL);
		glfwMakeContextCurrent(window);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			std::cout << "Failed to initialize GLAD" << std::endl;
			return false;
		}

		glViewport(0, 0, scrWidth, scrHeight);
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

bool shouldCloseWindow() override {
		return glfwWindowShouldClose(window);
}

void setShouldCloseWindow(bool shouldClose) override {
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
