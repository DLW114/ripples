#include "SDL3/SDL.h"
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
    window = SDL_CreateWindow(window_title, window_w, window_h, SDL_WINDOW_RESIZABLE);
    renderer = SDL_CreateRenderer(window, NULL);

    SDL_Event event;
    while (isRuning) {
        SDL_WaitEvent(&event);

        switch (event.type) {
        case SDL_EVENT_QUIT: {
            isRuning = false;
            break;
        }

        case SDL_EVENT_WINDOW_EXPOSED: {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderClear(renderer);
            SDL_RenderPresent(renderer);
            break;
        }
        }
    }

    SDL_Quit();
}
