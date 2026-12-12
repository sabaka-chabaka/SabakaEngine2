#pragma once
#include <Sabaka/ComPtr.hpp>
#include <Sabaka/Log.hpp>

#include <cstdint>
#include <cstring>
#include <d3d11.h>

namespace Sabaka {

    template <class T>
    class ConstantBuffer {
        static_assert(sizeof(T) % 16 == 0, "Constant buffer size must be a multiple of 16 bytes");

    public:
        bool Create(ID3D11Device* device) {
            D3D11_BUFFER_DESC desc{};
            desc.ByteWidth = sizeof(T);
            desc.Usage = D3D11_USAGE_DYNAMIC;
            desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

            const HRESULT hr = device->CreateBuffer(&desc, nullptr, &m_buffer);
            if (FAILED(hr)) {
                spdlog::error("Constant buffer creation failed: {:#x}", static_cast<unsigned>(hr));
                return false;
            }
            return true;
        }

        void Update(ID3D11DeviceContext* context, const T& data) {
            D3D11_MAPPED_SUBRESOURCE mapped{};
            if (SUCCEEDED(context->Map(m_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
                std::memcpy(mapped.pData, &data, sizeof(T));
                context->Unmap(m_buffer.Get(), 0);
            }
        }

        void BindVS(ID3D11DeviceContext* context, uint32_t slot) const {
            ID3D11Buffer* buffer = m_buffer.Get();
            context->VSSetConstantBuffers(slot, 1, &buffer);
        }

        void BindPS(ID3D11DeviceContext* context, uint32_t slot) const {
            ID3D11Buffer* buffer = m_buffer.Get();
            context->PSSetConstantBuffers(slot, 1, &buffer);
        }

    private:
        ComPtr<ID3D11Buffer> m_buffer;
    };

}