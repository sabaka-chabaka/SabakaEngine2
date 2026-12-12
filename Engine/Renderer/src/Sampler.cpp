#include <Sabaka/Sampler.hpp>
#include <Sabaka/Log.hpp>

#include <algorithm>
#include <cstring>

namespace Sabaka {
    namespace{
        D3D11_FILTER ToD3DFilter(FilterMode mode) {
            switch (mode) {
                case FilterMode::Point:
                    return D3D11_FILTER_MIN_MAG_MIP_POINT;
                case FilterMode::Bilinear:
                    return D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                case FilterMode::Trilinear:
                    return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
                case FilterMode::Anisotropic:
                    return D3D11_FILTER_ANISOTROPIC;
            }
            return D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        }

        D3D11_TEXTURE_ADDRESS_MODE ToD3DAddress(AddressMode mode) {
            switch (mode) {
                case AddressMode::Wrap:
                    return D3D11_TEXTURE_ADDRESS_WRAP;
                case AddressMode::Mirror:
                    return D3D11_TEXTURE_ADDRESS_MIRROR;
                case AddressMode::Clamp:
                    return D3D11_TEXTURE_ADDRESS_CLAMP;
                case AddressMode::Border:
                    return D3D11_TEXTURE_ADDRESS_BORDER;
            }
            return D3D11_TEXTURE_ADDRESS_WRAP;
        }
    }

    bool Sampler::Create(ID3D11Device* device, const SamplerDesc& desc) {
        D3D11_SAMPLER_DESC d3d{};
        d3d.Filter = ToD3DFilter(desc.filter);
        d3d.AddressU = ToD3DAddress(desc.address);
        d3d.AddressV = ToD3DAddress(desc.address);
        d3d.AddressW = ToD3DAddress(desc.address);
        d3d.MipLODBias = desc.mipLodBias;
        d3d.MaxAnisotropy = desc.filter == FilterMode::Anisotropic ? std::clamp(desc.maxAnisotropy, 1u, 16u) : 1u;
        d3d.ComparisonFunc = D3D11_COMPARISON_NEVER;
        std::memcpy(d3d.BorderColor, desc.borderColor, sizeof(d3d.BorderColor));
        d3d.MinLOD = 0.0f;
        d3d.MaxLOD = D3D11_FLOAT32_MAX;

        const HRESULT hr = device->CreateSamplerState(&d3d, &m_state);
        if (FAILED(hr)) {
            spdlog::error("CreateSamplerState failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }
        return true;
    }

    void Sampler::Bind(ID3D11DeviceContext* context, uint32_t slot) const {
        ID3D11SamplerState* state = m_state.Get();
        context->PSSetSamplers(slot, 1, &state);
    }

    const char* ToString(FilterMode mode) {
        switch (mode) {
            case FilterMode::Point:
                return "Point";
            case FilterMode::Bilinear:
                return "Bilinear";
            case FilterMode::Trilinear:
                return "Trilinear";
            case FilterMode::Anisotropic:
                return "Anisotropic 16x";
        }
        return "Unknown";
    }
}
