#include <Sabaka/Shader.hpp>
#include <Sabaka/Log.hpp>

#include <d3dcompiler.h>
#include <string_view>

namespace Sabaka {

namespace {

ComPtr<ID3DBlob> Compile(const std::filesystem::path& path, const char* entry, const char* target) {
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef SABAKA_DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    ComPtr<ID3DBlob> blob;
    ComPtr<ID3DBlob> errors;

    const HRESULT hr = D3DCompileFromFile(
        path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
        entry, target, flags, 0, &blob, &errors);

    if (FAILED(hr)) {
        if (errors) {
            const std::string_view message(
                static_cast<const char*>(errors->GetBufferPointer()), errors->GetBufferSize());
            spdlog::error("Shader compile error ({}):\n{}", entry, message);
        } else {
            spdlog::error("Cannot read shader file {}: {:#x}", path.string(), static_cast<unsigned>(hr));
        }
        return nullptr;
    }

    return blob;
}

}

bool Shader::Load(ID3D11Device* device, const std::filesystem::path& path,
                  const D3D11_INPUT_ELEMENT_DESC* layout, uint32_t layoutCount) {
    const ComPtr<ID3DBlob> vsBlob = Compile(path, "VSMain", "vs_5_0");
    const ComPtr<ID3DBlob> psBlob = Compile(path, "PSMain", "ps_5_0");
    if (!vsBlob || !psBlob) {
        return false;
    }

    HRESULT hr = device->CreateVertexShader(
        vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &m_vs);
    if (FAILED(hr)) {
        spdlog::error("CreateVertexShader failed: {:#x}", static_cast<unsigned>(hr));
        return false;
    }

    hr = device->CreatePixelShader(
        psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &m_ps);
    if (FAILED(hr)) {
        spdlog::error("CreatePixelShader failed: {:#x}", static_cast<unsigned>(hr));
        return false;
    }

    hr = device->CreateInputLayout(
        layout, layoutCount, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &m_layout);
    if (FAILED(hr)) {
        spdlog::error("CreateInputLayout failed: {:#x}", static_cast<unsigned>(hr));
        return false;
    }

    spdlog::info("Shader loaded: {}", path.filename().string());
    return true;
}

void Shader::Bind(ID3D11DeviceContext* context) const {
    context->IASetInputLayout(m_layout.Get());
    context->VSSetShader(m_vs.Get(), nullptr, 0);
    context->PSSetShader(m_ps.Get(), nullptr, 0);
}

}