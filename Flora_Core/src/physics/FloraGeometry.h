#ifndef FLORA_GEOMETRY_H
#define FLORA_GEOMETRY_H

#include <glm/glm.hpp>
#ifndef GLM_ENABLE_EXPERIMENTAL
#define GLM_ENABLE_EXPERIMENTAL
#endif
#include <glm/gtx/norm.hpp>

struct AABB {
	glm::vec3 min = glm::vec3(0.0f);
	glm::vec3 max = glm::vec3(1.0f);

	AABB() = default;
	AABB(const glm::vec3& minPoint, const glm::vec3& maxPoint) : min(minPoint), max(maxPoint)
	{}

	static AABB fromCenterExtents(const glm::vec3& center, const glm::vec3& halfExtents) {
		return AABB(center - halfExtents, center + halfExtents);
	}

	glm::vec3 getCenter() const { return (min + max) * 0.5f; }
	glm::vec3 getHalfExtents() const { return (max - min) * 0.5f; }
	glm::vec3 getSize() const { return max - min; }

	bool intersects(const AABB& other) const {
		return (min.x <= other.max.x && max.x >= other.min.x) &&
			(min.y <= other.max.y && max.y >= other.min.y) &&
			(min.z <= other.max.z && max.z >= other.min.z);
	}

	void expand(const glm::vec3& point) {
		min = glm::min(min, point);
		max = glm::max(max, point);
	}
};

struct BoundingSphere {
	glm::vec3 center = glm::vec3(0.0f);
	float radius = 0.5f;

	BoundingSphere() = default;
	BoundingSphere(const glm::vec3& c, float r) : center(c), radius(r) {}

	bool intersects(const BoundingSphere& other) const {
		float distSq = glm::distance2(center, other.center);
		float radiusSum = radius + other.radius;
		return distSq <= (radiusSum * radiusSum);
	}

	bool intersects(const AABB& aabb) const {
		glm::vec3 closestPoint = glm::clamp(center, aabb.min, aabb.max);
		float distSq = glm::distance2(center, closestPoint);
		return distSq <= (radius * radius);
	}
};

#endif // !FLORA_GEOMETRY_H

