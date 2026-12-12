#pragma once
#include <Sabaka/ComPtr.hpp>

#include <cstdint>
#include <d3d11.h>

namespace Sabaka {
    enum class FilterMode : uint8_t {
        Point,
        Bilinear,
        Trilinear,
        Anisotropic,
    };

    enum class AddressMode : uint8_t {
        Wrap,
        Mirror,
        Clamp,
        Border,
    };

    struct SamplerDesc {
        FilterMode filter = FilterMode::Trilinear;
        AddressMode address = AddressMode::Wrap;
        uint32_t maxAnisotropy = 16;
        float mipLodBias = 0.0f;
        float borderColor[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    };

    class Sampler {
    public:
        bool Create(ID3D11Device* device, const SamplerDesc& desc);
        void Bind(ID3D11DeviceContext* context, uint32_t slot) const;

    private:
        ComPtr<ID3D11SamplerState> m_state;
    };

    const char* ToString(FilterMode mode);
}