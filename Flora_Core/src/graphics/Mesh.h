#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>
#include <glm/glm.hpp>

#include "Shader.hpp"
#include "Texture.h"
#include "Material.h"

#include "VertexMemory.hpp"

#include "models/Box.hpp"

#include "../algorithms/Bounds.h"

#include "../physics/CollisionMesh.h"


struct Vertex {
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 texCoord;
	glm::vec3 tangent;

	static std::vector<struct Vertex> genList(float* vertices, int noVertices);

	static void calcTanVectors(std::vector<Vertex>& list, std::vector<unsigned int> indices);
};

typedef struct Vertex Vertex;

class Mesh {
public:
	BoundingRegion br;

	CollisionMesh* collision;

	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	ArrayObject VAO;

	std::vector<Texture> textures;
	aiColor4D diffuse;
	aiColor4D specular;

	Mesh();
	Mesh(BoundingRegion br);
	Mesh(BoundingRegion br, std::vector<Texture> textures);
	Mesh(BoundingRegion br, aiColor4D diff, aiColor4D spec);
	Mesh(BoundingRegion br, Material m);

	void loadData(std::vector<Vertex> vertices, std::vector<unsigned int> indices,bool pad = false);

	void loadCollisionMesh(unsigned int noPoints, float* coordinates,unsigned int noFaces,unsigned int* indices);

	void setupTextures(std::vector<Texture> textures);

	void setupColors(aiColor4D diff, aiColor4D spec);

	void setupMaterial(Material mat);

	void render(Shader shader, unsigned int noInstances);

	void cleanup();

private:
	unsigned int VBO, EBO;

	bool noTex;

	void setup();

};


#endif