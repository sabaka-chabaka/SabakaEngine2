#pragma once
#include <DirectXMath.h>

namespace Sabaka {

    class Camera {
    public:
        void SetPerspective(float fovYRadians, float aspect, float nearZ, float farZ);
        void SetAspect(float aspect) { m_aspect = aspect; }

        void LookAt(const DirectX::XMFLOAT3& eye, const DirectX::XMFLOAT3& target);
        void SetPosition(const DirectX::XMFLOAT3& position) { m_position = position; }
        void Rotate(float deltaYaw, float deltaPitch);
        void Move(float right, float up, float forward);

        DirectX::XMVECTOR Forward() const;
        DirectX::XMVECTOR Right() const;

        DirectX::XMMATRIX View() const;
        DirectX::XMMATRIX Projection() const;

    private:
        DirectX::XMFLOAT3 m_position{0.0f, 0.0f, -5.0f};
        float m_yaw = 0.0f;
        float m_pitch = 0.0f;

        float m_fovY = DirectX::XM_PIDIV4;
        float m_aspect = 1.0f;
        float m_nearZ = 0.1f;
        float m_farZ = 1000.0f;
    };

}