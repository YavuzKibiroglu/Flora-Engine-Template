#ifndef FLORAMESH_H
#define FLORAMESH_H

#include <memory>
#include <vector>
#include "../PAL/RHI/FloraRenderer.h"
#include "../PAL/RHI/FloraBuffer.h"
#include "../PAL/RHI/FloraVertexLayout.h"
#include "../physics/FloraGeometry.h"

class FloraMesh {
public:
	FloraMesh(FloraRenderer* renderer,
		const void* vertexData, size_t vertexDataSize,
		const uint32_t* indexData, uint32_t indexCount,
		const FloraVertexLayout& layout);

	~FloraMesh() = default;

	void draw(FloraRenderer* renderer) const;

	uint32_t getIndexCount() const { return m_indexCount; }

	const AABB& getLocalAABB() const { return m_localAABB; }

	const FloraVertexLayout& getLayout() const { return m_layout;}

	static std::shared_ptr<FloraMesh> createCube(FloraRenderer* renderer);

	static std::shared_ptr<FloraMesh> createPlane(FloraRenderer* renderer, float width = 20.0f, float depth = 20.0f, float uvTile = 10.0f);

private:
	std::unique_ptr<FloraBuffer> m_vertexBuffer;
	std::unique_ptr<FloraBuffer> m_indexBuffer;
	FloraVertexLayout m_layout;
	uint32_t m_indexCount = 0;
	AABB m_localAABB;
};

#endif // !FLORAMESH_H

