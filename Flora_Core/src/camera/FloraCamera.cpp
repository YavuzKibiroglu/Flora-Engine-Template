#include "FloraCamera.h"

FloraCamera::FloraCamera(glm::vec3 position, glm::vec3 worldUp, float yaw, float pitch)
	: m_position(position),
	m_worlUp(worldUp),
	m_yaw(yaw),
	m_pitch(pitch),
	m_fov(45.0f),
	m_nearPlane(0.1f),
	m_farPlane(100.0f),
	moveSpeed(3.5f),
	m_mouseSensitivity(0.1f)
{
	updateCameraVectors();
}

glm::mat4 FloraCamera::getViewMatrix() const
{
	return glm::lookAt(m_position, m_position + m_forward, m_up);
}

glm::mat4 FloraCamera::getProjectionMatrix(float aspectRadio) const
{
	return glm::perspectiveRH_ZO(glm::radians(m_fov), aspectRadio, m_nearPlane, m_farPlane);
}

void FloraCamera::move(float forwardAxis, float strafeAxis, float upAxis, float dt)
{
	float velocity = moveSpeed * dt;
	m_position += m_forward * forwardAxis * velocity;
	m_position += m_right * strafeAxis * velocity;
	m_position += m_worlUp * upAxis * velocity;
}

void FloraCamera::rotate(float deltaYaw, float deltaPitch)
{
	m_yaw += deltaYaw * m_mouseSensitivity;
	m_pitch += deltaPitch * m_mouseSensitivity;

	if (m_pitch > 89.0f) m_pitch = 89.0f;
	if (m_pitch < -89.0f) m_pitch = -89.0f;

	updateCameraVectors();
}

void FloraCamera::zoom(float deltaFov)
{
	setFov(m_fov - deltaFov);
}

void FloraCamera::updateCameraVectors()
{
	glm::vec3 direction;
	direction.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
	direction.y = sin(glm::radians(m_pitch));
	direction.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));

	m_forward = glm::normalize(direction);
	m_right = glm::normalize(glm::cross(m_forward, m_worlUp));
	m_up = glm::normalize(glm::cross(m_right, m_forward));
}
