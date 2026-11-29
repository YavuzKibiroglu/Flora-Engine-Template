#ifndef FLORA_PHYSICS_SYSTEM_H
#define FLORA_PHYSICS_SYSTEM_H

#include <glm/glm.hpp>
#include "../scene/FloraScene.h"
#include "../memory/LinearArena.h"

enum class FloraColliderType : uint8_t {
	BOX = 0,
	SPHERE = 1
};

struct ColliderProxy {
	AABB worldAABB;                           
	BoundingSphere worldSphere;               
	TransformComponent* transform = nullptr;  
	RigidBodyComponent* rb = nullptr;         
	FloraColliderType type = FloraColliderType::BOX;
	bool isDynamic = false;
};

struct ContactManifold {
	glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f);
	float penetration = 0.0f;
	TransformComponent* transformA = nullptr;
	TransformComponent* transformB = nullptr;
	RigidBodyComponent* rbA = nullptr;
	RigidBodyComponent* rbB = nullptr;
};

class FloraPhysicsSystem {
public:
	FloraPhysicsSystem() = default;
	~FloraPhysicsSystem() = default;

	void update(FloraScene* scene, float dt, FloraLinearArena& frameArena);

	void setGravity(const glm::vec3& gravity) { m_gravity = gravity; }
	glm::vec3 getGravity() const { return m_gravity; }

	static constexpr float getFixedTimeStep() { return m_fixedTimeStep; }

private:
	void stepSimulation(FloraScene* scene, float fixedDt, FloraLinearArena& frameArena);
	void integrateBodies(FloraScene* scene, float fixedDt);
	void resolveCollisions(FloraScene* scene, FloraLinearArena& frameArena);

private:
	glm::vec3 m_gravity = glm::vec3(0.0f, -9.81f, 0.0f);
	static constexpr float m_fixedTimeStep = 1.0f / 60.0f;
	float m_accumulator = 0.0f;
};

#endif // !FLORA_PHYSICS_SYSTEM_H

