#include <string.h>
#include <stdbool.h>
#include <time.h>
#include "window.h"
#include "game.h"

int main(int argc, char *argv[]){
    
    memset(&app, 0, sizeof(App));
    bool gameRunning = true;
    int currentGameSpeed = ROAD_SPEED;
    double gameInterval = 60.0;
    time_t last_time = time(NULL);

    // initialise program window
    if ( initSDL() == -1 ) {
        return 1;
    }

    // load textures here
    SDL_Texture *roadTexture = loadTexture("images/road1.jpg");
    if ( !roadTexture ) {
        cleanupSDL();
        return -1;
    }

    // instantiate rect objects for road
    SDL_Rect road1 = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_Rect road2 = {0, -SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT};

    // main game loop
    while (gameRunning){

        while(SDL_PollEvent(&app.event)){
            if (app.event.type == SDL_QUIT){
                gameRunning = false;
            }
        }

        // time interval 
        time_t current_time = time(NULL);

        if ( difftime(current_time, last_time) >= gameInterval ) {
            printf("10 seconds have passed at %f\n", gameInterval);
            last_time = current_time;

            // increase road speed
            currentGameSpeed += 1;
        }
        // end time interval

        // animate road
        road1.y += currentGameSpeed;
        road2.y += currentGameSpeed;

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

        SDL_RenderPresent(app.renderer);
    }

    // destroy textures here
    cleanupTexture(roadTexture);

    // clean up resources when program exists
    cleanupSDL();

    return 0;
}