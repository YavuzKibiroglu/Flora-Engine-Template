#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include "FloraMesh.h"
#include "FloraMaterial.h"

struct TransformComponent {
	glm::vec3 position = glm::vec3(0.0f);
	glm::vec3 rotation = glm::vec3(0.0f);
	glm::vec3 scale = glm::vec3(1.0f);

	TransformComponent() = default;
	TransformComponent(const glm::vec3& pos, const glm::vec3& rot, const glm::vec3& size)
		: position(pos),rotation(rot),scale(size) { }

	glm::mat4 getModelMatrix() const {
		glm::mat4 model = glm::translate(glm::mat4(1.0f), position);

		model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
		model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

		model = glm::scale(model,scale);
		return model;
	}
};

struct MeshRendererComponent {
	std::shared_ptr<FloraMesh> mesh = nullptr;
	std::shared_ptr<FloraMaterial> material = nullptr;
	bool isVisible = true;

	MeshRendererComponent() = default;
	MeshRendererComponent(std::shared_ptr<FloraMesh> mesh, std::shared_ptr<FloraMaterial> mat)
		: mesh(mesh), material(mat) {

	}
};

struct DirectionalLightComponent {
	glm::vec3 direction = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.5f));
	glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
	float ambientStrength = 0.2f;

	DirectionalLightComponent() = default;
};

struct PointLightComponent {
	glm::vec3 color = glm::vec3(1.0f);
	float intensity = 1.0f;
	float range = 10.0f;

	PointLightComponent() = default;
};

#endif // !COMPONENTS_H

