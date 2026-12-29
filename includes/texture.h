#ifndef TEXTURE_H
#define TEXTURE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

typedef struct {
    int width;
    int height;
} TextureDimension;

SDL_Texture *loadTexture(const char *path);
void cleanupTexture(SDL_Texture *texture);
TextureDimension getTextureDimensions(SDL_Texture *texture);
void cleanupSDL(void);

#endif // TEXTURE_H