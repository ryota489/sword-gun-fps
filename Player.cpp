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
    FILE* fp = nullptr;
    fopen_s(&fp, "C:\\FBXTest\\debug.txt", "w");

    if (fp == nullptr)
        return false;

    fprintf(fp, "1: Initialize開始\n");

    int fileHandle = FileRead_open("C:\\FBXTest\\Enemy.fbx");

    fprintf(fp, "File Handle = %d\n", fileHandle);

    if (fileHandle != -1)
    {
        FileRead_close(fileHandle);
    }

    playermodel_ = MV1LoadModel("C:\\FBXTest\\Enemy.fbx");

    fprintf(fp, "Model Handle = %d\n", playermodel_);

    fclose(fp);

    if (playermodel_ == -1)
        return false;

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