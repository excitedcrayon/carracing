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

    Mix_AllocateChannels(16);
    Mix_ReserveChannels(1); // reserve channel 0 exclusively

    return 0;
}

/**
 * Load Mix_Music 
 */
int loadMusic(Audio *audio, const char *path){
    
    audio->gMusic = Mix_LoadMUS(path);

    if ( audio->gMusic == NULL ) {
        fprintf(stderr, "Failed to load bg music %s\n", Mix_GetError());
        return -1;
    }
    return 0;
}

/**
 * Load Mix_Chunk
 */
int loadChunk(Audio *audio, const char *path){

    audio->gChunk = Mix_LoadWAV(path);

    if ( audio->gChunk == NULL ) {
        fprintf(stderr, "Failed to load bg chunk %s\n", Mix_GetError());
        return -1;
    }
    return 0;
}

/**
 * Load either music or chunk
 */
int loadAudio(Audio *audio, AudioType audioType, const char *path) {

    if ( audio == NULL || path == NULL ) {
        printf("Audio not specified (music or chunk). \n");
        return -1;
    }

    switch (audioType) {
        case AUDIO_MUSIC:
            audio->gMusic = Mix_LoadMUS(path);
            if ( audio->gMusic == NULL ) {
                fprintf(stderr, "Failed to load music: %s\n", Mix_GetError());
                return -1;
            }
            break;
        case AUDIO_CHUNK:
            audio->gChunk = Mix_LoadWAV(path);
            if ( audio->gChunk == NULL ) {
                fprintf(stderr, "Failed to load chunk: %s\n", Mix_GetError());
                return -1;
            }
            break;
    }

    return 0;
}

/**
 * Play the background music or chunk
 * User can assign 0 or -1 to determine if songs loops or plays once
 */
void playAudio(Audio *audio, AudioType audioType, Playmode playMode){

    Mix_VolumeMusic(MIX_MAX_VOLUME / 4);

    if ( audio == NULL ) {
        printf("Neither music or chunk audio configured. Failed to play audio. \n");
        return;
    } 

    int playModeStatus = ( playMode == PLAY_ONCE ) ? PLAY_ONCE : PLAY_LOOP;

    switch(audioType){
        case AUDIO_MUSIC:
            Mix_PlayMusic(audio->gMusic, playModeStatus);
            break;
        case AUDIO_CHUNK:
            Mix_PlayChannel(-1, audio->gChunk, playModeStatus);
            break;
    }  
}


int loadTrackList(Radio tracklist[], size_t count, AudioType audioType) {

    if ( tracklist == NULL ) return -1;

    for ( size_t i = 0; i < count; i++ ) {

        switch(audioType){
            case AUDIO_MUSIC:
                tracklist[i].trackMusic = Mix_LoadMUS(tracklist[i].path);
                if ( tracklist[i].trackMusic == NULL ) {
                    fprintf(stderr, "Failed to load music tracklist: %s\n", Mix_GetError());
                    return -1;
                }
                break;
            case AUDIO_CHUNK:
                tracklist[i].trackChunks = Mix_LoadWAV(tracklist[i].path);
                if ( tracklist[i].trackChunks == NULL ) {
                    fprintf(stderr, "Failed to load chunk tracklist: %s\n", Mix_GetError());
                    return -1;
                }
                break;
        }
    }

    return 0;
}

void playTrackList(int index, Radio tracklist[], AudioType audioType, Playmode playMode) {

    if ( tracklist == NULL ) printf("Tracklist cannot be null \n");

    int playModeStatus = ( playMode == PLAY_ONCE ) ? PLAY_ONCE : PLAY_LOOP;

    switch(audioType) {
        case AUDIO_MUSIC:
            Mix_HaltMusic();
            Mix_PlayMusic ( tracklist[index].trackMusic, playModeStatus );
            printf("Currently playing music track %s\n", tracklist[index].trackName);
            break;
        case AUDIO_CHUNK:
            Mix_HaltChannel(0);
            Mix_PlayChannel(0, tracklist[index].trackChunks, playModeStatus);
            printf("Currently playing chunk track %s\n", tracklist[index].trackName);
            break;
    }
}

void cleanUpAudio(Audio *audio){

    if ( audio == NULL ) return;

    if ( audio->gMusic != NULL ) {
        Mix_FreeMusic(audio->gMusic);
        audio->gMusic = NULL;
    }

    if ( audio->gChunk != NULL ) {
        Mix_FreeChunk(audio->gChunk);
        audio->gChunk = NULL;
    }
}

void cleanUpTrackList(Radio tracklist[], size_t count){

    for ( size_t i = 0; i < count; i++ ){

        if ( tracklist[i].trackMusic != NULL ) {
            Mix_FreeMusic(tracklist[i].trackMusic);
            tracklist[i].trackMusic = NULL;
        }

        if ( tracklist[i].trackChunks != NULL ) {
            Mix_FreeChunk(tracklist[i].trackChunks);
            tracklist[i].trackChunks = NULL;
        }
    }

}

void closeAudioSystem(void){
    Mix_CloseAudio();
    Mix_Quit();
}