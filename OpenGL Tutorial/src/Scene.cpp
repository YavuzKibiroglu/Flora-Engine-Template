#include "Scene.h"

#define MAX_POINT_LIGHTS 10
#define MAX_SPOT_LIGHTS 2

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

Scene::Scene() : currentId("aaaaaaaa"),lightUBO(0) {}

Scene::Scene(int glfwVersionMajor, int glfwVersionMinor, const char* title, unsigned int scrWidth, unsigned int scrHeight)
	:glfwVersionMajor(glfwVersionMajor), glfwVersionMinor(glfwVersionMinor), title(title), activeCamera(-1), activePointLights(0), activeSpotLights(0), currentId("aaaaaaaa"), lightUBO(0)
{
	Scene::scrWidth = scrWidth;
	Scene::scrHeight = scrHeight;

	defaultFBO = FramebufferObject(scrWidth, scrHeight, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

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

	//depth testing
	glEnable(GL_DEPTH_TEST);

	//Text Rendering
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// stencil testing
	glEnable(GL_STENCIL_TEST);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);


	//init octree
	octree = new Octree::node(BoundingRegion(glm::vec3(-16.0f), glm::vec3(16.0f)));


	/* 
	
	free tpye library

	*/
	if (FT_Init_FreeType(&ft))
	{
		std::cout << "Could not init FreeType Library" << std::endl;
		return false;
	}

	//insert font
	fonts.insert("comic", TextRenderer(32));
	if (!fonts["comic"].loadFont(ft, "resources/fonts/comic.ttf"))
	{
		std::cout << "Could not load font" << std::endl;
		return false;
	}

	FT_Done_FreeType(ft);

	return true;

}

void Scene::prepare(Box &box,std::vector<Shader> shaders)
{
	octree->update(box);

	lightUBO = UBO::UBO(0, {
		UBO::newStruct({ // dir light
			UBO::Type::VEC3,

			UBO::Type::VEC4,
			UBO::Type::VEC4,
			UBO::Type::VEC4,

			UBO::newColMat(4,4),

			UBO::Type::SCALAR,
			}),

		UBO::Type::SCALAR,
		UBO::newArray(MAX_POINT_LIGHTS,UBO::newStruct({ //point light
			UBO::Type::VEC3,

			UBO::Type::SCALAR,
			UBO::Type::SCALAR,
			UBO::Type::SCALAR,

			UBO::Type::VEC4,
			UBO::Type::VEC4,
			UBO::Type::VEC4,

			UBO::Type::SCALAR
		})),

		UBO::Type::SCALAR,
		UBO::newArray(MAX_SPOT_LIGHTS,UBO::newStruct({ //SPOT light
			UBO::Type::VEC3,
			UBO::Type::VEC3,

			UBO::Type::SCALAR,
			UBO::Type::SCALAR,

			UBO::Type::SCALAR,
			UBO::Type::SCALAR,
			UBO::Type::SCALAR,

			UBO::Type::VEC4,
			UBO::Type::VEC4,
			UBO::Type::VEC4,

			UBO::Type::SCALAR,
			UBO::Type::SCALAR,

			UBO::newColMat(4,4)
		}))
		});

	for (Shader s : shaders) {
		lightUBO.attachToShader(s, "Lights");
	}

	lightUBO.generate();
	lightUBO.bind();
	lightUBO.initNullData(GL_STATIC_DRAW);
	lightUBO.bindRange();

	lightUBO.startWrite();

	lightUBO.writeElement<glm::vec3>(&dirLight->direction);
	lightUBO.writeElement<glm::vec4>(&dirLight->ambient);
	lightUBO.writeElement<glm::vec4>(&dirLight->diffuse);
	lightUBO.writeElement<glm::vec4>(&dirLight->specular);
	lightUBO.writeArrayContainer<glm::mat4, glm::vec4>(&dirLight->lightSpaceMatrix, 4);
	lightUBO.writeElement<float>(&dirLight->br.max.z);


	noPointLights = std::min<unsigned int>(pointLights.size(), MAX_POINT_LIGHTS);
	lightUBO.writeElement<unsigned int>(&noPointLights);
	unsigned int i = 0;
	for (; i < noPointLights;i++) {
		lightUBO.writeElement<glm::vec3>(&pointLights[i]->position);
		lightUBO.writeElement<float>(&pointLights[i]->k0);
		lightUBO.writeElement<float>(&pointLights[i]->k1);
		lightUBO.writeElement<float>(&pointLights[i]->k2);
		lightUBO.writeElement<glm::vec4>(&pointLights[i]->ambient);
		lightUBO.writeElement<glm::vec4>(&pointLights[i]->diffuse);
		lightUBO.writeElement<glm::vec4>(&pointLights[i]->specular);
		lightUBO.writeElement<float>(&pointLights[i]->farPlane);
	}
	lightUBO.advanceArray(MAX_POINT_LIGHTS - i);


	noSpotLights = std::min<unsigned int>(spotLights.size(), MAX_SPOT_LIGHTS);
	lightUBO.writeElement<unsigned int>(&noSpotLights);
	for (i = 0; i < noSpotLights;i++) {
		lightUBO.writeElement<glm::vec3>(&spotLights[i]->position);
		lightUBO.writeElement<glm::vec3>(&spotLights[i]->direction);
		lightUBO.writeElement<float>(&spotLights[i]->cutOff);
		lightUBO.writeElement<float>(&spotLights[i]->outerCutOff);
		lightUBO.writeElement<float>(&spotLights[i]->k0);
		lightUBO.writeElement<float>(&spotLights[i]->k1);
		lightUBO.writeElement<float>(&spotLights[i]->k2);
		lightUBO.writeElement<glm::vec4>(&spotLights[i]->ambient);
		lightUBO.writeElement<glm::vec4>(&spotLights[i]->diffuse);
		lightUBO.writeElement<glm::vec4>(&spotLights[i]->specular);
		lightUBO.writeElement<float>(&spotLights[i]->nearPlane);
		lightUBO.writeElement<float>(&spotLights[i]->farPlane);
		lightUBO.writeArrayContainer<glm::mat4, glm::vec4>(&spotLights[i]->lightSpaceMatrix, 4);
	}

	lightUBO.advanceArray(MAX_SPOT_LIGHTS - i);

	lightUBO.clear();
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
		textProjection = glm::ortho(0.0f, (float)scrWidth, 0.0f, (float)scrHeight);

		cameraPos = cameras[activeCamera]->cameraPos;
	}
}

