#include <Sabaka/Buffer.hpp>
#include <Sabaka/Log.hpp>

namespace Sabaka {

    bool Buffer::Create(ID3D11Device* device, UINT bindFlags, const void* data, uint32_t sizeBytes, uint32_t stride) {
        D3D11_BUFFER_DESC desc{};
        desc.ByteWidth = sizeBytes;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = bindFlags;

        D3D11_SUBRESOURCE_DATA init{};
        init.pSysMem = data;

        const HRESULT hr = device->CreateBuffer(&desc, &init, &m_buffer);
        if (FAILED(hr)) {
            spdlog::error("CreateBuffer failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        m_stride = stride;
        m_count = sizeBytes / stride;
        return true;
    }

    void Buffer::BindVertex(ID3D11DeviceContext* context, uint32_t slot) const {
        ID3D11Buffer* buffer = m_buffer.Get();
        const UINT offset = 0;
        context->IASetVertexBuffers(slot, 1, &buffer, &m_stride, &offset);
    }

    void Buffer::BindIndex(ID3D11DeviceContext* context) const {
        context->IASetIndexBuffer(m_buffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    }

}