#ifndef CUBEMAP_H
#define CUBEMAP_H

#include <stb/stb_image.h>

#include "VertexMemory.hpp"
#include "Shader.hpp"

class Scene;


class Cubemap {
public:

	unsigned int id;

	Cubemap();

	void generate();

	void bind();


	void loadTextures(std::string dir,
		std::string right = "right.png",
		std::string left = "left.png",
		std::string top = "top.png",
		std::string bottom = "bottom.png",
		std::string front = "front.png",
		std::string  back = "back.png");

	void allocate(GLenum format, GLuint width, GLuint height, GLenum type);

	void init();

	void render(Shader shader,Scene* scene);

	void cleanup();

private:
	std::string dir;
	std::vector<std::string> faces;
	bool hasTextures;

	ArrayObject VAO;
};

#endif // !CUBEMAP_H
