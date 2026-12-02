#ifndef DIRECTMEMORY_HPP
#define DIRECTMEMORY_HPP

#include "pch.h"
#include "PAL/RHI/FloraBuffer.h"
#include <wrl/client.h>
#include <d3d11_3.h>

class DirectMemory : public FloraBuffer {
public:
	Microsoft::WRL::ComPtr<ID3D11Buffer> buffer;
	FloraBufferUsage usage = FloraBufferUsage::STATIC;

	DirectMemory(ID3D11Device* device, ID3D11DeviceContext* context,
		FloraBufferType type, size_t size,const void* initialData = nullptr,
		FloraBufferUsage usage = FloraBufferUsage::STATIC)
		: FloraBuffer(type, size), m_device(device), m_context(context) {

		m_bindFlags = directBindFlagFromFloraBuffer(type);
		setDataRaw(initialData, size, usage);
	}

	~DirectMemory() override = default;

	void setDataRaw(const void* data, size_t dataSize, FloraBufferUsage usage) override {
		this->usage = usage;

		if (buffer && dataSize == this->size && usage == FloraBufferUsage::STATIC && data != nullptr) {
			m_context->UpdateSubresource(buffer.Get(), 0, nullptr, data, 0, 0);
			return;
		}

		this->size = dataSize;
		size_t allocSize = dataSize;
		if (type == FloraBufferType::CONSTANT) {
			allocSize = (allocSize + 15) & ~15;
		}

		if (allocSize == 0) return;

		D3D11_BUFFER_DESC desc{};
		desc.ByteWidth = static_cast<UINT>(allocSize);
		desc.Usage = directUsageFromFloraBuffer(usage);
		desc.BindFlags = m_bindFlags;
		desc.CPUAccessFlags = (usage == FloraBufferUsage::DYNAMIC) ? D3D11_CPU_ACCESS_WRITE : 0;

		buffer.Reset();

		if (data != nullptr) {
			D3D11_SUBRESOURCE_DATA subData{};
			subData.pSysMem = data;
			m_device->CreateBuffer(&desc, &subData, buffer.GetAddressOf());
		}
		else {
			m_device->CreateBuffer(&desc, nullptr, buffer.GetAddressOf());
		}

	}

	void updateSubDataRaw(const void* data, size_t updateSize, size_t offset) override {
		if (!buffer || !data || updateSize == 0) return;

		if (usage == FloraBufferUsage::DYNAMIC) {
			D3D11_MAPPED_SUBRESOURCE mappedResource{};
			HRESULT hr = m_context->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
			if (FAILED(hr)) {
				return;
			}
			memcpy(static_cast<uint8_t*>(mappedResource.pData) + offset, data, updateSize);
			m_context->Unmap(buffer.Get(), 0);
			return;
		}

		if (type == FloraBufferType::CONSTANT) {
			m_context->UpdateSubresource(buffer.Get(), 0, nullptr, data, 0, 0);
			return;
		}

		D3D11_BOX box{};
		box.left = static_cast<UINT>(offset);
		box.right = static_cast<UINT>(offset + updateSize);
		box.top = 0;
		box.bottom = 1;
		box.front = 0;
		box.back = 1;

		m_context->UpdateSubresource(buffer.Get(), 0, &box, data, 0, 0);
	}

	void bind(uint32_t slot = 0) override {
		if (type == FloraBufferType::CONSTANT) {
			ID3D11Buffer* b = buffer.Get();
			m_context->VSSetConstantBuffers(slot, 1, &b);
			m_context->PSSetConstantBuffers(slot, 1, &b);
		}
	}

	void unbind(uint32_t slot = 0) override {
		if (type == FloraBufferType::CONSTANT) {
			ID3D11Buffer* nullBuffer = nullptr;
			m_context->VSSetConstantBuffers(slot, 1, &nullBuffer);
			m_context->PSSetConstantBuffers(slot, 1, &nullBuffer);
		}
	}

#pragma region Helpers
	static UINT directBindFlagFromFloraBuffer(FloraBufferType type) {
		switch (type) {
			case FloraBufferType::VERTEX: return D3D11_BIND_VERTEX_BUFFER;
			case FloraBufferType::INDEX: return D3D11_BIND_INDEX_BUFFER;
			case FloraBufferType::CONSTANT: return D3D11_BIND_CONSTANT_BUFFER;
			default:                        return D3D11_BIND_VERTEX_BUFFER;
		}
	}

	static D3D11_USAGE directUsageFromFloraBuffer(FloraBufferUsage usage) {
		switch (usage) {
		case FloraBufferUsage::STATIC: return D3D11_USAGE_DEFAULT;
		case FloraBufferUsage::DYNAMIC: return D3D11_USAGE_DYNAMIC;
		default:                        return D3D11_USAGE_DEFAULT;
		}
	}
#pragma endregion
private:
	ID3D11Device* m_device;
	ID3D11DeviceContext* m_context;
	UINT m_bindFlags = 0;
};

#endif // !DIRECTMEMORY_HPP

