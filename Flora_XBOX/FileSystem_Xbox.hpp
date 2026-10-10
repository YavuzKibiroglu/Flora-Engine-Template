#ifndef FILESYSTEM_XBOX_HPP
#define FILESYSTEM_XBOX_HPP

#include <windows.h>
#include <fstream>

#include "PAL/IO/FloraFileSystem.h"

inline std::string FloraFileSystem::resolvePath(const std::string& path) {
	if (path.size() >= 2 && (path[1] == ':' || (path[0] == '\\' && path[1] == '\\'))) {
		return path;
	}

	auto installedFolder = Windows::ApplicationModel::Package::Current->InstalledLocation;
	std::wstring packagePath = installedFolder->Path->Data();

	int len = WideCharToMultiByte(CP_UTF8, 0, packagePath.c_str(), -1, nullptr, 0, nullptr, nullptr);
	std::string packagePathStr(len > 1 ? len - 1 : 0, '\0');
	if (len > 1) {
		WideCharToMultiByte(CP_UTF8, 0, packagePath.c_str(), -1, &packagePathStr[0], len, nullptr, nullptr);
	}

	return packagePathStr + "\\" + path;
}

inline std::vector<uint8_t> FloraFileSystem::readBinaryFile(const std::string& relativePath) {
	std::string fullPath = resolvePath(relativePath);

	std::ifstream file(fullPath, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		std::wstring wideFullPath(fullPath.begin(), fullPath.end());
		OutputDebugStringW((L"Failed to open file on Xbox: " + wideFullPath + L"\n").c_str());
		return {};
	}

	size_t fileSize = static_cast<size_t>(file.tellg());
	std::vector<uint8_t> buffer(fileSize);
	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
	return buffer;
}


#endif // !FILESYSTEM_XBOX_HPP

