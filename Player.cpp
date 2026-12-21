#include "Player.h"
#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>

Player::Player() : position_(VGet(100.0f, 0.0f, 200.0f)), playermodel_(-1)
{}

Player::~Player()
{
    Finalize();
}

bool Player::Initialize()
{

    printfDx("Player Initialize Called\n");

    char fullPath[MAX_PATH];

    GetFullPathNameA(
        "Asset/Playerkarimodel.fbx",
        MAX_PATH,
        fullPath,
        nullptr
    );

    printfDx("FullPath: %s\n", fullPath);
    printfDx("TEST: C FBX PATH\n");

    FILE* fp = nullptr;

    errno_t err = fopen_s(
        &fp,
        "C:\\FBXTest\\Playerkarimodel.fbx",
        "rb"
    );

    if (err == 0 && fp != nullptr)
    {
        printfDx("FILE FOUND\n");
        fclose(fp);
    }
    else
    {
        printfDx("FILE NOT FOUND\n");
    }

    playermodel_ = MV1LoadModel("C:\\FBXTest\\Playerkarimodel.fbx");

    printfDx("PlayerModel: %d\n", playermodel_);

    if (playermodel_ == -1)
    {
        return false;
    }
    printfDx("FBX LOAD SUCCESS\n");

    return true;
}

void Player::Update()
{
    if (CheckHitKey(KEY_INPUT_W))
        position_.z += 1;

    if (CheckHitKey(KEY_INPUT_S))
        position_.z -= 1;

    if (CheckHitKey(KEY_INPUT_A))
        position_.x -= 1;

    if (CheckHitKey(KEY_INPUT_D))
        position_.x += 1;
}

void Player::Draw()
{
    if (playermodel_ != -1)
    {
        MV1SetPosition(playermodel_, position_);
        MV1DrawModel(playermodel_);
    }
}

void Player::Finalize()
{
    if (playermodel_ != -1)
    {
        MV1DeleteModel(playermodel_);
        playermodel_ = -1;
    }
}

VECTOR Player::GetPosition() const
{
    return position_;
}