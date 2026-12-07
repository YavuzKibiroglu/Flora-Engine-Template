#ifndef CUBEMAP_GL_HPP
#define CUBEMAP_GL_HPP

#include <array>
#include "PAL/RHI/FloraCubemap.h"
#include "GLTextureFormatInfo.hpp"



class Cubemap_GL : public FloraCubemap {

public:
	Cubemap_GL(const FloraTextureDesc& desc, const std::array<const void*, 6>& initialData) : FloraCubemap(desc),
		m_id(0) {
		glGenTextures(1, &m_id);
		glBindTexture(GL_TEXTURE_CUBE_MAP, m_id);

		GLTextureFormatInfo formatInfo = floraTextureFormatToGL(m_desc.format);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		for(int i = 0; i < 6; ++i) {

			const void* faceData = (i < 6) ? initialData[i] : nullptr;

			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, formatInfo.internalFormat,
				static_cast<GLsizei>(m_desc.width),
				static_cast<GLsizei>(m_desc.height),
				0, formatInfo.format, formatInfo.type, faceData);
		}

		if (m_desc.generateMipmaps && initialData[0] != nullptr && m_desc.width > 1 && m_desc.height > 1) {
			glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
		}
		else {
			glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_BASE_LEVEL, 0);
			glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAX_LEVEL, 0);
		}

		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, m_desc.generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);


		glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	}

	Cubemap_GL(GLuint id, const FloraTextureDesc& desc) : FloraCubemap(desc), m_id(id) {}

	~Cubemap_GL() override {
		if (m_id != 0) {
			glDeleteTextures(1, &m_id);
		}
	}

	GLuint getID() const { return m_id; }


private:
	GLuint m_id;
};


#endif // !CUBEMAP_GL_HPP

