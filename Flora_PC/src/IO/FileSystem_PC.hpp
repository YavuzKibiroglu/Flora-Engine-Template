#ifndef FILESYSTEM_PC
#define FILESYSTEM_PC

#include <iostream>
#include <fstream>

#include "PAL/IO/FloraFileSystem.h"

inline std::vector<uint8_t> FloraFileSystem::readBinaryFile(const std::string& relativePath) {
	std::ifstream file(relativePath, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		std::cerr << "Failed to open file on PC: " << relativePath << std::endl;
		return {};
	}

	size_t fileSize = static_cast<size_t>(file.tellg());
	std::vector<uint8_t> buffer(fileSize);
	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
	return buffer;
}

#endif // !FILESYSTEM_PC

