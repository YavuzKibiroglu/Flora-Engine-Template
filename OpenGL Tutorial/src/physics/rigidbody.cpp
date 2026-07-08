#include "rigidbody.h"


bool RigidBody::operator==(RigidBody rb) {
	return instanceId == rb.instanceId;
}

bool RigidBody::operator==(std::string id) {
	return instanceId == id;
}

RigidBody::RigidBody(){}

RigidBody::RigidBody(std::string modelId, glm::vec3 size, float mass, glm::vec3 pos)
	: modelId(modelId),size(size),mass(mass),pos(pos),velocity(0.0f),acceleration(0.0f),state(0){
}

void RigidBody::update(float dt) {
	pos += velocity * dt + 0.5f * acceleration * dt * dt;
	velocity += acceleration * dt;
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
