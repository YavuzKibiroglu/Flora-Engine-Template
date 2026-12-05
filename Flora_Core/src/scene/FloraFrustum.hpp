#ifndef FLORA_FRUSTUM_HPP
#define FLORA_FRUSTUM_HPP

#include <array>
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_access.hpp>

#include "../physics/FloraGeometry.h"

enum FrustumPlane : uint8_t {
	LEFT = 0,
	RIGHT,
	BOTTOM,
	TOP,
	NEAR_PLANE,
	FAR_PLANE
};

struct FloraFrustum {
	std::array<glm::vec4, 6> planes{};

	void calculateFrustum(const glm::mat4& viewProj) {
		glm::vec4 row0 = glm::row(viewProj, 0);
		glm::vec4 row1 = glm::row(viewProj, 1);
		glm::vec4 row2 = glm::row(viewProj, 2);
		glm::vec4 row3 = glm::row(viewProj, 3);

		planes[LEFT]       = row3 + row0;
		planes[RIGHT]      = row3 - row0;
		planes[BOTTOM]     = row3 + row1;
		planes[TOP]        = row3 - row1;
		planes[NEAR_PLANE] = row2;
		planes[FAR_PLANE]  = row3 - row2;

		for (auto& p : planes) {
			float len = glm::length(glm::vec3(p));
			if (len > 0.0f) {
				p /= len;
			}
		}
	}

	bool isVisibleInFrustum(const glm::vec3& center, const glm::vec3& extents) const {
		for (const auto& p : planes) {
			float r = extents.x * glm::abs(p.x) + extents.y * glm::abs(p.y) + extents.z * glm::abs(p.z);
			float dist = glm::dot(glm::vec3(p), center) + p.w;
			if (dist < -r) return false;
		}
		return true;
	}

	bool isVisibleInFrustum(const AABB& worldAABB) const {
		return isVisibleInFrustum(worldAABB.getCenter(), worldAABB.getHalfExtents());
	}
};

#endif // !FLORA_FRUSTUM_HPP
