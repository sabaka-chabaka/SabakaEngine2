#include <Sabaka/Device.hpp>
#include <Sabaka/Log.hpp>

namespace Sabaka {
    bool Device::Init(void *windowHandle, uint32_t width, uint32_t height) {
        UINT flags = 0;
#ifdef SABAKA_DEBUG
        flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

        constexpr D3D_FEATURE_LEVEL levels[] = {
            D3D_FEATURE_LEVEL_11_1,
            D3D_FEATURE_LEVEL_11_0,
        };
        D3D_FEATURE_LEVEL obtained{};

        HRESULT hr = D3D11CreateDevice(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
            levels, static_cast<UINT>(std::size(levels)), D3D11_SDK_VERSION,
            &m_device, &obtained, &m_context);

        if (FAILED(hr) && (flags & D3D11_CREATE_DEVICE_DEBUG)) {
            spdlog::warn("Debug layer unavailable, creating device without it");
            flags &= ~static_cast<UINT>(D3D11_CREATE_DEVICE_DEBUG);
            hr = D3D11CreateDevice(
                nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
                levels, static_cast<UINT>(std::size(levels)), D3D11_SDK_VERSION,
                &m_device, &obtained, &m_context);
        }

        if (FAILED(hr)) {
            spdlog::error("D3D11CreateDevice failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        spdlog::info("D3D11 device created, feature level {:#x}", static_cast<unsigned>(obtained));

#ifdef SABAKA_DEBUG
        ComPtr<ID3D11InfoQueue> infoQueue;
        if (SUCCEEDED(m_device.As(&infoQueue))) {
            infoQueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_CORRUPTION, TRUE);
            infoQueue->SetBreakOnSeverity(D3D11_MESSAGE_SEVERITY_ERROR, TRUE);
        }
#endif

        ComPtr<IDXGIDevice> dxgiDevice;
        ComPtr<IDXGIAdapter> adapter;
        ComPtr<IDXGIFactory2> factory;

        if (FAILED(m_device.As(&dxgiDevice)) ||
            FAILED(dxgiDevice->GetAdapter(&adapter)) ||
            FAILED(adapter->GetParent(IID_PPV_ARGS(&factory)))) {
            spdlog::error("Failed to obtain DXGI factory");
            return false;
            }

        DXGI_ADAPTER_DESC adapterDesc{};
        if (SUCCEEDED(adapter->GetDesc(&adapterDesc))) {
            spdlog::info("GPU: {}", std::string(adapterDesc.Description, adapterDesc.Description + wcslen(adapterDesc.Description)));
        }

        DXGI_SWAP_CHAIN_DESC1 desc{};
        desc.Width = width;
        desc.Height = height;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

        HWND hwnd = static_cast<HWND>(windowHandle);
        hr = factory->CreateSwapChainForHwnd(m_device.Get(), hwnd, &desc, nullptr, nullptr, &m_swapChain);
        if (FAILED(hr)) {
            spdlog::error("CreateSwapChainForHwnd failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);

        m_width = width;
        m_height = height;

        return CreateRenderTarget();
    }

    bool Device::CreateRenderTarget() {
        ComPtr<ID3D11Texture2D> backBuffer;
        HRESULT hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
        if (FAILED(hr)) {
            spdlog::error("GetBuffer failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        hr = m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, &m_rtv);
        if (FAILED(hr)) {
            spdlog::error("CreateRenderTargetView failed: {:#x}", static_cast<unsigned>(hr));
            return false;
        }

        return true;
    }

    void Device::Resize(uint32_t width, uint32_t height) {
        if (!m_swapChain || width == 0 || height == 0) {
            return;
        }

        m_context->OMSetRenderTargets(0, nullptr, nullptr);
        m_rtv.Reset();

        const HRESULT hr = m_swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);
        if (FAILED(hr)) {
            spdlog::error("ResizeBuffers failed: {:#x}", static_cast<unsigned>(hr));
            return;
        }

        m_width = width;
        m_height = height;
        CreateRenderTarget();
    }

    void Device::BeginFrame(const float clearColor[4]) {
        D3D11_VIEWPORT viewport{};
        viewport.Width = static_cast<float>(m_width);
        viewport.Height = static_cast<float>(m_height);
        viewport.MaxDepth = 1.0f;

        m_context->RSSetViewports(1, &viewport);
        m_context->OMSetRenderTargets(1, m_rtv.GetAddressOf(), nullptr);
        m_context->ClearRenderTargetView(m_rtv.Get(), clearColor);
    }

    void Device::Present(bool vsync) {
        m_swapChain->Present(vsync ? 1 : 0, 0);
    }
}