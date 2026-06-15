#include "game.h"

bool initAudio()
{
    // water
    if (SDL_LoadWAV("water.wav", &wavSpec, &wavBuffer, &wavLength) == NULL) 
    {
        printf("WAV 파일 로드 실패: %s\n", SDL_GetError());
        return false;
    }
    audioDevice = SDL_OpenAudioDevice(NULL, 0, &wavSpec, NULL, 0);
    if (audioDevice == 0) 
    {
        printf("오디오 장치 열기 실패: %s\n", SDL_GetError());
        SDL_FreeWAV(wavBuffer); wavBuffer = NULL; return false;
    }
    SDL_PauseAudioDevice(audioDevice, 0);

    // levelup
    if (SDL_LoadWAV("levelup.wav", &levelUpSpec, &levelUpBuffer, &levelUpLength) == NULL)
    {
        printf("WAV 파일 로드 실패: %s\n", SDL_GetError());
        return false;
    }
    levelUpDevice = SDL_OpenAudioDevice(NULL, 0, &levelUpSpec, NULL, 0);
    if (levelUpDevice == 0) 
    {
        printf("오디오 장치 열기 실패: %s\n", SDL_GetError());
        SDL_FreeWAV(levelUpBuffer); levelUpBuffer = NULL; return false;
    }
    SDL_PauseAudioDevice(levelUpDevice, 0);

    // dead
    if (SDL_LoadWAV("dead.wav", &deadSpec, &deadBuffer, &deadLength) == NULL)
    {
        printf("WAV 파일 로드 실패: %s\n", SDL_GetError());
        return false;
    }
    deadDevice = SDL_OpenAudioDevice(NULL, 0, &deadSpec, NULL, 0);
    if (deadDevice == 0)
    {
        printf("오디오 장치 열기 실패: %s\n", SDL_GetError());
        SDL_FreeWAV(deadBuffer); deadBuffer = NULL; return false;
    }
    SDL_PauseAudioDevice(deadDevice, 0);

    return true;
}

// 물 소리 재생
void playWaterSound()
{
    if (audioDevice != 0 && wavBuffer != NULL)
    {
        SDL_ClearQueuedAudio(audioDevice);
        SDL_QueueAudio(audioDevice, wavBuffer, wavLength);
    }
}
// 레벨 업 소리 재생
void playLevelUpSound()
{
    if (levelUpDevice != 0 && levelUpBuffer != NULL)
    {
        SDL_ClearQueuedAudio(levelUpDevice);
        SDL_QueueAudio(levelUpDevice, levelUpBuffer, levelUpLength);
    }
}
//  죽는 소리 재생
void playDeadSound()
{
    if (deadDevice != 0 && deadBuffer != NULL) 
    {
        SDL_ClearQueuedAudio(deadDevice);
        SDL_QueueAudio(deadDevice, deadBuffer, deadLength);
    }
}