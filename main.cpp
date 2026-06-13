#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <format>
#include <iostream>
#include <thread>

using namespace std;

string getTime() {
    while (true) {
        chrono::time_point<chrono::system_clock> now =
            chrono::system_clock::now();
        time_t time = chrono::system_clock::to_time_t(now);

        tm local;

#if defined(_WIN32)
        localtime_s(&local, &time);
#else
        localtime_r(&time, &local);
#endif

        return format("{:02d}:{:02d}:{:02d}", local.tm_hour, local.tm_min,
                      local.tm_sec);
    }
}

SDL_Texture *createFontTex(SDL_Renderer *renderer, TTF_Font *font,
                           const string &text, SDL_Color color) {
    SDL_Surface *surf =
        TTF_RenderText_Blended(font, text.c_str(), text.size(), color);

    if (!surf) {
        return nullptr;
    }

    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);

    SDL_DestroySurface(surf);

    return tex;
}

bool drawClockFont(SDL_Renderer *renderer) {}

bool drawColorChangeBtn(SDL_Renderer *renderer) {
    SDL_FRect btnRect = {10, 10, 150, 50};
    SDL_Color btnColor = {60, 60, 60, 255};
    if (!SDL_SetRenderDrawColor(renderer, btnColor.r, btnColor.g, btnColor.b,
                                btnColor.a)) {
        return false;
    }

    SDL_RenderFillRect(renderer, &btnRect);

    return true;
}

int main(int, char **) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed to initialize SDL Video: %s", SDL_GetError());
        return 1;
    }

    if (!TTF_Init()) {
        SDL_Log("Failed to initialize font engine: %s", SDL_GetError());
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("font.ttf", 64);
    if (!font) {
        SDL_Log("Failed to initialize font: %s", SDL_GetError());
        return 1;
    }

    SDL_Color fgColor = {0, 255, 0, 255};
    SDL_Color bgColor = {0, 0, 0, 255};

    int refreshDelayMs = 50;

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    int winWidth = 720, winHeight = 480;
    float texWidth = 0, texHeight = 0;

    if (!SDL_CreateWindowAndRenderer("Clock", 720, 480, 0, &window,
                                     &renderer)) {
        SDL_Log("Failed to create window and renderer in SDL: %s",
                SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Texture *tex = nullptr;
    while (running) {
        SDL_Event evt;
        while (SDL_PollEvent(&evt)) {
            if (evt.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // Clock Font Rendering START
        SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b,
                               bgColor.a);
        SDL_DestroyTexture(tex);
        SDL_RenderClear(renderer);
        tex = createFontTex(renderer, font, getTime(), fgColor);
        SDL_GetTextureSize(tex, &texWidth, &texHeight);
        SDL_FRect dstrect = {(winWidth - texWidth) / 2,
                             (winHeight - texHeight) / 2, texWidth, texHeight};
        SDL_RenderTexture(renderer, tex, nullptr, &dstrect);
        // Clock Font Rendering END

        if (!drawColorChangeBtn(renderer)) {
            SDL_Log("Failed to render color change button: %s", SDL_GetError());
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(refreshDelayMs);
    }

    SDL_DestroyTexture(tex);
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
