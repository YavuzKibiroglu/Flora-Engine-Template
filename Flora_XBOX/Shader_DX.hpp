#ifndef SHADER_DX_HPP
#define SHADER_DX_HPP

#include <iostream>
#include <d3d11.h>
#include <wrl/client.h>

#include "PAL/RHI/FloraShader.h"
#include "PAL/IO/FloraFileSystem.h"

using Microsoft::WRL::ComPtr;

class Shader_DX : public FloraShader {
private:
	ComPtr<ID3D11VertexShader> m_vertexShader;
	ComPtr<ID3D11PixelShader> m_pixelShader;
	ComPtr<ID3D11InputLayout> m_inputLayout;

	ComPtr<ID3D11Device> m_device;
	ComPtr<ID3D11DeviceContext> m_context;

public:
	Shader_DX(const std::string& name, 
	const std::string& vertexPath,
	const std::string& fragmentPath,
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

		D3D11_INPUT_ELEMENT_DESC layoutDesc[] = {
			{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
			{"COLOR",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0}
		};

		device->CreateInputLayout(
			layoutDesc,
			ARRAYSIZE(layoutDesc),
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

