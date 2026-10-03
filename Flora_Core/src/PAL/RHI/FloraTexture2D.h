#ifndef FLORATEXTURE2D_H
#define FLORATEXTURE2D_H

#include <cstdint>

enum class FloraTextureFormat : uint8_t {
	RGBA8_UNORM,
	RGB8_UNORM,
	R8_UNORM
};

struct FloraTextureDesc {
	uint32_t width = 0;
	uint32_t height = 0;
	FloraTextureFormat format = FloraTextureFormat::RGBA8_UNORM;
	bool generateMipmaps = true;
};

class FloraTexture2D {
public:
	virtual ~FloraTexture2D() = default;

	virtual uint32_t getWidth() const = 0;
	virtual uint32_t getHeight() const = 0;
	virtual FloraTextureFormat getFormat() const = 0;
};

#endif // !FLORATEXTURE2D_H

