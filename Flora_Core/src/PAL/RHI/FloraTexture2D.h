#ifndef FLORATEXTURE2D_H
#define FLORATEXTURE2D_H

#include <cstdint>

enum class FloraTextureFormat : uint8_t {
	RGBA8_UNORM,
	RGB8_UNORM,
	R8_UNORM,
	RGBA16_FLOAT
};

struct FloraTextureDesc {
	uint32_t width = 0;
	uint32_t height = 0;
	FloraTextureFormat format = FloraTextureFormat::RGBA8_UNORM;
	bool generateMipmaps = true;
};


class FloraTexture2D {
public:
	FloraTexture2D() = default;
	FloraTexture2D(const FloraTextureDesc& desc) : m_desc(desc) {}
	virtual ~FloraTexture2D() = default;

	uint32_t getWidth() const { return m_desc.width; }
	uint32_t getHeight() const { return m_desc.height; }
	FloraTextureFormat getFormat() const { return m_desc.format; }
	const FloraTextureDesc& getDesc() const { return m_desc; }

protected:
	FloraTextureDesc m_desc;
};

#endif // !FLORATEXTURE2D_H

