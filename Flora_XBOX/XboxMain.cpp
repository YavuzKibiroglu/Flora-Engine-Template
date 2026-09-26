#include "pch.h"
#include "XboxMain.h"
#include "Input_Xbox.hpp"
#include "Window_Xbox.hpp"

XboxMain::XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources,
	Input_Xbox* input,
	Window_Xbox* window) : m_deviceResources(deviceResources), m_input(input), m_window(window)
{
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

	return true;
}
