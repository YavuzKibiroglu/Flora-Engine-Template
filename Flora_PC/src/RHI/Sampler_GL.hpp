#ifndef SAMPLER_GL_HPP
#define SAMPLER_GL_HPP

#include <glad/glad.h>
#include "PAL/RHI/FloraSampler.h"

struct GLFilterInfo {
	GLint minFilter;
	GLint magFilter;
};

inline GLFilterInfo getGLFilterInfo(FloraSamplerFilter filter) {
	switch (filter) {
	case FloraSamplerFilter::POINT:
		return { GL_NEAREST_MIPMAP_NEAREST, GL_NEAREST };
	case FloraSamplerFilter::LINEAR:
	case FloraSamplerFilter::ANISOTROPIC:
	default:
		return { GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR };
	}
}

inline GLint toGLAddressMode(FloraSamplerAddressMode mode) {
	switch (mode) {
	case FloraSamplerAddressMode::CLAMP_TO_EDGE: return GL_CLAMP_TO_EDGE;
	case FloraSamplerAddressMode::MIRROR: return GL_MIRRORED_REPEAT;
	case FloraSamplerAddressMode::REPEAT:
	default: return GL_REPEAT;
	}
}

class Sampler_GL : public FloraSampler {
public:
	Sampler_GL(const FloraSamplerDesc& desc) : m_desc(desc), m_id(0) {
		glGenSamplers(1, &m_id);


		GLFilterInfo filterInfo = getGLFilterInfo(desc.filter);
		glSamplerParameteri(m_id, GL_TEXTURE_MIN_FILTER, filterInfo.minFilter);
		glSamplerParameteri(m_id, GL_TEXTURE_MAG_FILTER, filterInfo.magFilter);

		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_S, toGLAddressMode(desc.addressU));
		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_T, toGLAddressMode(desc.addressV));
		glSamplerParameteri(m_id, GL_TEXTURE_WRAP_R, toGLAddressMode(desc.addressW));
	}

	~Sampler_GL() override {
		if (m_id != 0) {
			glDeleteSamplers(1, &m_id);
		}
	}

	GLuint getID() const { return m_id; }
	const FloraSamplerDesc& getDesc() const { return m_desc; }

private:
	FloraSamplerDesc m_desc;
	GLuint m_id;
};

#endif // !SAMPLER_GL_HPP

