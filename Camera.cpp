#include "Camera.h"

Camera::Camera()
{
    position_ = VGet(0, 200, -500);
    target_ = VGet(0, 0, 0);
}

void Camera::Update(VECTOR playerPos)
{
    position_ = VAdd(playerPos, VGet(0, 80, 0));

    target_ = VAdd(position_, VGet(0, 0, 100));

    SetCameraPositionAndTarget_UpVecY(position_, target_);
}