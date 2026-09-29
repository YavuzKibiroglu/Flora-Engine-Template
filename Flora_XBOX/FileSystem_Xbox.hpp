#ifndef FILESYSTEM_XBOX_HPP
#define FILESYSTEM_XBOX_HPP

#include <windows.h>
#include <fstream>

#include "PAL/IO/FloraFileSystem.h"

inline std::vector<uint8_t> FloraFileSystem::readBinaryFile(const std::string& relativePath) {

	auto installedFolder = Windows::ApplicationModel::Package::Current->InstalledLocation;
	std::wstring packagePath = installedFolder->Path->Data();

	std::wstring wideRelative(relativePath.begin(), relativePath.end());
	std::wstring fullPath = packagePath + L"\\" + wideRelative;

	std::ifstream file(fullPath, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		OutputDebugStringW((L"Failed to open file on Xbox: " + fullPath + L"\n").c_str());
		return {};
	}

	size_t fileSize = static_cast<size_t>(file.tellg());
	std::vector<uint8_t> buffer(fileSize);
	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
	return buffer;
}


#endif // !FILESYSTEM_XBOX_HPP

