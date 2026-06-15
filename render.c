#include "game.h"

// 텍스트 렌더링
void renderText(const char* text, int x, int y)
{
    SDL_Color    color = { 255, 255, 255 };
    SDL_Surface* surf = TTF_RenderText_Solid(font, text, color);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect     dest = { x, y, surf->w, surf->h };
    SDL_RenderCopy(renderer, tex, NULL, &dest);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

// 물고기 종류 이름
const char* getFishTypeName(FishType type)
{
    switch (type) {
    case NORMAL_FISH: return "Normal";
    case FAST_FISH:   return "Fast";
    case BIG_FISH:    return "Big";
    case SLOW_FISH:   return "Slow";
    case SMALL_FISH:  return "Small";
    case BABY_FISH:   return "Baby";
    }
}

// 어항 렌더링
void renderFishTanks()
{
    for (int i = 0; i < NUM; i++) 
    {
        int x = 50 + i * (FISHTANK_WIDTH + 10);

        SDL_Rect bowl = { x, 300, FISHTANK_WIDTH, FISHTANK_HEIGHT };
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderDrawRect(renderer, &bowl);

        int waterHeight = fishTanks[i].water * FISHTANK_HEIGHT / 100;
        SDL_Rect water = { x, 300 + FISHTANK_HEIGHT - waterHeight,
                            FISHTANK_WIDTH, waterHeight };

        if (fishTanks[i].isAlive && fishTanks[i].water <= 30)
            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
        else
            SDL_SetRenderDrawColor(renderer, 0, 128, 255, 255);
        SDL_RenderFillRect(renderer, &water);

        // 물고기 이미지
        if (fishTanks[i].isAlive) 
        {
            SDL_Rect fishRect = { x + 20,
                                  300 + FISHTANK_HEIGHT - waterHeight - 30,
                                  60, 30 };
            SDL_RenderCopy(renderer,
                fishTextures[fishTanks[i].type],
                NULL, &fishRect);
        }
        else {
            SDL_Rect deadRect = { x + 20,
                                  300 + FISHTANK_HEIGHT - 35,
                                  60, 30 };
            SDL_RenderCopy(renderer, deadFishTexture, NULL, &deadRect);
        }

        // 상태 텍스트
        char status[64];
        if (fishTanks[i].isAlive)
            sprintf_s(status, sizeof(status),
                "F:%d W:%d", fishTanks[i].fish, fishTanks[i].water);
        else
            sprintf_s(status, sizeof(status), "DEAD");
        renderText(status, x + 10, 520);

        // 종류 이름
        char typeText[32];
        sprintf_s(typeText, sizeof(typeText),
            "[%s]", getFishTypeName(fishTanks[i].type));
        renderText(typeText, x + 10, 540);

        // 물 부족 경고
        if (fishTanks[i].isAlive && fishTanks[i].water <= 30)
            renderText("!LOW!", x + 30, 560);

        // 커서
        if (i == position) 
        {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            SDL_RenderDrawRect(renderer, &bowl);
        }
    }
}

// 게임 화면 렌더링
void renderGame()
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    renderFishTanks();

    char levelText[64];
    sprintf_s(levelText, sizeof(levelText), "Level %d", level);
    renderText(levelText, 10, 10);

    // 햇살 이벤트 경고 배너
    if (sunEvent.active) 
    {
        SDL_SetRenderDrawColor(renderer, 255, 200, 0, 80);
        SDL_Rect sunOverlay = { 0, 0, SCREEN_WIDTH, 40 };
        SDL_RenderFillRect(renderer, &sunOverlay);
        renderText("!! STRONG SUNLIGHT - Water evaporating fast !!",
            120, 10);
    }

    SDL_RenderPresent(renderer);
}

// 메뉴 화면 렌더링
void renderMenu()
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    renderText("== Fish Raising Game ==", 260, 150);

    if (menuSelection == 0) 
    {
        renderText(">> Start Game", 300, 250);
        renderText("   Exit", 300, 290);
    }
    else 
    {
        renderText("   Start Game", 300, 250);
        renderText(">> Exit", 300, 290);
    }

    char scoreText[64];
    sprintf_s(scoreText, sizeof(scoreText), "Best Score: %d", bestScore);
    renderText("[ Best Record ]", 320, 380);
    renderText(scoreText, 320, 410);

    SDL_RenderPresent(renderer);
}