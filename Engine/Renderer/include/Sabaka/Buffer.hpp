#pragma once
#include <Sabaka/ComPtr.hpp>

#include <cstdint>
#include <d3d11.h>

namespace Sabaka {

    class Buffer {
    public:
        template <class T>
        bool CreateVertex(ID3D11Device* device, const T* data, uint32_t count) {
            return Create(device, D3D11_BIND_VERTEX_BUFFER, data, count * sizeof(T), sizeof(T));
        }

        bool CreateIndex(ID3D11Device* device, const uint32_t* data, uint32_t count) {
            return Create(device, D3D11_BIND_INDEX_BUFFER, data, count * sizeof(uint32_t), sizeof(uint32_t));
        }

        void BindVertex(ID3D11DeviceContext* context, uint32_t slot = 0) const;
        void BindIndex(ID3D11DeviceContext* context) const;

        uint32_t Count() const { return m_count; }

    private:
        bool Create(ID3D11Device* device, UINT bindFlags, const void* data, uint32_t sizeBytes, uint32_t stride);

        ComPtr<ID3D11Buffer> m_buffer;
        uint32_t m_stride = 0;
        uint32_t m_count = 0;
    };

}