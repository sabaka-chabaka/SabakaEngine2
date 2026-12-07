#pragma once
#include <Sabaka/ComPtr.hpp>

#include <cstdint>
#include <d3d11.h>
#include <filesystem>

namespace Sabaka {

    class Shader {
    public:
        bool Load(ID3D11Device* device, const std::filesystem::path& path,
                  const D3D11_INPUT_ELEMENT_DESC* layout, uint32_t layoutCount);
        void Bind(ID3D11DeviceContext* context) const;

    private:
        ComPtr<ID3D11VertexShader> m_vs;
        ComPtr<ID3D11PixelShader> m_ps;
        ComPtr<ID3D11InputLayout> m_layout;
    };

}