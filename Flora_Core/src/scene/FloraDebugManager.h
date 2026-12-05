#ifndef FLORA_DEBUG_MANAGER_H
#define FLORA_DEBUG_MANAGER_H

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include "../memory/LinearArena.h"
#include "../PAL/RHI/FloraRenderer.h"
#include "../PAL/RHI/FloraShader.h"

constexpr size_t MAX_VERTICES = 20000;

struct DebugVertex {
	glm::vec3 position;
	glm::vec3 color;
};

class FloraDebugManager {
public:

	FloraDebugManager(FloraLinearArena& arena, FloraRenderer* renderer, FloraShader* debugShader)
		: frameArena(&arena) {
		init(renderer, debugShader);
	}

	void init(FloraRenderer* renderer, FloraShader* debugShader) {
		m_renderer = renderer;
		m_debugShader = debugShader;
		m_vertexBuffer = renderer->createBuffer(FloraBufferType::VERTEX, MAX_VERTICES * sizeof(DebugVertex), nullptr, FloraBufferUsage::DYNAMIC);
		m_constantBuffer = renderer->createBuffer(FloraBufferType::CONSTANT,sizeof(glm::mat4), nullptr, FloraBufferUsage::DYNAMIC);

		m_debugShader->bindUniformBlock("type_TransformBuffer", 0);

		m_depthVertices = nullptr;
		m_overlayVertices = nullptr;
	}

	void addLine(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color, float thickness = 1.0f, bool depthEnabled = true)
	{

		if (depthEnabled) {
			if (!m_depthVertices) {
				m_depthVertices = frameArena->pushArray<DebugVertex>(MAX_VERTICES / 2);
			}
			if (!m_depthVertices || m_depthVertexCount + 2 > MAX_VERTICES / 2) return;
			m_depthVertices[m_depthVertexCount++] = { start, color };
			m_depthVertices[m_depthVertexCount++] = { end, color };
		}
		else {
			if (!m_overlayVertices) {
				m_overlayVertices = frameArena->pushArray<DebugVertex>(MAX_VERTICES / 2);
			}
			if (!m_overlayVertices || m_overlayVertexCount + 2 > MAX_VERTICES / 2) return;
			m_overlayVertices[m_overlayVertexCount++] = { start, color };
			m_overlayVertices[m_overlayVertexCount++] = { end, color };
		}
	}

	void addCross(const glm::vec3& position, const glm::vec3& color, float size = 1.0f, bool depthEnabled = true) {
		addLine(position - glm::vec3(size, 0.0f, 0.0f), position + glm::vec3(size, 0.0f, 0.0f), color, 1.0f, depthEnabled);
		addLine(position - glm::vec3(0.0f, size, 0.0f), position + glm::vec3(0.0f, size, 0.0f), color, 1.0f, depthEnabled);
		addLine(position - glm::vec3(0.0f, 0.0f, size), position + glm::vec3(0.0f, 0.0f, size), color, 1.0f, depthEnabled);
	}

	void addTriangle(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& color, bool depthEnabled = true) {
		addLine(v0, v1, color, 1.0f, depthEnabled);
		addLine(v1, v2, color, 1.0f, depthEnabled);
		addLine(v2, v0, color, 1.0f, depthEnabled);
	}


