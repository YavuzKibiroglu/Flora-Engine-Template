#ifndef FLORAMODEL_H
#define FLORAMODEL_H

#include "../PAL/RHI/FloraRenderer.h"
#include "FloraMaterial.h"
#include "../physics/FloraGeometry.h"

struct FloraVertex {
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec2 texCoord = glm::vec2(0.0f);
    glm::vec3 tangent = glm::vec3(1.0f, 0.0f, 0.0f);
};

struct FloraSubMesh {
    uint32_t indexCount = 0;
    uint32_t startIndexLocation = 0;
    int32_t  baseVertexLocation = 0;
    uint32_t materialIndex = 0;
};

class FloraModel {
public:
    FloraModel(FloraRenderer* renderer,
        const std::vector<FloraVertex>& vertices,
        const std::vector<uint32_t>& indices,
        const std::vector<FloraSubMesh>& subMeshes,
        const std::vector<FloraMaterial>& materials,
        std::vector<std::unique_ptr<FloraTexture2D>> textures,
        std::unique_ptr<FloraSampler> sampler);

    ~FloraModel() = default;

    void draw(FloraRenderer* renderer) const;

    const std::vector<FloraSubMesh>& getSubMeshes() const { return m_subMeshes; }
    const std::vector<FloraMaterial>& getMaterials() const { return m_materials; }
	const AABB& getLocalAABB() const { return m_localAABB; }

    static std::shared_ptr<FloraModel> loadFromFile(FloraRenderer* renderer, const std::string& filepath);
private:
    std::unique_ptr<FloraBuffer> m_vertexBuffer;
    std::unique_ptr<FloraBuffer> m_indexBuffer;
    FloraVertexLayout m_layout;
    std::vector<FloraSubMesh>  m_subMeshes;
    std::vector<FloraMaterial> m_materials;
    std::vector<std::unique_ptr<FloraTexture2D>> m_textures;
    std::unique_ptr<FloraSampler> m_sampler;
    AABB m_localAABB;
};

#endif // !FLORAMODEL_H

