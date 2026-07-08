#include "../Model.h"
#include "../../io/Camera.h"
#include "../../io/Keyboard.h"
#include "../../Scene.h"

class Gun : public Model {
public:
	Gun(unsigned int maxNoInstances) : Model("m4a1", BoundTypes::AABB, maxNoInstances, CONST_INSTANCES | NO_TEX) {}

	void init() {
		loadModel("resources/models/m4a1/scene.gltf");
	}

	void render(Shader shader, float dt, Scene* scene, bool setModel = false) {
		glm::mat4 model = glm::mat4(1.0f);


		//set position
		rb.pos = scene->getActiveCamera()->cameraPos - glm::vec3(scene->getActiveCamera()->cameraUp * 1.85f) + glm::vec3(scene->getActiveCamera()->cameraFront * 7.0f);
		model = glm::translate(model, rb.pos);


		//rotate around camera right using dot product
		float theta = acos(glm::dot(scene->getActiveCamera()->worldUp,scene->getActiveCamera()->cameraFront) / glm::length(scene->getActiveCamera()->cameraUp) / glm::length(scene->getActiveCamera()->cameraFront));
		model = glm::rotate(model, atanf(1) * 2 - theta, scene->getActiveCamera()->cameraRight); //offset by pi/2 radians because angle between cameraFront and gun front

		//rotate around cameraUp using dot product
		glm::vec2 front2d = glm::vec2(scene->getActiveCamera()->cameraFront.x, scene->getActiveCamera()->cameraFront.z);
		theta = acos(glm::dot(glm::vec2(1.0f, 0.0f), front2d) / glm::length(front2d));
		model = glm::rotate(model, scene->getActiveCamera()->cameraFront.z < 0 ? theta : -theta , scene->getActiveCamera()->worldUp);


		if (Keyboard::key(GLFW_KEY_SPACE)) {
			std::cout << scene->getActiveCamera()->cameraFront.x << ' ' <<
				scene->getActiveCamera()->cameraFront.y << ' ' <<
				scene->getActiveCamera()->cameraFront.z << ' ' <<
				scene->getActiveCamera()->cameraUp.x << ' ' <<
				scene->getActiveCamera()->cameraUp.y << ' ' <<
				scene->getActiveCamera()->cameraUp.z << std::endl;
		}

		//scale
		model = glm::scale(model, size);

		shader.SetMat4("model", model);

		Model::render(shader,dt,scene, false);
	}
};