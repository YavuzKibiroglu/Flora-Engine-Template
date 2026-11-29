#ifndef GLMEMORY_HPP
#define GLMEMORY_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "PAL/RHI/FloraBuffer.h"

class GLMemory : public FloraBuffer {
public:

	GLuint val;
	GLenum glType;

	GLMemory(FloraBufferType type, size_t size, const void* initialData = nullptr, FloraBufferUsage usage = FloraBufferUsage::STATIC)
		: FloraBuffer(type, size), val(0)
	{
		glType = glTypeFromFloraBuffer(type);
		glGenBuffers(1, &val);
		glBindBuffer(glType, val);
		if (initialData != nullptr && size > 0) {
			glBufferData(glType, size, initialData, glUsageFromFloraBuffer(usage));
		}
	}

	~GLMemory() override {
		if (val != 0) {
			glDeleteBuffers(1, &val);
			val = 0;
		}
	}

	void bind(uint32_t slot = 0) override {
		if (type == FloraBufferType::CONSTANT) {
			glBindBufferBase(GL_UNIFORM_BUFFER, slot, val);
		}
		else {
			glBindBuffer(glType, val);
		}
	}

	void unbind(uint32_t slot = 0) override {
		if (type == FloraBufferType::CONSTANT) {
			glBindBufferBase(GL_UNIFORM_BUFFER, slot, 0);
			glBindBuffer(GL_UNIFORM_BUFFER, 0);
		}
		else {
			glBindBuffer(glType, 0);
		}
	}




#pragma region Helpers
	inline GLenum glTypeFromFloraBuffer(FloraBufferType type) {
		switch (type) {
		case FloraBufferType::VERTEX:
			return GL_ARRAY_BUFFER;
		case FloraBufferType::INDEX:
			return GL_ELEMENT_ARRAY_BUFFER;
		case FloraBufferType::CONSTANT:
			return GL_UNIFORM_BUFFER;
		default:
			return GL_ARRAY_BUFFER;
		}
	}

	inline GLenum glTypeFromFloraBuffer(const FloraBuffer& buffer) {
		return glTypeFromFloraBuffer(buffer.getType());
	}

	inline GLenum glUsageFromFloraBuffer(FloraBufferUsage usage) {
		switch (usage) {
		case FloraBufferUsage::STATIC:
			return GL_STATIC_DRAW;
		case FloraBufferUsage::DYNAMIC:
			return GL_DYNAMIC_DRAW;
		default:
			return GL_STATIC_DRAW;
		}
	}
#pragma endregion

protected:
	void setDataRaw(const void* data, size_t size, FloraBufferUsage usage) override {
		glBindBuffer(glType, val);
		glBufferData(glType, size, data, glUsageFromFloraBuffer(usage));
	}

	void updateSubDataRaw(const void* data, size_t size, size_t offset) override {
		glBindBuffer(glType, val);
		glBufferSubData(glType, offset, size, data);
	}
	
};


#endif // !GLMEMORY_HPP

