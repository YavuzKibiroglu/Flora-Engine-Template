#ifndef SAMPLER_GL_HPP
#define SAMPLER_GL_HPP

#include <glad/glad.h>
#include "PAL/RHI/FloraSampler.h"

struct GLFilterInfo {
	GLint minFilter;
	GLint magFilter;
};

inline GLFilterInfo getGLFilterInfo(FloraSamplerFilter filter,bool useMipmaps = true) {
	switch (filter) {
	case FloraSamplerFilter::POINT:
		return { useMipmaps ? GL_NEAREST_MIPMAP_NEAREST : GL_NEAREST, GL_NEAREST };
	case FloraSamplerFilter::LINEAR:
	case FloraSamplerFilter::ANISOTROPIC:
	default:
		return { useMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR, GL_LINEAR };
	}
}

inline GLint toGLAddressMode(FloraSamplerAddressMode mode) {
	switch (mode) {
	case FloraSamplerAddressMode::CLAMP_TO_EDGE: return GL_CLAMP_TO_EDGE;
	case FloraSamplerAddressMode::CLAMP_TO_BORDER: return GL_CLAMP_TO_BORDER;
	case FloraSamplerAddressMode::MIRROR: return GL_MIRRORED_REPEAT;
	case FloraSamplerAddressMode::REPEAT:
	default: return GL_REPEAT;
	}
}

class Sampler_GL : public FloraSampler {
public:
	Sampler_GL(const FloraSamplerDesc& desc) : m_id(0),FloraSampler(desc) {
		glGenSamplers(1, &m_id);

		GLFilterInfo filterInfo = getGLFilterInfo(desc.filter,desc.useMipmaps);
		glSamplerParameteri(m_id, GL_TEXTURE_MIN_FILTER, filterInfo.minFilter);
		glSamplerParameteri(m_id, GL_TEXTURE_MAG_FILTER, filterInfo.magFilter);

		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_S, toGLAddressMode(desc.addressU));
		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_T, toGLAddressMode(desc.addressV));
		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_R, toGLAddressMode(desc.addressW));

		if (desc.addressU == FloraSamplerAddressMode::CLAMP_TO_BORDER ||
			desc.addressV == FloraSamplerAddressMode::CLAMP_TO_BORDER) {

			float borderColor[4];
			borderColor[0] = desc.borderColor[0];
			borderColor[1] = desc.borderColor[1];
			borderColor[2] = desc.borderColor[2];
			borderColor[3] = desc.borderColor[3];

			glSamplerParameterfv(m_id, GL_TEXTURE_BORDER_COLOR, borderColor);
		}
	}

	~Sampler_GL() override {
		if (m_id != 0) {
			glDeleteSamplers(1, &m_id);
		}
	}

	GLuint getID() const { return m_id; }

private:
	GLuint m_id;
};

#endif // !SAMPLER_GL_HPP

