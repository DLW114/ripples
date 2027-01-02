#ifndef RH_H
#define RH_H

#include "SDL3/SDL.h"
#include <stdbool.h>

//-------------------------initArun.c----------------------------

extern int window_w;
extern int window_h;
extern char *window_title;
extern SDL_Window *window;
extern void run_window();
extern bool isRuning;
extern SDL_Renderer *renderer;

//-------------------------rinit.c----------------------------

extern double *rcanvas;

#endif
