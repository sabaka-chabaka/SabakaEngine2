#include <Sabaka/FlyCameraController.hpp>

#include <algorithm>
#include <cmath>

namespace Sabaka {

    void FlyCameraController::Update(Camera& camera, const Input& input, float dt) {
        camera.Rotate(input.MouseDeltaX() * lookSensitivity, -input.MouseDeltaY() * lookSensitivity);

        const float wheel = input.WheelDelta();
        if (wheel != 0.0f) {
            moveSpeed = std::clamp(moveSpeed * std::pow(1.2f, wheel), 0.1f, 100.0f);
        }

        float forward = 0.0f;
        float right = 0.0f;
        float up = 0.0f;

        if (input.IsKeyDown(Key::W)) forward += 1.0f;
        if (input.IsKeyDown(Key::S)) forward -= 1.0f;
        if (input.IsKeyDown(Key::D)) right += 1.0f;
        if (input.IsKeyDown(Key::A)) right -= 1.0f;
        if (input.IsKeyDown(Key::E)) up += 1.0f;
        if (input.IsKeyDown(Key::Q)) up -= 1.0f;

        const float length = std::sqrt(forward * forward + right * right + up * up);
        if (length == 0.0f) {
            return;
        }

        float speed = moveSpeed;
        if (input.IsKeyDown(Key::Shift)) {
            speed *= boostMultiplier;
        }

        const float scale = speed * dt / length;
        camera.Move(right * scale, up * scale, forward * scale);
    }

}