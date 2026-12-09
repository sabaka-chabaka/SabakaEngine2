#include <Sabaka/Camera.hpp>

#include <algorithm>
#include <cmath>

using namespace DirectX;

namespace Sabaka {

    namespace {

        const float kMaxPitch = XMConvertToRadians(89.0f);

    }

    void Camera::SetPerspective(float fovYRadians, float aspect, float nearZ, float farZ) {
        m_fovY = fovYRadians;
        m_aspect = aspect;
        m_nearZ = nearZ;
        m_farZ = farZ;
    }

    void Camera::LookAt(const XMFLOAT3& eye, const XMFLOAT3& target) {
        m_position = eye;

        const XMVECTOR direction = XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&target), XMLoadFloat3(&eye)));
        XMFLOAT3 d{};
        XMStoreFloat3(&d, direction);

        m_yaw = std::atan2(d.x, d.z);
        m_pitch = std::asin(std::clamp(d.y, -1.0f, 1.0f));
    }

    void Camera::Rotate(float deltaYaw, float deltaPitch) {
        m_yaw += deltaYaw;
        m_pitch = std::clamp(m_pitch + deltaPitch, -kMaxPitch, kMaxPitch);
    }

    void Camera::Move(float right, float up, float forward) {
        XMVECTOR position = XMLoadFloat3(&m_position);
        position = XMVectorAdd(position, XMVectorScale(Right(), right));
        position = XMVectorAdd(position, XMVectorScale(XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f), up));
        position = XMVectorAdd(position, XMVectorScale(Forward(), forward));
        XMStoreFloat3(&m_position, position);
    }

    XMVECTOR Camera::Forward() const {
        const float cosPitch = std::cos(m_pitch);
        return XMVectorSet(cosPitch * std::sin(m_yaw), std::sin(m_pitch), cosPitch * std::cos(m_yaw), 0.0f);
    }

    XMVECTOR Camera::Right() const {
        return XMVectorSet(std::cos(m_yaw), 0.0f, -std::sin(m_yaw), 0.0f);
    }

    XMMATRIX Camera::View() const {
        return XMMatrixLookToLH(XMLoadFloat3(&m_position), Forward(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    }

    XMMATRIX Camera::Projection() const {
        return XMMatrixPerspectiveFovLH(m_fovY, m_aspect, m_nearZ, m_farZ);
    }

}