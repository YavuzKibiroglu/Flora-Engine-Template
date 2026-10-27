#include "FloraPhysicsSystem.h"
#include <algorithm>
#include <cmath>

void FloraPhysicsSystem::update(FloraScene* scene, float dt, FloraLinearArena& frameArena)
{
	if (!scene) return;

	if (dt > 0.25f) {
		dt = 0.25f;
	}

	m_accumulator += dt;

	while (m_accumulator >= m_fixedTimeStep) {
		stepSimulation(scene, m_fixedTimeStep, frameArena);
		m_accumulator -= m_fixedTimeStep;
	}
}

void FloraPhysicsSystem::stepSimulation(FloraScene* scene, float fixedDt, FloraLinearArena& frameArena)
{
	integrateBodies(scene, fixedDt);
	resolveCollisions(scene, frameArena);
}

void FloraPhysicsSystem::integrateBodies(FloraScene* scene, float fixedDt)
{
	auto rbPool = scene->getPool<RigidBodyComponent>();
	if (!rbPool) return;

	for (auto& [entityId, rb] : rbPool->data) {
		if (rb.isKinematic || rb.invMass <= 0.0f) continue;
		if (!scene->hasComponent<TransformComponent>(entityId)) continue;

		auto& transform = scene->getComponent<TransformComponent>(entityId);

		if (rb.useGravity) {
			rb.velocity += m_gravity * fixedDt;
		}

		rb.velocity += rb.acceleration * fixedDt;
		rb.acceleration = glm::vec3(0.0f);

		float damping = glm::clamp(1.0f - (rb.friction * 0.5f * fixedDt), 0.0f, 1.0f);
		rb.velocity *= damping;

		transform.position += rb.velocity * fixedDt;
	}
}

