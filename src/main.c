#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "window.h"
#include "texture.h"
#include "game.h"
#include "audio.h"
#include "radio.h"

int main(int argc, char *argv[]){
    
    memset(&app, 0, sizeof(App));

    // Game properties
    Game game = {0};
    game.gameRunning = true;
    game.currentGameSpeed = ROAD_SPEED;
    game.gameInterval = 15.0;
    game.last_time = time(NULL);

    // initialise program window
    if ( initSDL() == -1 ) {
        return 1;
    }

    // initialise audio system
    if ( initAudio() == - 1 ) {
        return 1;
    }

    // audio instances | always load after initialising video and audio
    //Audio bgMusicOne = {0};
    // audio loading
    //loadBgMusic(&bgMusicOne, "audio/songs/chiptune-dubmood.mp3");

    // Player Car SFX
    Audio playerCarSfx = {0};
    loadAudio(&playerCarSfx, AUDIO_CHUNK, "audio/sfx/cruise.mp3");
    playAudio(&playerCarSfx, AUDIO_CHUNK, PLAY_LOOP);

    // Radio Music
    loadTrackList(tracklist, TRACKLIST_COUNT, AUDIO_CHUNK);
    int RADIO_INDEX = 0;
    playTrackList(RADIO_INDEX, tracklist, AUDIO_CHUNK, PLAY_LOOP);


    // load textures here
    SDL_Texture *roadTexture = loadTexture("images/road1.jpg");
    SDL_Texture *playerCarTexture = loadTexture("images/car.png");

    if ( !roadTexture || !playerCarTexture ) {
        cleanupSDL();
        return -1;
    }

    // get texture width and height
    TextureDimension playerCarTextureDimensions = getTextureDimensions(playerCarTexture);
    const int PLAYER_CAR_WIDTH = playerCarTextureDimensions.width;
    const int PLAYER_CAR_HEIGHT = playerCarTextureDimensions.height;

    // instantiate rect objects
    SDL_Rect road1 = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_Rect road2 = {0, -SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_Rect playerCar = { 
        ( SCREEN_WIDTH - PLAYER_CAR_WIDTH ) / 4, 
        ( SCREEN_HEIGHT - (PLAYER_CAR_HEIGHT + OFFSET) ), 
        PLAYER_CAR_WIDTH, 
        PLAYER_CAR_HEIGHT 
    };

    // main game loop
    while (game.gameRunning){

        while(SDL_PollEvent(&app.event)){
            if (app.event.type == SDL_QUIT){
                game.gameRunning = false;
            } else if (app.event.type == SDL_KEYDOWN && app.event.key.repeat == 0) {
                printf("Key pressed: %s\n", SDL_GetKeyName(app.event.key.keysym.sym));
                // handle key events
                switch ( app.event.key.keysym.sym ) {
                    case SDLK_r:
                        RADIO_INDEX = (RADIO_INDEX + 1) % TRACKLIST_COUNT;
                        playTrackList(RADIO_INDEX, tracklist, AUDIO_CHUNK, PLAY_LOOP);
                        break;
                    case SDLK_q:
                        game.gameRunning = false;
                        SDL_Quit();
                    case SDLK_SPACE:
                        game.currentGameSpeed += 20;
                        break;
                }
            } 
        }

        /*
        game.current_time = time(NULL);

        if ( difftime(game.current_time, game.last_time) >= game.gameInterval ) {
            printf("%f seconds have passed..game speed increased by 1.\n", game.gameInterval);
            game.last_time = game.current_time;

            // increase road speed
            game.currentGameSpeed += 100;
        }
        // end time interval
        */

        // continous steering while keys pressed
        const Uint8* keystates = SDL_GetKeyboardState(NULL);

        if ( keystates[SDL_SCANCODE_UP] ) {
            game.currentGameSpeed = GAME_SPEED * 5;
            playerCar.y = SCREEN_HEIGHT - (PLAYER_CAR_HEIGHT + (OFFSET * 5));
        }
        if ( keystates[SDL_SCANCODE_DOWN] ) {
            game.currentGameSpeed = GAME_SPEED;
            playerCar.y = SCREEN_HEIGHT - (PLAYER_CAR_HEIGHT + OFFSET);
        }
        if ( keystates[SDL_SCANCODE_RIGHT] ) {
            playerCar.x += OFFSET;
        }
        if ( keystates[SDL_SCANCODE_LEFT] ) {
            playerCar.x -= OFFSET;
        }

        // animate road based on gamespeed
        road1.y += game.currentGameSpeed;
        road2.y += game.currentGameSpeed;

        // check for bound and reanimate
        if ( road1.y >= SCREEN_HEIGHT ) {
            road1.y = road2.y - SCREEN_HEIGHT;
        }
        if ( road2.y >= SCREEN_HEIGHT) {
            road2.y = road1.y - SCREEN_HEIGHT;
        }

        SDL_SetRenderDrawColor(app.renderer, 0,0,0,255);
        SDL_RenderClear(app.renderer);

        // load textures in game loop
        //SDL_RenderCopy(app.renderer, roadTexture, NULL, NULL);
        SDL_RenderCopy(app.renderer, roadTexture, NULL, &road1);
        SDL_RenderCopy(app.renderer, roadTexture, NULL, &road2);
        SDL_RenderCopy(app.renderer, playerCarTexture, NULL, &playerCar);

        SDL_RenderPresent(app.renderer);

        // temp cap
        SDL_Delay(16);
    }

    // destroy textures here
    cleanupTexture(roadTexture);
    cleanupTexture(playerCarTexture);

    // destroy mix resources
    cleanUpAudio(&playerCarSfx);
    cleanUpTrackList(tracklist, TRACKLIST_COUNT);
    closeAudioSystem();

    // clean up resources when program exists
    cleanupSDL();

    return 0;
}