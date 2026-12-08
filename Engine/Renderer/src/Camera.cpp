#include <Sabaka/Camera.hpp>

using namespace DirectX;

namespace Sabaka {

    void Camera::SetPerspective(float fovYRadians, float aspect, float nearZ, float farZ) {
        m_fovY = fovYRadians;
        m_aspect = aspect;
        m_nearZ = nearZ;
        m_farZ = farZ;
    }

    void Camera::LookAt(const XMFLOAT3& eye, const XMFLOAT3& target) {
        m_eye = eye;
        m_target = target;
    }

    XMMATRIX Camera::View() const {
        return XMMatrixLookAtLH(XMLoadFloat3(&m_eye), XMLoadFloat3(&m_target), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    }

    XMMATRIX Camera::Projection() const {
        return XMMatrixPerspectiveFovLH(m_fovY, m_aspect, m_nearZ, m_farZ);
    }

}