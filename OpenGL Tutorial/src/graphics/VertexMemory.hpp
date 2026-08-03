#ifndef VERTEXMEMORY_HPP
#define VERTEXMEMORY_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <map>

//VBOs, EBOs, etc
class BufferObject {
public:
	//value/location
	GLuint val;
	// buffer type
	GLenum type;

	BufferObject() {}

	BufferObject(GLenum type) : type(type) {}

	//buffer generation
	void generate() {
		glGenBuffers(1, &val);
	}

	// bind object
	void bind() {
		glBindBuffer(type, val);
	}

	//set data
	template<typename T>
	void setData(GLuint noElemenents, T* data, GLenum usage) {
		glBufferData(type, noElemenents * sizeof(T), data, usage);
	}

	// update data
	template<typename T>
	void updateData(GLintptr offset, GLuint noElements, T* data) {
		glBufferSubData(type, offset, noElements * sizeof(T), data);
	}

	// set attribute pointers
	template<typename T>
	void setAttPointer(GLuint idx, GLint size, GLenum type, GLuint stride, GLuint offset, GLuint divisor = 0) {
		glVertexAttribPointer(idx, size, type, GL_FALSE, stride * sizeof(T), (void*)(offset * sizeof(T)));
		glEnableVertexAttribArray(idx);

		if (divisor > 0) {
			// reset index attrib every divisor iter
			glVertexAttribDivisor(idx, divisor);
		}
	}

	// clear buffer object
	void clear() {
		glBindBuffer(type, 0);
	}

	// cleanup
	void cleanup() {
		glDeleteBuffers(1, &val);
	}
};


//VAO
class ArrayObject {
public:
	//value
	GLuint val;

	//buffer map
	std::map<const char*, BufferObject> buffers;

	// get buffer //operator overriding bak
	BufferObject& operator[](const char* key) {
		return buffers[key];
	}

	void generate() {
		glGenVertexArrays(1, &val);
	}

	void bind() {
		glBindVertexArray(val);
	}

	void draw(GLenum mode, GLuint first, GLuint count)
	{
		glDrawArrays(mode, first, count);
	}

	void draw(GLenum mode, GLuint count, GLenum type, GLint indices, GLuint instanceCount = 1) {
		glDrawElementsInstanced(mode, count, type, (void*)indices, instanceCount);
	}

	void cleanup() {
		glDeleteVertexArrays(1, &val);
		for (auto& pair : buffers) {
			pair.second.cleanup();
		}
	}
	
	static void clear() {
		glBindVertexArray(0);
	}
};

#endif // !GLMEMORY_HPP
