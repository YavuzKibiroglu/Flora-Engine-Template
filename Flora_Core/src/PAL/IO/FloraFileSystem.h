#ifndef FLORA_FILE_SYSTEM_H
#define FLORA_FILE_SYSTEM_H

#include <string>
#include <vector>
#include <cstdint>

typedef struct GLSLFileParams {
	const char* code;
	unsigned int lenght;
} GLSLFileParams;

class FloraFileSystem {
public:
	static std::vector<uint8_t> readBinaryFile(const std::string& relativePath);
	static std::string resolvePath(const std::string& path);


	static GLSLFileParams convertToTheGLSLFileParams(const std::vector<uint8_t>& fileBytes) {
		GLSLFileParams temp{};

		temp.code = reinterpret_cast<const char*>(fileBytes.data());
		temp.lenght = static_cast<unsigned int>(fileBytes.size());

		return temp;
	}
};


#endif // !FLORA_FILE_SYSTEM_H

