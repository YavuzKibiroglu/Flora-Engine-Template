#ifndef RENDERER_GL_HPP
#define RENDERER_GL_HPP

#include <glad/glad.h>
#include "PAL/RHI/FloraRenderer.h"
#include "GLMemory.hpp"
#include "Sampler_GL.hpp"
#include "Texture_GL.hpp"
#include "Framebuffer_GL.hpp"
#include "Cubemap_GL.hpp"


class Renderer_GL : public FloraRenderer {

public:
	Renderer_GL(FloraWindow* window) : m_window(window) {
		glGenVertexArrays(1, &m_defaultVAO);
		glBindVertexArray(m_defaultVAO);

		glEnable(GL_DEPTH_TEST);
		glDepthMask(GL_TRUE);
		glDepthFunc(GL_LESS);

		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);

		glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

	}

	~Renderer_GL() override {
		if(m_defaultVAO != 0) {
			glDeleteVertexArrays(1, &m_defaultVAO);
		}
	}

	void beginFrame() override {

	}

	void endFrame() override {

	}

	void setViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override {

		glViewport(static_cast<GLint>(x),
			static_cast<GLint>(y),
			static_cast<GLsizei>(width),
			static_cast<GLsizei>(height));
	}

	void clear(float r, float g, float b, float a = 1.0f, float depth = 1.0f, uint8_t stencil = 0) override {
		if (m_currentDepthState != FloraDepthState::DEFAULT_OPAQUE) {
			glDepthMask(GL_TRUE);
		}
		glClearColor(r, g, b, a);
		glClearDepth(depth);
		glClearStencil(static_cast<GLint>(stencil));
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		if (m_currentDepthState != FloraDepthState::DEFAULT_OPAQUE) {
			glDepthMask(GL_FALSE);
		}
	}

	void changeDepthState(FloraDepthState state) override {
		if (state >= FloraDepthState::COUNT || state == m_currentDepthState) return;
		m_currentDepthState = state;

		switch (state) {
		case FloraDepthState::DEFAULT_OPAQUE:
			glEnable(GL_DEPTH_TEST);
			glDepthMask(GL_TRUE);
			glDepthFunc(GL_LESS);
			break;
		case FloraDepthState::SKYBOX:
			glEnable(GL_DEPTH_TEST);
			glDepthMask(GL_FALSE);
			glDepthFunc(GL_LEQUAL);
			break;
		case FloraDepthState::TRANSPARENT_READ_ONLY:
			glEnable(GL_DEPTH_TEST);
			glDepthMask(GL_FALSE);
			glDepthFunc(GL_LESS);
			break;
		case FloraDepthState::NO_DEPTH_UI:
			glDisable(GL_DEPTH_TEST);
			glDepthMask(GL_FALSE);
			break;
		default:
			break;
		}
	}

	void changeCullMode(FloraCullMode mode) override {
		if (mode >= FloraCullMode::COUNT || mode == m_currentCullMode) return;
		m_currentCullMode = mode;

		switch (mode) {
		case FloraCullMode::NONE: 
			glDisable(GL_CULL_FACE); 
			break;
		case FloraCullMode::FRONT:
			glEnable(GL_CULL_FACE);
			glCullFace(GL_FRONT);
			break;
		case FloraCullMode::BACK:
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
			break;
		default:
			break;
		}
	}

	void setPrimitiveTopology(FloraPrimitiveTopology topology) override {
		switch (topology) {
		case FloraPrimitiveTopology::TRIANGLE_LIST:
			glTopology = GL_TRIANGLES;
			break;
		case FloraPrimitiveTopology::TRIANGLE_STRIP:
			glTopology = GL_TRIANGLE_STRIP;
			break;
		case FloraPrimitiveTopology::LINE_LIST:
			glTopology = GL_LINES;
			break;
		case FloraPrimitiveTopology::POINT_LIST:
			glTopology = GL_POINTS;
			break;
		default:
			break;
		}
		//glPolygonMode(GL_FRONT_AND_BACK, glTopology);
	}

	void bindShader(FloraShader* shader) override {
		if (shader) {
			shader->bind();
		}
		else {
			glUseProgram(0);
		}
	}

	std::unique_ptr<FloraBuffer> createBuffer(
		FloraBufferType type,size_t size,
		const void* data = nullptr,FloraBufferUsage usage = FloraBufferUsage::STATIC) override {
		return std::make_unique<GLMemory>(type, size, data, usage);
	}

	void bindConstantBuffer(FloraBuffer* buffer, uint32_t slot = 0) override {
		if (buffer) {
			buffer->bind(slot);
		}
		else {
			glBindBufferBase(GL_UNIFORM_BUFFER, slot, 0);
		}
	}

	static GLenum floraDataTypeToGL(FloraVertexAttributeType type) {
		switch (type) {
		case FloraVertexAttributeType::FLOAT:
		case FloraVertexAttributeType::FLOAT2:
		case FloraVertexAttributeType::FLOAT3:
		case FloraVertexAttributeType::FLOAT4:
		case FloraVertexAttributeType::MAT3:
		case FloraVertexAttributeType::MAT4:
			return GL_FLOAT;
		case FloraVertexAttributeType::INT:
		case FloraVertexAttributeType::INT2:
		case FloraVertexAttributeType::INT3:
		case FloraVertexAttributeType::INT4:
			return GL_INT;
		case FloraVertexAttributeType::BOOL:
			return GL_BOOL;
		default:
			return GL_FLOAT;
		}
	}

	void bindVertexBuffer(FloraBuffer* buffer, const FloraVertexLayout& layout, uint32_t slot = 0) override {
		if (buffer) {
			buffer->bind();
			uint32_t index = 0;
			for (const auto& element : layout) {
				glEnableVertexAttribArray(index);
				glVertexAttribPointer(
					index,
					static_cast<GLint>(getFloraDataTypeComponentCount(element.type)),
					floraDataTypeToGL(element.type),
					element.normalized ? GL_TRUE : GL_FALSE,
					static_cast<GLsizei>(layout.getStride()),
					reinterpret_cast<const void*>(static_cast<uintptr_t>(element.offset)));

				index++;
					
			}
		}
		else {
			glBindBuffer(GL_ARRAY_BUFFER, 0);
		}
	}

	void bindIndexBuffer(FloraBuffer* buffer, uint32_t offset = 0) override {
		if (buffer) {
			buffer->bind();
		}
		else {
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		}
	}

	std::unique_ptr<FloraFramebuffer> createFramebuffer(const FloraFramebufferDesc& desc) override {
		return std::make_unique<Framebuffer_GL>(desc);
	}

	void bindFramebuffer(FloraFramebuffer* framebuffer) override {
		if (framebuffer) {
			framebuffer->bind();
		}
		else {
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
			if (m_window) {
				glViewport(0, 0, m_window->getWidth(), m_window->getHeight());
			}
			
		}
	}

	std::unique_ptr<FloraTexture2D> createTexture2D(const FloraTextureDesc& desc, const void* data = nullptr) override {
		return std::make_unique<Texture_GL>(desc, data);
	}

	std::unique_ptr<FloraSampler> createSampler(const FloraSamplerDesc& desc) override {
		return std::make_unique<Sampler_GL>(desc);
	}

	std::unique_ptr<FloraCubemap> createCubemap(const FloraTextureDesc& desc, const std::array<const void*, 6>& data) override {
		return std::make_unique<Cubemap_GL>(desc, data);
	}

	void bindCubemap(uint32_t slot, FloraCubemap* cubemap) override {
		glActiveTexture(GL_TEXTURE0 + slot);
		if (cubemap) {
			Cubemap_GL* glCube = static_cast<Cubemap_GL*>(cubemap);
			glBindTexture(GL_TEXTURE_CUBE_MAP, glCube->getID());
		}
		else {
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
		}
	}

	void bindTexture(uint32_t slot, FloraTexture2D* texture) override {
		glActiveTexture(GL_TEXTURE0 + slot);
		if (texture) {
			Texture_GL* glTex = static_cast<Texture_GL*>(texture);
			glBindTexture(GL_TEXTURE_2D, glTex->getID());
		}
		else {
			glBindTexture(GL_TEXTURE_2D, 0);
		}
	}

	void bindSampler(uint32_t slot, FloraSampler* sampler) override {
		if (sampler) {
			Sampler_GL* glSamp = static_cast<Sampler_GL*>(sampler);
			glBindSampler(slot, glSamp->getID());
		}
		else {
			glBindSampler(slot, 0);
		}
	}


	void draw(uint32_t vertexCount, uint32_t startVertexLocation = 0) override {
		glDrawArrays(glTopology, static_cast<GLint>(startVertexLocation), static_cast<GLsizei>(vertexCount));
	}

	void drawIndexed(uint32_t indexCount, uint32_t startIndexLocation = 0, int32_t baseVertexLocation = 0) override {
		glDrawElementsBaseVertex(
			glTopology,
			static_cast<GLsizei>(indexCount),
			GL_UNSIGNED_INT,
			reinterpret_cast<void*>(static_cast<uintptr_t>(startIndexLocation * sizeof(uint32_t))),
			static_cast<GLint>(baseVertexLocation));
	}


private:
	GLuint m_defaultVAO = 0;
	GLenum glTopology = GL_TRIANGLES;
	FloraDepthState m_currentDepthState = FloraDepthState::DEFAULT_OPAQUE;
	FloraCullMode m_currentCullMode = FloraCullMode::BACK;
	FloraWindow* m_window = nullptr;
	FloraFramebuffer* m_currentFramebuffer = nullptr;
};

#endif // !RENDERER_GL_HPP

