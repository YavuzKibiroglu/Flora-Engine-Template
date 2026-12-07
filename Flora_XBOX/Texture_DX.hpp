#ifndef TEXTURE_DX_HPP
#define TEXTURE_DX_HPP

#include "pch.h"
#include "PAL/RHI/FloraTexture2D.h"
#include "DirectXHelper.h"

inline DXGI_FORMAT floraTextureFormatToDXGI(FloraTextureFormat format) {
	switch (format) {
	case FloraTextureFormat::R8_UNORM:
		return DXGI_FORMAT_R8_UNORM;
	case FloraTextureFormat::RGBA16_FLOAT:
		return DXGI_FORMAT_R16G16B16A16_FLOAT;
	case FloraTextureFormat::RGB8_UNORM:
	case FloraTextureFormat::RGBA8_UNORM:
	default:
		return DXGI_FORMAT_R8G8B8A8_UNORM;
	}
}

class Texture_DX : public FloraTexture2D {
public:
	Texture_DX(ID3D11Device* device, ID3D11DeviceContext* context,
		const FloraTextureDesc& desc, const void* initialData = nullptr) : FloraTexture2D(desc)
	{

		D3D11_TEXTURE2D_DESC texDesc = {};
		texDesc.Width = desc.width;
		texDesc.Height = desc.height;
		texDesc.MipLevels = desc.generateMipmaps ? 0 : 1;
		texDesc.ArraySize = 1;
		texDesc.Format = floraTextureFormatToDXGI(desc.format);
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Usage = D3D11_USAGE_DEFAULT;
		texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

		if (desc.generateMipmaps) {
			texDesc.BindFlags |= D3D11_BIND_RENDER_TARGET;
			texDesc.MiscFlags |= D3D11_RESOURCE_MISC_GENERATE_MIPS;
		}

		if (!desc.generateMipmaps && initialData) {
			D3D11_SUBRESOURCE_DATA subData = {};
			subData.pSysMem = initialData;
			subData.SysMemPitch = desc.width * 4; // 4 bytes per pixel
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, &subData, &m_texture));
		}
		else {
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, nullptr, &m_texture));
			if (initialData) {
				context->UpdateSubresource(m_texture.Get(), 0, nullptr, initialData, desc.width * 4, 0);
			}
		}

		// Create the Shader Resource View (SRV) for the pixel shader
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Format = texDesc.Format;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MostDetailedMip = 0;
		srvDesc.Texture2D.MipLevels = desc.generateMipmaps ? -1 : 1;
		DX::ThrowIfFailed(device->CreateShaderResourceView(m_texture.Get(), &srvDesc, &m_srv));
		if (desc.generateMipmaps && initialData && context) {
			context->GenerateMips(m_srv.Get());
		}

	}

	Texture_DX(Microsoft::WRL::ComPtr<ID3D11Texture2D> texture,
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> srv,
		const FloraTextureDesc& desc) : FloraTexture2D(desc),m_texture(texture),m_srv(srv) { }

	~Texture_DX() override = default;

	ID3D11ShaderResourceView* getSRV() const { return m_srv.Get(); }


private:
	Microsoft::WRL::ComPtr<ID3D11Texture2D> m_texture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_srv;
};

#endif // !TEXTURE_DX_HPP

