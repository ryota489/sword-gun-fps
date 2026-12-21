#pragma once
#include "DxLib.h"

class Camera
{
private:
    VECTOR position_;
    VECTOR target_;

public:
    Camera();

    void Update(VECTOR playerPos);
};