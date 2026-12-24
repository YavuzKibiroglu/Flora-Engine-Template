#ifndef XBOXMAIN_H
#define XBOXMAIN_H

#include "pch.h"
#include "DeviceResources.h"
#include <iostream>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <chrono>

#include "FileSystem_Xbox.hpp"
#include "Shader_DX.hpp"
#include "DirectMemory.hpp"
#include "Renderer_DX.hpp"
#include "Texture_DX.hpp"
#include "Sampler_DX.hpp"

#include "camera/FloraCamera.h"
#include "PAL/IO/FloraImage.h"

#include "scene/FloraScene.h"
#include "scene/FloraMesh.h"
#include "scene/FloraMaterial.h"
#include "scene/FloraModel.h"
#include "scene/FloraDebugManager.h"
#include "physics/FloraPhysicsSystem.h"
#include "memory/LinearArena.h"

class Input_Xbox;
class Window_Xbox;

class XboxMain : public DX::IDeviceNotify {
public:
	XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources,
		Input_Xbox* input,
		Window_Xbox* window);
	~XboxMain();

	virtual void OnDeviceLost();
	virtual void OnDeviceRestored();

	void changeBackgroundColor(float r, float g, float b, float a);
	void update();
	bool Render();

private:
	std::shared_ptr<DX::DeviceResources> m_deviceResources;
	Input_Xbox* m_input;
	Window_Xbox* m_window;

	std::unique_ptr<Renderer_DX> m_renderer;
	std::unique_ptr<FloraDebugManager> m_debugManager;
	std::unique_ptr<Shader_DX> m_triangleShader;
	std::unique_ptr<Shader_DX> m_debugShader;
	std::unique_ptr<Shader_DX> m_skyboxShader;
	std::unique_ptr<FloraCubemap> m_skyboxCubemap;
	std::unique_ptr<Texture_DX> m_texture;
	std::unique_ptr<Sampler_DX> m_sampler;

	std::shared_ptr<FloraCamera> m_camera;
	std::unique_ptr<FloraScene> m_scene;
	FloraEntity m_cubeEntity;
	std::shared_ptr<FloraModel> m_trollModel;
	std::shared_ptr<FloraModel> m_sphereModel;
	FloraEntity m_trollEntity;
	FloraEntity m_ball;

	FloraPhysicsSystem m_physicsSystem;
	std::unique_ptr<FloraLinearArena> m_frameArena;

	float m_totalTime = 0.0f;
	std::chrono::steady_clock::time_point m_lastTime;
	float bg[4];
};

#endif // !XBOXMAIN_H
