#ifndef FLORA_CUBEMAP_H
#define FLORA_CUBEMAP_H

#include "FloraTexture2D.h"

class FloraCubemap {
public:
	FloraCubemap() = default;
	FloraCubemap(const FloraTextureDesc& desc) : m_desc(desc) {}
	virtual ~FloraCubemap() = default;

	uint32_t getWidth() const { return m_desc.width; }
	uint32_t getHeight() const { return m_desc.height; }
	FloraTextureFormat getFormat() const { return m_desc.format; }
	const FloraTextureDesc& getDesc() const { return m_desc; }

protected:
	FloraTextureDesc m_desc;
};

#endif // !FLORA_CUBEMAP_H

