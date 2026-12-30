#ifndef AUDIO_H
#define AUDIO_H

#include <SDL2/SDL_mixer.h>
#include <string.h>
#include "radio.h"

typedef enum {
    AUDIO_MUSIC,
    AUDIO_CHUNK
} AudioType;

typedef enum {
    PLAY_ONCE = 0,
    PLAY_LOOP = -1
} Playmode;

// music | chunk to be played
typedef struct {
    Mix_Music *gMusic; 
    Mix_Chunk *gChunk; 
} Audio;

extern Audio audio;

int initAudio(void);
int loadMusic(Audio *audio, const char *path);
int loadChunk(Audio *audio, const char *path);
int loadAudio(Audio *audio, AudioType audioType, const char *path);
void playAudio(Audio *audio, AudioType audioType, Playmode playMode);
int loadTrackList(Radio tracklist[], size_t count, AudioType audioType);
void playTrackList(int index, Radio tracklist[], AudioType audioType, Playmode playMode);
void cleanUpAudio(Audio *audio);
void cleanUpTrackList(Radio tracklist[], size_t count);
void closeAudioSystem(void);

#endif // AUDIO_H