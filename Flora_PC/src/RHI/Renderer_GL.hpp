#ifndef RENDERER_GL_HPP
#define RENDERER_GL_HPP

#include <glad/glad.h>
#include "PAL/RHI/FloraRenderer.h"
#include "GLMemory.hpp"

class Renderer_GL : public FloraRenderer {

public:
	Renderer_GL() = default;
	~Renderer_GL() override = default;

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
		glClearColor(r, g, b, a);
		glClearDepth(depth);
		glClearStencil(static_cast<GLint>(stencil));
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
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

	void bindConstantBuffer(FloraBuffer* buffer, uint32_t slot = 0) override {
		if (buffer) {
			buffer->bind(slot);
		}
		else {
			glBindBufferBase(GL_UNIFORM_BUFFER, slot, 0);
		}
	}

	void bindVertexBuffer(FloraBuffer* buffer, uint32_t stride, uint32_t offset = 0, uint32_t slot = 0) override {
		if (buffer) {
			buffer->bind(slot);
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

	void draw(uint32_t vertexCount, uint32_t startVertexLocation = 0) override {
		glDrawArrays(glTopology, static_cast<GLint>(startVertexLocation), static_cast<GLsizei>(vertexCount));
	}

	void drawIndexed(uint32_t indexCount, uint32_t startIndexLocation = 0, int32_t baseVertexLocation = 0) override {
		glDrawElements(glTopology,
			static_cast<GLsizei>(indexCount),
			GL_UNSIGNED_INT,
			reinterpret_cast<void*>(static_cast<uintptr_t>(startIndexLocation * sizeof(uint32_t))));
	}

private:
	GLenum glTopology = GL_TRIANGLES;
};

#endif // !RENDERER_GL_HPP

