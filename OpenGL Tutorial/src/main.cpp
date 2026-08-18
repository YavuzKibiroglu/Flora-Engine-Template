#include <iostream>



#include<string>
#include<stack>

#include "io/Joystick.h"


#include "graphics/Texture.h"
#include "graphics/Model.h"
#include "graphics/Cubemap.h"
#include "graphics/FrameMemory.hpp"
#include "graphics/UniformMemory.hpp"

#include "graphics/models/Cube.hpp"
#include "graphics/models/Box.hpp"
#include "graphics/models/Lamp.hpp"
#include "graphics/models/Sphere.hpp"
#include "graphics/models/Plane.hpp"
#include "graphics/models/Brickwall.hpp"


#include "physics/environment.h"
#include "physics/CollisionMesh.h"

#include "algorithms/States.hpp"

#include <ft2build.h>

Scene scene;


void processInput(double dt);
void launchItem();

void renderScene(Shader shader);


unsigned int SCR_WIDTH = 800;
unsigned int SCR_HEIGHT = 600;


Camera cam;

float deltaTime = 0.0f;
float lastFrame = 0.0f;


//Sphere sphere(50);
//Cube cube(10);
Lamp lamp(4);
Brickwall wall;

float mixValue = 0.2f;

//Joystick mainJ(0);


struct Color {
	glm::vec3 c;
};

