#include "pch.h"
#include "XboxMain.h"
#include "Input_Xbox.hpp"
#include "Window_Xbox.hpp"


XboxMain::XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources,
	Input_Xbox* input,
	Window_Xbox* window) : m_deviceResources(deviceResources), m_input(input), m_window(window)
{
	float triangleVertices[] = {
		//   X,     Y,    Z,       R,    G,    B
		 0.0f,  0.5f, 0.0f,    1.0f, 0.0f, 0.0f, // Top vertex (Red)
		 0.5f, -0.5f, 0.0f,    0.0f, 1.0f, 0.0f, // Bottom-right vertex (Green)
		-0.5f, -0.5f, 0.0f,    0.0f, 0.0f, 1.0f  // Bottom-left vertex (Blue)
	};

	float cubeVertices[] = {
		//  Position (X,Y,Z)        Normal (X,Y,Z)          UV (U,V)
		// Front Face (Facing +Z)
		-0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 1.0f,
		// Back Face (Facing -Z)
		 0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 0.0f,
		-0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 1.0f,
		 // Left Face (Facing -X)
		 -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 0.0f,
		 -0.5f, -0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 0.0f,
		 -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 1.0f,
		 -0.5f,  0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 1.0f,
		 // Right Face (Facing +X)
		  0.5f, -0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 0.0f,
		  0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 0.0f,
		  0.5f,  0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 1.0f,
		  0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 1.0f,
		  // Top Face (Facing +Y)
		  -0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 0.0f,
		   0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 0.0f,
		   0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 1.0f,
		  -0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 1.0f,
		  // Bottom Face (Facing -Y)
		  -0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 0.0f,
		   0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 0.0f,
		   0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 1.0f,
		  -0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 1.0f
	};

	uint32_t cubeIndices[] = {
		 0,  1,  2,   0,  2,  3, // Front
		 4,  5,  6,   4,  6,  7, // Back
		 8,  9, 10,   8, 10, 11, // Left
		12, 13, 14,  12, 14, 15, // Right
		16, 17, 18,  16, 18, 19, // Top
		20, 21, 22,  20, 22, 23  // Bottom
	};

	m_layout = {
		{ "POSITION", FloraVertexAttributeType::FLOAT3},
		{ "NORMAL", FloraVertexAttributeType::FLOAT3},
		{ "TEXCOORD", FloraVertexAttributeType::FLOAT2}
	};


	ID3D11Device3* device = m_deviceResources->GetD3DDevice();
	ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();


	m_triangleShader = std::make_unique<Shader_DX>(
		"Triangle",
		"Assets/shaders/triangle_vs.cso",
		"Assets/shaders/triangle_ps.cso",
		m_layout,
		device,
		context
	);

#pragma region Texture
	FloraImage image("Assets/textures/container.jpg");
	
	FloraTextureDesc texDesc;
	texDesc.width = image.getWidth();
	texDesc.height = image.getHeight();
	texDesc.format = FloraTextureFormat::RGBA8_UNORM;
	texDesc.generateMipmaps = true;

	m_texture = std::make_unique<Texture_DX>(device, context, texDesc, image.getData());

	FloraSamplerDesc samplerDesc;
	samplerDesc.filter = FloraSamplerFilter::LINEAR;
	m_sampler = std::make_unique<Sampler_DX>(device, samplerDesc);

#pragma endregion

	m_vertexBuffer = std::make_unique<DirectMemory>(device,
		context,
		FloraBufferType::VERTEX,
		sizeof(cubeVertices),
		cubeVertices,
		FloraBufferUsage::STATIC);

	m_indexBuffer = std::make_unique<DirectMemory>(device,
		context,
		FloraBufferType::INDEX, sizeof(cubeIndices), cubeIndices,
		FloraBufferUsage::STATIC);

	m_constantBuffer = std::make_unique<DirectMemory>(device,
		context,
		FloraBufferType::CONSTANT,
		sizeof(TransformData),
		&m_transformData, FloraBufferUsage::STATIC);

	m_lightBuffer = std::make_unique<DirectMemory>(device, context, FloraBufferType::CONSTANT,
		sizeof(LightData), &m_lightData, FloraBufferUsage::STATIC);

	m_renderer = std::make_unique<Renderer_DX>(m_deviceResources);

	m_camera = std::make_unique<FloraCamera>(glm::vec3(0.0f, 0.0f, 3.0f));

}

XboxMain::~XboxMain()
{
}

void XboxMain::OnDeviceLost()
{
}

void XboxMain::OnDeviceRestored()
{
}

void XboxMain::changeBackgroundColor(float r, float g, float b, float a)
{
	bg[0] = r;
	bg[1] = g;
	bg[2] = b;
	bg[3] = a;
}

