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

	ID3D11Device3* device = m_deviceResources->GetD3DDevice();
	ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();

	m_triangleShader = std::make_unique<Shader_DX>(
		"Triangle",
		"Assets/shaders/triangle_vs.cso",
		"Assets/shaders/triangle_ps.cso",
		device,
		context
	);

	m_vertexBuffer = std::make_unique<DirectMemory>(device,
		context,
		FloraBufferType::VERTEX,
		sizeof(triangleVertices),
		triangleVertices,
		FloraBufferUsage::STATIC);

	m_constantBuffer = std::make_unique<DirectMemory>(device,
		context,
		FloraBufferType::CONSTANT,
		sizeof(TransformData),
		&m_transformData, FloraBufferUsage::STATIC);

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
	if (m_input != nullptr) {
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
	}
#endif

	m_totalTime += 0.016f;
	m_transformData.offset[0] = std::sin(m_totalTime) * 0.5f;
}

bool XboxMain::Render()
{
	ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();

	D3D11_VIEWPORT viewport = m_deviceResources->GetScreenViewport();
	context->RSSetViewports(1, &viewport);

	ID3D11RenderTargetView* const targets[1] = { m_deviceResources->GetBackBufferRenderTargetView() };
	context->OMSetRenderTargets(1, targets, m_deviceResources->GetDepthStencilView());

	context->ClearRenderTargetView(m_deviceResources->GetBackBufferRenderTargetView(), bg);
	context->ClearDepthStencilView(m_deviceResources->GetDepthStencilView(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

	m_triangleShader->bind();

	UINT stride = 6 * sizeof(float);
	UINT offset = 0;
	ID3D11Buffer* vBuffer = m_vertexBuffer->buffer.Get();
	context->IASetVertexBuffers(0, 1, &vBuffer, &stride, &offset);
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	m_constantBuffer->updateStruct(m_transformData);
	m_constantBuffer->bind(0);

	context->Draw(3, 0);

	return true;
}
