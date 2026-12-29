#include "window.h"

App app = {0};

/**
 * Initializes the SDL window
 */
int initSDL(){

    if ( SDL_Init(SDL_INIT_VIDEO) < 0 ) {
        fprintf(stderr, "Failed to initialise SDL window. Error: %s\n", SDL_GetError());
        return - 1;
    }

    app.window = SDL_CreateWindow(
        "Car Racing Game",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if ( !app.window || app.window == NULL ) {
        fprintf(stderr, "Problem creating SDL window! Error: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    app.renderer = SDL_CreateRenderer(app.window, -1, SDL_RENDERER_ACCELERATED);

    if ( !app.renderer || app.renderer == NULL ) {
        fprintf(stderr, "Problem creating SDL renderer! Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(app.window);
        app.window = NULL;
        SDL_Quit();
        return -1;
    }

    return 0;
}