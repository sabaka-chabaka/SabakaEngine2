#include <Sabaka/Mesh.hpp>
#include <Sabaka/Vertex.hpp>

#include <cstdint>
#include <vector>

namespace Sabaka {
    namespace {
        struct Corner {
            float x, y, z;
        };

        void AddFace(std::vector<Vertex> &vertices, std::vector<uint32_t> &indices,
                     const Corner &topLeft, const Corner &topRight,
                     const Corner &bottomRight, const Corner &bottomLeft) {
            const auto base = static_cast<uint32_t>(vertices.size());

            vertices.push_back({{topLeft.x, topLeft.y, topLeft.z}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}});
            vertices.push_back({{topRight.x, topRight.y, topRight.z}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}});
            vertices.push_back({{bottomRight.x, bottomRight.y, bottomRight.z}, {1.0f, 1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}});
            vertices.push_back({{bottomLeft.x, bottomLeft.y, bottomLeft.z}, {1.0f, 1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}});

            indices.insert(indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
        }
    }

    Mesh Mesh::CreateCube(ID3D11Device *device) {
        constexpr float h = 0.5f;

        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;
        vertices.reserve(24);
        indices.reserve(36);

        AddFace(vertices, indices, {-h, h, -h}, {h, h, -h}, {h, -h, -h}, {-h, -h, -h});
        AddFace(vertices, indices, {h, h, h}, {-h, h, h}, {-h, -h, h}, {h, -h, h});
        AddFace(vertices, indices, {-h, h, h}, {-h, h, -h}, {-h, -h, -h}, {-h, -h, h});
        AddFace(vertices, indices, {h, h, -h}, {h, h, h}, {h, -h, h}, {h, -h, -h});
        AddFace(vertices, indices, {-h, h, h}, {h, h, h}, {h, h, -h}, {-h, h, -h});
        AddFace(vertices, indices, {-h, -h, -h}, {h, -h, -h}, {h, -h, h}, {-h, -h, h});

        Mesh mesh;
        mesh.m_vertices.CreateVertex(device, vertices.data(), static_cast<uint32_t>(vertices.size()));
        mesh.m_indices.CreateIndex(device, indices.data(), static_cast<uint32_t>(indices.size()));
        return mesh;
    }

    void Mesh::Draw(ID3D11DeviceContext *context) const {
        m_vertices.BindVertex(context);
        m_indices.BindIndex(context);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->DrawIndexed(m_indices.Count(), 0, 0);
    }
}