#include "SceneManager.h"

bool SceneManager::Initialize()
{
    SetOutApplicationLogValidFlag(TRUE);

    if (DxLib_Init() == -1)
    {
        return false;
    }

    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    if (!player_.Initialize())
    {
        return false;
    }

    return true;
}

void SceneManager::Update()
{
    player_.Update();

    camera_.Update(
        player_.GetPosition()
    );
}

void SceneManager::Draw()
{
    ClearDrawScreen();

    player_.Draw();

    ScreenFlip();
}

void SceneManager::Finalize()
{
    player_.Finalize();

    DxLib_End();
}

void SceneManager::Run()
{
    while (ProcessMessage() == 0)
    {
        if (CheckHitKey(KEY_INPUT_SPACE))
            break;

        Update();
        Draw();
    }
}