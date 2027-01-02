#include "SDL3/SDL.h"
#include "SDL3/SDL_video.h"
#include <rH.h>
#include <stdbool.h>
#include <stdio.h>

int window_w = 800;
int window_h = 600;
char *window_title = "ripples";
SDL_Window *window = NULL;
bool isRuning = true;
SDL_Renderer *renderer = NULL;

void run_window() {
    if (!SDL_Init(SDL_INIT_VIDEO))
        printf("can't INIT SDL VIDEO");
    window = SDL_CreateWindow(window_title, window_w, window_h, 0);
    renderer = SDL_CreateRenderer(window, NULL);

    rinit();
    double fec = -5;

    SDL_Event event;
    Uint64 last = SDL_GetPerformanceCounter();
    double freq = (double)SDL_GetPerformanceFrequency();

    while (isRuning) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT)
                isRuning = false;
        }

        Uint64 now = SDL_GetPerformanceCounter();
        double dt = (now - last) / freq;
        (void)dt; // 后续更新 rcanvas 时使用
        last = now;

        // 这里更新 renv（移动、波纹计算等），然后计算颜色并画到屏幕
        roffset += dt * fec;
        rcomp();
        rdraw();
        SDL_Delay(1);
    }

    rend();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
