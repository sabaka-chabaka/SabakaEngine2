#include <Sabaka/Mesh.hpp>
#include <Sabaka/Vertex.hpp>

#include <iterator>

namespace Sabaka {

    Mesh Mesh::CreateCube(ID3D11Device* device) {
        constexpr float h = 0.5f;

        const Vertex vertices[] = {
            {{-h, -h, -h}, {1.0f, 0.0f, 0.0f, 1.0f}},
            {{-h,  h, -h}, {0.0f, 1.0f, 0.0f, 1.0f}},
            {{ h,  h, -h}, {0.0f, 0.0f, 1.0f, 1.0f}},
            {{ h, -h, -h}, {1.0f, 1.0f, 0.0f, 1.0f}},
            {{-h, -h,  h}, {0.0f, 1.0f, 1.0f, 1.0f}},
            {{-h,  h,  h}, {1.0f, 0.0f, 1.0f, 1.0f}},
            {{ h,  h,  h}, {1.0f, 1.0f, 1.0f, 1.0f}},
            {{ h, -h,  h}, {0.2f, 0.2f, 0.2f, 1.0f}},
        };

        const uint32_t indices[] = {
            0, 1, 2,  0, 2, 3,
            4, 6, 5,  4, 7, 6,
            4, 5, 1,  4, 1, 0,
            3, 2, 6,  3, 6, 7,
            1, 5, 6,  1, 6, 2,
            4, 0, 3,  4, 3, 7,
        };

        Mesh mesh;
        mesh.m_vertices.CreateVertex(device, vertices, static_cast<uint32_t>(std::size(vertices)));
        mesh.m_indices.CreateIndex(device, indices, static_cast<uint32_t>(std::size(indices)));
        return mesh;
    }

    void Mesh::Draw(ID3D11DeviceContext* context) const {
        m_vertices.BindVertex(context);
        m_indices.BindIndex(context);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->DrawIndexed(m_indices.Count(), 0, 0);
    }

}