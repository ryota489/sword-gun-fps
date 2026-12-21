#pragma once
#include "Player.h"
#include "Camera.h"

class SceneManager
{
private:
    Player player_;
    Camera camera_;

public:
    bool Initialize();
    void Update();
    void Draw();
    void Finalize();
    void Run();
};