void Scene::update()
{
	glClearColor(bg[0], bg[1], bg[2], bg[3]);
	defaultFBO.clear();
}

void Scene::newFrame(Box &box)
{
	box.positions.clear();
	box.sizes.clear();

	octree->processPending();
	octree->update(box);

	glfwSwapBuffers(window);
	glfwPollEvents();
}

void Scene::renderShader(Shader shader, bool applyLighting)
{
	shader.use();

	for (int i = 0; i < 20; i++) {
		shader.setInt("pointLights[" + std::to_string(i) + "].depthBuffer", 10);
	}

	shader.SetMat4("view", view);
	shader.SetMat4("projection", projection);
	shader.set3Float("viewPos", cameraPos);

	if (applyLighting)
	{
		unsigned int textureIdx = 31;

		//dir light
		dirLight->render(shader, textureIdx--);

		unsigned int noLights = pointLights.size();
		unsigned int noActiveLights = 0;

		//point Light
		for (unsigned int i = 0; i < noLights; i++) {
			if (State::isIndexActive<unsigned int>(&activePointLights, i)) { // is bitwise really performant way to do it?
				pointLights[i]->render(shader,noActiveLights,textureIdx--); //check lamb is active, if it is render it
				noActiveLights++;
			}
		}
		shader.setInt("noPointLights", noActiveLights);

		//spot light
		noLights = spotLights.size();
		noActiveLights = 0;
		for (unsigned int i = 0; i < noLights;i++) {
			if (State::isIndexActive(&activeSpotLights, i)) {
				spotLights[i]->render(shader,noActiveLights,textureIdx--);
				noActiveLights++;
			}
		}
		shader.setInt("noSpotLights", noActiveLights);



	}
}

void Scene::renderDirLightShader(Shader shader)
{
	shader.use();
	shader.SetMat4("lightSpaceMatrix", dirLight->lightSpaceMatrix);
}

void Scene::renderPointLightShader(Shader shader, unsigned int idx)
{
	shader.use();

	for (unsigned int i = 0; i < 6; i++) {
		shader.SetMat4("lightSpaceMatrices[" + std::to_string(i) + "]", pointLights[idx]->lightSpaceMatrices[i]);
	}

	shader.set3Float("lightPos", pointLights[idx]->position);

	shader.setFloat("farPlane", pointLights[idx]->farPlane);
}

void Scene::renderSpotLightShader(Shader shader, unsigned int idx)
{
	shader.use();
	shader.SetMat4("lightSpaceMatrix", spotLights[idx]->lightSpaceMatrix);

	shader.set3Float("lightPos", spotLights[idx]->position);

	shader.setFloat("farPlane", spotLights[idx]->farPlane);

}

void Scene::renderInstances(std::string modelId, Shader shader, float dt)
{
	shader.use();
	models[modelId]->render(shader, dt, this);
}

void Scene::renderText(std::string font, Shader shader, std::string text, float x, float y, glm::vec2 scale, glm::vec3 color)
{
	shader.use();
	shader.SetMat4("projection", textProjection);

	fonts[font].render(shader, text, x, y, scale, color);
}

void Scene::cleanup()
{
	models.traverse([](Model* model) -> void {
		model->cleanup();
		});

	models.cleanup();
	instances.cleanup();

	fonts.traverse([](TextRenderer tr)-> void {
		tr.cleanup();
		});

	fonts.cleanup();

	octree->destroy();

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
	models.insert(model->id, model);
}

RigidBody* Scene::generateInstance(std::string modelId,float mass, glm::vec3 pos,glm::vec3 rot,glm::vec3 size)
{
	RigidBody* rb = models[modelId]->generateInstance(size, mass, pos,rot);
	if (rb) {
		std::string id = generateId();
		rb->instanceId = id;
		instances.insert(id, rb);
		octree->addToPending(rb, models);
		return rb;
	}

	return nullptr;
}

void Scene::initInstances()
{
	models.traverse([](Model* model) -> void {
		model->initInstances();
		});
}

void Scene::loadModels()
{
	models.traverse([](Model* model) -> void {
		model->init();
		});
}

void Scene::removeInstance(std::string instanceId)
{
	//remove locations
	std::string targetModel = instances[instanceId]->modelId;
	
	models[targetModel]->removeInstance(instanceId);

	instances[instanceId] = nullptr;

	instances.erase(instanceId);
}

void Scene::markForDeletion(std::string instanceId)
{
	State::activate(&instances[instanceId]->state, INSTANCE_DEAD);
	instancesToDelete.push_back(instances[instanceId]);
}

void Scene::clearDeadInstances()
{
	for (RigidBody* rb : instancesToDelete) {
		removeInstance(rb->instanceId);
	}
	instancesToDelete.clear();
}
