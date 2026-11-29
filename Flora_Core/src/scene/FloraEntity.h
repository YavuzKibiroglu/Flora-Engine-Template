#ifndef FLORAENTITY_H
#define FLORAENTITY_H

#include <string>
#include <cstdint>
#include "Components.h"

class FloraScene;

class FloraEntity {
public:
	FloraEntity() = default;
	FloraEntity(uint32_t id,FloraScene* scene) : m_id(id),m_scene(scene) {}

	uint32_t getId() const { return m_id; }
	bool isValid() const { return m_scene != nullptr; }
	
	const std::string& getName() const;
	void setName(const std::string& name);


	template<typename T, typename... Args>
	T& addComponent(Args&&... args);

	template<typename T>
	T& getComponent();

	template<typename T>
	bool hasComponent() const;

	template<typename T>
	void removeComponent();


	TransformComponent& getTransform() { return getComponent<TransformComponent>();  }

private:
	uint32_t m_id = 0;
	FloraScene* m_scene = nullptr;
};

#endif // !FLORAENTITY_H

