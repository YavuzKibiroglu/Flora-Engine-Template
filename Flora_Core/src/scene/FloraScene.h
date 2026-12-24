#ifndef FLORASCENE_H
#define FLORASCENE_H

#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include <typeindex>

#include "FloraEntity.h"
#include "Components.h"
#include "../camera/FloraCamera.h"
#include "../PAL/RHI/FloraRenderer.h"
#include "../PAL/RHI/FloraShader.h"
#include "../PAL/RHI/FloraFramebuffer.h"
#include "FloraFrustum.hpp"

class FloraScene {

	friend class FloraPhysicsSystem;

public:
	FloraScene(FloraRenderer* renderer);
	~FloraScene() = default;

	FloraEntity createEntity(const std::string& name = "Entity");
	void destroyEntity(FloraEntity entity);

	void setCamera(std::shared_ptr<FloraCamera> camera) { m_camera = camera; }
	std::shared_ptr<FloraCamera> getCamera() const { return m_camera; }

	void renderSkybox(FloraRenderer* renderer, FloraShader* shader, FloraCubemap* cubemap, float aspectRatio);
	void render(FloraRenderer* renderer, FloraShader* shader, float aspectRatio);

	const std::string& getEntityName(uint32_t id) const;
	void setEntityName(uint32_t id, const std::string& name);

	FloraTexture2D* getShadowDepthTexture() const{
		return m_shadowFramebuffer ? m_shadowFramebuffer->getDepthTexture() : nullptr;
	}

	template<typename T,typename... Args>
	T& addComponent(uint32_t entityId, Args&&... args) {
		auto pool = getOrCreatePool<T>();
		auto [it, inserted] = pool->data.try_emplace(entityId, std::forward<Args>(args)...);
		return it->second;
	}

	template<typename T>
	bool hasComponent(uint32_t entityId) const {
		auto pool = getPool<T>();
		return pool && (pool->data.find(entityId) != pool->data.end());
	}

	template<typename T>
	T& getComponent(uint32_t entityId) {
		auto pool = getOrCreatePool<T>();
		return pool->data.at(entityId);
	}

	template<typename T>
	void removeComponent(uint32_t entityId) {
		auto pool = getPool<T>();
		if (pool) pool->removeEntity(entityId);
	}

private:
	struct IComponentPool {
		virtual ~IComponentPool() = default;
		virtual void removeEntity(uint32_t entityId) = 0;
	};

	template<typename T>
	struct ComponentPool : public IComponentPool {
		std::unordered_map<uint32_t, T> data;
		void removeEntity(uint32_t entityId) override {
			data.erase(entityId);
		}
	};

	template<typename T>
	std::shared_ptr<ComponentPool<T>> getOrCreatePool() {
		std::type_index type = std::type_index(typeid(T));
		if (m_pools.find(type) == m_pools.end()) {
			m_pools[type] = std::make_shared<ComponentPool<T>>();
		}

		return std::static_pointer_cast<ComponentPool<T>>(m_pools[type]);
	}

	template<typename T>
	std::shared_ptr<ComponentPool<T>> getPool() const {
		std::type_index type = std::type_index(typeid(T));
		auto it = m_pools.find(type);
		if (it != m_pools.end()) {
			return std::static_pointer_cast<ComponentPool<T>>(it->second);
		}

		return nullptr;
	}

	std::unordered_map<std::type_index, std::shared_ptr<IComponentPool>> m_pools;
	std::unordered_map<uint32_t, std::string> m_entityNames;
	uint32_t m_nexEntityId = 1;

	std::shared_ptr<FloraCamera> m_camera = nullptr;

	std::unique_ptr<FloraBuffer> m_transformBuffer;
	std::unique_ptr<FloraBuffer> m_lightBuffer;

	std::unique_ptr<FloraTexture2D> m_defaultNormalTexture;
	std::unique_ptr<FloraTexture2D> m_defaultMetallicTexture;
	std::unique_ptr<FloraTexture2D> m_defaultAOTexture;
	std::unique_ptr<FloraFramebuffer> m_shadowFramebuffer;

	std::unique_ptr<FloraSampler> m_shadowSampler;

	glm::vec2 m_shadowTexelSize = glm::vec2(0.0f);

	FloraFrustum m_frustum;
	FloraFrustum m_lightFrustum;

	std::shared_ptr<FloraMesh> m_skyboxCube;
	std::unique_ptr<FloraSampler> m_skyboxSampler;
};

template <typename T, typename... Args>
inline T& FloraEntity::addComponent(Args&&... args) {
	return m_scene->addComponent<T>(m_id, std::forward<Args>(args)...);
}

template<typename T>
inline T& FloraEntity::getComponent() {
	return m_scene->getComponent<T>(m_id);
}

template<typename T>
inline bool FloraEntity::hasComponent() const {
	return m_scene->hasComponent<T>(m_id);
}

template<typename T>
inline void FloraEntity::removeComponent() {
	m_scene->removeComponent<T>(m_id);
}

inline const std::string& FloraEntity::getName() const {
	return m_scene->getEntityName(m_id);
}

inline void FloraEntity::setName(const std::string& name) {
	m_scene->setEntityName(m_id, name);
}

#endif // !FLORASCENE_H

