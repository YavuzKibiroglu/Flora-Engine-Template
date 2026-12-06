#include "FloraModel.h"
#include "../PAL/IO/FloraImage.h"
#include "../PAL/IO/FloraFileSystem.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>
#include <unordered_map>

FloraModel::FloraModel(FloraRenderer* renderer,
	const std::vector<FloraVertex>& vertices,
	const std::vector<uint32_t>& indices,
	const std::vector<FloraSubMesh>& subMeshes,
	const std::vector<FloraMaterial>& materials,
	std::vector<std::unique_ptr<FloraTexture2D>> textures,
	std::unique_ptr<FloraSampler> sampler)
	: m_subMeshes(subMeshes),m_materials(materials),m_textures(std::move(textures)),m_sampler(std::move(sampler))
{
	m_layout = {
		{"POSITION",FloraVertexAttributeType::FLOAT3},
		{"NORMAL",FloraVertexAttributeType::FLOAT3},
		{"TEXCOORD",FloraVertexAttributeType::FLOAT2},
		{"TANGENT" ,FloraVertexAttributeType::FLOAT3}
	};

	if (!vertices.empty()) {
		m_vertexBuffer = renderer->createBuffer(
			FloraBufferType::VERTEX,
			vertices.size() * sizeof(FloraVertex),
			vertices.data(),
			FloraBufferUsage::STATIC
		);
	}

	if (!indices.empty()) {
		m_indexBuffer = renderer->createBuffer(
			FloraBufferType::INDEX,
			indices.size() * sizeof(uint32_t),
			indices.data(),
			FloraBufferUsage::STATIC
		);

	}

#pragma region Calculate Local AABB
	if (!vertices.empty()) {
		m_localAABB.min = glm::vec3(std::numeric_limits<float>::max());
		m_localAABB.max = glm::vec3(std::numeric_limits<float>::lowest());
	}

	for (const auto& v : vertices) {
		m_localAABB.expand(v.position);
	}
#pragma endregion

}

void FloraModel::draw(FloraRenderer* renderer) const
{
	if (!renderer || !m_vertexBuffer || !m_indexBuffer) return;

	renderer->bindVertexBuffer(m_vertexBuffer.get(), m_layout);
	renderer->bindIndexBuffer(m_indexBuffer.get());

	for (const FloraSubMesh& subMesh : m_subMeshes) {
		if (subMesh.materialIndex < m_materials.size()) {
			const auto& mat = m_materials[subMesh.materialIndex];
			if (mat.albedoMap) {
				renderer->bindTexture(0, mat.albedoMap);
			}

			if (mat.normalMap) {
				renderer->bindTexture(1, mat.normalMap);
			}

			if (mat.metallicMap) {
				renderer->bindTexture(2, mat.metallicMap);
			}

			if (mat.ambientOcclusionMap) {
				renderer->bindTexture(4, mat.ambientOcclusionMap);	
			}

			if (mat.sampler) {
				renderer->bindSampler(0, mat.sampler);
				renderer->bindSampler(1, mat.sampler);
				renderer->bindSampler(2, mat.sampler);
				renderer->bindSampler(4, mat.sampler);
			}
			
			renderer->drawIndexed(subMesh.indexCount, subMesh.startIndexLocation, subMesh.baseVertexLocation);
		}
	}

}

