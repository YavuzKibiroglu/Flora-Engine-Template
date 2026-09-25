#ifndef SCENE_H
#define SCENE_H

#include <vector>

#include "graphics/Light.h"
#include "graphics/Shader.hpp"
#include "graphics/Model.h"
#include "graphics/Text.h"
#include "graphics/FrameMemory.hpp"
#include "graphics/UniformMemory.hpp"

#include "io/Camera.h"
#include "io/Keyboard.h"
#include "io/Mouse.h"

#include "algorithms/States.hpp"
#include "algorithms/trie.hpp"
//#include "algorithms/Octree.h"

#include "PAL/Window/FloraWindow.h"
#include "PAL/IO/FloraInput.h"
#include "PAL/IO/FloraInputFactory.hpp"	

#include <jsoncpp/json.hpp>

namespace Octree {
	class node;
}

class Model;

class Scene {
public:

	trie::Trie<Model*> models;
	trie::Trie<RigidBody*> instances;
	

	std::vector<RigidBody*> instancesToDelete;

	//Octree::node* octree;

	jsoncpp::json variableLog;

	FT_Library ft;
	trie::Trie<TextRenderer> fonts;

	FramebufferObject defaultFBO;

	UBO::UBO lightUBO;


	//callbacks
	static void frameBufferSizeCallBack(GLFWwindow* window, int width, int height);

	//constructer
	Scene();
	Scene(FloraWindow* window, FloraInput* input, const char* title);

	bool init();

	void prepare(Box &box, std::vector<Shader> shaders);

	/*
	* main loop methods
	*/

	void processInput(float dt);

	void update();

	//update screen after frame
	void newFrame();

	// set uniform shader variables
	void renderShader(Shader shader, bool applyLighting = true);

	void renderDirLightShader(Shader shader);

	void renderPointLightShader(Shader shader, unsigned int idx);

	void renderSpotLightShader(Shader shader,unsigned int idx);

	void renderInstances(std::string modelId, Shader shader, float dt);

	void renderText(std::string font, Shader shader, std::string text, float x, float y, glm::vec2 scale, glm::vec3 color);


	void cleanup();


	bool shouldClose();

	Camera* getActiveCamera();

	FloraWindow* getWindow();

	FloraInput* getInput();

	void setShouldClose(bool shouldClose);

	void setWindowColor(float r, float g, float b, float a);

	/*
	* instance methods
	*/
	void registerModel(Model* model);

	RigidBody* generateInstance(std::string modelId, float mass, glm::vec3 pos = glm::vec3(0.0f), glm::vec3 rot = glm::vec3(0.0f),glm::vec3 size = glm::vec3(1.0f));

	void initInstances();

	void loadModels();

	void removeInstance(std::string instanceId);

	void markForDeletion(std::string instanceId);

	void clearDeadInstances();

	std::string currentId;
	std::string generateId();


	/*
	* Lights
	*/
	
	//Point Lights
	unsigned int noPointLights;
	std::vector<PointLight*> pointLights;
	unsigned int activePointLights;

	//spot lights
	unsigned int noSpotLights;
	std::vector<SpotLight*> spotLights;
	unsigned int activeSpotLights;

	//direction light
	DirLight* dirLight;
	bool dirLightActive;


	/*
		camera
	*/

	std::vector<Camera*> cameras;
	unsigned int activeCamera;
	glm::mat4 view;
	glm::mat4 projection;
	glm::mat4 textProjection;
	glm::vec3 cameraPos;

protected:
	GLFWwindow* window;
	FloraWindow* FWindow;
	FloraInput* FInput;

	//window vals
	const char* title;
	static unsigned int scrWidth;
	static unsigned int scrHeight;

	float bg[4]; // background color

	// GLFW info
	int glfwVersionMajor;
	int glfwVersionMinor;

};

#endif // !SCENE_H
