#include "window.h"
#include "texture.h"

SDL_Texture *loadTexture(const char *path){

    app.surface = IMG_Load(path);

    if (!app.surface) {
        fprintf(stderr, "Failed to open resource for surface! Error: %s\n", SDL_GetError());
        return NULL;
    }

    app.texture = SDL_CreateTextureFromSurface(app.renderer, app.surface);
    SDL_FreeSurface(app.surface);
    app.surface = NULL;

    if (!app.texture || app.texture == NULL){
        fprintf(stderr, "Failed to create texture! Error: %s\n", SDL_GetError());
        return NULL;
    }

    return app.texture;
}

TextureDimension getTextureDimensions(SDL_Texture *texture){
    int textureWidth;
    int textureHeight;
    SDL_QueryTexture(texture, NULL, NULL, &textureWidth, &textureHeight);
    TextureDimension td = { textureWidth, textureHeight };
    return td;
}

/**
 * Clears texture resources from memory
 */
void cleanupTexture(SDL_Texture *texture){
    if (texture) {
        SDL_DestroyTexture(texture);
    }
}

/**
 * Cleans up the SDL window object when program is closed
 */
void cleanupSDL(){
    if (app.renderer){
        SDL_DestroyRenderer(app.renderer);
        app.renderer = NULL;
    }

    if (app.window){
        SDL_DestroyWindow(app.window);
        app.window = NULL;
    }

    SDL_Quit();
}