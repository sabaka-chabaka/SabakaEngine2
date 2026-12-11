#include <Sabaka/Log.hpp>
#include <Sabaka/Window.hpp>
#include <Sabaka/Input.hpp>
#include <Sabaka/Timer.hpp>
#include <Sabaka/Device.hpp>
#include <Sabaka/Shader.hpp>
#include <Sabaka/Vertex.hpp>
#include <Sabaka/Mesh.hpp>
#include <Sabaka/Camera.hpp>
#include <Sabaka/FlyCameraController.hpp>
#include <Sabaka/ConstantBuffer.hpp>
#include <Sabaka/ConstantBuffers.hpp>
#include <Sabaka/Texture2D.hpp>
#include <Sabaka/ComPtr.hpp>

#include <DirectXMath.h>
#include <filesystem>

int main() {
    Sabaka::InitLog();

    Sabaka::Input input;

    Sabaka::Window window;
    if (!window.Create(L"SabakaEngine 2", 1280, 720)) {
        return 1;
    }
    window.AttachInput(&input);

    Sabaka::Device device;
    if (!device.Init(window.NativeHandle(), window.Width(), window.Height())) {
        return 1;
    }

    const std::filesystem::path shaderDir = SABAKA_SHADER_DIR;

    Sabaka::Shader shader;
    if (!shader.Load(device.GetDevice(), shaderDir / "Basic.hlsl",
                     Sabaka::kVertexLayout, static_cast<uint32_t>(std::size(Sabaka::kVertexLayout)))) {
        return 1;
    }

    Sabaka::ConstantBuffer<Sabaka::PerObjectData> perObject;
    if (!perObject.Create(device.GetDevice())) {
        return 1;
    }

    const std::filesystem::path textureDir = SABAKA_TEXTURE_DIR;

    Sabaka::Texture2D texture;
    if (!texture.Load(device.GetDevice(), device.GetContext(), textureDir / "test.png", false)) {
        return 1;
    }

    D3D11_SAMPLER_DESC samplerDesc{};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    Sabaka::ComPtr<ID3D11SamplerState> sampler;
    if (FAILED(device.GetDevice()->CreateSamplerState(&samplerDesc, &sampler))) {
        return 1;
    }

    const Sabaka::Mesh cube = Sabaka::Mesh::CreateCube(device.GetDevice());
    if (!cube.IsValid()) {
        return 1;
    }

    Sabaka::Camera camera;
    camera.SetPerspective(DirectX::XMConvertToRadians(60.0f), device.AspectRatio(), 0.1f, 100.0f);
    camera.LookAt({0.0f, 1.5f, -4.0f}, {0.0f, 0.0f, 0.0f});

    Sabaka::FlyCameraController cameraController;

    Sabaka::Timer timer;
    float elapsed = 0.0f;
    int frames = 0;
    float angle = 0.0f;

    constexpr float clearColor[4] = {0.10f, 0.12f, 0.18f, 1.0f};

    while (true) {
        input.NewFrame();
        if (!window.PollEvents()) {
            break;
        }

        const float dt = timer.Tick();

        if (window.ConsumeResize()) {
            device.Resize(window.Width(), window.Height());
            camera.SetAspect(device.AspectRatio());
        }

        if (input.WasMousePressed(Sabaka::MouseButton::Right) && window.IsCursorOverClient()) {
            window.SetCursorCaptured(true);
        }
        if (window.IsCursorCaptured() && !input.IsMouseDown(Sabaka::MouseButton::Right)) {
            window.SetCursorCaptured(false);
        }

        if (window.IsCursorCaptured()) {
            cameraController.Update(camera, input, dt);
        }

        if (input.WasKeyPressed(Sabaka::Key::F1)) {
            device.SetWireframe(!device.IsWireframe());
        }

        angle += dt;

        const DirectX::XMMATRIX world =
            DirectX::XMMatrixRotationY(angle) * DirectX::XMMatrixRotationX(angle * 0.5f);
        const DirectX::XMMATRIX worldViewProj = world * camera.View() * camera.Projection();

        Sabaka::PerObjectData data{};
        DirectX::XMStoreFloat4x4(&data.worldViewProj, worldViewProj);

        ID3D11DeviceContext* context = device.GetContext();
        perObject.Update(context, data);

        device.BeginFrame(clearColor);
        shader.Bind(context);
        perObject.BindVS(context, 0);
        texture.Bind(context, 0);
        ID3D11SamplerState* samplers[] = {sampler.Get()};
        context->PSSetSamplers(0, 1, samplers);
        cube.Draw(context);
        device.Present(true);

        elapsed += dt;
        ++frames;
        if (elapsed >= 1.0f) {
            spdlog::info("FPS: {}", frames);
            elapsed = 0.0f;
            frames = 0;
        }
    }

    spdlog::info("Shutting down");
    return 0;
}