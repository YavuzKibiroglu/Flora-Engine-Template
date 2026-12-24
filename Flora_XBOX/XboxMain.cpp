#include "pch.h"
#include "XboxMain.h"
#include "Input_Xbox.hpp"
#include "Window_Xbox.hpp"


XboxMain::XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources,
	Input_Xbox* input,
	Window_Xbox* window) : m_deviceResources(deviceResources), m_input(input), m_window(window)
{
	m_renderer = std::make_unique<Renderer_DX>(m_deviceResources);
	m_frameArena = std::make_unique<FloraLinearArena>(FLORA_MB(4));
	m_camera = std::make_shared<FloraCamera>(glm::vec3(0.0f, 0.0f, 3.0f));


	m_scene = std::make_unique<FloraScene>(m_renderer.get());
	m_scene->setCamera(m_camera);

	ID3D11Device3* device = m_deviceResources->GetD3DDevice();
	ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();

	FloraVertexLayout layout = {
		{ "POSITION", FloraVertexAttributeType::FLOAT3},
		{ "NORMAL",   FloraVertexAttributeType::FLOAT3},
		{ "TEXCOORD", FloraVertexAttributeType::FLOAT2},
		{ "TANGENT", FloraVertexAttributeType::FLOAT3}
	};

	m_triangleShader = std::make_unique<Shader_DX>(
		"Triangle",
		"Assets/shaders/triangle_vs.cso",
		"Assets/shaders/triangle_ps.cso",
		layout,
		device,
		context
	);

	m_debugShader = std::make_unique<Shader_DX>(
		"Debug",
		"Assets/shaders/DebugShader_vs.cso",
		"Assets/shaders/DebugShader_ps.cso",
		FloraVertexLayout{
			{ "POSITION", FloraVertexAttributeType::FLOAT3 },
			{ "COLOR",   FloraVertexAttributeType::FLOAT3 }
		},
		device,
		context
	);

	m_skyboxShader = std::make_unique<Shader_DX>(
		"Skybox",
		"Assets/shaders/SkyboxShader_vs.cso",
		"Assets/shaders/SkyboxShader_ps.cso",
		FloraVertexLayout{
			{ "POSITION", FloraVertexAttributeType::FLOAT3 }
		},
		device,
		context
	);

	{
		const std::array<std::string, 6> skyboxPaths = {
			"Assets/textures/skybox/right.jpg",
			"Assets/textures/skybox/left.jpg",
			"Assets/textures/skybox/top.jpg",
			"Assets/textures/skybox/bottom.jpg",
			"Assets/textures/skybox/front.jpg",
			"Assets/textures/skybox/back.jpg"
		};

		std::array<FloraImage, 6> skyboxImages;
		std::array<const void*, 6> skyboxData = {};
		for (size_t i = 0; i < 6; ++i) {
			skyboxImages[i] = FloraImage(skyboxPaths[i]);
			skyboxData[i] = skyboxImages[i].getData();
		}

		if (skyboxImages[0].isValid()) {
			FloraTextureDesc skyboxDesc;
			skyboxDesc.width = skyboxImages[0].getWidth();
			skyboxDesc.height = skyboxImages[0].getHeight();
			skyboxDesc.format = FloraTextureFormat::RGBA8_UNORM;
			skyboxDesc.generateMipmaps = true;
			m_skyboxCubemap = m_renderer->createCubemap(skyboxDesc, skyboxData);
		}
	}

	m_debugManager = std::make_unique<FloraDebugManager>(*m_frameArena, m_renderer.get(), m_debugShader.get());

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

	auto cubeMesh = FloraMesh::createCube(m_renderer.get());
	auto cubeMaterial = std::make_shared<FloraMaterial>(m_texture.get(), m_sampler.get());

	m_cubeEntity = m_scene->createEntity("Crate");
	m_cubeEntity.addComponent<MeshRendererComponent>(cubeMesh, cubeMaterial);
	m_cubeEntity.getTransform().position = glm::vec3(-2.5f, 5.0f, 0.0f);
	m_cubeEntity.addComponent<RigidBodyComponent>(2.0f, 0.6f, true);
	m_cubeEntity.addComponent<BoxColliderComponent>(glm::vec3(0.5f));

	m_trollModel = FloraModel::loadFromFile(m_renderer.get(), "Assets/models/lotr_troll/scene.gltf");
	m_sphereModel = FloraModel::loadFromFile(m_renderer.get(), "Assets/models/sphere/scene.gltf");

	m_trollEntity = m_scene->createEntity("Troll");
	m_trollEntity.getTransform().position = glm::vec3(0.0f, -1.5f, 0.0f);
	m_trollEntity.getTransform().scale = glm::vec3(0.01f);
	m_trollEntity.addComponent<MeshRendererComponent>(m_trollModel);

	FloraEntity sunEntity = m_scene->createEntity("Sun");

	sunEntity.addComponent<DirectionalLightComponent>(
		glm::vec3(-0.4f, -1.0f, -0.3f), // Sun shining from camera towards model
		glm::vec3(4.0f, 3.8f, 3.5f),  // Warm HDR sunlight for PBR
		0.03f                          // ambient light
	);

	auto planeMesh = FloraMesh::createPlane(m_renderer.get(), 20.0f, 20.0f, 10.0f);
	auto planeMaterial = std::make_shared<FloraMaterial>(m_texture.get(), m_sampler.get());

	FloraEntity floorEntity = m_scene->createEntity("Floor");
	floorEntity.getTransform().position = glm::vec3(0.0f, -3.5f, 0.0f);
	floorEntity.addComponent<MeshRendererComponent>(planeMesh, planeMaterial);
	floorEntity.addComponent<PlaneColliderComponent>(glm::vec3(0.0f, 1.0f, 0.0f), 0.0f);

	FloraEntity redLamp = m_scene->createEntity("Red Lamp");
	redLamp.getTransform().position = glm::vec3(2.0f, 0.5f, 0.5f);
	redLamp.addComponent<PointLightComponent>(
		glm::vec3(1.0f, 0.1f, 0.1f), // Color: Red
		25.0f,                        // PBR HDR Intensity
		10.0f                         // Range
	);

	FloraEntity spotLight = m_scene->createEntity("Flashlight");
	spotLight.getTransform().position = glm::vec3(0.0f, 2.5f, 0.0f);
	spotLight.addComponent<SpotLightComponent>(
		glm::vec3(0.0f, -1.0f, 0.0f), // Direction: Pointing down
		glm::vec3(0.2f, 0.6f, 1.0f),  // Color: Cyan/Blue
		12.0f,                         // PBR HDR Intensity
		12.0f,                         // Range
		15.0f,                         // Inner angle
		25.0f                          // Outer angle 
	);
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

			if (m_input->getKeyboard()->keyWentDown(FloraKey::F)) {
				static int ballCount = 0;
				m_ball = m_scene->createEntity("Ball_" + std::to_string(++ballCount));
				const float ballRadius = 0.35f;
				m_ball.getTransform().position = m_camera->getPosition() + m_camera->getForward() * 0.8f;
				m_ball.getTransform().scale = glm::vec3(ballRadius);
				m_ball.addComponent<MeshRendererComponent>(m_sphereModel);

				auto& rb = m_ball.addComponent<RigidBodyComponent>(1.5f, 0.75f, true);
				rb.velocity = m_camera->getForward() * 20.0f;
				m_ball.addComponent<SphereColliderComponent>(1.0f);
			}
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

	m_physicsSystem.update(m_scene.get(), dt, *m_frameArena);

	// m_cubeEntity.getTransform().rotation.x += 30.0f * dt;
	// m_cubeEntity.getTransform().rotation.y += 30.0f * dt;
	// m_cubeEntity.getTransform().rotation.z += 30.0f * dt;

	if (m_ball.isValid()) {
		m_debugManager->addSphere(m_ball.getTransform().position, 0.40, glm::vec3(1.0f, 0.0f, 0.0f));
	}


}

bool XboxMain::Render()
{
	m_renderer->beginFrame();
	m_renderer->clear(bg[0], bg[1], bg[2], bg[3]);
	D3D11_VIEWPORT vp = m_deviceResources->GetScreenViewport();
	float aspect = vp.Width / vp.Height;

	m_scene->render(m_renderer.get(), m_triangleShader.get(), aspect);
	m_scene->renderSkybox(m_renderer.get(), m_skyboxShader.get(), m_skyboxCubemap.get(), aspect);

	glm::mat4 viewProj = m_camera->getProjectionMatrix(aspect) * m_camera->getViewMatrix();
	m_debugManager->Flush(viewProj);

	m_renderer->endFrame();

	m_frameArena->reset();
	return true;
}
