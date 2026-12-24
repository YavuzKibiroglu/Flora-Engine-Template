#ifndef RENDERER_DX_HPP
#define RENDERER_DX_HPP

#include "pch.h"

#include "PAL/RHI/FloraRenderer.h"
#include "DeviceResources.h"
#include "DirectMemory.hpp"
#include "Sampler_DX.hpp"
#include "Texture_DX.hpp"
#include "Framebuffer_DX.hpp"
#include "Cubemap_DX.hpp"

class Renderer_DX : public FloraRenderer {
public:
	Renderer_DX(const std::shared_ptr<DX::DeviceResources>& deviceResources) : m_deviceResources(deviceResources) {
		ID3D11Device* device = m_deviceResources->GetD3DDevice();

		const D3D11_CULL_MODE cullModes[static_cast<size_t>(FloraCullMode::COUNT)] = {
			D3D11_CULL_NONE,
			D3D11_CULL_FRONT,
			D3D11_CULL_BACK
		};

		for (size_t i = 0; i < static_cast<size_t>(FloraCullMode::COUNT); ++i) {
			D3D11_RASTERIZER_DESC rasterDesc = {};
			rasterDesc.FillMode = D3D11_FILL_SOLID;
			rasterDesc.CullMode = cullModes[i];
			rasterDesc.FrontCounterClockwise = TRUE;
			rasterDesc.DepthClipEnable = TRUE;
			device->CreateRasterizerState(&rasterDesc, &m_rasterStates[i]);
		}

		struct DepthPresetConfig {
			BOOL depthEnable;
			D3D11_DEPTH_WRITE_MASK writeMask;
			D3D11_COMPARISON_FUNC func;
		};

		const DepthPresetConfig depthConfigs[static_cast<size_t>(FloraDepthState::COUNT)] = {
			{ TRUE,  D3D11_DEPTH_WRITE_MASK_ALL,  D3D11_COMPARISON_LESS },       // DEFAULT_OPAQUE
			{ TRUE,  D3D11_DEPTH_WRITE_MASK_ZERO, D3D11_COMPARISON_LESS_EQUAL }, // SKYBOX
			{ TRUE,  D3D11_DEPTH_WRITE_MASK_ZERO, D3D11_COMPARISON_LESS },       // TRANSPARENT_READ_ONLY
			{ FALSE, D3D11_DEPTH_WRITE_MASK_ZERO, D3D11_COMPARISON_ALWAYS }      // NO_DEPTH_UI
		};

		for (size_t i = 0; i < static_cast<size_t>(FloraDepthState::COUNT); ++i) {
			D3D11_DEPTH_STENCIL_DESC dsDesc = {};
			dsDesc.DepthEnable = depthConfigs[i].depthEnable;
			dsDesc.DepthWriteMask = depthConfigs[i].writeMask;
			dsDesc.DepthFunc = depthConfigs[i].func;
			dsDesc.StencilEnable = FALSE;
			device->CreateDepthStencilState(&dsDesc, &m_depthStates[i]);
		}
	}

	~Renderer_DX() override = default;

	void beginFrame() override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		D3D11_VIEWPORT viewport = m_deviceResources->GetScreenViewport();
		context->RSSetViewports(1, &viewport);
		
		context->RSSetState(m_rasterStates[static_cast<size_t>(m_currentCullMode)].Get());
		context->OMSetDepthStencilState(m_depthStates[static_cast<size_t>(m_currentDepthState)].Get(), 0);

		ID3D11RenderTargetView* const targets[1] = {
			m_deviceResources->GetBackBufferRenderTargetView()
		};
		context->OMSetRenderTargets(1, targets, m_deviceResources->GetDepthStencilView());

