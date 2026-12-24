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
    glm::mat4 lightSpaceMatrix = glm::mat4(1.0f);
    glm::vec3 cameraPos = glm::vec3(0.0f);
    float specularStrength = 0.6f;
    int numPointLights = 0;
    int numSpotLights = 0;
    float shininess = 32.0f;
    float padding = 0.0f;
    glm::vec2 shadowTexelSize = glm::vec2(1.0f / 2048.0f); 
    glm::vec2 padding2 = glm::vec2(0.0f);                 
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

    // Default PBR fallbacks: G = roughness (~0.55), B = metallic (0.0); AO = white (1.0)
    uint8_t defaultMetallicPixel[4] = { 0, 140, 0, 255 };
    m_defaultMetallicTexture = renderer->createTexture2D(normDesc, defaultMetallicPixel);

    uint8_t defaultAOPixel[4] = { 255, 255, 255, 255 };
    m_defaultAOTexture = renderer->createTexture2D(normDesc, defaultAOPixel);


    FloraFramebufferDesc shadowDesc;
    shadowDesc.width = 2048;
    shadowDesc.height = 2048;
    shadowDesc.colorFormat = FloraFramebufferFormat::NONE;
    shadowDesc.depthFormat = FloraFramebufferFormat::DEPTH24_STENCIL8;
    m_shadowFramebuffer = renderer->createFramebuffer(shadowDesc);

    FloraSamplerDesc shadowSampDesc;
    shadowSampDesc.filter = FloraSamplerFilter::POINT;
    shadowSampDesc.addressU = FloraSamplerAddressMode::CLAMP_TO_BORDER;
    shadowSampDesc.addressV = FloraSamplerAddressMode::CLAMP_TO_BORDER;
    shadowSampDesc.addressW = FloraSamplerAddressMode::CLAMP_TO_BORDER;
    shadowSampDesc.useMipmaps = false;
    m_shadowSampler = renderer->createSampler(shadowSampDesc);

    FloraSamplerDesc skyboxSampDesc;
	skyboxSampDesc.filter = FloraSamplerFilter::LINEAR;
	skyboxSampDesc.addressU = FloraSamplerAddressMode::CLAMP_TO_EDGE;
	skyboxSampDesc.addressV = FloraSamplerAddressMode::CLAMP_TO_EDGE;
	skyboxSampDesc.addressW = FloraSamplerAddressMode::CLAMP_TO_EDGE;
	m_skyboxSampler = renderer->createSampler(skyboxSampDesc);


    m_shadowTexelSize = glm::vec2(1.0f / shadowDesc.width, 1.0f / shadowDesc.height);

	m_frustum = FloraFrustum();
	m_lightFrustum = FloraFrustum();
    
	m_skyboxCube = FloraMesh::createCube(renderer);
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

