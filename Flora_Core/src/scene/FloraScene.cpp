#include "FloraScene.h"

FLORA_CONSTANT_BUFFER_STRUCT SceneTransformData{
glm::mat4 mvp = glm::mat4(1.0f);
glm::mat4 model = glm::mat4(1.0f);
};

FLORA_CONSTANT_BUFFER_STRUCT FloraDirLightData{
    glm::vec3 direction = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.5f));
    float ambientStrength = 0.2f;
    glm::vec3 color = glm::vec3(1.0f);
    float padding = 0.0f;
};

FLORA_CONSTANT_BUFFER_STRUCT FloraPointLightData{
    glm::vec3 position = glm::vec3(0.0f);
    float range = 10.0f;
    glm::vec3 color = glm::vec3(1.0f);
    float intensity = 1.0f;
};

FLORA_CONSTANT_BUFFER_STRUCT FloraSpotLightData{
    glm::vec3 position = glm::vec3(0.0f);
    float range = 15.0f;
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    float innerCutoff = 0.976f;
    glm::vec3 color = glm::vec3(1.0f);
    float outerCutoff = 0.953f;
}; 

FLORA_CONSTANT_BUFFER_STRUCT SceneLightData{
    FloraDirLightData dirLight;
    FloraPointLightData pointLights[4];
    FloraSpotLightData spotLights[4];
    glm::vec3 cameraPos = glm::vec3(0.0f);
    float specularStrength = 0.6f;
    int numPointLights = 0;
    int numSpotLights = 0;
    float shininess = 32.0f;
    float padding = 0.0f;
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


    uint8_t flatNormalPixel[4] = { 128, 128, 255, 255 };
    FloraTextureDesc normDesc;
    normDesc.width = 1;
    normDesc.height = 1;
    normDesc.format = FloraTextureFormat::RGBA8_UNORM;
    normDesc.generateMipmaps = false;
    m_defaultNormalTexture = renderer->createTexture2D(normDesc, flatNormalPixel);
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
#pragma region Lights
    auto dirLightPool = getPool<DirectionalLightComponent>();
    if (dirLightPool && !dirLightPool->data.empty()) {
        const auto& sun = dirLightPool->data.begin()->second;
        lightData.dirLight.direction = sun.direction;
        lightData.dirLight.ambientStrength = sun.ambientStrength;
        lightData.dirLight.color = sun.color;
    }
    else {
        lightData.dirLight.direction = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.5f));
        lightData.dirLight.ambientStrength = 0.2f;
        lightData.dirLight.color = glm::vec3(1.0f);
    }

    auto pointLightPool = getPool<PointLightComponent>();
    lightData.numPointLights = 0;
    if (pointLightPool) {
        int idx = 0;
        for (const auto& [entityId, pLight] : pointLightPool->data) {
            if (idx >= 4) break;
            if (hasComponent<TransformComponent>(entityId)) {
                lightData.pointLights[idx].position = getComponent<TransformComponent>(entityId).position;
            }
            lightData.pointLights[idx].range = pLight.range;
            lightData.pointLights[idx].color = pLight.color;
            lightData.pointLights[idx].intensity = pLight.intensity;
            idx++;
        }
        lightData.numPointLights = idx;
    }

    auto spotLightPool = getPool<SpotLightComponent>();
    lightData.numSpotLights = 0;
    if (spotLightPool) {
        int idx = 0;
        for (const auto& [entityId, sLight] : spotLightPool->data) {
            if (idx >= 4) break;
            if (hasComponent<TransformComponent>(entityId)) {
                lightData.spotLights[idx].position = getComponent<TransformComponent>(entityId).position;
            }
            lightData.spotLights[idx].range = sLight.range;
            lightData.spotLights[idx].direction = sLight.direction;
            lightData.spotLights[idx].color = sLight.color * sLight.intensity;
            lightData.spotLights[idx].innerCutoff = sLight.innerCutoff;
            lightData.spotLights[idx].outerCutoff = sLight.outerCutoff;
            idx++;
        }
        lightData.numSpotLights = idx;
    }

    lightData.cameraPos = m_camera->getPosition();
    lightData.specularStrength = 0.6f;
    lightData.shininess = 32.0f;

    m_lightBuffer->updateStruct(lightData);
    renderer->bindConstantBuffer(m_lightBuffer.get(), 1);
#pragma endregion

    glm::mat4 view = m_camera->getViewMatrix();
    glm::mat4 proj = m_camera->getProjectionMatrix(aspectRatio);

    glm::mat4 viewProj = proj * view;

    auto meshPool = getPool<MeshRendererComponent>();
    if (!meshPool) return;

    for (const auto& [entityId, meshRenderer] : meshPool->data) {
        if (!meshRenderer.isVisible || (!meshRenderer.mesh && !meshRenderer.model)) continue;

        auto& transform = getComponent<TransformComponent>(entityId);
        glm::mat4 model = transform.getModelMatrix();

        SceneTransformData transformData;
        transformData.mvp = viewProj * model;
        transformData.model = model;

        m_transformBuffer->updateStruct(transformData);
        renderer->bindConstantBuffer(m_transformBuffer.get(), 0);

        if (meshRenderer.model) {
            meshRenderer.model->draw(renderer);
        }

        if (meshRenderer.mesh) {
            if (meshRenderer.material) {
                if (meshRenderer.material->texture) {
                    renderer->bindTexture(0, meshRenderer.material->texture);
                }

                if (meshRenderer.material->normalMap) {
                    renderer->bindTexture(1, meshRenderer.material->normalMap);
                }
                else {
                    renderer->bindTexture(1, m_defaultNormalTexture.get());
                }

                if (meshRenderer.material->sampler) {
                    renderer->bindSampler(0,meshRenderer.material->sampler);
                    renderer->bindSampler(1, meshRenderer.material->sampler);
                }
            }
            meshRenderer.mesh->draw(renderer);
        }

        
    }
}

