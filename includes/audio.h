#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL_mixer.h>
#include "radio.h"

typedef struct {
    // music | song to be played
    Mix_Music *gMusic; 
    // sound effects
    Mix_Chunk *gScratch;
    Mix_Chunk *gHigh;
    Mix_Chunk *gMedium;
    Mix_Chunk *gLow;
} Audio;

extern Audio audio;

int initAudio(void);
int loadBgMusic(Audio *audio, const char *path);
void playBgMusic(Audio *audio);
int loadBgRadio(Radio tracks[], size_t count);
void playBgRadio(int index, Radio tracks[]);
void cleanupAudio(Audio *audio);
void cleanupRadio(Radio tracks[], size_t count);

#endif // AUDIO_H