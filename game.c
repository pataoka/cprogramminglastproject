#include "game.h"
#include <stdlib.h>

// 점수 저장/불러오기
void saveBestScore(int score)
{
    FILE* f;
    fopen_s(&f, "bestscore.txt", "w");
    if (f) 
    { 
        fprintf(f, "%d", score); fclose(f); 
    }
}

int loadBestScore()
{
    FILE* f;
    int score = 0;
    fopen_s(&f, "bestscore.txt", "r");
    if (f) 
    {
        fscanf_s(f, "%d", &score); fclose(f);
    }
    return score;
}

int calcScore()
{
    int alive = 0;
    for (int i = 0; i < NUM; i++)
        if (fishTanks[i].isAlive) 
            alive++;
    return 
        alive * level * 10;
}

// 게임 초기화
void initGame()
{
    FishType types[NUM] = {
        NORMAL_FISH, FAST_FISH, BIG_FISH,
        SLOW_FISH,   SMALL_FISH, BABY_FISH
    };
    for (int i = 0; i < NUM; i++) 
    {
        fishTanks[i].fish = 10;
        fishTanks[i].water = 100;
        fishTanks[i].isAlive = 1;
        fishTanks[i].type = types[i];
    }
    level = 1;
    gameOver = false;
    gameWin = false;
    startTime = SDL_GetTicks();
    lastUpdateTime = startTime;

    sunEvent.active = false;
    sunEvent.nextEventTime = SDL_GetTicks() + 10000 + rand() % 20000;
}

// 게임 상태 업데이트
void updateGame()
{
    long currentTime = SDL_GetTicks();
    long elapsed = (currentTime - lastUpdateTime) / 1000;

    // 햇살 이벤트 업데이트
    if (!sunEvent.active && currentTime >= sunEvent.nextEventTime)
    {
        sunEvent.active = true;
        sunEvent.startTime = currentTime;
        sunEvent.nextEventTime = currentTime + 20000 + rand() % 20000;
    }
    if (sunEvent.active &&
        currentTime - sunEvent.startTime >= sunEvent.duration)
    {
        sunEvent.active = false;
    }
    float sunMultiplier = sunEvent.active ? 1.5f : 1.0f;

    if (elapsed > 0)
    {
        int aliveCount = 0;

        for (int i = 0; i < NUM; i++) 
        {
            if (fishTanks[i].isAlive == 1) 
            {

                float waterConsume = 1.0f;
                float growRate = 1.0f;
                switch (fishTanks[i].type) 
                {
                case NORMAL_FISH: waterConsume = 1.0f; growRate = 1.0f; break;
                case FAST_FISH:   waterConsume = 1.2f; growRate = 2.0f; break;
                case BIG_FISH:    waterConsume = 2.5f; growRate = 1.0f; break;
                case SLOW_FISH:   waterConsume = 0.8f; growRate = 0.5f; break;
                case SMALL_FISH:  waterConsume = 0.5f; growRate = 1.0f; break;
                case BABY_FISH:   waterConsume = 0.6f; growRate = 1.8f; break;
                }

                // 물 감소 (햇살 배율 적용)
                fishTanks[i].water -= (int)(level
                    * (fishTanks[i].fish / 20 + 1)
                    * elapsed
                    * waterConsume
                    * sunMultiplier);

                if (fishTanks[i].water < 0)
                {
                    fishTanks[i].water = 0;
                    fishTanks[i].isAlive = 0;
                    playDeadSound();
                }

                // 물 100 이상이면 성장률 x2
                if (fishTanks[i].water >= 100)
                    growRate *= 2.0f;

                if (fishTanks[i].water > 0)
                    fishTanks[i].fish += 
                    (int)(
                        (fishTanks[i].water / 100 + 1)
                        * elapsed
                        * growRate
                         );
                if (fishTanks[i].fish > 100) 
                    fishTanks[i].fish = 100;

                aliveCount++;
            }
        }

        if (aliveCount == 0) 
        { 
            gameOver = true; running = false; 
        }

        long totalElapsed = (currentTime - startTime) / 1000;
        if (totalElapsed / 20 > level - 1) 
        {
            level++;
            if (level > 5) 
            {
                level = 5; gameWin = true; running = false;
            }
            else 
            {
                playLevelUpSound();
            }
        }

        lastUpdateTime = currentTime;
    }
}

// 메뉴 입력 처리
void handleMenuInput(SDL_Event* e)
{
    if (e->type == SDL_KEYDOWN) 
    {
        switch (e->key.keysym.sym) 
        {
        case SDLK_UP:
        case SDLK_DOWN:
            menuSelection = (menuSelection == 0) ? 1 : 0;
            break;
        case SDLK_RETURN:
            if (menuSelection == 0) 
            {
                initGame();
                currentScene = SCENE_GAME;
            }
            else
            {
                running = false;
            }
            break;
        case SDLK_ESCAPE:
            running = false;
            break;
        }
    }
}

// 게임 입력 처리
void handleInput(SDL_Event* e)
{
    if (e->type == SDL_KEYDOWN) 
    {
        switch (e->key.keysym.sym) 
        {
        case SDLK_j:
            if (position > 0) 
                position--;
            break;

        case SDLK_l:
            if (position < NUM - 1) 
                position++;
            break;

        case SDLK_k:
            if (fishTanks[position].isAlive &&
                fishTanks[position].water < 100)
                fishTanks[position].water += 5;
            if (fishTanks[position].water > 100)
                fishTanks[position].water = 100;
            playWaterSound();
            break;

        case SDLK_ESCAPE:
            running = false;
            break;
        }
    }
}