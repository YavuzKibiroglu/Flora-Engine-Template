#ifndef SCENE_H
#define SCENE_H

#include <vector>

#include "graphics/Light.h"
#include "graphics/Shader.hpp"

#include "io/Camera.h"
#include "io/Keyboard.h"
#include "io/Mouse.h"

#include "algorithms/States.hpp"

class Scene {
public:
	//callbacks
	static void frameBufferSizeCallBack(GLFWwindow* window, int width, int height);

	//constructer
	Scene();
	Scene(int glfwVersionMajor, int glfwVertsionMinor, const char* title, unsigned int scrWidth, unsigned int scrHeight);


	bool init();

	/*
	* main loop methods
	*/

	void processInput(float dt);

	void update();

	//update screen after frame
	void newFrame();

	// set uniform shader variables
	void render(Shader shader, bool applyLighting = true);


	void cleanup();


	bool shouldClose();

	Camera* getActiveCamera();


	void setShouldClose(bool shouldClose);

	void setWindowColor(float r, float g, float b, float a);


	/*
	* Lights
	*/
	
	//Point Lights
	std::vector<PointLight*> pointLights;
	unsigned int activePointLights;

	//spot lights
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
	glm::vec3 cameraPos;

protected:
	GLFWwindow* window;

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
