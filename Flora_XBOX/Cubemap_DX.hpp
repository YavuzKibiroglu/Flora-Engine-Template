#ifndef CUBEMAP_DX_HPP
#define CUBEMAP_DX_HPP

#include "pch.h"
#include <array>
#include "PAL/RHI/FloraCubemap.h"
#include "DXTextureFormatInfo.hpp"
#include "DirectXHelper.h"

class Cubemap_DX : public FloraCubemap {
public:
	Cubemap_DX(ID3D11Device* device,
		ID3D11DeviceContext* context,
		const FloraTextureDesc& desc,
		const std::array<const void*, 6> data) : FloraCubemap(desc) {


		D3D11_TEXTURE2D_DESC texDesc = {};
		texDesc.Width = desc.width;
		texDesc.Height = desc.height;
		texDesc.MipLevels = desc.generateMipmaps ? 0 : 1;
		texDesc.ArraySize = 6;
		texDesc.Format = floraTextureFormatToDXGI(desc.format);
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0;
		texDesc.Usage = D3D11_USAGE_DEFAULT;
		texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		texDesc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;

		if (desc.generateMipmaps) {
			texDesc.BindFlags |= D3D11_BIND_RENDER_TARGET;
			texDesc.MiscFlags |= D3D11_RESOURCE_MISC_GENERATE_MIPS;
		}

		if (!desc.generateMipmaps && data[0] != nullptr) {
			D3D11_SUBRESOURCE_DATA subData[6] = {};
			for(int i = 0; i < 6;i++)
			{
				subData[i].pSysMem = data[i];
				subData[i].SysMemPitch = desc.width * getBytesPerPixel(desc.format);
				subData[i].SysMemSlicePitch = 0;
			}
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, subData, &m_texture));
		}
		else {
			DX::ThrowIfFailed(device->CreateTexture2D(&texDesc, nullptr, &m_texture));

			D3D11_TEXTURE2D_DESC actualDesc{};
			m_texture->GetDesc(&actualDesc);

			for (UINT face = 0; face < 6; ++face) {
				if (data[face] != nullptr) {
					UINT subresource = D3D11CalcSubresource(0, face, actualDesc.MipLevels);
					context->UpdateSubresource(m_texture.Get(), subresource, nullptr,
						data[face], desc.width * getBytesPerPixel(desc.format), 0);
				}
			}
		}

		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Format = texDesc.Format;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
		srvDesc.TextureCube.MostDetailedMip = 0;
		srvDesc.TextureCube.MipLevels = desc.generateMipmaps ? -1 : 1;
		DX::ThrowIfFailed(device->CreateShaderResourceView(m_texture.Get(), &srvDesc, &m_srv));
		if (desc.generateMipmaps && data[0] != nullptr && context) {
			context->GenerateMips(m_srv.Get());
		}

	}

	ID3D11ShaderResourceView* getSRV() const { return m_srv.Get(); }
	ID3D11Texture2D* getTexture() const { return m_texture.Get(); }

private:
	Microsoft::WRL::ComPtr<ID3D11Texture2D> m_texture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_srv;
};

#endif // !CUBEMAP_DX_HPP

