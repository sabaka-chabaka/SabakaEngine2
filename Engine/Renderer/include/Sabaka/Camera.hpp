#pragma once
#include <DirectXMath.h>

namespace Sabaka {

    class Camera {
    public:
        void SetPerspective(float fovYRadians, float aspect, float nearZ, float farZ);
        void SetAspect(float aspect) { m_aspect = aspect; }
        void LookAt(const DirectX::XMFLOAT3& eye, const DirectX::XMFLOAT3& target);

        DirectX::XMMATRIX View() const;
        DirectX::XMMATRIX Projection() const;

    private:
        DirectX::XMFLOAT3 m_eye{0.0f, 0.0f, -5.0f};
        DirectX::XMFLOAT3 m_target{0.0f, 0.0f, 0.0f};

        float m_fovY = DirectX::XM_PIDIV4;
        float m_aspect = 1.0f;
        float m_nearZ = 0.1f;
        float m_farZ = 1000.0f;
    };

}