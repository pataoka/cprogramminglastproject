#pragma once

#include <SDL.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>

#define NUM 6
#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600
#define FISHTANK_WIDTH  100
#define FISHTANK_HEIGHT 200

// 게임 씬 상태
typedef enum {
    SCENE_MENU = 0,
    SCENE_GAME = 1
} GameScene;

// 물고기 종류
typedef enum {
    NORMAL_FISH = 0,
    FAST_FISH = 1,
    BIG_FISH = 2,
    SLOW_FISH = 3,
    SMALL_FISH = 4,
    BABY_FISH = 5
} FishType;

// 어항 구조체
typedef struct {
    int fish;
    int water;
    int isAlive;
    FishType type;
} FishTank;

// 햇살 이벤트 구조체
typedef struct {
    bool active;           // 현재 발동 중인가
    long startTime;        // 이벤트 시작 시각
    long duration;         // 지속 시간 (ms)
    long nextEventTime;    // 다음 이벤트 발생 시각
} SunEvent;

// 전역 변수
extern FishTank  fishTanks[NUM];
extern int       level;
extern int       position;
extern bool      running;
extern bool      gameOver;
extern bool      gameWin;
extern long      startTime;
extern long      lastUpdateTime;
extern GameScene currentScene;
extern int       menuSelection;   // 0: Start, 1: Exit
extern int       bestScore;       // 최고기록 (살아남은 물고기 수 * 레벨)
extern SunEvent  sunEvent;

extern SDL_Window* window;
extern SDL_Renderer* renderer;
extern TTF_Font* font;

// 종류별 물고기 텍스처
extern SDL_Texture* fishTextures[NUM];   // 인덱스 = FishType
extern SDL_Texture* deadFishTexture;

extern SDL_AudioDeviceID audioDevice;
extern SDL_AudioSpec     wavSpec;
extern Uint8* wavBuffer;
extern Uint32            wavLength;

extern SDL_AudioDeviceID levelUpDevice;
extern SDL_AudioSpec     levelUpSpec;
extern Uint8* levelUpBuffer;
extern Uint32            levelUpLength;

extern SDL_AudioDeviceID deadDevice;
extern SDL_AudioSpec     deadSpec;
extern Uint8* deadBuffer;
extern Uint32            deadLength;

bool         engine_init();
void         initGame();
void         renderText(const char* text, int x, int y);
void         renderFishTanks();
void         updateGame();
void         renderGame();
void         renderMenu();
void         cleanupGame();
void         handleInput(SDL_Event* e);
void         handleMenuInput(SDL_Event* e);
SDL_Texture* loadTexture(const char* path);
const char* getFishTypeName(FishType type);

bool initAudio();
void playWaterSound();
void playLevelUpSound();
void playDeadSound();

void saveBestScore(int score);
int  loadBestScore();
int  calcScore();