#include <Sabaka/Log.hpp>
#include <Sabaka/Window.hpp>
#include <Sabaka/Timer.hpp>
#include <Sabaka/Device.hpp>
#include <Sabaka/Buffer.hpp>
#include <Sabaka/Shader.hpp>
#include <Sabaka/Vertex.hpp>

#include <filesystem>

int main() {
    Sabaka::InitLog();

    Sabaka::Window window;
    if (!window.Create(L"SabakaEngine 2", 1280, 720)) {
        return 1;
    }

    Sabaka::Device device;
    if (!device.Init(window.NativeHandle(), window.Width(), window.Height())) {
        return 1;
    }

    const std::filesystem::path shaderDir = SABAKA_SHADER_DIR;

    Sabaka::Shader shader;
    if (!shader.Load(device.GetDevice(), shaderDir / "Triangle.hlsl",
                     Sabaka::kVertexLayout, static_cast<uint32_t>(std::size(Sabaka::kVertexLayout)))) {
        return 1;
    }

    const Sabaka::Vertex vertices[] = {
        {{ 0.0f,  0.5f, 0.0f}, {1.0f, 0.0f, 0.0f, 1.0f}},
        {{ 0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f, 1.0f}},
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f, 1.0f}},
    };
    const uint32_t indices[] = {0, 1, 2};

    Sabaka::Buffer vertexBuffer;
    Sabaka::Buffer indexBuffer;
    if (!vertexBuffer.CreateVertex(device.GetDevice(), vertices, static_cast<uint32_t>(std::size(vertices))) ||
        !indexBuffer.CreateIndex(device.GetDevice(), indices, static_cast<uint32_t>(std::size(indices)))) {
        return 1;
    }

    Sabaka::Timer timer;
    float elapsed = 0.0f;
    int frames = 0;

    constexpr float clearColor[4] = {0.10f, 0.12f, 0.18f, 1.0f};

    while (window.PollEvents()) {
        const float dt = timer.Tick();

        if (window.ConsumeResize()) {
            device.Resize(window.Width(), window.Height());
        }

        device.BeginFrame(clearColor);

        ID3D11DeviceContext* context = device.GetContext();
        shader.Bind(context);
        vertexBuffer.BindVertex(context);
        indexBuffer.BindIndex(context);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->DrawIndexed(indexBuffer.Count(), 0, 0);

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