#ifndef FLORA_FRAMEBUFFER_H
#define FLORA_FRAMEBUFFER_H

#include <cstdint>

#include "FloraTexture2D.h"

enum class FloraFramebufferFormat : uint32_t {
	NONE = 0,
	RGBA8,
	DEPTH24_STENCIL8,
	DEPTH32F
};

struct FloraFramebufferDesc {
	uint32_t width = 0;
	uint32_t height = 0;
	FloraFramebufferFormat colorFormat = FloraFramebufferFormat::NONE;
	FloraFramebufferFormat depthFormat = FloraFramebufferFormat::DEPTH24_STENCIL8;
};

class FloraFramebuffer {
public:
	FloraFramebuffer(const FloraFramebufferDesc& desc) : m_desc(desc) {}
	virtual ~FloraFramebuffer() = default;

	virtual void bind() = 0;
	virtual void unbind() = 0;

	virtual void clear(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f,
		float depth = 1.0f, uint8_t stencil = 0) = 0;

	virtual FloraTexture2D* getColorTexture() const = 0;
	virtual FloraTexture2D* getDepthTexture() const = 0;

	uint32_t getWidth() const { return m_desc.width; }
	uint32_t getHeight() const { return m_desc.height; }
	const FloraFramebufferDesc& getDesc() const { return m_desc; }


protected:
	FloraFramebufferDesc m_desc;
};




#endif // !FLORAFRAMEBUFFER_H

