#include "game.h"

int main(int argc, char* argv[])
{
    if (!engine_init()) 
    {
        printf("Error initializing engine: %s\n", SDL_GetError());
        return 1;
    }

    while (running) 
    {
        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            if (event.type == SDL_QUIT)
                running = false;

            // 씬에 따라 입력 처리 분기
            if (currentScene == SCENE_MENU)
                handleMenuInput(&event);
            else
                handleInput(&event);
        }

        // 씬에 따라 업데이트/렌더링 분기
        if (currentScene == SCENE_MENU) 
        {
            renderMenu();
        }
        else 
        {
            updateGame();
            renderGame();

            // 게임 종료 조건 감지
            if (!running || gameOver || gameWin)
            {
                cleanupGame();
                return 0;
            }
        }

        SDL_Delay(100);
    }

    cleanupGame();
    return 0;
}