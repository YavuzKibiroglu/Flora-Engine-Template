#ifndef FLORASAMPLER_H
#define FLORASAMPLER_H

#include <cstdint>

enum class FloraSamplerFilter : uint8_t {
	POINT,
	LINEAR,
	ANISOTROPIC
};

enum class FloraSamplerAddressMode : uint8_t {
	REPEAT,
	CLAMP_TO_EDGE,
	MIRROR
};

struct FloraSamplerDesc {
	FloraSamplerFilter filter = FloraSamplerFilter::LINEAR;
	FloraSamplerAddressMode addressU = FloraSamplerAddressMode::REPEAT;
	FloraSamplerAddressMode addressV = FloraSamplerAddressMode::REPEAT;
	FloraSamplerAddressMode addressW = FloraSamplerAddressMode::REPEAT;
};

class FloraSampler {
public:
	virtual ~FloraSampler() = default;
};

#endif // !FLORASAMPLER_H