int main()
{
	std::cout <<"Hello World" << std::endl;

	float P[9] = {
		0.0f,0.0f,1.0f,
		0.0f,1.0f,0.0f,
		1.0f,0.0f,0.0f
	};

	unsigned int Pi[3] = {
		0,1,2
	};

	float U[9] = {
		-1.0f,1.0f,0.0f,
		0.0f,0.0f,0.0f,
		1.0f,2.0f,0.5f
	};

	unsigned int Ui[3]{
		0,1,2
	};

	CollisionMesh PF(3, P, 1, Pi);
	CollisionMesh UF(3, U, 1, Ui);

	RigidBody prb;
	RigidBody urb;

	std::cout << PF.faces[0].collidesWithFace(&prb, UF.faces[0], &urb) << std::endl;

	float V[9] = {
		0.0f,0.0f,0.0f,
		3.0f,1.0f,sqrt(3.0f),
		-3.0f,0.6f,-sqrt(3.0f)
	};
	unsigned int Vi[3] = {
		0,1,2
	};
	CollisionMesh VF(3, V, 1, Vi);
	RigidBody vrb;
	vrb.pos = { 0.0f, 10.0f, 0.0f };
	vrb.update(0.0f);

	//vrb.pos = { 0.0f,10.0f,0.0f };
	//vrb.update(0.0f);

	BoundingRegion br({ 1.0f,0.0f,-1.0f }, 2.0f);
	RigidBody rb2;
	br.instance = &rb2;
	br.transform();


	std::cout << VF.faces[0].collidesWithSphere(&vrb, br);

	return 0;

	scene = Scene(3, 3, "Yavuz Selim Kibiroğlu", 1200, 720);
	if (!scene.init()) {
		std::cout << "Could not open window" << std::endl;
		glfwTerminate();
		return -1;
	}

	scene.cameras.push_back(&cam);
	scene.activeCamera = 0;

#pragma endregion

	//shaders
	//Shader shader("Assets/Shaders/vertex.vs", "Assets/Shaders/fragment.fs");

	Shader::loadIntoDefault("Assets/Shaders/DefaultHead.gh");

	Shader shader("Assets/Shaders/instanced/instanced.vs", "Assets/Shaders/fragment.fs", nullptr, true);
	Shader boxShader("Assets/Shaders/instanced/box.vs", "Assets/Shaders/instanced/box.fs"); 
	Shader dirShadowShader("Assets/Shaders/Shadows/dirSpotShadow.vs", "Assets/Shaders/Shadows/dirShadow.fs");
	Shader spotShadowShader("Assets/Shaders/Shadows/dirSpotShadow.vs", "Assets/Shaders/Shadows/pointSpotShadow.fs");
	Shader pointShadowShader("Assets/Shaders/Shadows/pointShadow.vs", "Assets/Shaders/Shadows/pointSpotShadow.fs", "Assets/Shaders/Shadows/pointShadow.gs");

	Shader::clearDefault();


	//Shader skyboxShader("Assets/Shaders/skybox/skybox.vs", "Assets/Shaders/skybox/sky.fs");
	//skyboxShader.use();
	//skyboxShader.set3Float("min", 0.047f, 0.016f, 0.239f);
	//skyboxShader.set3Float("max", 0.945f, 1.00f, 0.682f);


	//skybox
	//Cubemap skybox;
	//skybox.init();
	//skybox.loadTextures("resources/skybox");

	scene.registerModel(&lamp);

	scene.registerModel(&wall);

	//scene.registerModel(&sphere);

	Box box;
	box.init();


	//scene.registerModel(&cube);



	scene.loadModels();

	scene.defaultFBO.bind();


	// LIGHTS

	DirLight dirLight(glm::vec3(-0.2f, -0.9f, -0.2f),
		glm::vec4(0.1f, 0.1f, 0.1f, 1.0f),
		glm::vec4(0.6f, 0.6f, 0.6f, 1.0f),
		glm::vec4(0.7f, 0.7f, 0.7f, 1.0f),
		BoundingRegion(glm::vec3(-20.0f, -20.0f, 0.5f), glm::vec3(20.0f, 20.0f, 20.0f)));

	scene.dirLight = &dirLight;


	glm::vec3 pointLightPositions[] = {
		glm::vec3(1.0f, 1.0f, 0.0f),
		glm::vec3(0.0f,  15.0f,  0.0f),
		glm::vec3(2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3(0.0f,  0.0f, -3.0f)
	};

	glm::vec4 ambient = glm::vec4(0.05f, 0.05f, 0.05f, 1.0f);
	glm::vec4 diffuse = glm::vec4(0.8f, 0.8f, 0.8f, 1.0f);
	glm::vec4 specular = glm::vec4(1.0f);
	float k0 = 1.0f;
	float k1 = 0.0014f;
	float k2 = 0.000007f;


	PointLight pointLights[4];

	for (unsigned int i = 0;i < 1;i++) {
		pointLights[i] = PointLight(
			pointLightPositions[i],
			k0,k1,k2,
			ambient,diffuse,specular,
			0.5f,50.0f
		);
		scene.generateInstance(lamp.id,0.25f, pointLightPositions[i], glm::vec3(0.0f), glm::vec3(0.25f));
		scene.pointLights.push_back(&pointLights[i]);
		State::activateIndex(&scene.activePointLights, i);
	}
	

	SpotLight spotLight(//glm::vec3(0.0f, 10.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f),
		cam.cameraPos,cam.cameraFront,cam.cameraUp,
		glm::cos(glm::radians(12.5f)), glm::cos(glm::radians(20.0f)),
		1.0f, 0.0014f, 0.000007f,
		glm::vec4(0.0f, 0.0f, 0.0f, 1.0f), glm::vec4(1.0f), glm::vec4(1.0f),
		0.1f, 100.0f);

	scene.spotLights.push_back(&spotLight);
	//scene.activeSpotLights = 1;

	//scene.generateInstance(cube.id, glm::vec3(20.0f, 0.1f, 20.0f), 100.0f, glm::vec3(0.0f, -3.0f, 0.0f));
	glm::vec3 cubePositions[] = {
		{ 1.0f, 3.0f, -5.0f },
		{ -7.25f, 2.1f, 1.5f },
		{ -15.0f, 2.55f, 9.0f },
		{ 4.0f, -3.5f, 5.0f },
		{ 2.8f, 1.9f, -6.2f },
		{ 3.5f, 6.3f, -1.0f },
		{ -3.4f, 10.9f, -5.5f },
		{ 0.0f, 11.0f, 0.0f },
		{ 0.0f, 5.0f, 0.0f },
	};
	for (unsigned int i = 0; i < 9; i++) {
		//scene.generateInstance(cube.id, glm::vec3(0.5f), 1.0f, cubePositions[i]);
	}

	scene.generateInstance(wall.id, 1.0f, { 0.0f, 0.0f, 2.0f }, { -1.0f,glm::pi<float>(),0.0f }, glm::vec3(1.0f));

	scene.initInstances();

	scene.prepare(box,{shader});

	scene.variableLog["time"] = (double)0.0f;

	while (!scene.shouldClose())
	{

		double currentTime = glfwGetTime();
		deltaTime = currentTime - lastFrame;
		lastFrame = currentTime;

		scene.variableLog["time"] += deltaTime;
		scene.variableLog["fps"] = 1 / deltaTime;



		//Process Input
		processInput(deltaTime);


		// Render New Color
		scene.update();



		std::stack<unsigned int> removeObjects;
		//for (int i = 0; i < sphere.currentNoInstances;i++) {
		//	if (glm::length(cam.cameraPos - sphere.instances[i]->pos) > 250.0f) {
		//		scene.markForDeletion(sphere.instances[i]->instanceId);
		//	}
		//}

		//if (scene.variableLog["dispOutline"].val<bool>())
		//{
		//	glStencilMask(0x00);
		//}

		////scene.renderShader(shader);

		//dirLight.shadowFBO.activate();
		//scene.renderDirLightShader(dirShadowShader);
		//renderScene(dirShadowShader);

		//for (unsigned int i = 0, len = scene.pointLights.size(); i < len; i++) {
		//	if (State::isIndexActive(&scene.activePointLights, i)) {
		//		scene.pointLights[i]->shadowFBO.activate();
		//		scene.renderPointLightShader(pointShadowShader, i);
		//		renderScene(pointShadowShader);
		//	}
		//}

		//for (unsigned int i = 0, len = scene.spotLights.size(); i < len; i++) {
		//	if (State::isIndexActive(&scene.activeSpotLights, i)) {
		//		scene.spotLights[i]->shadowFBO.activate();
		//		scene.renderSpotLightShader(spotShadowShader,i);
		//		renderScene(spotShadowShader);
		//	}
		//}

		scene.defaultFBO.activate();
		scene.renderShader(shader);
		renderScene(shader);
		

		//scene.renderShader(boxShader,false);
		//box.render(boxShader);




		//scene.renderText("comic", textShader, "Hello World!", 50.0f, 50.0f, glm::vec2(1.0f), glm::vec3(0.5f,0.6f,1.0f));

		//scene.renderText("comic", textShader, "Time: " + scene.variableLog["time"].dump(), 50.0f, 550.0f, glm::vec2(1.0f), glm::vec3(0.0f));
		//scene.renderText("comic", textShader, "Fps: " + scene.variableLog["fps"].dump(), 50.0f, 550.0f - 40.0f , glm::vec2(1.0f), glm::vec3(0.0f));


		//scene.defaultFBO.activate();

		scene.newFrame(box);
		scene.clearDeadInstances();
	}
	
	//skybox.cleanup();
	scene.cleanup();
	return 0;
}

void renderScene(Shader shader)
{
	/*if (sphere.currentNoInstances > 0)
	{
		scene.renderInstances(sphere.id, shader, deltaTime);

	}*/
	//scene.renderInstances(cube.id, shader, deltaTime);

	scene.renderInstances(lamp.id, shader, deltaTime);

	scene.renderInstances(wall.id, shader, deltaTime);
}

void launchItem() {
	/*RigidBody* rb = scene.generateInstance(sphere.id, glm::vec3(0.1f), 1.0f, cam.cameraPos);
	if (rb) {
		rb->transferEnergy(50.0f, cam.cameraFront);
		rb->applyAcceleration(Environment::gravitationalAcceleration);
	}*/
}


void processInput(double dt)
{
	scene.processInput(dt);

	if (State::isIndexActive(&scene.activeSpotLights, 0)) {
		scene.spotLights[0]->position = scene.getActiveCamera()->cameraPos;
		scene.spotLights[0]->direction = scene.getActiveCamera()->cameraFront;
		scene.spotLights[0]->up = scene.getActiveCamera()->cameraUp;
		scene.spotLights[0]->updateMatrices();
	}

	if (Keyboard::key(GLFW_KEY_ESCAPE))
	{
		scene.setShouldClose(true);
	}

	if (Keyboard::keyWentDown(GLFW_KEY_L)) {
		State::toggleIndex(&scene.activeSpotLights, 0);
	}

	if (Keyboard::keyWentDown(GLFW_KEY_F)) {
		launchItem();
	}

	if (Keyboard::keyWentDown(GLFW_KEY_P))
	{
		std::cout << scene.variableLog["time"].val<double>() << std::endl;
	}

	for (int i = 0; i < 4;i++) {
		if (Keyboard::keyWentDown(GLFW_KEY_1 + i)) {
			//State::toggleIndex(&scene.activePointLights, i);
		}
	}

	

}

