#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>
#include <glm/glm.hpp>

#include "Shader.hpp"
#include "Texture.h"

#include "GLMemory.hpp"

#include "models/Box.hpp"

#include "../algorithms/Bounds.h"


struct Vertex {
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 texCoord;

	static std::vector<struct Vertex> genList(float* vertices, int noVertices);
};

typedef struct Vertex Vertex;

class Mesh {
public:
	BoundingRegion br;

	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	ArrayObject VAO;

	std::vector<Texture> textures;
	aiColor4D diff;
	aiColor4D spec;

	Mesh();
	Mesh(BoundingRegion br, std::vector<Texture> textures);
	Mesh(BoundingRegion br, aiColor4D diff, aiColor4D spec);

	void loadData(std::vector<Vertex> vertices, std::vector<unsigned int> indices);

	void render(Shader shader,glm::vec3 pos,glm::vec3 size,Box* box,bool doRender = true);

	void cleanup();

private:
	unsigned int VBO, EBO;

	bool noTex;

	void setup();

};


#endif