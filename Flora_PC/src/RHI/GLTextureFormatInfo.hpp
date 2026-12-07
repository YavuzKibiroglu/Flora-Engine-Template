#ifndef GL_TEXTURE_FORMAT_INFO_HPP
#define GL_TEXTURE_FORMAT_INFO_HPP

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
	case FloraTextureFormat::RGBA16_FLOAT:
		return { GL_RGBA16F,GL_RGBA,GL_FLOAT };
	case FloraTextureFormat::RGBA8_UNORM:
	default:
		return { GL_RGBA8,GL_RGBA,GL_UNSIGNED_BYTE };
	}
}

#endif // !GL_TEXTURE_FORMAT_INFO_HPP

