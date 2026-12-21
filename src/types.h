#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>

#define SCREEN_WIDTH       800
#define SCREEN_HEIGHT      600
#define FIXED_DT           (1.0f / 60.0f)
#define MAX_FRAME_DT       0.1f

#define BIRD_START_X       200.0f
#define BIRD_START_Y       (SCREEN_HEIGHT / 2.0f)
#define BIRD_RADIUS        14.0f
#define GRAVITY            900.0f
#define FLAP_VELOCITY      (-340.0f)
#define MAX_FALL_SPEED     500.0f

#define PIPE_POOL_CAPACITY 4
#define PIPE_WIDTH         64.0f
#define PIPE_SPACING       260.0f
#define PIPE_START_OFFSET  (SCREEN_WIDTH + 100.0f)
#define GAP_MARGIN         60.0f

#define BASE_PIPE_SPEED    200.0f
#define SPEED_INCREMENT    25.0f
#define MAX_PIPE_SPEED     350.0f

#define BASE_GAP_HEIGHT    170.0f
#define GAP_DECREMENT      10.0f
#define MIN_GAP_HEIGHT     110.0f
#define DIFFICULTY_STEP    5

#define HIGHSCORE_FILE     "highscore.txt"

typedef enum GameState {
    STATE_READY = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER
} GameState;

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Bird {
    Vec2 pos;
    float radius;
    float vel_y;
} Bird;

typedef struct PipePair {
    float x;
    float gap_y;
    float gap_height;
    float width;
    bool scored;
} PipePair;

typedef struct PipePool {
    PipePair *items;
    size_t capacity;
    size_t count;
    float spacing;
    float speed;
} PipePool;

typedef struct Game {
    GameState state;
    Bird *bird;
    PipePool *pipes;
    int score;
    int best_score;
    float current_speed;
    float current_gap;
    float accumulator;
    bool new_best;
    bool save_failed;
    const char *highscore_path;
} Game;

#endif /* TYPES_H */
