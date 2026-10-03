#ifndef SAMPLER_DX_HPP
#define SAMPLER_DX_HPP

#include "pch.h"
#include "PAL/RHI/FloraSampler.h"
#include "DirectXHelper.h"

inline D3D11_FILTER floraFilterToD3D11(FloraSamplerFilter filter) {
	switch (filter) {
	case FloraSamplerFilter::POINT:
		return D3D11_FILTER_MIN_MAG_MIP_POINT;
	case FloraSamplerFilter::ANISOTROPIC:
		return D3D11_FILTER_ANISOTROPIC;
	case FloraSamplerFilter::LINEAR:
	default:
		return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	}
}

inline D3D11_TEXTURE_ADDRESS_MODE floraAddressMoteToD3D11(FloraSamplerAddressMode mode) {
	switch (mode) {
	case FloraSamplerAddressMode::CLAMP_TO_EDGE:
		return D3D11_TEXTURE_ADDRESS_CLAMP;
	case FloraSamplerAddressMode::MIRROR:
		return D3D11_TEXTURE_ADDRESS_MIRROR;
	case FloraSamplerAddressMode::REPEAT:
	default:
		return D3D11_TEXTURE_ADDRESS_WRAP;
	}
}

class Sampler_DX : public FloraSampler {
public:

	Sampler_DX(ID3D11Device* device, const FloraSamplerDesc& desc) : m_desc(desc) {
		D3D11_SAMPLER_DESC samplerDesc = {};
		samplerDesc.Filter = floraFilterToD3D11(desc.filter);
		samplerDesc.AddressU = floraAddressMoteToD3D11(desc.addressU);
		samplerDesc.AddressV = floraAddressMoteToD3D11(desc.addressV);
		samplerDesc.AddressW = floraAddressMoteToD3D11(desc.addressW);
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		samplerDesc.MaxAnisotropy = 16;

		DX::ThrowIfFailed(
			device->CreateSamplerState(&samplerDesc, &m_samplerState)
		);
	}

	~Sampler_DX() override = default;
	
	ID3D11SamplerState* getSamplerState() const { return m_samplerState.Get(); }
	const FloraSamplerDesc& getDesc() const { return m_desc; }

private:
	FloraSamplerDesc m_desc;
	Microsoft::WRL::ComPtr<ID3D11SamplerState> m_samplerState;
};

#endif // !SAMPLER_DX_HPP

