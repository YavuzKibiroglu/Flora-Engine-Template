#ifndef FLORACAMERA_H
#define FLORACAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class FloraCamera {
public:
	FloraCamera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f),
		glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = -90.0f, float pitch = 0.0f);

	glm::mat4 getViewMatrix() const;
	glm::mat4 getProjectionMatrix(float aspectRadio) const;

	void move(float forwardAxis, float strafeAxis, float upAxis, float dt);
	void rotate(float deltaYaw, float deltaPitch);
	void zoom(float deltaFov);

	const glm::vec3& getPosition() const { return m_position; }
	void setPosition(const glm::vec3& position) { m_position = position; }

	const glm::vec3& getForward() const { return m_forward; }
	const glm::vec3& getRight() const { return m_right; }
	const glm::vec3& getUp() const { return m_up; }

	float getFov() const { return m_fov; }
	void setFov(float fov) { m_fov = glm::clamp(fov, 1.0f, 90.0f); }

	float getMoveSpeed() const { return moveSpeed; }
	void setMoveSpeed(float speed) { moveSpeed = speed; }

	float getMouseSensitivity() const { return m_mouseSensitivity; }
	void setMouseSensitivity(float sens) { m_mouseSensitivity = sens; }

private:
	void updateCameraVectors();

	glm::vec3 m_position;
	glm::vec3 m_forward;
	glm::vec3 m_right;
	glm::vec3 m_up;
	glm::vec3 m_worlUp;

	float m_yaw;
	float m_pitch;

	float m_fov;
	float m_nearPlane;
	float m_farPlane;
	float moveSpeed;
	float m_mouseSensitivity;

};

#endif // !FLORACAMERA_H

