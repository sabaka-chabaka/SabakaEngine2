#pragma once
#include <DirectXMath.h>
#include <cstdint>

namespace Sabaka {

    struct PerObjectData {
        DirectX::XMFLOAT4X4 worldViewProj;
    };

    struct MaterialData {
        uint32_t viewMode;
        uint32_t padding[3];
    };

}