#include "FloraScene.h"

FLORA_CONSTANT_BUFFER_STRUCT SceneTransformData{
glm::mat4 mvp = glm::mat4(1.0f);
glm::mat4 model = glm::mat4(1.0f);
};

FLORA_CONSTANT_BUFFER_STRUCT SceneLightData{
    glm::vec3 lightDir = glm::vec3(0.0f);
    float ambientStrength = 0.2f;
    glm::vec3 lightColor = glm::vec3(1.0f);
    float specularStrength = 0.6f;
    glm::vec3 cameraPos = glm::vec3(0.0f);
    float shininess = 32.0f;
};

FloraScene::FloraScene(FloraRenderer* renderer)
{
    SceneTransformData initialTransform;
    m_transformBuffer = renderer->createBuffer(
        FloraBufferType::CONSTANT,
        sizeof(SceneTransformData), &initialTransform, FloraBufferUsage::STATIC
    );

    SceneLightData initialLightData;
    m_lightBuffer = renderer->createBuffer(FloraBufferType::CONSTANT,
        sizeof(SceneLightData), &initialLightData, FloraBufferUsage::STATIC);
}

FloraEntity FloraScene::createEntity(const std::string& name)
{
    uint32_t id = m_nexEntityId++;
    m_entityNames[id] = name;

    addComponent<TransformComponent>(id);

    return FloraEntity(id, this);
}

void FloraScene::destroyEntity(FloraEntity entity)
{
    uint32_t id = entity.getId();
    for (auto& [type, pool] : m_pools) {
        pool->removeEntity(id);
    }

    m_entityNames.erase(id);
}

const std::string& FloraScene::getEntityName(uint32_t id) const
{
    return m_entityNames.at(id);
}

void FloraScene::setEntityName(uint32_t id, const std::string& name)
{
    m_entityNames[id] = name;
}

void FloraScene::render(FloraRenderer* renderer, FloraShader* shader, float aspectRatio)
{
    if (!renderer || !shader || !m_camera) return;

    renderer->bindShader(shader);

    SceneLightData lightData;
    auto dirLightPool = getPool<DirectionalLightComponent>();

    if (dirLightPool && !dirLightPool->data.empty()) {
        const auto& sun = dirLightPool->data.begin()->second;
        lightData.lightDir = sun.direction;
        lightData.ambientStrength = sun.ambientStrength;
        lightData.lightColor = sun.color;
    }
    else {
        lightData.lightDir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.5f));
        lightData.ambientStrength = 0.2f;
        lightData.lightColor = glm::vec3(1.0f);
    }

    lightData.cameraPos = m_camera->getPosition();
    lightData.specularStrength = 0.6f;
    lightData.shininess = 32.0f;

    m_lightBuffer->updateStruct(lightData);
    renderer->bindConstantBuffer(m_lightBuffer.get(), 1);

    glm::mat4 view = m_camera->getViewMatrix();
    glm::mat4 proj = m_camera->getProjectionMatrix(aspectRatio);

    auto meshPool = getPool<MeshRendererComponent>();
    if (!meshPool) return;

    for (const auto& [entityId, meshRenderer] : meshPool->data) {
        if (!meshRenderer.isVisible || !meshRenderer.mesh) continue;

        auto& transform = getComponent<TransformComponent>(entityId);
        glm::mat4 model = transform.getModelMatrix();

        SceneTransformData transformData;
        transformData.mvp = proj * view * model;
        transformData.model = model;

        m_transformBuffer->updateStruct(transformData);
        renderer->bindConstantBuffer(m_transformBuffer.get(), 0);

        if (meshRenderer.material) {
            if (meshRenderer.material->texture) {
                renderer->bindTexture(0, meshRenderer.material->texture);
            }
            if (meshRenderer.material->sampler) {
                renderer->bindSampler(0, meshRenderer.material->sampler);
            }
        }

        meshRenderer.mesh->draw(renderer);
    }
}

