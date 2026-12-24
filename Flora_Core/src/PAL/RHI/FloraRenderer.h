#ifndef FLORARENDERER_H
#define FLORARENDERER_H

#include <cstdint>
#include <memory>
#include <array>
#include "FloraShader.h"
#include "FloraBuffer.h"
#include "FloraVertexLayout.h"
#include "FloraTexture2D.h"
#include "FloraSampler.h"
#include "FloraFramebuffer.h"
#include "FloraCubemap.h"

enum class FloraPrimitiveTopology : uint8_t {
	TRIANGLE_LIST,
	TRIANGLE_STRIP,
	LINE_LIST,
	POINT_LIST
};

enum class FloraDepthState : uint8_t {
	DEFAULT_OPAQUE,
	SKYBOX,
	TRANSPARENT_READ_ONLY,
	NO_DEPTH_UI,
	COUNT
};

enum class FloraCullMode : uint8_t {
	NONE,
	FRONT,
	BACK,
	COUNT
};

class FloraRenderer {

public:
	virtual ~FloraRenderer() = default;

	virtual void beginFrame() = 0;
	virtual void endFrame() = 0;

	virtual void setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
	virtual void clear(float r, float g, float b, float a = 1.0f, float depth = 1.0f, uint8_t stencil = 0) = 0;

	virtual void changeDepthState(FloraDepthState state) = 0;
	virtual void changeCullMode(FloraCullMode mode) = 0;


	virtual void setPrimitiveTopology(FloraPrimitiveTopology topology) = 0;
	virtual void bindShader(FloraShader* shader) = 0;

	virtual std::unique_ptr<FloraBuffer> createBuffer(FloraBufferType type,
		size_t size,
		const void* data = nullptr, FloraBufferUsage usage = FloraBufferUsage::STATIC) = 0;

	virtual void bindConstantBuffer(FloraBuffer* buffer, uint32_t slot = 0) = 0;
	virtual void bindVertexBuffer(FloraBuffer* buffer, const FloraVertexLayout& layout,uint32_t slot = 0) = 0;
	virtual void bindIndexBuffer(FloraBuffer* buffer, uint32_t offset = 0) = 0;

	virtual std::unique_ptr<FloraFramebuffer> createFramebuffer(const FloraFramebufferDesc& desc) = 0;
	virtual void bindFramebuffer(FloraFramebuffer* framebuffer) = 0;

	virtual std::unique_ptr<FloraTexture2D> createTexture2D(const FloraTextureDesc& desc, const void* data = nullptr) = 0;
	virtual std::unique_ptr<FloraSampler> createSampler(const FloraSamplerDesc& desc) = 0;
	virtual std::unique_ptr<FloraCubemap> createCubemap(const FloraTextureDesc& desc, const std::array<const void*, 6>& data) = 0;

	virtual void bindCubemap(uint32_t slot, FloraCubemap* cubemap) = 0;
	virtual void bindTexture(uint32_t slot, FloraTexture2D* texture) = 0;
	virtual void bindSampler(uint32_t slot, FloraSampler* sampler) = 0;

	virtual void draw(uint32_t vertexCount, uint32_t startVertexLocation = 0) = 0;
	virtual void drawIndexed(uint32_t indexCount, uint32_t startIndexLocation = 0, int32_t baseVertexLocation = 0) = 0;

};

#endif // !FLORARENDERER_H

