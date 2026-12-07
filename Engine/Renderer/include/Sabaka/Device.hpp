#pragma once
#include <cstdint>
#include <d3d11.h>
#include <dxgi1_3.h>
#include <Sabaka/ComPtr.hpp>

namespace Sabaka {
    class Device {
    public:
        bool Init(void* windowHandle, uint32_t width, uint32_t height);
        void Resize(uint32_t width, uint32_t height);
        void BeginFrame(const float clearColor[4]);
        void Present(bool vsync);

        ID3D11Device* GetDevice() const { return m_device.Get(); }
        ID3D11DeviceContext* GetContext() const { return m_context.Get(); }

    private:
        bool CreateRenderTarget();

        ComPtr<ID3D11Device> m_device;
        ComPtr<ID3D11DeviceContext> m_context;
        ComPtr<IDXGISwapChain1> m_swapChain;
        ComPtr<ID3D11RenderTargetView> m_rtv;

        uint32_t m_width = 0;
        uint32_t m_height = 0;
    };
}