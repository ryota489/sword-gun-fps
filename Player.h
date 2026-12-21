#pragma once
#include "DxLib.h"

class Player
{
private:
    VECTOR position_;
    int playermodel_;

public:
    Player();
    ~Player();

    bool Initialize();
    void Update();
    void Draw();
    void Finalize();

    VECTOR GetPosition() const;
};