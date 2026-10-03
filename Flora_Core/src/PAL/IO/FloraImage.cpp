#include "FloraImage.h"
#include "FloraFileSystem.h"

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

FloraImage::FloraImage(const std::string& path) {
	std::vector<uint8_t> fileBytes = FloraFileSystem::readBinaryFile(path);
	if (fileBytes.empty()) {
		return;
	}

	int w = 0, h = 0, channels = 0;

	m_data = stbi_load_from_memory(fileBytes.data(), static_cast<int>(fileBytes.size()),
		&w, &h, &channels, 4);
	
	m_width = static_cast<uint32_t>(w);
	m_height = static_cast<uint32_t>(h);
	m_channels = 4;
}


FloraImage::~FloraImage() {
	if (m_data) {
		stbi_image_free(m_data);
		m_data = nullptr;
	}
}

FloraImage::FloraImage(FloraImage&& other) noexcept : m_data(other.m_data), m_width(other.m_width),
m_height(other.m_height), m_channels(other.m_channels) {
	other.m_data = nullptr;
	other.m_width = 0;
	other.m_height = 0;
	other.m_channels = 0;
}

FloraImage& FloraImage::operator=(FloraImage&& other) noexcept {
	if (this != &other) {
		if (m_data) stbi_image_free(m_data);
		m_data = other.m_data;
		m_width = other.m_width;
		m_height = other.m_height;
		m_channels = other.m_channels;
		other.m_data = nullptr;
		other.m_width = 0;
		other.m_height = 0;
		other.m_channels = 0;
	}
	return *this;
}