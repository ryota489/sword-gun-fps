#include "SceneManager.h"

bool SceneManager::Initialize()
{
    SetOutApplicationLogValidFlag(TRUE);

    FILE* fp = nullptr;

    fopen_s(&fp, "C:\\FBXTest\\debug.txt", "w");

    if (fp != nullptr)
    {
        fprintf(fp, "Player Initialize Called\n");
        fclose(fp);
    }

    ChangeWindowMode(TRUE);

    if (DxLib_Init() == -1)
    {
        return false;
    }

    printfDx("SCENE MANAGER INITIALIZE\n");

    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    printfDx("BEFORE PLAYER INITIALIZE\n");

    if (!player_.Initialize())
    {
        printfDx("PLAYER INITIALIZE FAILED\n");
        return false;
    }

    printfDx("PLAYER INITIALIZE SUCCESS\n");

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