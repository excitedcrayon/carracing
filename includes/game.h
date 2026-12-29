#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <time.h>

enum {
    GAME_SPEED = 1,
    ROAD_SPEED = 1,
    ROAD_WIDTH = 400,
    //PLAYER_CAR_WIDTH = 64,
    //PLAYER_CAR_HEIGHT = 104,
    OFFSET = 5
};

typedef struct {
    bool gameRunning;
    int currentGameSpeed;
    double gameInterval;
    time_t last_time;
    time_t current_time;
} Game;

#endif // GAME_H