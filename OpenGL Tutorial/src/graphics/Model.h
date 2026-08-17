#ifndef MODEL_H
#define MODEL_H


#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include<glm/gtc/matrix_transform.hpp>

#include "Mesh.h"

#include "../physics/rigidbody.h"
#include "../physics/CollisionModel.h"

#include "../Scene.h"


#define DYNAMIC					(unsigned int) 1
#define CONST_INSTANCES			(unsigned int) 2
#define NO_TEX					(unsigned int) 4



class Scene; //forward decleration

class Model {
public:

	std::string id;

	BoundTypes boundType;

	RigidBody rb;

	std::vector<Mesh> meshes;

	CollisionModel* collision;

	std::vector<BoundingRegion> boundingRegions;

	std::vector<RigidBody*> instances;

	unsigned int maxNoInstances;
	unsigned int currentNoInstances;

	unsigned int switches;


	Model(std::string id, BoundTypes boundType,unsigned int maxNoInstances, unsigned int flags = 0);

	virtual void init();

	RigidBody* generateInstance(glm::vec3 size, float mass, glm::vec3 pos);

	void initInstances();

	void loadModel(std::string path);

	void enableCollisionModel();

	void addMesh(Mesh* mesh);

	virtual void render(Shader shader,float dt,Scene *scene, glm::mat4 model = glm::mat4(1.0f));

	void cleanup();

	void removeInstance(unsigned int idx);

	void removeInstance(std::string instanceId);

	unsigned int getIdx(std::string id);

protected:
	bool noTex;

	std::string directory;

	std::vector<Texture> textures_loaded;

	void processNode(aiNode* node, const aiScene* scene);

	Mesh processMesh(aiMesh* mesh, const aiScene* scene);

	Mesh processMesh(BoundingRegion br,
		unsigned int noVertices, float* vertices,
		unsigned int noIndices, unsigned int* indices,
		bool calcTanVectors = true,
		unsigned int noCollisionPoints = 0, float* collisionPoints = NULL,
		unsigned int noCollisionFaces = 0, unsigned int* collisionIndices = NULL,
		bool pad = false);

	std::vector<Texture> loadTextures(aiMaterial* mat, aiTextureType type);

	BufferObject posVBO;
	BufferObject sizeVBO;
		
};


#endif // !MODEL_H
