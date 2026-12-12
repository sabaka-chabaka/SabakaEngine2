#pragma once
#include <Sabaka/ComPtr.hpp>

#include <cstdint>
#include <d3d11.h>
#include <filesystem>

namespace Sabaka {
    class Texture2D {
    public:
        bool Load(ID3D11Device* device, ID3D11DeviceContext* context,
            const std::filesystem::path& path, bool srgb);

        bool Create(ID3D11Device* device, ID3D11DeviceContext* context,
                    uint32_t width, uint32_t height, const uint8_t* rgbaPixels, bool srgb);

        void Bind(ID3D11DeviceContext* context, uint32_t slot) const;

        bool IsValid() const { return m_srv != nullptr; }
        uint32_t Width() const { return m_width; }
        uint32_t Height() const { return m_height; }
        uint32_t MipLevels() const { return m_mipLevels; }
        ID3D11ShaderResourceView* GetSRV() const { return m_srv.Get(); }

    private:
        ComPtr<ID3D11Texture2D> m_texture;
        ComPtr<ID3D11ShaderResourceView> m_srv;
        uint32_t m_width = 0;
        uint32_t m_height = 0;
        uint32_t m_mipLevels = 0;
    };
}