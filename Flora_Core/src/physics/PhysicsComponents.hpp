#ifndef FLORA_PHYSICS_COMPONENTS_HPP
#define FLORA_PHYSICS_COMPONENTS_HPP

#include "FloraGeometry.h"

struct RigidBodyComponent {
	glm::vec3 velocity = glm::vec3(0.0f);
	glm::vec3 acceleration = glm::vec3(0.0f);
	float mass = 1.0f;
	float invMass = 1.0f;
	float restitution = 0.5f;
	float friction = 0.2f;
	bool useGravity = true;
	bool isKinematic = false;

	RigidBodyComponent() = default;

	explicit RigidBodyComponent(float m, float rest = 0.5f, bool gravity = true)
		: mass(m), restitution(rest), useGravity(gravity)
	{
		invMass = (m > 0.0f) ? (1.0f / m) : 0.0f;
	}

	void setMass(float m) {
		mass = m;
		invMass = (m > 0.0f) ? (1.0f / m) : 0.0f;
	}

	void applyForce(const glm::vec3& force) {
		if (!isKinematic && invMass > 0.0f) {
			acceleration += force * invMass;
		}
	}

	void applyImpulse(const glm::vec3& impulse) {
		if (!isKinematic && invMass > 0.0f) {
			velocity += impulse * invMass;
		}
	}
};

struct SphereColliderComponent {
	float radius = 0.5f;
	glm::vec3 centerOffset = glm::vec3(0.0f);

	SphereColliderComponent() = default;
	explicit SphereColliderComponent(float r, const glm::vec3& offset = glm::vec3(0.0f))
		: radius(r), centerOffset(offset){}

	BoundingSphere getWorldSphere(const glm::vec3& entityPos, const glm::vec3& entityScale) const {
		return BoundingSphere(entityPos + centerOffset, radius * glm::max(entityScale.x, glm::max(entityScale.y, entityScale.z)));
	}
};

struct BoxColliderComponent {
	glm::vec3 halfExtents = glm::vec3(0.5f);
	glm::vec3 centerOffset = glm::vec3(0.0f);

	BoxColliderComponent() = default;
	explicit BoxColliderComponent(const glm::vec3& halfSizes, const glm::vec3& offset = glm::vec3(0.0f))
		: halfExtents(halfSizes), centerOffset(offset) {}

	AABB getWorldAABB(const glm::vec3& entityPos, const glm::vec3& entityScale) const {
		glm::vec3 center = entityPos + centerOffset;
		glm::vec3 extents = halfExtents * entityScale;
		return AABB(center - extents, center + extents);
	}
};


struct PlaneColliderComponent {
	glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f);
	float distance = 0.0f;

	PlaneColliderComponent() = default;
	explicit PlaneColliderComponent(const glm::vec3& n, float d = 0.0f)
		: normal(glm::normalize(n)), distance(d) {}
};


#endif // !FLORA_PHYSICS_COMPONENTS_HPP

