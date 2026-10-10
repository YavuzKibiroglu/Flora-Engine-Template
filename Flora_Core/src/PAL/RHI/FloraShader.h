#ifndef FLORASHADER_H
#define FLORASHADER_H

#include <string>
#include <vector>
#include <cstdint>

class FloraShader {
public:
	virtual ~FloraShader() = default;

	virtual void bind() = 0;
	virtual void unbind() = 0;
	virtual void bindUniformBlock(const std::string& blockName, unsigned int slot){}

	virtual void setUniformInt(const std::string& name, int value){}

	const std::string& getName() const { return m_name; }

protected:
	FloraShader(const std::string& name,const std::string& vertexPath,const std::string& fragmentPath) : m_name(name){}

	std::string m_name;
};


#endif // !FLORASHADER_H

