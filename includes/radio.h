#ifndef RADIO_H
#define RADIO_H

#include <SDL2/SDL_mixer.h>

typedef struct {
    int trackId;
    const char *trackName;
    const char *path;
    Mix_Music *trackMusic;
    Mix_Chunk *trackChunks;
} Radio;

#define TRACKLIST_COUNT 5

extern Radio tracklist[TRACKLIST_COUNT];

#endif // RADIO_H