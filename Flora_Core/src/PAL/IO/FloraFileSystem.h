#ifndef FLORA_FILE_SYSTEM_H
#define FLORA_FILE_SYSTEM_H

#include <string>
#include <vector>
#include <cstdint>

class FloraFileSystem {
public:
	static std::vector<uint8_t> readBinaryFile(const std::string& relativePath);


	static GLSLFileParams convertToTheCharPtr(const std::vector<uint8_t> fileBytes) {
		GLSLFileParams temp{};

		temp.path = reinterpret_cast<const char*>(fileBytes.data());
		temp.lenght = static_cast<unsigned int>(fileBytes.size());

		return temp;
	}
};

typedef struct GLSLFileParams {
	const char* path;
	unsigned int lenght;
} GLSLFileParams;

#endif // !FLORA_FILE_SYSTEM_H

