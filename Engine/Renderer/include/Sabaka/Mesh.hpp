#pragma once
#include <Sabaka/Buffer.hpp>

#include <d3d11.h>

namespace Sabaka {

    class Mesh {
    public:
        static Mesh CreateCube(ID3D11Device* device);
        static Mesh CreatePlane(ID3D11Device* device, float halfSize, float uvRepeat);

        bool IsValid() const { return m_indices.Count() > 0; }
        void Draw(ID3D11DeviceContext* context) const;

    private:
        Buffer m_vertices;
        Buffer m_indices;
    };

}