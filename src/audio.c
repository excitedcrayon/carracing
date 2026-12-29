#include <stdio.h>
#include <SDL2/SDL.h>
#include "audio.h"

int initAudio(){

    if ( SDL_Init(SDL_INIT_AUDIO) < 0 ) {
        fprintf(stderr, "Failed to initialise SDL audio. Error: %s\n", SDL_GetError());
        return -1;
    }

    if ( Mix_OpenAudio( 44100, MIX_DEFAULT_FORMAT, 2, 2048 ) < 0 ) {
        fprintf(stderr, "Failed to initialise SDL Mixer. Error: %s\n", Mix_GetError());
        return -1;
    }

    return 0;
}

int loadBgMusic(Audio *audio, const char *path){
    
    audio->gMusic = Mix_LoadMUS(path);

    if ( audio->gMusic == NULL ) {
        fprintf(stderr, "Failed to load bg music %s\n", Mix_GetError());
        return -1;
    }

    return 0;
}

void playBgMusic(Audio *audio){

    if ( Mix_PlayingMusic() == 0 ) {
        Mix_PlayMusic( audio->gMusic, -1 );
    }
}

int loadBgRadio(Radio tracks[], size_t count){
    for ( size_t i = 0; i < count; i++ ) {
        tracks[i].track = Mix_LoadMUS(tracks[i].path);
        if ( tracks[i].track == NULL ) {
            fprintf(stderr, "Failed to load bg radio tracks %s\n", Mix_GetError());
            return -1;
        }
    }

    return 0;
}

void playBgRadio(int index, Radio tracks[]){
    Mix_HaltMusic();
    Mix_PlayMusic ( tracks[index].track, - 1 );
    printf("Current playing track %s\n", tracks[index].trackName);
}

void cleanupAudio(Audio *audio){
    // clear bg music
    Mix_FreeMusic(audio->gMusic);
    audio->gMusic = NULL;

    Mix_Quit();
}

void cleanupRadio(Radio tracks[], size_t count){
    for ( size_t i = 0; i < count; i++ ){
        Mix_FreeMusic(tracks[i].track);
        tracks[i].track = NULL;
    }
}