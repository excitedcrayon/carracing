#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

enum {
    SCREEN_WIDTH = 700,
    SCREEN_HEIGHT = 500
};

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;
    SDL_Surface *surface;
    SDL_Texture *texture;
} App;

extern App app;

int initSDL(void);

#endif // WINDOW_H