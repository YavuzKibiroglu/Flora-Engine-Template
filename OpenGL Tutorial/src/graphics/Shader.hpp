#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include<glm/gtc/type_ptr.hpp>

#include <assimp/scene.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>


class Shader
{


public:
    unsigned int ID;


    inline static std::stringstream defaultHeaders;

    Shader(const char* vertexPath, const char* fragmentPath, const char* geoShaderPath = nullptr,bool includeDefaultHeaders = false)
    {
        generate(includeDefaultHeaders, vertexPath, fragmentPath, geoShaderPath);
    }

    void generate(bool includeDefaultHeaders, const char* vertexPath, const char* fragmentPath, const char* geoShaderPath = nullptr)
    {

        std::string vShaderCode = TakeShaderCodeFromThePath(includeDefaultHeaders, vertexPath);
        std::string fShaderCode = TakeShaderCodeFromThePath(includeDefaultHeaders, fragmentPath);

        const char* vShaderCodePtr = vShaderCode.c_str();
        const char* fShaderCodePtr = fShaderCode.c_str();

        // 2. compile shaders
        unsigned int vertex,fragment,geometry;

        // vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCodePtr, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX", vertexPath);

        //if there is a gemoetry shader
        if (geoShaderPath)
        {
            std::string gShaderCode = TakeShaderCodeFromThePath(includeDefaultHeaders, geoShaderPath);
            const char* gShaderCodePtr = gShaderCode.c_str();
            geometry = glCreateShader(GL_GEOMETRY_SHADER);
            glShaderSource(geometry, 1, &gShaderCodePtr, NULL);
            glCompileShader(geometry);
            checkCompileErrors(geometry, "GEOMETRY", geoShaderPath);
        }

        // fragment Shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCodePtr, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT", fragmentPath);



        // shader Program
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);

        if (geoShaderPath)
        {
            glAttachShader(ID, geometry);
        }

        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM");


        // delete the shaders as they're linked into our program now and no longer necessary
        glDeleteShader(vertex);
        glDeleteShader(fragment);

        if (geoShaderPath)
        {
            glDeleteShader(geometry);
        }
    }

	static std::string TakeShaderCodeFromThePath(bool includeDefaultHeaders, const char* path) {
		std::string shaderCode;
		std::ifstream shaderFile;

		// ensure ifstream objects can throw exceptions:
		shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		try
		{
			std::stringstream shaderStream;
			if (includeDefaultHeaders) {
				shaderStream << defaultHeaders.str();
				shaderStream << "\n";  // Ensure newline between headers and shader
			}
			// open files
			shaderFile.open(path);
			// read file's buffer contents into streams
			shaderStream << shaderFile.rdbuf();
			// close file handlers
			shaderFile.close();
			// convert stream into string
			shaderCode = shaderStream.str();

		}
		catch (std::ifstream::failure& e)
		{
			std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
		}

		return shaderCode;
	}

	static void loadIntoDefault(const char* path) {
		std::string fileContent = TakeShaderCodeFromThePath(false, path);
		defaultHeaders << fileContent;
	}

    static void clearDefault() {
        defaultHeaders.clear();
    }

    // activate the shader
    void use()
    {
        glUseProgram(ID);
    }

    void setBool(const std::string& name, bool value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
    }


    void setInt(const std::string& name, int value) const
    {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
    }


    void setFloat(const std::string& name, float value) const
    {
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
    }



    void set3Float(const std::string& name, glm::vec3 v) const
    {
        set3Float(name, v.x, v.y, v.z);
    }

    void set3Float(const std::string& name, float v1, float v2, float v3) const
    {
        glUniform3f(glGetUniformLocation(ID, name.c_str()),v1,v2,v3);
    }



    void set4Float(const std::string& name, float v1, float v2, float v3, float v4) const
    {
        glUniform4f(glGetUniformLocation(ID, name.c_str()), v1, v2, v3, v4);
	}
    
    void set4Float(const std::string& name, glm::vec4 v) const
    {
        set4Float(name, v.x, v.y, v.z, v.w);
	}

    void Set4Float(const std::string& name, aiColor4D color) const {
        glUniform4f(glGetUniformLocation(ID, name.c_str()), color.r, color.g, color.b, color.a);
    }

    void setMat3(const std::string& name, glm::mat3 value) const {
        glUniformMatrix3fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
    }

    void SetMat4(const std::string& name, glm::mat4 value) const
    {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
    }


private:
    void checkCompileErrors(unsigned int shader, std::string type,const char* filePath = nullptr)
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
#endif