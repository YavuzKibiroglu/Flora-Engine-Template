#include "Scene.h"

unsigned int Scene::scrHeight = 0;
unsigned int Scene::scrWidth = 0;

std::string Scene::generateId() {
	for (int i = currentId.length() - 1; i >= 0; i--) {
		if ((int)currentId[i] != (int)'z') {
			currentId[i] = (char)(((int)currentId[i]) + 1);
			break;
		}
		else {
			currentId[i] = 'a';
		}
	}
	return currentId;
}

void Scene::frameBufferSizeCallBack(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
	Scene::scrWidth = width;
	Scene::scrHeight = height;
}

Scene::Scene() : currentId("aaaaaaaa") {}

Scene::Scene(int glfwVersionMajor, int glfwVersionMinor, const char* title, unsigned int scrWidth, unsigned int scrHeight)
	:glfwVersionMajor(glfwVersionMajor), glfwVersionMinor(glfwVersionMinor), title(title), activeCamera(-1),activePointLights(0),activeSpotLights(0),currentId("aaaaaaaa")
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
		double dx = Mouse::getDX(), dy = Mouse::getDY();
		if (dx != 0 || dy != 0)
		{
			cameras[activeCamera]->updateCameraDirection(dx,dy);
		}

		//camera zoom
		double scrollDy = Mouse::getScrollDY();
		if (scrollDy != 0)
		{
			cameras[activeCamera]->updateCameraZoom(Mouse::getScrollDY());
		}
		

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

void Scene::renderShader(Shader shader, bool applyLighting)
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
			if (State::isIndexActive<unsigned int>(&activePointLights, i)) { // is bitwise really performant way to do it?
				pointLights[i]->render(noActiveLights,shader); //check lamb is active, if it is render it
				noActiveLights++;
			}
		}
		shader.setInt("noPointLights", noActiveLights);

		//spot light
		noLights = spotLights.size();
		noActiveLights = 0;
		for (unsigned int i = 0; i < noLights;i++) {
			if (State::isIndexActive(&activeSpotLights, i)) {
				spotLights[i]->render(noActiveLights, shader);
				noActiveLights++;
			}
		}
		shader.setInt("noSpotLights", noActiveLights);

		//dir light
		dirLight->render(shader);


	}
}

void Scene::renderInstances(std::string modelId, Shader shader, float dt)
{
	models[modelId]->render(shader, dt, this);
}

void Scene::cleanup()
{
	for (auto& pair : models) {
		pair.second->cleanup();
	}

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

void Scene::registerModel(Model* model)
{
	models[model->id] = model;
}

std::string Scene::generateInstance(std::string modelId, glm::vec3 size, float mass, glm::vec3 pos)
{
	unsigned int idx = models[modelId]->generateInstance(size, mass, pos); // currentinstances yerine hep 0 dönderiyor (en azından sphere için)
	if (idx != 1) {
		std::string id = generateId();
		models[modelId]->instances[idx].instanceId = id;
		instances[id] = { modelId,idx }; //burda bir hata var
		return id;
	}

	return "";
}

void Scene::initInstances()
{
	for (auto& pair : models) {
		pair.second->initInstances();
	}
}

void Scene::loadModels()
{
	for (auto& pair : models) {
		pair.second->init();
	}
}

void Scene::removeInstance(std::string instanceId)
{
	//remove locations
	std::string targetModel = instances[instanceId].first;
	unsigned int targetIdx = instances[instanceId].second;

	models[targetModel]->removeInstance(targetIdx);

	instances.erase(instanceId);
}