		context->IASetPrimitiveTopology(m_dxTopology);
	}

	void endFrame() override {

	}

	void setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override {
		D3D11_VIEWPORT vp = {};
		vp.TopLeftX = static_cast<float>(x);
		vp.TopLeftY = static_cast<float>(y);
		vp.Width = static_cast<float>(width);
		vp.Height = static_cast<float>(height);
		vp.MinDepth = 0.0f;
		vp.MaxDepth = 1.0f;
		m_deviceResources->GetD3DDeviceContext()->RSSetViewports(1, &vp);
	}

	void clear(float r, float g, float b, float a = 1.0f, float depth = 1.0f, uint8_t stencil = 0) override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		const float color[4] = { r,g,b,a };

		ID3D11RenderTargetView* rtv = m_deviceResources->GetBackBufferRenderTargetView();
		if (rtv) {
			context->ClearRenderTargetView(rtv, color);
		}

		ID3D11DepthStencilView* dsv = m_deviceResources->GetDepthStencilView();
		if (dsv) {
			context->ClearDepthStencilView(dsv, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, depth, stencil);
		}
	}

	void changeDepthState(FloraDepthState state) override {
		size_t idx = static_cast<size_t>(state);
		if (idx >= static_cast<size_t>(FloraDepthState::COUNT) || state == m_currentDepthState) return;

		m_currentDepthState = state;
		m_deviceResources->GetD3DDeviceContext()->OMSetDepthStencilState(m_depthStates[idx].Get(), 0);
	}

	void changeCullMode(FloraCullMode mode) override {
		size_t idx = static_cast<size_t>(mode);
		if (idx >= static_cast<size_t>(FloraCullMode::COUNT) || mode == m_currentCullMode) return;

		m_currentCullMode = mode;
		m_deviceResources->GetD3DDeviceContext()->RSSetState(m_rasterStates[idx].Get());
	}

	void setPrimitiveTopology(FloraPrimitiveTopology topology) override {
		switch (topology) {
		case FloraPrimitiveTopology::TRIANGLE_LIST:
			m_dxTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
			break;
		case FloraPrimitiveTopology::TRIANGLE_STRIP:
			m_dxTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
			break;
		case FloraPrimitiveTopology::LINE_LIST:
			m_dxTopology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
			break;
		case FloraPrimitiveTopology::POINT_LIST:
			m_dxTopology = D3D11_PRIMITIVE_TOPOLOGY_POINTLIST;
			break;
		default:
			break;
		}

		m_deviceResources->GetD3DDeviceContext()->IASetPrimitiveTopology(m_dxTopology);
	}


	void bindShader(FloraShader* shader) override {
		if (shader) {
			shader->bind();
		}
		else {
			m_deviceResources->GetD3DDeviceContext()->VSSetShader(nullptr, nullptr, 0);
			m_deviceResources->GetD3DDeviceContext()->PSSetShader(nullptr, nullptr, 0);
		}
	}

	std::unique_ptr<FloraBuffer> createBuffer(
		FloraBufferType type,size_t size,
		const void* data = nullptr,FloraBufferUsage usage = FloraBufferUsage::STATIC) override {

		return std::make_unique<DirectMemory>(
			m_deviceResources->GetD3DDevice(),
			m_deviceResources->GetD3DDeviceContext(),
			type, size, data, usage
		);
	}

	std::unique_ptr<FloraTexture2D> createTexture2D(const FloraTextureDesc& desc, const void* data = nullptr) override {
		return std::make_unique<Texture_DX>(m_deviceResources->GetD3DDevice(), m_deviceResources->GetD3DDeviceContext(), desc, data);
	}

	std::unique_ptr<FloraSampler> createSampler(const FloraSamplerDesc& desc) override {
		return std::make_unique<Sampler_DX>(m_deviceResources->GetD3DDevice(), desc);
	}

	std::unique_ptr<FloraCubemap> createCubemap(const FloraTextureDesc& desc, const std::array<const void*, 6>& data) override {
		return std::make_unique<Cubemap_DX>(m_deviceResources->GetD3DDevice(), m_deviceResources->GetD3DDeviceContext(), desc, data);
	}

	void bindConstantBuffer(FloraBuffer* buffer, uint32_t slot = 0) override {
		if (buffer) {
			buffer->bind(slot);
		}
		else {
			ID3D11Buffer* nullBuffer = nullptr;
			m_deviceResources->GetD3DDeviceContext()->VSSetConstantBuffers(slot, 1, &nullBuffer);
			m_deviceResources->GetD3DDeviceContext()->PSSetConstantBuffers(slot, 1, &nullBuffer);
		}
	}

	void bindVertexBuffer(FloraBuffer* buffer, const FloraVertexLayout& layout, uint32_t slot = 0) override {
		if (!buffer) return;
		bindVertexBuffer(buffer, layout.getStride(), 0, slot);
	}


	void bindIndexBuffer(FloraBuffer* buffer, uint32_t offset = 0) override {
		if (!buffer) return;
		DirectMemory* dxBuf = static_cast<DirectMemory*>(buffer);
		if (dxBuf && dxBuf->buffer) {
			m_deviceResources->GetD3DDeviceContext()->IASetIndexBuffer(dxBuf->buffer.Get(), DXGI_FORMAT_R32_UINT, offset);
		}
	}

	std::unique_ptr<FloraFramebuffer> createFramebuffer(const FloraFramebufferDesc& desc) override {
		return std::make_unique<Framebuffer_DX>(m_deviceResources->GetD3DDevice(),
			m_deviceResources->GetD3DDeviceContext(),
			desc);
	}

	void bindFramebuffer(FloraFramebuffer* framebuffer) override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		if (framebuffer) {
			framebuffer->bind();
		}
		else {
			ID3D11RenderTargetView* const targets[1] = {
				m_deviceResources->GetBackBufferRenderTargetView()
			};

			context->OMSetRenderTargets(1, targets, m_deviceResources->GetDepthStencilView());
			D3D11_VIEWPORT viewport = m_deviceResources->GetScreenViewport();
			context->RSSetViewports(1, &viewport);
		}
	}

	void bindCubemap(uint32_t slot, FloraCubemap* cubemap) override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		if (cubemap) {
			Cubemap_DX* dxCubemap = static_cast<Cubemap_DX*>(cubemap);
			ID3D11ShaderResourceView* srv = dxCubemap->getSRV();
			context->PSSetShaderResources(slot, 1, &srv);
		}
		else {
			ID3D11ShaderResourceView* nullSRV = nullptr;
			context->PSSetShaderResources(slot, 1, &nullSRV);
		}
	}

	void bindTexture(uint32_t slot, FloraTexture2D* texture) override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		if (texture) {
			Texture_DX* dxTex = static_cast<Texture_DX*>(texture);
			ID3D11ShaderResourceView* srv = dxTex->getSRV();
			context->PSSetShaderResources(slot, 1, &srv);
		}
		else {
			ID3D11ShaderResourceView* nullSRV = nullptr;
			context->PSSetShaderResources(slot, 1, &nullSRV);
		}
	}

	void bindSampler(uint32_t slot, FloraSampler* sampler) override {
		ID3D11DeviceContext3* context = m_deviceResources->GetD3DDeviceContext();
		if (sampler) {
			Sampler_DX* dxSamp = static_cast<Sampler_DX*>(sampler);
			ID3D11SamplerState* samp = dxSamp->getSamplerState();
			context->PSSetSamplers(slot, 1, &samp);
		}
		else {
			ID3D11SamplerState* nullSamp = nullptr;
			context->PSSetSamplers(slot, 1, &nullSamp);
		}
	}

	void draw(uint32_t vertexCount, uint32_t startVertexLocation = 0) override {
		m_deviceResources->GetD3DDeviceContext()->Draw(vertexCount, startVertexLocation);
	}

	void drawIndexed(uint32_t indexCount, uint32_t startIndexLocation = 0, int32_t baseVertexLocation = 0) override {
		m_deviceResources->GetD3DDeviceContext()->DrawIndexed(indexCount, startIndexLocation, baseVertexLocation);
	}

private:
	std::shared_ptr<DX::DeviceResources> m_deviceResources;
	D3D11_PRIMITIVE_TOPOLOGY m_dxTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

	Microsoft::WRL::ComPtr<ID3D11RasterizerState> m_rasterStates[static_cast<size_t>(FloraCullMode::COUNT)];
	FloraCullMode m_currentCullMode = FloraCullMode::BACK;

	Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_depthStates[static_cast<size_t>(FloraDepthState::COUNT)];
	FloraDepthState m_currentDepthState = FloraDepthState::DEFAULT_OPAQUE;

	void bindVertexBuffer(FloraBuffer* buffer, uint32_t stride, uint32_t offset = 0, uint32_t slot = 0) {
		if (!buffer) return;
		DirectMemory* dxBuf = static_cast<DirectMemory*>(buffer);
		if (dxBuf && dxBuf->buffer) {
			ID3D11Buffer* b = dxBuf->buffer.Get();
			UINT s = stride;
			UINT o = offset;
			m_deviceResources->GetD3DDeviceContext()->IASetVertexBuffers(slot, 1, &b, &s, &o);
		}
	}
};


#endif // !RENDERER_DX_HPP

