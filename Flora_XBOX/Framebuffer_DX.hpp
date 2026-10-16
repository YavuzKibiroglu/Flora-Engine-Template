#ifndef FRAMEBUFFER_DX_HPP
#define FRAMEBUFFER_DX_HPP

#include "pch.h"
#include "PAL/RHI/FloraFramebuffer.h"
#include "Texture_DX.hpp"
#include "DirectXHelper.h"

class Framebuffer_DX : public FloraFramebuffer {

public:
	Framebuffer_DX(ID3D11Device* device, ID3D11DeviceContext* context,const FloraFramebufferDesc& desc)
		: FloraFramebuffer(desc),m_context(context) 
	{

#ifdef _DEBUG
		assert(m_desc.width > 0 && m_desc.height > 0 && "Framebuffer dimensions must be > 0!");
#endif // _DEBUG

		if (m_desc.colorFormat != FloraFramebufferFormat::NONE) {
			D3D11_TEXTURE2D_DESC texDesc = {};
			texDesc.Width = m_desc.width;
			texDesc.Height = m_desc.height;
			texDesc.MipLevels = 1;
			texDesc.ArraySize = 1;
			texDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			texDesc.SampleDesc.Count = 1;
			texDesc.SampleDesc.Quality = 0;
			texDesc.Usage = D3D11_USAGE_DEFAULT;
			texDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

			Microsoft::WRL::ComPtr<ID3D11Texture2D> colorTex;
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, nullptr, &colorTex));
			DX::ThrowIfFailed(device->CreateRenderTargetView(colorTex.Get(), nullptr, &m_rtv));
			
			Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> colorSrv;
			DX::ThrowIfFailed(device->CreateShaderResourceView(colorTex.Get(), nullptr, &colorSrv));
			
			FloraTextureDesc colDesc;
			colDesc.width = m_desc.width;
			colDesc.height = m_desc.height;
			colDesc.format = FloraTextureFormat::RGBA8_UNORM;
			m_colorTexture = std::make_unique<Texture_DX>(colorTex, colorSrv, colDesc);

		}

		if (m_desc.depthFormat != FloraFramebufferFormat::NONE) {
			bool is32F = (m_desc.depthFormat == FloraFramebufferFormat::DEPTH32F);
			D3D11_TEXTURE2D_DESC texDesc = {};
			texDesc.Width = m_desc.width;
			texDesc.Height = m_desc.height;
			texDesc.MipLevels = 1;
			texDesc.ArraySize = 1;
			texDesc.Format = is32F ? DXGI_FORMAT_R32_TYPELESS : DXGI_FORMAT_R24G8_TYPELESS;
			texDesc.SampleDesc.Count = 1;
			texDesc.SampleDesc.Quality = 0;
			texDesc.Usage = D3D11_USAGE_DEFAULT;
			texDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
			

			Microsoft::WRL::ComPtr<ID3D11Texture2D> depthTex;
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, nullptr, &depthTex));

			D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
			dsvDesc.Format = is32F ? DXGI_FORMAT_D32_FLOAT : DXGI_FORMAT_D24_UNORM_S8_UINT;
			dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
			DX::ThrowIfFailed(device->CreateDepthStencilView(depthTex.Get(), &dsvDesc, &m_dsv));



			D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
			srvDesc.Format = is32F ? DXGI_FORMAT_R32_FLOAT : DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
			srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			srvDesc.Texture2D.MipLevels = 1;

			Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> depthSrv;
			DX::ThrowIfFailed(device->CreateShaderResourceView(depthTex.Get(), &srvDesc, &depthSrv));

			FloraTextureDesc dDesc;
			dDesc.width = m_desc.width;
			dDesc.height = m_desc.height;
			m_depthTexture = std::make_unique<Texture_DX>(depthTex, depthSrv, dDesc);
		}

		m_viewport.TopLeftX = 0.0f;
		m_viewport.TopLeftY = 0.0f;
		m_viewport.Width = static_cast<float>(m_desc.width);
		m_viewport.Height = static_cast<float>(m_desc.height);
		m_viewport.MinDepth = 0.0f;
		m_viewport.MaxDepth = 1.0f;
	}

	~Framebuffer_DX() override = default;

	void bind() override {
		ID3D11RenderTargetView* rtvArray[1] = { m_rtv.Get() };
		m_context->OMSetRenderTargets(m_rtv ? 1 : 0, m_rtv ? rtvArray : nullptr, m_dsv.Get());
		m_context->RSSetViewports(1, &m_viewport);
	}

	void unbind() override {
		//Renderer_DX::bindFramebuffer(nullptr)
	}

	void clear(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f,float depth = 1.0f, uint8_t stencil = 0) override 
	{

		if (m_rtv) {
			const float clearColor[4] = { r, g, b, a };
			m_context->ClearRenderTargetView(m_rtv.Get(), clearColor);
		}

		if (m_dsv) {
			UINT clearFlags = D3D11_CLEAR_DEPTH;
			if (m_desc.depthFormat == FloraFramebufferFormat::DEPTH24_STENCIL8) {
				clearFlags |= D3D11_CLEAR_STENCIL;
			}
			m_context->ClearDepthStencilView(m_dsv.Get(), clearFlags, depth, stencil);
		}
	}

	FloraTexture2D* getColorTexture() const override { return m_colorTexture.get(); }
	FloraTexture2D* getDepthTexture() const override { return m_depthTexture.get(); }

private:
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_context;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_rtv;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_dsv;
	D3D11_VIEWPORT m_viewport{};
	std::unique_ptr<Texture_DX> m_colorTexture;
	std::unique_ptr<Texture_DX> m_depthTexture;
};

#endif // !FRAMEBUFFER_DX_HPP

