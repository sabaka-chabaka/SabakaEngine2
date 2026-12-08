#pragma once
#include <Sabaka/ComPtr.hpp>

#include <cstdint>
#include <d3d11.h>
#include <dxgi1_3.h>

namespace Sabaka {

    class Device {
    public:
        bool Init(void* windowHandle, uint32_t width, uint32_t height);
        void Resize(uint32_t width, uint32_t height);
        void BeginFrame(const float clearColor[4]);
        void Present(bool vsync);

        void SetWireframe(bool enabled) { m_wireframe = enabled; }
        bool IsWireframe() const { return m_wireframe; }

        ID3D11Device* GetDevice() const { return m_device.Get(); }
        ID3D11DeviceContext* GetContext() const { return m_context.Get(); }

        uint32_t Width() const { return m_width; }
        uint32_t Height() const { return m_height; }
        float AspectRatio() const {
            return m_height > 0 ? static_cast<float>(m_width) / static_cast<float>(m_height) : 1.0f;
        }

    private:
        bool CreateRenderTarget();
        bool CreateDepthBuffer();
        bool CreateRasterizerStates();

        ComPtr<ID3D11Device> m_device;
        ComPtr<ID3D11DeviceContext> m_context;
        ComPtr<IDXGISwapChain1> m_swapChain;
        ComPtr<ID3D11RenderTargetView> m_rtv;
        ComPtr<ID3D11Texture2D> m_depthTexture;
        ComPtr<ID3D11DepthStencilView> m_dsv;
        ComPtr<ID3D11RasterizerState> m_rasterSolid;
        ComPtr<ID3D11RasterizerState> m_rasterWireframe;

        uint32_t m_width = 0;
        uint32_t m_height = 0;
        bool m_wireframe = false;
    };

}