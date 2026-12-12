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
#include <Sabaka/Sampler.hpp>
#include <Sabaka/Paths.hpp>

#include <DirectXMath.h>
#include <filesystem>
#include <iterator>
#include <cmath>
#include <vector>

namespace {

    std::vector<uint8_t> GenerateRingPattern(uint32_t size) {
        std::vector<uint8_t> pixels(static_cast<size_t>(size) * size * 4);
        const float center = static_cast<float>(size) * 0.5f;

        for (uint32_t y = 0; y < size; ++y) {
            for (uint32_t x = 0; x < size; ++x) {
                const float dx = static_cast<float>(x) - center;
                const float dy = static_cast<float>(y) - center;
                const float distance = std::sqrt(dx * dx + dy * dy);
                const float value = 0.5f + 0.5f * std::sin(distance * 0.12f);
                const auto byte = static_cast<uint8_t>(value * 255.0f);

                const size_t index = (static_cast<size_t>(y) * size + x) * 4;
                pixels[index + 0] = byte;
                pixels[index + 1] = byte;
                pixels[index + 2] = byte;
                pixels[index + 3] = 255;
            }
        }
        return pixels;
    }

}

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

    const std::filesystem::path assetsDir = Sabaka::ExecutableDirectory() / "Assets";
    const std::filesystem::path shaderDir = assetsDir / "Shaders";
    const std::filesystem::path textureDir = assetsDir / "Textures";

    Sabaka::Shader shader;
    if (!shader.Load(device.GetDevice(), shaderDir / "Basic.hlsl",
                     Sabaka::kVertexLayout, static_cast<uint32_t>(std::size(Sabaka::kVertexLayout)))) {
        return 1;
    }

    Sabaka::ConstantBuffer<Sabaka::PerObjectData> perObject;
    if (!perObject.Create(device.GetDevice())) {
        return 1;
    }

    Sabaka::Texture2D texture;
    if (!texture.Load(device.GetDevice(), device.GetContext(), textureDir / "test.png", false)) {
        return 1;
    }

    Sabaka::Texture2D specularTexture;
    const std::filesystem::path specularPath = textureDir / "test_specular.png";
    if (std::filesystem::exists(specularPath)) {
        if (!specularTexture.Load(device.GetDevice(), device.GetContext(), specularPath, false)) {
            return 1;
        }
    } else {
        spdlog::warn("test_specular.png not found, using generated ring pattern");
        const std::vector<uint8_t> ring = GenerateRingPattern(256);
        if (!specularTexture.Create(device.GetDevice(), device.GetContext(), 256, 256, ring.data(), false)) {
            return 1;
        }
    }

    Sabaka::ConstantBuffer<Sabaka::MaterialData> material;
    if (!material.Create(device.GetDevice())) {
        return 1;
    }
    uint32_t viewMode = 2;
    constexpr const char* viewModeNames[] = {"Diffuse", "Specular", "Diffuse x Specular"};

    constexpr Sabaka::FilterMode filterModes[] = {
        Sabaka::FilterMode::Point,
        Sabaka::FilterMode::Bilinear,
        Sabaka::FilterMode::Trilinear,
        Sabaka::FilterMode::Anisotropic,
    };
    constexpr Sabaka::Key filterKeys[] = {
        Sabaka::Key::F2,
        Sabaka::Key::F3,
        Sabaka::Key::F4,
        Sabaka::Key::F5,
    };

    Sabaka::Sampler samplers[std::size(filterModes)];
    for (size_t i = 0; i < std::size(filterModes); ++i) {
        Sabaka::SamplerDesc samplerDesc;
        samplerDesc.filter = filterModes[i];
        if (!samplers[i].Create(device.GetDevice(), samplerDesc)) {
            return 1;
        }
    }
    size_t activeSampler = 2;

    const Sabaka::Mesh cube = Sabaka::Mesh::CreateCube(device.GetDevice());
    const Sabaka::Mesh floor = Sabaka::Mesh::CreatePlane(device.GetDevice(), 20.0f, 20.0f);
    if (!cube.IsValid() || !floor.IsValid()) {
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

    spdlog::info("Sampler: {}", Sabaka::ToString(filterModes[activeSampler]));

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

        if (input.WasKeyPressed(Sabaka::Key::F6)) {
            viewMode = (viewMode + 1) % 3;
            spdlog::info("View mode: {}", viewModeNames[viewMode]);
        }

        for (size_t i = 0; i < std::size(filterKeys); ++i) {
            if (input.WasKeyPressed(filterKeys[i])) {
                activeSampler = i;
                spdlog::info("Sampler: {}", Sabaka::ToString(filterModes[i]));
            }
        }

        angle += dt;

        const DirectX::XMMATRIX viewProjection = camera.View() * camera.Projection();
        ID3D11DeviceContext* context = device.GetContext();

        device.BeginFrame(clearColor);
        shader.Bind(context);
        perObject.BindVS(context, 0);

        Sabaka::MaterialData materialData{};
        materialData.viewMode = viewMode;
        material.Update(context, materialData);
        material.BindPS(context, 1);

        texture.Bind(context, 0);
        specularTexture.Bind(context, 1);
        samplers[activeSampler].Bind(context, 0);

        auto drawObject = [&](const Sabaka::Mesh& mesh, const DirectX::XMMATRIX& world) {
            Sabaka::PerObjectData data{};
            DirectX::XMStoreFloat4x4(&data.worldViewProj, world * viewProjection);
            perObject.Update(context, data);
            mesh.Draw(context);
        };

        drawObject(floor, DirectX::XMMatrixTranslation(0.0f, -1.2f, 0.0f));
        drawObject(cube, DirectX::XMMatrixRotationY(angle) * DirectX::XMMatrixRotationX(angle * 0.5f));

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