#pragma once
#include <Sabaka/Camera.hpp>
#include <Sabaka/Input.hpp>

namespace Sabaka {

    struct FlyCameraController {
        float moveSpeed = 4.0f;
        float boostMultiplier = 4.0f;
        float lookSensitivity = 0.0025f;

        void Update(Camera& camera, const Input& input, float dt);
    };

}