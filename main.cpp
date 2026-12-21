#include "DxLib.h"
#include "SceneManager.h"

int main()
{
    SceneManager sceneManager;

    if (!sceneManager.Initialize())
    {
        sceneManager.Finalize();
        return -1;
    }
    sceneManager.Run();
    sceneManager.Finalize();

    return 0;
}
