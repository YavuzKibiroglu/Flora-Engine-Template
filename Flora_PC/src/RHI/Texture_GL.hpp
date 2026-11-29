#ifndef TEXTURE_GL_HPP
#define TEXTURE_GL_HPP

#include <glad/glad.h>
#include "PAL/RHI/FloraTexture2D.h"

struct GLTextureFormatInfo {
	GLenum internalFormat;
	GLenum format;
	GLenum type;
};

inline GLTextureFormatInfo floraTextureFormatToGL(FloraTextureFormat format) {
	switch (format) {
	case FloraTextureFormat::RGB8_UNORM:
		return { GL_RGB8,GL_RGB,GL_UNSIGNED_BYTE };
	case FloraTextureFormat::R8_UNORM:
		return { GL_R8,GL_RED,GL_UNSIGNED_BYTE };
	case FloraTextureFormat::RGBA8_UNORM:
	default:
		return { GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE };
	}
}

class Texture_GL : public FloraTexture2D {
public:
	Texture_GL(const FloraTextureDesc& desc, const void* initialData = nullptr) : FloraTexture2D(desc),
		m_id(0) {
		glGenTextures(1, &m_id);
		glBindTexture(GL_TEXTURE_2D, m_id);

		GLTextureFormatInfo formatInfo = floraTextureFormatToGL(m_desc.format);
		
		//1 - byte row alignment to prevent skewing with odd texture widths
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glTexImage2D(GL_TEXTURE_2D, 0, formatInfo.internalFormat,
			static_cast<GLsizei>(m_desc.width),
			static_cast<GLsizei>(m_desc.height),
			0, formatInfo.format, formatInfo.type, initialData);

		if (m_desc.generateMipmaps && initialData != nullptr && m_desc.width > 1 && m_desc.height > 1) {
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else {
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
		}

		glBindTexture(GL_TEXTURE_2D, 0);
	}

	Texture_GL(GLuint id, const FloraTextureDesc& desc) : FloraTexture2D(desc), m_id(id) {}

	~Texture_GL() override {
		if (m_id != 0) {
			glDeleteTextures(1, &m_id);
		}
	}

	GLuint getID() const { return m_id; }
	
private:
	GLuint m_id;
};

#endif // !TEXTURE_GL_HPP

