#include "pch.h"
#include "XboxMain.h"

XboxMain::XboxMain(const std::shared_ptr<DX::DeviceResources>& deviceResources) : m_deviceResources(deviceResources)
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

void XboxMain::update()
{
	//std::cout << "Hello World" << std::endl;
}

bool XboxMain::Render()
{
	ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();

	D3D11_VIEWPORT viewport = m_deviceResources->GetScreenViewport();
	context->RSSetViewports(1, &viewport);

	ID3D11RenderTargetView* const targets[1] = { m_deviceResources->GetBackBufferRenderTargetView() };
	context->OMSetRenderTargets(1, targets, m_deviceResources->GetDepthStencilView());

	context->ClearRenderTargetView(m_deviceResources->GetBackBufferRenderTargetView(), DirectX::Colors::Blue);
	context->ClearDepthStencilView(m_deviceResources->GetDepthStencilView(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,1.0f,0.0f);

	return true;
}
