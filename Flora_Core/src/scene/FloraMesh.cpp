#include "FloraMesh.h"

FloraMesh::FloraMesh(FloraRenderer* renderer, const void* vertexData, size_t vertexDataSize, const uint32_t* indexData, uint32_t indexCount, const FloraVertexLayout& layout)
	: m_layout(layout), m_indexCount(indexCount)
{
#pragma region Finding Max And Min For Local AABB
    m_localAABB.min = glm::vec3(std::numeric_limits<float>::max());
    m_localAABB.max = glm::vec3(std::numeric_limits<float>::lowest());

    uint32_t stride = m_layout.getStride();
	uint32_t positionOffset = 0;

    for (const auto& attribute : m_layout.getElements()) {
        if (attribute.name == "POSITION" && attribute.type == FloraVertexAttributeType::FLOAT3) {
			positionOffset = attribute.offset;
            break;
        }
    }

    if (vertexData && stride > 0 && vertexDataSize >= stride)
    {
        size_t vertexCount = vertexDataSize / stride;

        const uint8_t* bytes = static_cast<const uint8_t*>(vertexData);
        for (size_t i = 0; i < vertexCount;i++) {
            glm::vec3 pos;
            std::memcpy(&pos,bytes + i * stride + positionOffset,sizeof(glm::vec3));
			m_localAABB.expand(pos);
        }
    }
#pragma endregion


	m_vertexBuffer = renderer->createBuffer(FloraBufferType::VERTEX, vertexDataSize, vertexData,
		FloraBufferUsage::STATIC);

	m_indexBuffer = renderer->createBuffer(FloraBufferType::INDEX, indexCount * sizeof(uint32_t), indexData,
		FloraBufferUsage::STATIC);
}

void FloraMesh::draw(FloraRenderer* renderer) const
{
	renderer->bindVertexBuffer(m_vertexBuffer.get(), m_layout);
	renderer->bindIndexBuffer(m_indexBuffer.get());
	renderer->drawIndexed(m_indexCount);
}

std::shared_ptr<FloraMesh> FloraMesh::createCube(FloraRenderer* renderer)
{
    float cubeVertices[] = {
        //  Position (X,Y,Z)        Normal (X,Y,Z)          UV (U,V)   Tangent (X,Y,Z)
        // Front (+Z)
        -0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 0.0f,    1.0f,0.0f,0.0f,
         0.5f, -0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 0.0f,    1.0f,0.0f,0.0f,
         0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     1.0f, 1.0f,    1.0f,0.0f,0.0f,
        -0.5f,  0.5f,  0.5f,     0.0f,  0.0f,  1.0f,     0.0f, 1.0f,    1.0f,0.0f,0.0f,
        // Back (-Z)
         0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 0.0f,    -1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 0.0f,    -1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     1.0f, 1.0f,    -1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,     0.0f,  0.0f, -1.0f,     0.0f, 1.0f,    -1.0f, 0.0f, 0.0f,
         // Left (-X)
         -0.5f, -0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 0.0f,   0.0f, 0.0f, 1.0f,
         -0.5f, -0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 0.0f,   0.0f, 0.0f, 1.0f,
         -0.5f,  0.5f,  0.5f,    -1.0f,  0.0f,  0.0f,     1.0f, 1.0f,   0.0f, 0.0f, 1.0f,
         -0.5f,  0.5f, -0.5f,    -1.0f,  0.0f,  0.0f,     0.0f, 1.0f,   0.0f, 0.0f, 1.0f,
         // Right (+X)
          0.5f, -0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 0.0f,   0.0f, 0.0f, -1.0f,
          0.5f, -0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 0.0f,   0.0f, 0.0f, -1.0f,
          0.5f,  0.5f, -0.5f,     1.0f,  0.0f,  0.0f,     1.0f, 1.0f,   0.0f, 0.0f, -1.0f,
          0.5f,  0.5f,  0.5f,     1.0f,  0.0f,  0.0f,     0.0f, 1.0f,   0.0f, 0.0f, -1.0f,
          // Top (+Y)
          -0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 0.0f,  1.0f, 0.0f, 0.0f,
           0.5f,  0.5f,  0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 0.0f,  1.0f, 0.0f, 0.0f,
           0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     1.0f, 1.0f,  1.0f, 0.0f, 0.0f,
          -0.5f,  0.5f, -0.5f,     0.0f,  1.0f,  0.0f,     0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
          // Bottom (-Y)
          -0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 0.0f,  1.0f, 0.0f, 0.0f,
           0.5f, -0.5f, -0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 0.0f,  1.0f, 0.0f, 0.0f,
           0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     1.0f, 1.0f,  1.0f, 0.0f, 0.0f,
          -0.5f, -0.5f,  0.5f,     0.0f, -1.0f,  0.0f,     0.0f, 1.0f,  1.0f, 0.0f, 0.0f
    };

    uint32_t cubeIndices[] = {
         0,  1,  2,   0,  2,  3, // Front
         4,  5,  6,   4,  6,  7, // Back
         8,  9, 10,   8, 10, 11, // Left
        12, 13, 14,  12, 14, 15, // Right
        16, 17, 18,  16, 18, 19, // Top
        20, 21, 22,  20, 22, 23  // Bottom
    };

    FloraVertexLayout layout = {
        {"POSITION",FloraVertexAttributeType::FLOAT3},
        {"NORMAL",FloraVertexAttributeType::FLOAT3},
        {"TEXCOORD",FloraVertexAttributeType::FLOAT2},
        {"TANGENT", FloraVertexAttributeType::FLOAT3}
    };

    return std::make_shared<FloraMesh>(renderer, cubeVertices, sizeof(cubeVertices), cubeIndices, 36, layout);
}

std::shared_ptr<FloraMesh> FloraMesh::createPlane(FloraRenderer* renderer, float width, float depth, float uvTile)
{
    float hw = width * 0.5f;
    float hd = depth * 0.5f;

    float planeVertices[] = {
        // Position (X,Y,Z)      Normal (X,Y,Z)         UV (U,V)            Tangent (X,Y,Z)
        -hw, 0.0f,  hd,          0.0f, 1.0f, 0.0f,      0.0f,   0.0f,       1.0f, 0.0f, 0.0f,
         hw, 0.0f,  hd,          0.0f, 1.0f, 0.0f,      uvTile, 0.0f,       1.0f, 0.0f, 0.0f,
         hw, 0.0f, -hd,          0.0f, 1.0f, 0.0f,      uvTile, uvTile,     1.0f, 0.0f, 0.0f,
        -hw, 0.0f, -hd,          0.0f, 1.0f, 0.0f,      0.0f,   uvTile,     1.0f, 0.0f, 0.0f
    };

    uint32_t planeIndices[] = {
        0, 1, 2,
        0, 2, 3
    };

    FloraVertexLayout layout = {
        {"POSITION", FloraVertexAttributeType::FLOAT3},
        {"NORMAL",   FloraVertexAttributeType::FLOAT3},
        {"TEXCOORD", FloraVertexAttributeType::FLOAT2},
        {"TANGENT",  FloraVertexAttributeType::FLOAT3}
    };

    return std::make_shared<FloraMesh>(renderer, planeVertices, sizeof(planeVertices), planeIndices, 6, layout);
}
