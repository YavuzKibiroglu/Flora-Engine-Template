#ifndef FILESYSTEM_PC
#define FILESYSTEM_PC

#include <iostream>
#include <fstream>

#include "PAL/IO/FloraFileSystem.h"

inline std::string FloraFileSystem::resolvePath(const std::string& path) {
	return path;
}

inline std::vector<uint8_t> FloraFileSystem::readBinaryFile(const std::string& relativePath) {
	std::string fullPath = resolvePath(relativePath);
	std::ifstream file(fullPath, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		std::cerr << "Failed to open file on PC: " << fullPath << std::endl;
		return {};
	}

	size_t fileSize = static_cast<size_t>(file.tellg());
	std::vector<uint8_t> buffer(fileSize);
	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
	return buffer;
}

#endif // !FILESYSTEM_PC

