#ifndef SHADER_DX_HPP
#define SHADER_DX_HPP

#include <iostream>
#include <d3d11.h>
#include <wrl/client.h>

#include "PAL/RHI/FloraShader.h"
#include "PAL/IO/FloraFileSystem.h"
#include "PAL/RHI/FloraVertexLayout.h"

using Microsoft::WRL::ComPtr;

class Shader_DX : public FloraShader {
private:
	ComPtr<ID3D11VertexShader> m_vertexShader;
	ComPtr<ID3D11PixelShader> m_pixelShader;
	ComPtr<ID3D11InputLayout> m_inputLayout;

	ComPtr<ID3D11Device> m_device;
	ComPtr<ID3D11DeviceContext> m_context;

public:

	static DXGI_FORMAT floraDataTypeToDXGI(FloraVertexAttributeType type) {
		switch (type) {
		case FloraVertexAttributeType::FLOAT:  return DXGI_FORMAT_R32_FLOAT;
		case FloraVertexAttributeType::FLOAT2: return DXGI_FORMAT_R32G32_FLOAT;
		case FloraVertexAttributeType::FLOAT3: return DXGI_FORMAT_R32G32B32_FLOAT;
		case FloraVertexAttributeType::FLOAT4: return DXGI_FORMAT_R32G32B32A32_FLOAT;
		case FloraVertexAttributeType::INT:    return DXGI_FORMAT_R32_SINT;
		case FloraVertexAttributeType::INT2:   return DXGI_FORMAT_R32G32_SINT;
		case FloraVertexAttributeType::INT3:   return DXGI_FORMAT_R32G32B32_SINT;
		case FloraVertexAttributeType::INT4:   return DXGI_FORMAT_R32G32B32A32_SINT;
		default:                               return DXGI_FORMAT_UNKNOWN;
		}
	}

	Shader_DX(const std::string& name, 
	const std::string& vertexPath,
	const std::string& fragmentPath,
	const FloraVertexLayout& layout,
		ID3D11Device* device,
		ID3D11DeviceContext* context) :
		FloraShader(name, vertexPath, fragmentPath),m_device(device),m_context(context) {

		std::vector<uint8_t> vsByteCode = FloraFileSystem::readBinaryFile(vertexPath);
		std::vector<uint8_t> psByteCode = FloraFileSystem::readBinaryFile(fragmentPath);

#ifdef _DEBUG
		if (vsByteCode.empty() || psByteCode.empty()) {
			std::cerr << "Shader_DX Error: Could not read shader files!" << std::endl;
			return;
		}
#endif
		HRESULT hr = m_device->CreateVertexShader(
			vsByteCode.data(),
			vsByteCode.size(),
			nullptr,
			&m_vertexShader
		);

#ifdef _DEBUG
		if (FAILED(hr)) {
			std::cerr << "Shader_DX Error: Failed to create Vertex Shader: " << vertexPath << std::endl;
		}
#endif

		hr = m_device->CreatePixelShader(
			psByteCode.data(),
			psByteCode.size(),
			nullptr,
			&m_pixelShader
		);

#ifdef _DEBUG
		if (FAILED(hr)) {
			std::cerr << "Shader_DX Error: Failed to create Pixel Shader: " << fragmentPath << std::endl;
		}
#endif

		std::vector<D3D11_INPUT_ELEMENT_DESC> layoutDesc;
		layoutDesc.reserve(layout.getElements().size());
		for (const auto& element : layout.getElements()) {
			layoutDesc.push_back({
				element.name.c_str(),
				0,
				floraDataTypeToDXGI(element.type),
				0,
				static_cast<UINT>(element.offset),
				D3D11_INPUT_PER_VERTEX_DATA,
				0
				});
		}

		device->CreateInputLayout(
			layoutDesc.data(),
			static_cast<UINT>(layoutDesc.size()),
			vsByteCode.data(),
			vsByteCode.size(),
			&m_inputLayout);

	}

	~Shader_DX() override = default;

	void bind() override {
		m_context->IASetInputLayout(m_inputLayout.Get());
		m_context->VSSetShader(m_vertexShader.Get(), nullptr, 0);
		m_context->PSSetShader(m_pixelShader.Get(), nullptr, 0);
	}

	void unbind() override {
		m_context->VSSetShader(nullptr, nullptr, 0);
		m_context->PSSetShader(nullptr, nullptr, 0);
	}

};


#endif // !SHADER_DX_HPP