std::shared_ptr<FloraModel> FloraModel::loadFromFile(FloraRenderer* renderer, const std::string& filepath)
{
	if (!renderer) return nullptr;

	std::string resolvedPath = FloraFileSystem::resolvePath(filepath);

	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(resolvedPath,
		aiProcess_Triangulate |
		aiProcess_GenSmoothNormals |
		aiProcess_FlipUVs |
		aiProcess_CalcTangentSpace |
		aiProcess_JoinIdenticalVertices);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
		std::cerr << "[FloraModel] Assimp error loading " << resolvedPath << ": "<< importer.GetErrorString() << std::endl;
		return nullptr;
	}

	std::string directory = "";
	size_t lastSlash = resolvedPath.find_last_of("/\\");
	if (lastSlash != std::string::npos) {
		directory = resolvedPath.substr(0, lastSlash + 1);
	}

	FloraSamplerDesc samplerDesc;
	samplerDesc.filter = FloraSamplerFilter::LINEAR;
	samplerDesc.addressU = FloraSamplerAddressMode::REPEAT;
	samplerDesc.addressV = FloraSamplerAddressMode::REPEAT;
	std::unique_ptr<FloraSampler> sampler = renderer->createSampler(samplerDesc);

	uint32_t whitePixel = 0xFFFFFFFF;
	FloraTextureDesc fallbackDesc;
	fallbackDesc.width = 1;
	fallbackDesc.height = 1;
	fallbackDesc.format = FloraTextureFormat::RGBA8_UNORM;
	fallbackDesc.generateMipmaps = false;
	std::unique_ptr<FloraTexture2D> fallbackTex = renderer->createTexture2D(fallbackDesc, &whitePixel);
	FloraTexture2D* fallbackTexPtr = fallbackTex.get();

	uint8_t flatNormalPixel[4] = { 128,128,255,255 };
	FloraTextureDesc fallbackNormalDesc;
	fallbackNormalDesc.width = 1;
	fallbackNormalDesc.height = 1;
	fallbackNormalDesc.format = FloraTextureFormat::RGBA8_UNORM;
	fallbackNormalDesc.generateMipmaps = false;
	auto fallbackNormalTex = renderer->createTexture2D(fallbackNormalDesc, flatNormalPixel);
	FloraTexture2D* fallbackNormalTexPtr = fallbackNormalTex.get();

	// glTF 2.0 packing: G = roughness (~0.55), B = metallic (0.0)
	uint8_t defaultMetallicPixel[4] = { 0, 140, 0, 255 };
	auto fallbackMetallicTex = renderer->createTexture2D(fallbackDesc, defaultMetallicPixel);
	FloraTexture2D* fallbackMetallicTexPtr = fallbackMetallicTex.get();

	std::vector<std::unique_ptr<FloraTexture2D>> textures;
	std::unordered_map<std::string, FloraTexture2D*> textureCache;

	textures.push_back(std::move(fallbackTex));
	textures.push_back(std::move(fallbackNormalTex));
	textures.push_back(std::move(fallbackMetallicTex));

	std::vector<FloraMaterial> materials;
	materials.reserve(scene->mNumMaterials);

	for (unsigned int i = 0; i < scene->mNumMaterials;++i) {
		aiMaterial* aiMat = scene->mMaterials[i];
		FloraMaterial mat;
		mat.sampler = sampler.get();
		mat.albedoMap = fallbackTexPtr;
		mat.normalMap = fallbackNormalTexPtr;
		mat.metallicMap = fallbackMetallicTexPtr;
		mat.ambientOcclusionMap = fallbackTexPtr; // white (1.0) = full ambient

		aiString texPath;
		if (aiMat->GetTexture(aiTextureType_BASE_COLOR, 0, &texPath) == AI_SUCCESS
			 ||
			aiMat->GetTexture(aiTextureType_DIFFUSE,0,&texPath) == AI_SUCCESS) {
			std::string fullPath = directory + texPath.C_Str();
			if (textureCache.find(fullPath) != textureCache.end()) {
				mat.albedoMap = textureCache[fullPath];
			}
			else {
				FloraImage image(fullPath);
				if (image.getData()) {
					FloraTextureDesc texDesc;
					texDesc.width = image.getWidth();
					texDesc.height = image.getHeight();
					texDesc.format = FloraTextureFormat::RGBA8_UNORM;
					texDesc.generateMipmaps = true;

					auto newTex = renderer->createTexture2D(texDesc, image.getData());
					mat.albedoMap = newTex.get();
					textureCache[fullPath] = newTex.get();
					textures.push_back(std::move(newTex));
				}
			}
		}

		aiString normPath;
		if (aiMat->GetTexture(aiTextureType_NORMALS, 0, &normPath) == AI_SUCCESS
			||
			aiMat->GetTexture(aiTextureType_HEIGHT, 0, &normPath) == AI_SUCCESS) {
			std::string fullPath = directory + normPath.C_Str();
			if (textureCache.find(fullPath) != textureCache.end()) {
				mat.normalMap = textureCache[fullPath];
			}
			else {
				FloraImage image(fullPath);
				if (image.getData()) {
					FloraTextureDesc texDesc;
					texDesc.width = image.getWidth();
					texDesc.height = image.getHeight();
					texDesc.format = FloraTextureFormat::RGBA8_UNORM;
					texDesc.generateMipmaps = true;

					auto newTex = renderer->createTexture2D(texDesc, image.getData());
					mat.normalMap = newTex.get();
					textureCache[fullPath] = newTex.get();
					textures.push_back(std::move(newTex));
				}
			}
		}

		aiString metallicPath;
		if(aiMat->GetTexture(aiTextureType_METALNESS, 0, &metallicPath) == AI_SUCCESS) {
			std::string fullPath = directory + metallicPath.C_Str();
			if (textureCache.find(fullPath) != textureCache.end()) {
				mat.metallicMap = textureCache[fullPath];
			}
			else {
				FloraImage image(fullPath);
				if (image.getData()) {
					FloraTextureDesc texDesc;
					texDesc.width = image.getWidth();
					texDesc.height = image.getHeight();
					texDesc.format = FloraTextureFormat::RGBA8_UNORM;
					texDesc.generateMipmaps = true;

					auto newTex = renderer->createTexture2D(texDesc, image.getData());
					mat.metallicMap = newTex.get();
					textureCache[fullPath] = newTex.get();
					textures.push_back(std::move(newTex));
				}
			}
		}

		aiString aoPath;
		if(aiMat->GetTexture(aiTextureType_AMBIENT_OCCLUSION, 0, &aoPath) == AI_SUCCESS) {
			std::string fullPath = directory + aoPath.C_Str();
			if (textureCache.find(fullPath) != textureCache.end()) {
				mat.ambientOcclusionMap = textureCache[fullPath];
			}
			else {
				FloraImage image(fullPath);
				if (image.getData()) {
					FloraTextureDesc texDesc;
					texDesc.width = image.getWidth();
					texDesc.height = image.getHeight();
					texDesc.format = FloraTextureFormat::RGBA8_UNORM;
					texDesc.generateMipmaps = true;

					auto newTex = renderer->createTexture2D(texDesc, image.getData());
					mat.ambientOcclusionMap = newTex.get();
					textureCache[fullPath] = newTex.get();
					textures.push_back(std::move(newTex));
				}
			}
		}

		materials.push_back(mat);
	}

	if (materials.empty()) {
		FloraMaterial defaultMat;
		defaultMat.albedoMap = fallbackTexPtr;
		defaultMat.sampler = sampler.get();
		materials.push_back(defaultMat);
	}


	std::vector<FloraVertex> vertices;
	std::vector<uint32_t> indices;
	std::vector<FloraSubMesh> subMeshes;

	uint32_t vertexOffset = 0;
	uint32_t indexOffset = 0;

	for (unsigned int m = 0; m < scene->mNumMeshes; ++m) {
		aiMesh* mesh = scene->mMeshes[m];

		FloraSubMesh subMesh;
		subMesh.startIndexLocation = indexOffset;
		subMesh.baseVertexLocation = static_cast<int32_t>(vertexOffset);
		subMesh.materialIndex = mesh->mMaterialIndex < materials.size() ? mesh->mMaterialIndex : 0;
		subMesh.indexCount = 0;

		for (unsigned int v = 0; v < mesh->mNumVertices;++v) {
			FloraVertex vert{};
			vert.position = glm::vec3(mesh->mVertices[v].x, mesh->mVertices[v].y, mesh->mVertices[v].z);
			if (mesh->HasNormals()) {
				vert.normal = glm::vec3(mesh->mNormals[v].x, mesh->mNormals[v].y, mesh->mNormals[v].z);
			}
			else {
				vert.normal = glm::vec3(0.0f, 1.0f, 0.0f);
			}

			if (mesh->HasTangentsAndBitangents()) {
				vert.tangent = glm::vec3(mesh->mTangents[v].x, mesh->mTangents[v].y, mesh->mTangents[v].z);
			}
			else {
				vert.tangent = glm::vec3(1.0f, 0.0f, 0.0f);
			}

			if (mesh->mTextureCoords[0]) {
				vert.texCoord = glm::vec2(mesh->mTextureCoords[0][v].x, mesh->mTextureCoords[0][v].y);
			}
			else {
				vert.texCoord = glm::vec2(0.0f, 0.0f);
			}

			vertices.push_back(vert);
		}

		for (unsigned int f = 0; f < mesh->mNumFaces;++f) {
			const aiFace& face = mesh->mFaces[f];
			for (unsigned int idx = 0; idx < face.mNumIndices; ++idx) {
				indices.push_back(face.mIndices[idx]);
				subMesh.indexCount++;
			}
		}

		indexOffset += subMesh.indexCount;
		vertexOffset += mesh->mNumVertices;

		subMeshes.push_back(subMesh);

	}

	return std::make_shared<FloraModel>(
		renderer,
		vertices,
		indices,
		subMeshes,
		materials,
		std::move(textures),
		std::move(sampler)
	);

}
