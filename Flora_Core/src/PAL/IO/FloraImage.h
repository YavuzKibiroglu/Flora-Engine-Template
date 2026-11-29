#ifndef FLORA_IMAGE_H
#define FLORA_IMAGE_H

#include <string>
#include <cstdint>

class FloraImage {
public:
	FloraImage() = default;
	FloraImage(const std::string& path);
	~FloraImage();

	FloraImage(const FloraImage&) = delete;
	FloraImage& operator=(const FloraImage&) = delete;
	FloraImage(FloraImage&& other) noexcept;
	FloraImage& operator=(FloraImage&& other) noexcept;

	bool isValid() const { return m_data != nullptr; }
	const uint8_t* getData() const { return m_data; }
	uint32_t getWidth() const { return m_width; }
	uint32_t getHeight() const { return m_height; }
	uint32_t getChannels() const { return m_channels; }

private:
	uint8_t* m_data = nullptr;
	uint32_t m_width = 0;
	uint32_t m_height = 0;
	uint32_t m_channels = 0;
};

#endif // !FLORA_IMAGE_H