void FloraScene::renderSkybox(FloraRenderer* renderer, FloraShader* shader, FloraCubemap* cubemap,float aspectRatio)
{
    if (!renderer || !shader || !cubemap || !m_camera) return;

    renderer->changeDepthState(FloraDepthState::SKYBOX);
    renderer->changeCullMode(FloraCullMode::FRONT);

    renderer->bindShader(shader);

    renderer->bindCubemap(0, cubemap);
    renderer->bindSampler(0, m_skyboxSampler.get());

    glm::mat4 skyView = glm::mat4(glm::mat3(m_camera->getViewMatrix()));
    glm::mat4 skyViewProj = m_camera->getProjectionMatrix(aspectRatio) * skyView;
    SceneTransformData skyboxTransform;
	skyboxTransform.mvp = skyViewProj;

	m_transformBuffer->updateStruct(skyboxTransform);
	renderer->bindConstantBuffer(m_transformBuffer.get(), 0);
	m_skyboxCube->draw(renderer);

	renderer->changeDepthState(FloraDepthState::DEFAULT_OPAQUE);
	renderer->changeCullMode(FloraCullMode::BACK);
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

    glm::vec3 lightDir = glm::normalize(lightData.dirLight.direction);
    glm::vec3 lightPos = -lightDir * 20.0f;
    glm::mat4 lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 lightProj = glm::orthoRH_ZO(-15.0f, 15.0f, -15.0f, 15.0f, 1.0f, 50.0f);
    glm::mat4 lightSpaceMatrix = lightProj * lightView;

    lightData.cameraPos = m_camera->getPosition();
    lightData.specularStrength = 0.6f;
    lightData.shininess = 32.0f;

    m_lightBuffer->updateStruct(lightData);
    renderer->bindConstantBuffer(m_lightBuffer.get(), 1);
#pragma endregion

    auto meshPool = getPool<MeshRendererComponent>();
    if (!meshPool) return;

    renderer->bindTexture(5, nullptr);

    //Shadow pass
    renderer->bindFramebuffer(m_shadowFramebuffer.get());
    m_shadowFramebuffer->clear(0.0f, 0.0f, 0.0f, 1.0f, 1.0f);

	m_lightFrustum.calculateFrustum(lightSpaceMatrix);

    lightData.shadowTexelSize = m_shadowTexelSize;

    for (const auto& [entityId, meshRenderer] : meshPool->data) {
        if (!meshRenderer.isVisible || (!meshRenderer.mesh && !meshRenderer.model)) continue;


        auto& transform = getComponent<TransformComponent>(entityId);
        glm::mat4 model = transform.getModelMatrix();

        SceneTransformData shadowTransform;
        shadowTransform.mvp = lightSpaceMatrix * model;
        shadowTransform.model = model;

        // Shadow pass frustum culling
        const AABB& localAABB = meshRenderer.model ? meshRenderer.model->getLocalAABB() : meshRenderer.mesh->getLocalAABB();
        glm::vec3 localExtents = localAABB.getHalfExtents();
        glm::vec3 worldCenter = glm::vec3(model * glm::vec4(localAABB.getCenter(), 1.0f));
        glm::vec3 worldExtents =
            glm::abs(glm::vec3(model[0])) * localExtents.x +
            glm::abs(glm::vec3(model[1])) * localExtents.y +
            glm::abs(glm::vec3(model[2])) * localExtents.z;

        if (!m_lightFrustum.isVisibleInFrustum(worldCenter, worldExtents)) continue;

        m_transformBuffer->updateStruct(shadowTransform);
        renderer->bindConstantBuffer(m_transformBuffer.get(), 0);

        if (meshRenderer.model) meshRenderer.model->draw(renderer);
        else if (meshRenderer.mesh) meshRenderer.mesh->draw(renderer);

    }

    //Main camera pass
    renderer->bindFramebuffer(nullptr);

    lightData.lightSpaceMatrix = lightSpaceMatrix;
    m_lightBuffer->updateStruct(lightData);
    renderer->bindConstantBuffer(m_lightBuffer.get(), 1);

    renderer->bindTexture(5, m_shadowFramebuffer->getDepthTexture());
    renderer->bindSampler(5, m_shadowSampler.get());

    glm::mat4 view = m_camera->getViewMatrix();
    glm::mat4 proj = m_camera->getProjectionMatrix(aspectRatio);
    glm::mat4 viewProj = proj * view;
    m_frustum.calculateFrustum(viewProj);

    for (const auto& [entityId, meshRenderer] : meshPool->data) {
        if (!meshRenderer.isVisible || (!meshRenderer.mesh && !meshRenderer.model)) continue;

        auto& transform = getComponent<TransformComponent>(entityId);
        glm::mat4 model = transform.getModelMatrix();

        // Frustum culling (Arvo's transform -> direct center/extents test)
        const AABB& localAABB = meshRenderer.model ? meshRenderer.model->getLocalAABB() : meshRenderer.mesh->getLocalAABB();
        glm::vec3 localExtents = localAABB.getHalfExtents();
        glm::vec3 worldCenter = glm::vec3(model * glm::vec4(localAABB.getCenter(), 1.0f));
        glm::vec3 worldExtents =
            glm::abs(glm::vec3(model[0])) * localExtents.x +
            glm::abs(glm::vec3(model[1])) * localExtents.y +
            glm::abs(glm::vec3(model[2])) * localExtents.z;

        if (!m_frustum.isVisibleInFrustum(worldCenter, worldExtents)) continue;


        //draw
        SceneTransformData transformData;
        transformData.mvp = viewProj * model;
        transformData.model = model;

        m_transformBuffer->updateStruct(transformData);
        renderer->bindConstantBuffer(m_transformBuffer.get(), 0);

        if (meshRenderer.model) {
            meshRenderer.model->draw(renderer);
        }
        else if (meshRenderer.mesh) {
            if (meshRenderer.material) {
                if (meshRenderer.material->albedoMap) {
                    renderer->bindTexture(0, meshRenderer.material->albedoMap);
                }
                if (meshRenderer.material->normalMap) {
                    renderer->bindTexture(1, meshRenderer.material->normalMap);
                }
                else {
                    renderer->bindTexture(1, m_defaultNormalTexture.get());
                }
                if (meshRenderer.material->metallicMap) {
                    renderer->bindTexture(2, meshRenderer.material->metallicMap);
                }
                else {
                    renderer->bindTexture(2, m_defaultMetallicTexture.get());
                }
                if (meshRenderer.material->ambientOcclusionMap) {
                    renderer->bindTexture(4, meshRenderer.material->ambientOcclusionMap);
                }
                else {
                    renderer->bindTexture(4, m_defaultAOTexture.get());
                }

                if (meshRenderer.material->sampler) {
                    renderer->bindSampler(0, meshRenderer.material->sampler);
                    renderer->bindSampler(1, meshRenderer.material->sampler);
                    renderer->bindSampler(2, meshRenderer.material->sampler);
                    renderer->bindSampler(4, meshRenderer.material->sampler);
                }
            }
            meshRenderer.mesh->draw(renderer);
        }
    }

}

