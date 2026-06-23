#include "Scene.h"

unsigned int Scene::scrHeight = 0;
unsigned int Scene::scrWidth = 0;

void Scene::frameBufferSizeCallBack(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
	Scene::scrWidth = width;
	Scene::scrHeight = height;
}

Scene::Scene(){}

Scene::Scene(int glfwVersionMajor, int glfwVersionMinor, const char* title, unsigned int scrWidth, unsigned int scrHeight)
	:glfwVersionMajor(glfwVersionMajor), glfwVersionMinor(glfwVersionMinor), title(title), activeCamera(-1),activePointLights(0),activeSpotLights(0)
{
	Scene::scrWidth = scrWidth;
	Scene::scrHeight = scrHeight;

	setWindowColor(0.1f, 0.15f, 0.15f, 1.0f);
}


bool Scene::init()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, glfwVersionMajor);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, glfwVersionMinor);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	window = glfwCreateWindow(scrWidth, scrHeight, title, NULL, NULL);
	if (window == NULL) {
		return false;
	}
	glfwMakeContextCurrent(window);

	//set glad
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return false;
	}

	//setup screen
	glViewport(0, 0, scrWidth, scrHeight);

	/*
	callbacks
	*/

	// frame size
	glfwSetFramebufferSizeCallback(window,frameBufferSizeCallBack);

	//key pressed
	glfwSetKeyCallback(window, Keyboard::keyCallBack);
	// cursor moved
	glfwSetCursorPosCallback(window, Mouse::cursorPosCallback);
	//mouse btn pressed
	glfwSetMouseButtonCallback(window, Mouse::mouseButtonCallback);
	//mouse scroll
	glfwSetScrollCallback(window, Mouse::mouseWheelCallback);

	/*
	rendering params
	*/

	glEnable(GL_DEPTH_TEST);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	return true;

}

void Scene::processInput(float dt)
{
	if (activeCamera != -1 && activeCamera < cameras.size()) {
		// there is active camera

		//camera dir
		cameras[activeCamera]->updateCameraDirection(Mouse::getDX(), Mouse::getDY());

		//camera zoom
		cameras[activeCamera]->updateCameraZoom(Mouse::getScrollDY());
		

		//camera pos
		if (Keyboard::key(GLFW_KEY_W)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::FORWARD, dt);
		}

		if (Keyboard::key(GLFW_KEY_S)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::BACKWARD, dt);
		}

		if (Keyboard::key(GLFW_KEY_A)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::LEFT, dt);
		}

		if (Keyboard::key(GLFW_KEY_D)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::RIGHT, dt);
		}

		if (Keyboard::key(GLFW_KEY_SPACE)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::UP, dt);
		}

		if (Keyboard::key(GLFW_KEY_LEFT_SHIFT)) {
			cameras[activeCamera]->updateCameraPos(CameraDirection::DOWN, dt);
		}

		//matrice set
		view = cameras[activeCamera]->getViewMatrix();
		projection = glm::perspective(glm::radians(cameras[activeCamera]->getZoom()), (float)scrWidth / (float)scrHeight, 0.1f, 100.0f);

		cameraPos = cameras[activeCamera]->cameraPos;

	}
}

void Scene::update()
{
	glClearColor(bg[0], bg[1], bg[2], bg[3]);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Scene::newFrame()
{
	glfwSwapBuffers(window);
	glfwPollEvents();
}

void Scene::render(Shader shader, bool applyLighting)
{
	shader.use();

	shader.SetMat4("view", view);
	shader.SetMat4("projection", projection);
	shader.set3Float("viewPos", cameraPos);

	if (applyLighting)
	{
		unsigned int noLights = pointLights.size();
		unsigned int noActiveLights = 0;

		//point Light
		for (unsigned int i = 0; i < noLights; i++) {
			if (State::isActive<unsigned int>(&activePointLights, i)) { // is bitwise really performant way to do it?
				pointLights[i]->render(noActiveLights,shader); //check lamb is active, if it is render it
				noActiveLights++;
			}
		}
		shader.setInt("noPointLights", noActiveLights);

		//spot light
		noLights = spotLights.size();
		noActiveLights = 0;
		for (unsigned int i = 0; i < noLights;i++) {
			if (State::isActive(&activeSpotLights, i)) {
				spotLights[i]->render(noActiveLights, shader);
				noActiveLights++;
			}
		}
		shader.setInt("noSpotLights", noActiveLights);

		//dir light
		dirLight->render(shader);


	}
}

void Scene::cleanup()
{
	glfwTerminate();
}

bool Scene::shouldClose()
{
	return glfwWindowShouldClose(window);
}

Camera* Scene::getActiveCamera()
{
	return (activeCamera < cameras.size() && activeCamera >= 0) ? cameras[activeCamera] : nullptr;
}

void Scene::setShouldClose(bool shouldClose)
{
	glfwSetWindowShouldClose(window, shouldClose);
}

void Scene::setWindowColor(float r, float g, float b, float a)
{
	bg[0] = r;
	bg[1] = g;
	bg[2] = b;
	bg[3] = a;
}