void FloraPhysicsSystem::resolveCollisions(FloraScene* scene, FloraLinearArena& frameArena)
{
	auto rbPool = scene->getPool<RigidBodyComponent>();
	if (!rbPool || rbPool->data.empty()) return;

	FloraScopedArenaMarker scopeMarker(frameArena);

	auto planePool = scene->getPool<PlaneColliderComponent>();
	auto boxPool = scene->getPool<BoxColliderComponent>();
	auto spherePool = scene->getPool<SphereColliderComponent>();

	size_t totalBoxes = boxPool ? boxPool->data.size() : 0;
	size_t totalSpheres = spherePool ? spherePool->data.size() : 0;
	size_t maxProxies = totalBoxes + totalSpheres;

	if (maxProxies == 0) return;

	//all colliders to framearena
	ColliderProxy* proxies = frameArena.pushArray<ColliderProxy>(maxProxies);
	if (!proxies) return;
	size_t proxyCount = 0;

	if (boxPool) {
		for (auto& [id, box] : boxPool->data) {
			if (!scene->hasComponent<TransformComponent>(id)) continue;
			TransformComponent* transform = &scene->getComponent<TransformComponent>(id);
			RigidBodyComponent* rb = scene->hasComponent<RigidBodyComponent>(id)
				? &scene->getComponent<RigidBodyComponent>(id) : nullptr;

			ColliderProxy& p = proxies[proxyCount++];
			p.worldAABB = box.getWorldAABB(transform->position, transform->scale);
			p.transform = transform;
			p.rb = rb;
			p.type = FloraColliderType::BOX;
			p.isDynamic = (rb != nullptr && !rb->isKinematic && rb->invMass > 0.0f);
		}
	}

	if (spherePool) {
		for (auto& [id, sphere] : spherePool->data) {
			if (!scene->hasComponent<TransformComponent>(id)) continue;
			TransformComponent* transform = &scene->getComponent<TransformComponent>(id);
			RigidBodyComponent* rb = scene->hasComponent<RigidBodyComponent>(id)
				? &scene->getComponent<RigidBodyComponent>(id) : nullptr;

			BoundingSphere ws = sphere.getWorldSphere(transform->position, transform->scale);
			glm::vec3 rVec(ws.radius);

			ColliderProxy& p = proxies[proxyCount++];
			p.worldSphere = ws;
			p.worldAABB = AABB(ws.center - rVec, ws.center + rVec);
			p.transform = transform;
			p.rb = rb;
			p.type = FloraColliderType::SPHERE;
			p.isDynamic = (rb != nullptr && !rb->isKinematic && rb->invMass > 0.0f);
		}
	}

	constexpr size_t MAX_CONTACTS = 256;
	ContactManifold* contacts = frameArena.pushArray<ContactManifold>(MAX_CONTACTS);
	if (!contacts) return;
	size_t contactCount = 0;

	//Static Plane, Dynamic Object
	if (planePool) {
		for (const auto& [planeId, plane] : planePool->data) {
			glm::vec3 planePos = scene->hasComponent<TransformComponent>(planeId)
				? scene->getComponent<TransformComponent>(planeId).position : glm::vec3(0.0f);

			float worldPlaneDist = plane.distance + glm::dot(plane.normal, planePos);

			for (size_t i = 0; i < proxyCount; ++i) {
				if (contactCount >= MAX_CONTACTS) break;
				const ColliderProxy& proxy = proxies[i];
				if (!proxy.isDynamic) continue;

				//BOX,PLANE
				if (proxy.type == FloraColliderType::BOX) {
					glm::vec3 center = proxy.worldAABB.getCenter();
					glm::vec3 extents = proxy.worldAABB.getHalfExtents();

					float projectedRadius =
						extents.x * glm::abs(plane.normal.x) +
						extents.y * glm::abs(plane.normal.y) +
						extents.z * glm::abs(plane.normal.z);

					float signedDist = glm::dot(plane.normal, center) - worldPlaneDist;
					if (signedDist < projectedRadius) {
						contacts[contactCount++] = ContactManifold{
							plane.normal,
							projectedRadius - signedDist,
							proxy.transform,
							nullptr,
							proxy.rb,
							nullptr
						};
					}
				}
				else { //PLANE,SPHERE
					float signedDist = glm::dot(plane.normal, proxy.worldSphere.center) - worldPlaneDist;
					if (signedDist < proxy.worldSphere.radius) {
						contacts[contactCount++] = ContactManifold{
							plane.normal,
							proxy.worldSphere.radius - signedDist,
							proxy.transform,
							nullptr,
							proxy.rb,
							nullptr
						};
					}
				}
			}
		}
	}

	//sort for early elimination check
	std::sort(proxies, proxies + proxyCount, [](const ColliderProxy& a, const ColliderProxy& b) {
		return a.worldAABB.min.x < b.worldAABB.min.x;
		});

	for (size_t i = 0; i < proxyCount; ++i) {
		const ColliderProxy& A = proxies[i];

		for (size_t j = i + 1; j < proxyCount; ++j) {
			if (contactCount >= MAX_CONTACTS) break;
			const ColliderProxy& B = proxies[j];

			//array is sorted by min.x if B s left edge is past A s right edge
			// no object in the array overlap A
			if (B.worldAABB.min.x > A.worldAABB.max.x) {
				break;
			}

			if (!A.isDynamic && !B.isDynamic) continue;

			if (A.worldAABB.max.y < B.worldAABB.min.y || A.worldAABB.min.y > B.worldAABB.max.y ||
				A.worldAABB.max.z < B.worldAABB.min.z || A.worldAABB.min.z > B.worldAABB.max.z) {
				continue;
			}


			//BOX,BOX
			if (A.type == FloraColliderType::BOX && B.type == FloraColliderType::BOX) {
				glm::vec3 delta = A.worldAABB.getCenter() - B.worldAABB.getCenter();
				glm::vec3 overlap = (A.worldAABB.getHalfExtents() + B.worldAABB.getHalfExtents()) - glm::abs(delta);

				glm::vec3 normal(0.0f);
				float penetration = 0.0f;

				if (overlap.x < overlap.y && overlap.x < overlap.z) {
					penetration = overlap.x;
					normal.x = (delta.x >= 0.0f) ? 1.0f : -1.0f;
				}
				else if (overlap.y < overlap.z) {
					penetration = overlap.y;
					normal.y = (delta.y >= 0.0f) ? 1.0f : -1.0f;
				}
				else {
					penetration = overlap.z;
					normal.z = (delta.z >= 0.0f) ? 1.0f : -1.0f;
				}

				contacts[contactCount++] = ContactManifold{ normal, penetration, A.transform, B.transform, A.rb, B.rb };
			}
			//SPHERE,SPHERE
			else if (A.type == FloraColliderType::SPHERE && B.type == FloraColliderType::SPHERE) {
				glm::vec3 delta = A.worldSphere.center - B.worldSphere.center;
				float distSq = glm::length2(delta);
				float radiusSum = A.worldSphere.radius + B.worldSphere.radius;

				if (distSq < (radiusSum * radiusSum)) {
					float dist = std::sqrt(distSq);
					glm::vec3 normal = (dist > 0.0001f) ? (delta / dist) : glm::vec3(0.0f, 1.0f, 0.0f);
					contacts[contactCount++] = ContactManifold{
						normal,
						radiusSum - dist,
						A.transform,
						B.transform,
						A.rb,
						B.rb
					};
				}
			}
			//SPHERE,BOX
			else {
				const ColliderProxy& sphereProxy = (A.type == FloraColliderType::SPHERE) ? A : B;
				const ColliderProxy& boxProxy = (A.type == FloraColliderType::SPHERE) ? B : A;

				glm::vec3 closestPoint = glm::clamp(sphereProxy.worldSphere.center, boxProxy.worldAABB.min, boxProxy.worldAABB.max);
				glm::vec3 delta = sphereProxy.worldSphere.center - closestPoint;
				float distSq = glm::length2(delta);
				float r = sphereProxy.worldSphere.radius;

				if (distSq < (r * r)) {
					glm::vec3 normal(0.0f, 1.0f, 0.0f);
					float penetration = 0.0f;

					if (distSq > 0.00001f) {
						float dist = std::sqrt(distSq);
						normal = delta / dist;
						penetration = r - dist;
					}
					else {
						// Sphere center is inside the Box
						glm::vec3 localDelta = sphereProxy.worldSphere.center - boxProxy.worldAABB.getCenter();
						glm::vec3 overlap = boxProxy.worldAABB.getHalfExtents() - glm::abs(localDelta);
						if (overlap.x < overlap.y && overlap.x < overlap.z) {
							penetration = overlap.x + r;
							normal = glm::vec3((localDelta.x >= 0.0f) ? 1.0f : -1.0f, 0.0f, 0.0f);
						}
						else if (overlap.y < overlap.z) {
							penetration = overlap.y + r;
							normal = glm::vec3(0.0f, (localDelta.y >= 0.0f) ? 1.0f : -1.0f, 0.0f);
						}
						else {
							penetration = overlap.z + r;
							normal = glm::vec3(0.0f, 0.0f, (localDelta.z >= 0.0f) ? 1.0f : -1.0f);
						}
					}

					contacts[contactCount++] = ContactManifold{
						normal,
						penetration,
						sphereProxy.transform,
						boxProxy.transform,
						sphereProxy.rb,
						boxProxy.rb
					};
				}
			}
		}
	}

	//Contact Solvation
	for (size_t i = 0; i < contactCount; ++i) {
		const ContactManifold& c = contacts[i];

		RigidBodyComponent* rbA = c.rbA;
		RigidBodyComponent* rbB = c.rbB;

		float invMassA = (rbA && !rbA->isKinematic) ? rbA->invMass : 0.0f;
		float invMassB = (rbB && !rbB->isKinematic) ? rbB->invMass : 0.0f;
		float totalInvMass = invMassA + invMassB;

		if (totalInvMass <= 0.0f) continue;

		const float slop = 0.005f;
		const float percent = 0.8f;
		float corrMag = glm::max(c.penetration - slop, 0.0f) / totalInvMass * percent;
		glm::vec3 correction = c.normal * corrMag;

		if (invMassA > 0.0f && c.transformA) {
			c.transformA->position += correction * invMassA;
		}
		if (invMassB > 0.0f && c.transformB) {
			c.transformB->position -= correction * invMassB;
		}

		glm::vec3 velA = rbA ? rbA->velocity : glm::vec3(0.0f);
		glm::vec3 velB = rbB ? rbB->velocity : glm::vec3(0.0f);
		glm::vec3 relVel = velA - velB;

		float velAlongNormal = glm::dot(relVel, c.normal);
		if (velAlongNormal > 0.0f) continue;

		float e = rbA ? rbA->restitution : 0.5f;
		if (rbB) e = glm::min(e, rbB->restitution);

		if (glm::abs(velAlongNormal) < 0.5f) e = 0.0f;

		float j = -(1.0f + e) * velAlongNormal;
		j /= totalInvMass;

		glm::vec3 impulse = j * c.normal;

		if (rbA && invMassA > 0.0f) rbA->applyImpulse(impulse);
		if (rbB && invMassB > 0.0f) rbB->applyImpulse(-impulse);
	}
}
