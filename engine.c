#include "game.h"
#include <stdlib.h>
#include <time.h>

// 전역 변수 정의
FishTank  fishTanks[NUM];
int       level = 1;
int       position = 0;
bool      running = true;
bool      gameOver = false;
bool      gameWin = false;
long      startTime = 0;
long      lastUpdateTime = 0;
GameScene currentScene = SCENE_MENU;
int       menuSelection = 0;
int       bestScore = 0;
SunEvent  sunEvent = { false, 0, 5000, 0 };

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
TTF_Font* font = NULL;
SDL_Texture* fishTextures[NUM];
SDL_Texture* deadFishTexture = NULL;

SDL_AudioDeviceID audioDevice = 0;
SDL_AudioSpec     wavSpec;
Uint8* wavBuffer = NULL;
Uint32            wavLength = 0;

SDL_AudioDeviceID levelUpDevice = 0;
SDL_AudioSpec     levelUpSpec;
Uint8* levelUpBuffer = NULL;
Uint32            levelUpLength = 0;

SDL_AudioDeviceID deadDevice = 0;
SDL_AudioSpec     deadSpec;
Uint8* deadBuffer = NULL;
Uint32            deadLength = 0;

// 텍스처 로드
SDL_Texture* loadTexture(const char* path)
{
    SDL_Surface* surface = SDL_LoadBMP(path);
    if (!surface) 
    {
        printf("이미지 로드 실패: %s\n", SDL_GetError());
        return NULL;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

// 엔진 초기화
bool engine_init()
{
    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
        return false;

    window = SDL_CreateWindow("Raising Fishes",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!window) 
        return false;

    if (TTF_Init() != 0) 
        return false;
    font = TTF_OpenFont("C:\\Windows\\Fonts\\arial.ttf", 20);
    if (!font) 
    {
        printf("폰트 로드 실패: %s\n", TTF_GetError());
        SDL_Quit(); return false;
    }

    // 종류별 물고기 이미지 로드
    const char* fishImagePaths[NUM] = 
    {
        "fish.bmp", "fast.bmp", "big.bmp",
        "slow.bmp", "small.bmp", "baby.bmp"
    };
    for (int i = 0; i < NUM; i++) 
    {
        fishTextures[i] = loadTexture(fishImagePaths[i]);
        if (!fishTextures[i]) { SDL_Quit(); return false; }
    }
    
	// 죽은 물고기 이미지 로드
    deadFishTexture = loadTexture("dead_fish.bmp");
    if (!deadFishTexture) 
    { 
        SDL_Quit(); 
        return false; 
    }

    if (!initAudio())
    { 
        SDL_Quit(); 
        return false;
    }

    bestScore = loadBestScore();
    sunEvent.nextEventTime = SDL_GetTicks() + 10000 + rand() % 20000;

    return true;
}

// 게임 종료 및 자원 해제
void cleanupGame()
{
    int currentScore = calcScore();
    if (currentScore > bestScore) 
    {
        bestScore = currentScore;
        saveBestScore(bestScore);
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    if (gameWin)
        renderText("You Win! All levels completed!", 200, 200);
    else if (gameOver)
        renderText("Game Over! All fish are dead!", 200, 200);
    else
        renderText("Game Over", 200, 200);

    char scoreText[64];
    sprintf_s(scoreText, sizeof(scoreText),
        "Score: %d  Best: %d", currentScore, bestScore);
    renderText(scoreText, 200, 240);

    SDL_RenderPresent(renderer);
    SDL_Delay(3000);

    for (int i = 0; i < NUM; i++)
        if (fishTextures[i]) 
            SDL_DestroyTexture(fishTextures[i]);

    if (deadFishTexture) 
        SDL_DestroyTexture(deadFishTexture);

    if (audioDevice != 0) 
        SDL_CloseAudioDevice(audioDevice);

    if (levelUpDevice != 0) 
        SDL_CloseAudioDevice(levelUpDevice);
    if (deadDevice != 0) 
        SDL_CloseAudioDevice(deadDevice);

    if (wavBuffer != NULL) 
        SDL_FreeWAV(wavBuffer);

    if (levelUpBuffer != NULL) 
        SDL_FreeWAV(levelUpBuffer);

    if (deadBuffer != NULL) 
        SDL_FreeWAV(deadBuffer);

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}