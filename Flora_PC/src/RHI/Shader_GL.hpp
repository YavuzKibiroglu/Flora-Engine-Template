#ifndef SHADER_GL_HPP
#define SHADER_GL_HPP

#include <iostream>
#include <glad/glad.h>

#include "PAL/RHI/FloraShader.h"
#include "PAL/IO/FloraFileSystem.h"

class Shader_GL : public FloraShader {
public:
	unsigned int ID;
	Shader_GL(const std::string& name,const std::string& vertexPath,const std::string& fragmentPath) : FloraShader(name,vertexPath,fragmentPath) {
		
		std::vector<uint8_t> vertexBytes = FloraFileSystem::readBinaryFile(vertexPath);
		std::vector<uint8_t> fragmentBytes = FloraFileSystem::readBinaryFile(fragmentPath);
		
		GLSLFileParams vertexParams = FloraFileSystem::convertToTheGLSLFileParams(vertexBytes);
		GLSLFileParams fragmentParams = FloraFileSystem::convertToTheGLSLFileParams(fragmentBytes);

		const char* vShaderCodePtr = vertexParams.code;
		const char* fShaderCodePtr = fragmentParams.code;

		vertex = glCreateShader(GL_VERTEX_SHADER);
		GLint vLength = static_cast<GLint>(vertexParams.lenght);
		glShaderSource(vertex, 1, &vShaderCodePtr, &vLength);
		glCompileShader(vertex);
		checkCompileErrors(vertex, "VERTEX", vertexPath.c_str());


		fragment = glCreateShader(GL_FRAGMENT_SHADER);
		GLint fLength = static_cast<GLint>(fragmentParams.lenght);
		glShaderSource(fragment, 1, &fShaderCodePtr, &fLength);
		glCompileShader(fragment);
		checkCompileErrors(fragment, "FRAGMENT", fragmentPath.c_str());

		ID = glCreateProgram();
		glAttachShader(ID, vertex);
		glAttachShader(ID, fragment);


		glLinkProgram(ID);
		checkCompileErrors(ID, "PROGRAM");

		glDeleteShader(vertex);
		glDeleteShader(fragment);

		glUseProgram(ID);
		GLint locTex = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_Albedog_Sampler");
		if (locTex != -1) glUniform1i(locTex, 0);
		GLint locNorm = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_NormalTextureg_Sampler");
		if (locNorm != -1) glUniform1i(locNorm, 1);
		GLint locMetallic = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_MetallicMapg_Sampler");
		if (locMetallic != -1) glUniform1i(locMetallic, 2);
		GLint locAO = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_AOMapg_Sampler");
		if (locAO != -1) glUniform1i(locAO, 4);
		GLint locShadow = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_ShadowMapg_ShadowSampler");
		if (locShadow != -1) glUniform1i(locShadow, 5);
		GLint locSkybox = glGetUniformLocation(ID, "SPIRV_Cross_Combinedg_Skyboxg_Sampler");
		if (locSkybox != -1) glUniform1i(locSkybox, 0);
		glUseProgram(0);


	}

	void bind() override {
		glUseProgram(ID);
	}

	void unbind() override {
		glUseProgram(0);
	}

	void bindUniformBlock(const std::string& blockName, unsigned int slot) override {
		unsigned int blockIndex = glGetUniformBlockIndex(ID, blockName.c_str());
#ifdef _DEBUG

		if (blockIndex == GL_INVALID_INDEX) {
			std::cerr << "Uniform block '" << blockName << "' not found in shader program." << std::endl;
			return;
		}
#endif
		glUniformBlockBinding(ID, blockIndex, slot);
	}


	void setUniformInt(const std::string& name, int value) override {
		glUseProgram(ID);
		GLint loc = glGetUniformLocation(ID, name.c_str());

		if (loc != -1) {
			glUniform1i(loc, value);
		}
	}

	~Shader_GL() override = default;

private:
	unsigned int vertex, fragment;

	void checkCompileErrors(unsigned int shader, std::string type, const char* filePath = nullptr)
	{
		int success;
		char infoLog[1024];
		if (type != "PROGRAM")
		{
			glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
			if (!success)
			{
				glGetShaderInfoLog(shader, 1024, NULL, infoLog);
				std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << " " << filePath << "\n" << infoLog << "\n" << std::endl;
			}
		}
		else
		{
			glGetProgramiv(shader, GL_LINK_STATUS, &success);
			if (!success)
			{
				glGetProgramInfoLog(shader, 1024, NULL, infoLog);
				std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << " " << filePath << "\n" << infoLog << "\n" << std::endl;
			}
		}
	}
};

#endif // !SHADER_GL_HPP

