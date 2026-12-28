#ifndef WINDOW_H
#define WINDOW_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>

enum {
    SCREEN_WIDTH = 800,
    SCREEN_HEIGHT = 600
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
SDL_Texture *loadTexture(const char *path);
void cleanupTexture(SDL_Texture *texture);
void cleanupSDL(void);

#endif // WINDOW_H