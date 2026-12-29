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
    loadBgRadio(tracklist, 5);
    int RADIO_INDEX = 0;
    playBgRadio(RADIO_INDEX, tracklist);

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
                    case SDLK_SPACE:
                        RADIO_INDEX = (RADIO_INDEX + 1) % 5;
                        playBgRadio(RADIO_INDEX, tracklist);
                        break;
                }
            }
        }

        // play bg music
        //playBgMusic(&bgMusicOne);
        //playBgRadio(RADIO_INDEX, tracklist);
        

        // time interval 
        //time_t current_time = time(NULL);
        game.current_time = time(NULL);

        if ( difftime(game.current_time, game.last_time) >= game.gameInterval ) {
            printf("%f seconds have passed..game speed increased by 1.\n", game.gameInterval);
            game.last_time = game.current_time;

            // increase road speed
            //game.currentGameSpeed += 1;
        }
        // end time interval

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
    }

    // destroy textures here
    cleanupTexture(roadTexture);
    cleanupTexture(playerCarTexture);

    // destroy mix resources
    //cleanupAudio(&bgMusicOne);
    cleanupRadio(tracklist, 5);

    // clean up resources when program exists
    cleanupSDL();

    return 0;
}