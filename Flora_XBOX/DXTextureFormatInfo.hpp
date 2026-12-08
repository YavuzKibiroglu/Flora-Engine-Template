#ifndef DX_TEXTURE_FORMAT_INFO_HPP
#define DX_TEXTURE_FORMAT_INFO_HPP

#include "pch.h"
#include "PAL/RHI/FloraTexture2D.h"

inline DXGI_FORMAT floraTextureFormatToDXGI(FloraTextureFormat format) {
	switch (format) {
	case FloraTextureFormat::R8_UNORM:
		return DXGI_FORMAT_R8_UNORM;
	case FloraTextureFormat::RGBA16_FLOAT:
		return DXGI_FORMAT_R16G16B16A16_FLOAT;
	case FloraTextureFormat::RGB8_UNORM:
	case FloraTextureFormat::RGBA8_UNORM:
	default:
		return DXGI_FORMAT_R8G8B8A8_UNORM;
	}
}

inline int getBytesPerPixel(FloraTextureFormat format) {
	switch (format) {
	case FloraTextureFormat::R8_UNORM:
		return 1;
	case FloraTextureFormat::RGB8_UNORM:
		return 3;
	case FloraTextureFormat::RGBA16_FLOAT:
		return 8;
	case FloraTextureFormat::RGBA8_UNORM:
	default:
		return 4;
	}
}

#endif // !DX_TEXTURE_FORMAT_INFO_HPP

