#ifndef FRAMEBUFFER_GL_HPP
#define FRAMEBUFFER_GL_HPP

#include <glad/glad.h>
#include <memory>
#include <iostream>
#include <assert.h>

#include "PAL/RHI/FloraFramebuffer.h"
#include "Texture_GL.hpp"

class Framebuffer_GL : public FloraFramebuffer {
public:
	Framebuffer_GL(const FloraFramebufferDesc& desc) : FloraFramebuffer(desc),m_fbo(0){
	
		glGenFramebuffers(1, &m_fbo);
		glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

#ifdef _DEBUG
		assert(m_desc.width > 0 && m_desc.height > 0 && "Framebuffer dimensions must be > 0!");
#endif

		if (m_desc.colorFormat != FloraFramebufferFormat::NONE) {
			GLuint colorTexId = 0;
			glGenTextures(1, &colorTexId);
			glBindTexture(GL_TEXTURE_2D, colorTexId);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_desc.width, m_desc.height, 0, GL_RGBA,
				GL_UNSIGNED_BYTE,
				nullptr);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTexId, 0);

			FloraTextureDesc colDesc;
			colDesc.width = m_desc.width;
			colDesc.height = m_desc.height;
			colDesc.format = FloraTextureFormat::RGBA8_UNORM;
			m_colorTexture = std::make_unique<Texture_GL>(colorTexId, colDesc);
		}

		if (m_desc.depthFormat != FloraFramebufferFormat::NONE) {
			GLuint depthTexId = 0;
			glGenTextures(1, &depthTexId);
			glBindTexture(GL_TEXTURE_2D, depthTexId);

			GLenum internalFormat =
				(m_desc.depthFormat == FloraFramebufferFormat::DEPTH32F) ? GL_DEPTH_COMPONENT32F :
				GL_DEPTH_COMPONENT24;

			glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_desc.width, m_desc.height, 0, GL_DEPTH_COMPONENT,
				GL_FLOAT, nullptr);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
			float borderColor[] = { 1.0f,1.0f,1.0f,1.0f };
			glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexId, 0);


			FloraTextureDesc dDesc;
			dDesc.width = m_desc.width;
			dDesc.height = m_desc.height;
			m_depthTexture = std::make_unique<Texture_GL>(depthTexId, dDesc);
		}

		if (m_desc.colorFormat == FloraFramebufferFormat::NONE) {
			glDrawBuffer(GL_NONE);
			glReadBuffer(GL_NONE);
		}

		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
			std::cerr << "Flora Engine Error: Framebuffer is incomplete!\n";
		}

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	~Framebuffer_GL() override {
		if (m_fbo != 0) {
			glDeleteFramebuffers(1, &m_fbo);
		}
	}

	void bind() override {
		glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
		glViewport(0, 0, m_desc.width, m_desc.height);
	}

	void unbind() override {
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void clear(float r = 0.0f, float g = 0.0f, float b = 0.0f, float a = 1.0f,
		float depth = 1.0f, uint8_t stencil = 0) override 
	{

		bind();
		GLbitfield clearMask = 0;
		if (m_desc.colorFormat != FloraFramebufferFormat::NONE) {
			glClearColor(r, g, b, a);
			clearMask |= GL_COLOR_BUFFER_BIT;
		}

		if (m_desc.depthFormat != FloraFramebufferFormat::NONE) {
			glClearDepth(depth);
			clearMask |= GL_DEPTH_BUFFER_BIT;
		}

		if (m_desc.depthFormat == FloraFramebufferFormat::DEPTH24_STENCIL8) {
			glClearStencil(stencil);
			clearMask |= GL_STENCIL_BUFFER_BIT;
		}
		
		if (clearMask != 0) {
			glClear(clearMask);
		}

	}

	FloraTexture2D* getColorTexture() const override {
		return m_colorTexture.get();
	}

	FloraTexture2D* getDepthTexture() const override {
		return m_depthTexture.get();
	}

	GLuint getFBO() const { return m_fbo; }

private:
	GLuint m_fbo;
	std::unique_ptr<Texture_GL> m_colorTexture;
	std::unique_ptr<Texture_GL> m_depthTexture;
};

#endif // !FRAMEBUFFER_GL_HPP

