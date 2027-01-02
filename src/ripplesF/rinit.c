#include "SDL3/SDL.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_render.h"
#include "rH.h"
#include <stddef.h>
#include <stdlib.h>

double *renv = NULL;
SDL_Texture *rpix = NULL;
static Uint32 *rpixels = NULL;

void rinit(void) {
    renv = calloc((size_t)window_h * window_w, sizeof(double));
    rpixels = malloc((size_t)window_h * window_w * sizeof(Uint32));
    rpix = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                             window_w, window_h);
}

void rcomp(void) {
    for (int h = 0; h < window_h; ++h) {
        for (int w = 0; w < window_w; ++w) {
            double np[2] = {w, h};
            renv[(size_t)h * window_w + w] = r_func(np);
        }
    }

    for (int h = 0; h < window_h; ++h) {
        for (int w = 0; w < window_w; ++w) {
            size_t i = (size_t)h * window_w + w;
            double v = renv[i];

            Uint8 r, g, b;
            if (v > 0) {
                // 正值：红色为主，g/b 按强度衰减
                double f = v > 1.0 ? 1.0 : v;
                r = 255;
                g = (Uint8)(255.0 * (1.0 - f));
                b = (Uint8)(255.0 * (1.0 - f));
            } else if (v < 0) {
                // 负值：蓝色为主，r/g 按强度衰减
                double f = -v > 1.0 ? 1.0 : -v;
                r = (Uint8)(255.0 * (1.0 - f));
                g = (Uint8)(255.0 * (1.0 - f));
                b = 255;
            } else {
                r = g = b = 0;
            }

            // SDL_PIXELFORMAT_RGBA32 在小端机器上内存字节序为 R,G,B,A
            rpixels[i] = (Uint32)r | ((Uint32)g << 8) | ((Uint32)b << 16) | ((Uint32)255 << 24);
        }
    }

    SDL_UpdateTexture(rpix, NULL, rpixels, window_w * (int)sizeof(Uint32));
}

void rdraw(void) {
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, rpix, NULL, NULL);
    SDL_RenderPresent(renderer);
}

void rend(void) {
    if (rpix)
        SDL_DestroyTexture(rpix);
    rpix = NULL;
    free(rpixels);
    rpixels = NULL;
    free(renv);
    renv = NULL;
}
