#include <Sabaka/Texture2D.hpp>
#include <Sabaka/Log.hpp>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_BMP
#include <stb_image.h>

#include <cstdio>
#include <memory>

namespace Sabaka {
    namespace {
        struct FileCloser {
            void operator()(FILE *file) const {
                if (file) {
                    std::fclose(file);
                }
            }
        };

        struct PixelsDeleter {
            void operator()(stbi_uc *pixels) const { stbi_image_free(pixels); }
        };
    }

    bool Texture2D::Load(ID3D11Device *device, ID3D11DeviceContext *context,
                         const std::filesystem::path &path, bool srgb) {
        FILE *rawFile = nullptr;
        if (_wfopen_s(&rawFile, path.c_str(), L"rb") != 0 || !rawFile) {
            spdlog::error("Cannot open texture file: {}", path.string());
            return false;
        }
        const std::unique_ptr<FILE, FileCloser> file(rawFile);

        int width = 0;
        int height = 0;
        int channels = 0;
        const std::unique_ptr<stbi_uc, PixelsDeleter> pixels(
            stbi_load_from_file(file.get(), &width, &height, &channels, 4));
        if (!pixels) {
            spdlog::error("Cannot decode texture {}: {}", path.string(), stbi_failure_reason());
            return false;
        }

        if (!Create(device, context, static_cast<uint32_t>(width), static_cast<uint32_t>(height), pixels.get(), srgb)) {
            return false;
        }

        spdlog::info("Texture loaded: {} ({}x{}, {} mips, {})",
                     path.filename().string(), m_width, m_height, m_mipLevels, srgb ? "sRGB" : "linear");
        return true;
    }

    bool Texture2D::Create(ID3D11Device *device, ID3D11DeviceContext *context,
                           uint32_t width, uint32_t height, const uint8_t *rgbaPixels, bool srgb) {
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = width;
        desc.Height = height;
        desc.MipLevels = 0;
        desc.ArraySize = 1;
        desc.Format = srgb ? DXGI_FORMAT_R8G8B8A8_UNORM_SRGB : DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;

        HRESULT hr = device->CreateTexture2D(&desc, nullptr, &m_texture);
        if (FAILED(hr)) {
            spdlog::error("CreateTexture2D failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        context->UpdateSubresource(m_texture.Get(), 0, nullptr, rgbaPixels, width * 4, 0);

        hr = device->CreateShaderResourceView(m_texture.Get(), nullptr, &m_srv);
        if (FAILED(hr)) {
            spdlog::error("CreateShaderResourceView failed: {:#x}", static_cast<unsigned>(hr));
            m_texture.Reset();
            return false;
        }

        context->GenerateMips(m_srv.Get());

        D3D11_TEXTURE2D_DESC created{};
        m_texture->GetDesc(&created);

        m_width = width;
        m_height = height;
        m_mipLevels = created.MipLevels;
        return true;
    }

    void Texture2D::Bind(ID3D11DeviceContext *context, uint32_t slot) const {
        ID3D11ShaderResourceView *srv = m_srv.Get();
        context->PSSetShaderResources(slot, 1, &srv);
    }
}
