#include "rigidbody.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>


bool RigidBody::operator==(RigidBody rb) {
	return instanceId == rb.instanceId;
}

bool RigidBody::operator==(std::string id) {
	return instanceId == id;
}


RigidBody::RigidBody(std::string modelId, glm::vec3 size, float mass, glm::vec3 pos,glm::vec3 rot)
	: modelId(modelId),size(size),mass(mass),pos(pos), rot(rot), velocity(0.0f), acceleration(0.0f), state(0),lastCollision(COLLISION_THRESHOLD),lastCollisionID("") {
	update(0.0f);
}

void RigidBody::update(float dt) {
	pos += velocity * dt + 0.5f * acceleration * dt * dt;
	velocity += acceleration * dt;

	glm::mat4 rotMat = glm::toMat4(glm::quat(rot));

	model = glm::translate(glm::mat4(1.0f), pos);
	model = model * rotMat;
	model = glm::scale(model, size);

	normalModel = glm::transpose(glm::inverse(glm::mat3(model))); // buna bak

	lastCollision += dt;
}

void RigidBody::applyForce(glm::vec3 force) {
	acceleration += force / mass;
}

void RigidBody::applyForce(glm::vec3 direction, float magnitude)
{
	acceleration += direction * magnitude / mass;
}

void RigidBody::applyAcceleration(glm::vec3 acc)
{
	acceleration += acc;
}

void RigidBody::applyAcceleration(glm::vec3 direction, float magnitude)
{
	acceleration += direction * magnitude;
}


void RigidBody::applyImpulse(glm::vec3 force, float dt)
{
	velocity += force / mass * dt;
}

void RigidBody::applyImpulse(glm::vec3 direction, float magnitude, float dt)
{
	velocity += (direction * magnitude) / mass * dt;
}


void RigidBody::transferEnergy(float joules,glm::vec3 direction)
{
	if (joules == 0) return;

	glm::vec3 deltaV = sqrt(2 * abs(joules) / mass) * direction;

	//how we add float to the vec3
	velocity += joules > 0 ? deltaV : -deltaV;
}

void RigidBody::handleCollision(RigidBody* inst, glm::vec3 norm)
{
	if (lastCollision >= COLLISION_THRESHOLD || lastCollisionID != inst->instanceId) {
		this->velocity = glm::reflect(this->velocity, glm::normalize(norm));
		lastCollision = 0.0f;
	}

	lastCollisionID = inst->instanceId;

}
