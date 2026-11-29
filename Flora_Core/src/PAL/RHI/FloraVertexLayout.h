#ifndef FLORAVERTEXLAYOUT_H
#define FLORAVERTEXLAYOUT_H

#include <string>
#include <vector>
#include <cstdint>
#include <initializer_list>

enum class FloraVertexAttributeType : uint8_t {
	FLOAT,
	FLOAT2,
	FLOAT3,
	FLOAT4,
	MAT3,
	MAT4,
	INT,
	INT2,
	INT3,
	INT4,
	BOOL
};

inline uint32_t getFloraDataTypeSize(FloraVertexAttributeType type) {
	switch (type) {
	case FloraVertexAttributeType::FLOAT:
		return sizeof(float);
	case FloraVertexAttributeType::FLOAT2:
		return sizeof(float) * 2;
	case FloraVertexAttributeType::FLOAT3:
		return sizeof(float) * 3;
	case FloraVertexAttributeType::FLOAT4:
		return sizeof(float) * 4;
	case FloraVertexAttributeType::MAT3:
		return sizeof(float) * 9;
	case FloraVertexAttributeType::MAT4:
		return sizeof(float) * 16;
	case FloraVertexAttributeType::INT:
		return sizeof(int);
	case FloraVertexAttributeType::INT2:
		return sizeof(int) * 2;
	case FloraVertexAttributeType::INT3:
		return sizeof(int) * 3;
	case FloraVertexAttributeType::INT4:
		return sizeof(int) * 4;
	case FloraVertexAttributeType::BOOL:
		return sizeof(bool);
	default:
		return 0;
	}
}

inline uint32_t getFloraDataTypeComponentCount(FloraVertexAttributeType type) {
	switch (type) {
	case FloraVertexAttributeType::FLOAT:
	case FloraVertexAttributeType::INT:
	case FloraVertexAttributeType::BOOL:
		return 1;
	case FloraVertexAttributeType::FLOAT2:
	case FloraVertexAttributeType::INT2:
		return 2;
	case FloraVertexAttributeType::FLOAT3:
	case FloraVertexAttributeType::INT3:
		return 3;
	case FloraVertexAttributeType::FLOAT4:
	case FloraVertexAttributeType::INT4:
		return 4;
	case FloraVertexAttributeType::MAT3:
		return 9;
	case FloraVertexAttributeType::MAT4:
		return 16;
	default:
		return 0;
	}
}

struct FloraVertexElement {
	std::string name;
	FloraVertexAttributeType type;
	uint32_t size;
	uint32_t offset;
	bool normalized;

	FloraVertexElement(const std::string& name, FloraVertexAttributeType type, bool normalized = false)
		: name(name), type(type), size(getFloraDataTypeSize(type)), offset(0), normalized(normalized) {
	}
};


class FloraVertexLayout {
public:
	FloraVertexLayout() : m_stride(0) {}

	FloraVertexLayout(const std::initializer_list<FloraVertexElement>& elements) : m_elements(elements), 
		m_stride(0) {
		calculateOffsetAndStride();
	}

	const uint32_t getStride() const { return m_stride; }
	const std::vector<FloraVertexElement>& getElements() const { return m_elements; }

	auto begin() { return m_elements.begin(); }
	auto end() { return m_elements.end(); }
	auto begin() const { return m_elements.begin(); }
	auto end() const { return m_elements.end(); }

private:
	void calculateOffsetAndStride()
	{
		uint32_t currentOffset = 0;
		m_stride = 0;
		for (auto& element : m_elements) {
			element.offset = currentOffset;
			currentOffset += element.size;
			m_stride += element.size;
		}
	} 

	std::vector<FloraVertexElement> m_elements;
	uint32_t m_stride;

};


#endif // !FLORAVERTEXLAYOUT_H