	void addAABB(const glm::vec3& min, const glm::vec3& max, const glm::vec3& color, bool depthEnabled = true) {
		addLine(min, glm::vec3(max.x, min.y, min.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(max.x, min.y, min.z), glm::vec3(max.x, max.y, min.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(max.x, max.y, min.z), glm::vec3(min.x, max.y, min.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(min.x, max.y, min.z), min, color, 1.0f, depthEnabled);

		addLine(max, glm::vec3(min.x, max.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(min.x, max.y, max.z), glm::vec3(min.x, min.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(min.x, min.y, max.z), glm::vec3(max.x, min.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(max.x, min.y, max.z), max, color, 1.0f, depthEnabled);

		addLine(glm::vec3(min.x, min.y, min.z), glm::vec3(min.x, min.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(max.x, min.y, min.z), glm::vec3(max.x, min.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(max.x, max.y, min.z), glm::vec3(max.x, max.y, max.z), color, 1.0f, depthEnabled);
		addLine(glm::vec3(min.x, max.y, min.z), glm::vec3(min.x, max.y, max.z), color, 1.0f, depthEnabled);
	}

	void addCircle(const glm::vec3& position,
		const glm::vec3 planeNormal,
		float radius,
		const glm::vec3& color,
		uint16_t segments = 16,
		bool depthEnabled = true) {

		glm::vec3 n = glm::normalize(planeNormal);

		glm::vec3 up = (abs(n.y) < 0.99f) ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(1.0f, 0.0f, 0.0f);
		glm::vec3 tangent = glm::normalize(glm::cross(up, n));
		glm::vec3 bitangent = glm::cross(n, tangent);

		for (int i = 0; i < segments; i++)
		{
			float theta0 = static_cast<float>(i) / segments * 2.0f * glm::pi<float>();
			float theta1 = static_cast<float>(i + 1) / segments * 2.0f * glm::pi<float>();

			glm::vec3 p0 = position + radius * (tangent * cos(theta0) + bitangent * sin(theta0));
			glm::vec3 p1 = position + radius * (tangent * cos(theta1) + bitangent * sin(theta1));

			addLine(p0, p1, color, 1.0f, depthEnabled);
		}

	}

	void addSphere(const glm::vec3& position, float radius, const glm::vec3& color, bool depthEnabled = true)
	{
		addCircle(position, glm::vec3(1.0f, 0.0f, 0.0f), radius, color, 16, depthEnabled);
		addCircle(position, glm::vec3(0.0f, 1.0f, 0.0f), radius, color, 16, depthEnabled);
		addCircle(position, glm::vec3(0.0f, 0.0f, 1.0f), radius, color, 16, depthEnabled);
	}

	void addFrustum(const glm::mat4& viewProj, const glm::vec3& color, bool depthEnabled = true) {
		glm::mat4 invViewProj = glm::inverse(viewProj);

		// NDC corners for perspectiveRH_ZO (near z = 0, far z = 1)
		static constexpr glm::vec3 ndcCorners[8] = {
			{ -1.0f, -1.0f, 0.0f }, {  1.0f, -1.0f, 0.0f },
			{  1.0f,  1.0f, 0.0f }, { -1.0f,  1.0f, 0.0f },
			{ -1.0f, -1.0f, 1.0f }, {  1.0f, -1.0f, 1.0f },
			{  1.0f,  1.0f, 1.0f }, { -1.0f,  1.0f, 1.0f }
		};

		glm::vec3 worldCorners[8];
		for (int i = 0; i < 8; ++i) {
			glm::vec4 worldPos = invViewProj * glm::vec4(ndcCorners[i], 1.0f);
			worldCorners[i] = glm::vec3(worldPos) / worldPos.w;
		}

		// Near plane edges
		addLine(worldCorners[0], worldCorners[1], color, 1.0f, depthEnabled);
		addLine(worldCorners[1], worldCorners[2], color, 1.0f, depthEnabled);
		addLine(worldCorners[2], worldCorners[3], color, 1.0f, depthEnabled);
		addLine(worldCorners[3], worldCorners[0], color, 1.0f, depthEnabled);

		// Far plane edges
		addLine(worldCorners[4], worldCorners[5], color, 1.0f, depthEnabled);
		addLine(worldCorners[5], worldCorners[6], color, 1.0f, depthEnabled);
		addLine(worldCorners[6], worldCorners[7], color, 1.0f, depthEnabled);
		addLine(worldCorners[7], worldCorners[4], color, 1.0f, depthEnabled);

		// Connecting side edges (near -> far)
		addLine(worldCorners[0], worldCorners[4], color, 1.0f, depthEnabled);
		addLine(worldCorners[1], worldCorners[5], color, 1.0f, depthEnabled);
		addLine(worldCorners[2], worldCorners[6], color, 1.0f, depthEnabled);
		addLine(worldCorners[3], worldCorners[7], color, 1.0f, depthEnabled);
	}




	void Flush(const glm::mat4& viewProj) {
		if (m_depthVertexCount == 0 && m_overlayVertexCount == 0) {
			return;
		}

		m_constantBuffer->updateSubData(&viewProj, sizeof(glm::mat4), 0);
		m_renderer->bindConstantBuffer(m_constantBuffer.get(), 0);
		m_debugShader->bind();


		m_renderer->setPrimitiveTopology(FloraPrimitiveTopology::LINE_LIST);

		if (m_depthVertexCount > 0) {
			m_vertexBuffer->updateSubData(m_depthVertices, m_depthVertexCount * sizeof(DebugVertex), 0);
			m_renderer->bindVertexBuffer(m_vertexBuffer.get(),m_layout,0);
			m_renderer->draw(m_depthVertexCount, 0);
		}


		m_renderer->setPrimitiveTopology(FloraPrimitiveTopology::TRIANGLE_LIST);
		m_depthVertices = nullptr;
		m_overlayVertices = nullptr;
		m_depthVertexCount = 0;
		m_overlayVertexCount = 0;

	}


private:
	FloraLinearArena *frameArena;

	DebugVertex* m_depthVertices;
	DebugVertex* m_overlayVertices;
	uint32_t m_depthVertexCount = 0;
	uint32_t m_overlayVertexCount = 0;

	std::unique_ptr<FloraBuffer> m_vertexBuffer;
	std::unique_ptr<FloraBuffer> m_constantBuffer;

	FloraShader* m_debugShader;
	FloraRenderer* m_renderer;

	FloraVertexLayout m_layout = {
		{ "POSITION",FloraVertexAttributeType::FLOAT3,false },
		{ "COLOR",FloraVertexAttributeType::FLOAT3,false }
	};

};


#endif // !FLORA_DEBUG_MANAGER_H

