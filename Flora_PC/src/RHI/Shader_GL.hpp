#ifndef SHADER_GL_HPP
#define SHADER_GL_HPP

#include "PAL/RHI/FloraShader.h"

class Shader_GL : public FloraShader {
public:
	unsigned int ID;
	Shader_GL(std::string& name) : FloraShader(name) {

	}

private:
	unsigned int vertex, fragment, geometry;
};

#endif // !SHADER_GL_HPP