void XboxMain::update()
{

#ifdef _DEBUG
	/*if (m_input != nullptr) {
		if (m_input->getKeyboard() != nullptr) {
			if (m_input->getKeyboard()->keyWentDown(FloraKey::Space)) {
				std::cout << "Space key pressed!" << std::endl;
			}
			if (m_input->getKeyboard()->keyWentDown(FloraKey::Escape)) {
				m_window->setWindowClosed(true);
			}
			if (m_input->getKeyboard()->keyWentDown(FloraKey::A))
			{
				std::cout << "A key pressed!" << std::endl;
			}
		}

		if (m_input->getMouse() != nullptr) {
			if (m_input->getMouse()->buttonWentDown(FloraMouseButton::LEFT)) {
				std::cout << "Left mouse button clicked!" << std::endl;
			}
			if (m_input->getMouse()->buttonWentDown(FloraMouseButton::RIGHT)) {
				std::cout << "Right mouse button clicked!" << std::endl;
			}
			if (m_input->getMouse()->buttonWentDown(FloraMouseButton::MIDDLE)) {
				std::cout << "Middle mouse button clicked!" << std::endl;
			}

			double dx = m_input->getMouse()->getDX();
			double dy = m_input->getMouse()->getDY();
			if (dx != 0 || dy != 0) {
				std::cout << "Mouse moved - Pos: (" << m_input->getMouse()->getMouseX() << ", " << m_input->getMouse()->getMouseY()
					<< ") Delta: (" << dx << ", " << dy << ")" << std::endl;
			}

			double scrollDy = m_input->getMouse()->getScrollDY();
			if (scrollDy != 0) {
				std::cout << "Mouse wheel scrolled: " << scrollDy << std::endl;
			}
		}
	}*/
#endif

	auto currentTime = std::chrono::steady_clock::now();
	float dt = std::chrono::duration<float>(currentTime - m_lastTime).count();
	m_lastTime = currentTime;
	if (dt > 0.1f) dt = 0.016f;

	m_totalTime += dt;

	auto applyDeadzone = [](float value, float threshold = 0.18f) -> float {
		if (std::abs(value) < threshold) return 0.0f;
		return value;
		};

	if (m_input != nullptr) {

		float forward = 0.0f;
		float strafe = 0.0f;
		float up = 0.0f;

		if (m_input->getKeyboard() != nullptr) {
			if (m_input->getKeyboard()->key(FloraKey::W)) forward += 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::S)) forward -= 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::D)) strafe += 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::A)) strafe -= 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::Space)) up += 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::Shift)) up -= 1.0f;
			if (m_input->getKeyboard()->key(FloraKey::Escape)) m_window->setWindowClosed(true);
		}

		if (m_input->getGamepad() != nullptr) {
			m_input->getGamepad()->update();

			strafe += applyDeadzone(m_input->getGamepad()->axisState(0));
			forward += applyDeadzone(m_input->getGamepad()->axisState(1));

			if (m_input->getGamepad()->buttonState(5)) up += 1.0f; // RB
			if (m_input->getGamepad()->buttonState(4)) up -= 1.0f; // LB

			// Look: Right Stick
			float lookX = applyDeadzone(m_input->getGamepad()->axisState(2));
			float lookY = applyDeadzone(m_input->getGamepad()->axisState(3));
			if (lookX != 0.0f || lookY != 0.0f) {
				const float stickTurnSpeed = 1200.0f;
				m_camera->rotate(lookX * stickTurnSpeed * dt, lookY * stickTurnSpeed * dt);
			}
		}

		m_camera->move(forward, strafe, up, dt);

		if (m_input->getMouse() != nullptr) {
			float dx = (float)m_input->getMouse()->getDX();
			float dy = (float)m_input->getMouse()->getDY();
			if (dx != 0.0f || dy != 0.0f) {
				m_camera->rotate(dx, dy);
			}
			float scrollDy = (float)m_input->getMouse()->getScrollDY();
			if (scrollDy != 0.0f) {
				m_camera->zoom(scrollDy);
			}
		}
	}

	glm::mat4 model = glm::rotate(glm::mat4(1.0f), m_totalTime * 0.5f, glm::vec3(0.5f, 1.0f, 0.0f));
	glm::mat4 view = m_camera->getViewMatrix();

	D3D11_VIEWPORT vp = m_deviceResources->GetScreenViewport();
	float aspect = vp.Width / vp.Height;
	glm::mat4 proj = m_camera->getProjectionMatrix(aspect);

	m_transformData.mvp = proj * view * model;
	m_transformData.model = model;

	m_lightData.cameraPos = m_camera->getPosition();
}

bool XboxMain::Render()
{


	m_renderer->beginFrame();
	m_renderer->clear(bg[0], bg[1], bg[2], bg[3]);

	m_renderer->bindShader(m_triangleShader.get());

	m_constantBuffer->updateStruct(m_transformData);
	m_lightBuffer->updateStruct(m_lightData);

	m_renderer->bindConstantBuffer(m_constantBuffer.get(), 0);
	m_renderer->bindConstantBuffer(m_lightBuffer.get(), 1);

	m_renderer->bindTexture(0, m_texture.get());
	m_renderer->bindSampler(0, m_sampler.get());

	m_renderer->bindVertexBuffer(m_vertexBuffer.get(), m_layout);

	m_renderer->bindIndexBuffer(m_indexBuffer.get());
	m_renderer->drawIndexed(36);


	m_renderer->endFrame();
	return true;
}
