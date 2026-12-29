#ifndef RADIO_H
#define RADIO_H

#include <SDL2/SDL_mixer.h>

typedef struct {
    int trackId;
    const char *trackName;
    const char *path;
    Mix_Music *track;
} Radio;

extern Radio tracklist[5];

#endif // RADIO_H