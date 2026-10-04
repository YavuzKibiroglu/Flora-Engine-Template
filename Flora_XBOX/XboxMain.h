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

struct alignas(16) TransformData {
	glm::mat4 mvp = glm::mat4(1.0f);
};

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

	std::unique_ptr<Shader_DX> m_triangleShader;
	std::unique_ptr<DirectMemory> m_vertexBuffer;
	std::unique_ptr<DirectMemory> m_constantBuffer;
	std::unique_ptr<DirectMemory> m_indexBuffer;

	std::unique_ptr<Texture_DX> m_texture;
	std::unique_ptr<Sampler_DX> m_sampler;

	std::unique_ptr<Renderer_DX> m_renderer;

	FloraVertexLayout m_layout;
	TransformData m_transformData;
	
	float m_totalTime;

	std::unique_ptr<FloraCamera> m_camera;
	std::chrono::steady_clock::time_point m_lastTime;


	float bg[4];

};

#endif // !XBOXMAIN_H
