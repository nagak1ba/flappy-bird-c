#include "game.h"

#include "bird.h"
#include "pipe.h"
#include "score.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

static void game_update_difficulty(Game *game) {
    int level = game->score / DIFFICULTY_STEP;
    float speed = BASE_PIPE_SPEED + (float)level * SPEED_INCREMENT;
    float gap = BASE_GAP_HEIGHT - (float)level * GAP_DECREMENT;

    if (speed > MAX_PIPE_SPEED) {
        speed = MAX_PIPE_SPEED;
    }
    if (gap < MIN_GAP_HEIGHT) {
        gap = MIN_GAP_HEIGHT;
    }

    game->current_speed = speed;
    game->current_gap = gap;
    if (game->pipes != NULL) {
        game->pipes->speed = speed;
    }
}

static void game_trigger_over(Game *game) {
    if (game->state != STATE_PLAYING) {
        return;
    }
    game->state = STATE_GAME_OVER;
    if (game->score > game->best_score) {
        game->best_score = game->score;
        game->new_best = true;
        game->save_failed = !score_save(game->highscore_path, game->best_score);
    }
}

static bool check_collisions(const Game *game) {
    const Bird *b = game->bird;
    if (b->pos.y - b->radius <= 0.0f || b->pos.y + b->radius >= (float)SCREEN_HEIGHT) {
        return true;
    }

    Vector2 center = { b->pos.x, b->pos.y };
    const PipePool *pool = game->pipes;
    for (size_t i = 0; i < pool->count; i++) {
        const PipePair *p = &pool->items[i];
        Rectangle upper = { p->x, 0.0f, p->width, p->gap_y };
        float lower_y = p->gap_y + p->gap_height;
        Rectangle lower = { p->x, lower_y, p->width, (float)SCREEN_HEIGHT - lower_y };

        if (CheckCollisionCircleRec(center, b->radius, upper) ||
            CheckCollisionCircleRec(center, b->radius, lower)) {
            return true;
        }
    }
    return false;
}

static void update_scoring(Game *game) {
    const Bird *b = game->bird;
    PipePool *pool = game->pipes;
    for (size_t i = 0; i < pool->count; i++) {
        PipePair *p = &pool->items[i];
        if (!p->scored && (p->x + p->width) < (b->pos.x - b->radius)) {
            p->scored = true;
            game->score++;
            game_update_difficulty(game);
        }
    }
}

static void game_step(Game *game, float dt) {
    bird_update(game->bird, dt);
    pipe_pool_update(game->pipes, dt, game->current_gap);

    if (check_collisions(game)) {
        game_trigger_over(game);
        return;
    }
    update_scoring(game);
}

Game *game_create(const char *highscore_path) {
    Game *game = (Game *)malloc(sizeof(Game));
    if (game == NULL) {
        return NULL;
    }
    game->bird = NULL;
    game->pipes = NULL;
    game->highscore_path = (highscore_path != NULL) ? highscore_path : HIGHSCORE_FILE;
    game->best_score = score_load(game->highscore_path);

    if (!game_reset(game)) {
        game_destroy(game);
        return NULL;
    }
    return game;
}

void game_destroy(Game *game) {
    if (game == NULL) {
        return;
    }
    bird_destroy(game->bird);
    game->bird = NULL;
    pipe_pool_destroy(game->pipes);
    game->pipes = NULL;
    free(game);
}

bool game_reset(Game *game) {
    if (game == NULL) {
        return false;
    }
    bird_destroy(game->bird);
    game->bird = NULL;
    pipe_pool_destroy(game->pipes);
    game->pipes = NULL;

    game->current_speed = BASE_PIPE_SPEED;
    game->current_gap = BASE_GAP_HEIGHT;
    game->score = 0;
    game->accumulator = 0.0f;
    game->new_best = false;
    game->save_failed = false;
    game->state = STATE_READY;

    game->bird = bird_create(BIRD_START_X, BIRD_START_Y, BIRD_RADIUS);
    if (game->bird == NULL) {
        return false;
    }
    game->pipes = pipe_pool_create(PIPE_POOL_CAPACITY, PIPE_SPACING,
                                   game->current_speed, game->current_gap);
    if (game->pipes == NULL) {
        bird_destroy(game->bird);
        game->bird = NULL;
        return false;
    }
    return true;
}

void game_handle_input(Game *game) {
    if (game == NULL) {
        return;
    }
    switch (game->state) {
        case STATE_READY:
            if (IsKeyPressed(KEY_SPACE)) {
                game->state = STATE_PLAYING;
                bird_flap(game->bird);
            }
            break;
        case STATE_PLAYING:
            if (IsKeyPressed(KEY_P)) {
                game->state = STATE_PAUSED;
            } else if (IsKeyPressed(KEY_SPACE)) {
                bird_flap(game->bird);
            }
            break;
        case STATE_PAUSED:
            if (IsKeyPressed(KEY_P)) {
                game->state = STATE_PLAYING;
            }
            break;
        case STATE_GAME_OVER:
            if (IsKeyPressed(KEY_R)) {
                if (!game_reset(game)) {
                    fprintf(stderr, "Error: failed to allocate memory on restart.\n");
                }
            }
            break;
    }
}

void game_update(Game *game, float frame_dt) {
    if (game == NULL || game->state != STATE_PLAYING) {
        return;
    }
    if (frame_dt > MAX_FRAME_DT) {
        frame_dt = MAX_FRAME_DT;
    }
    game->accumulator += frame_dt;
    while (game->accumulator >= FIXED_DT && game->state == STATE_PLAYING) {
        game_step(game, FIXED_DT);
        game->accumulator -= FIXED_DT;
    }
}

void game_draw(const Game *game) {
    if (game == NULL) {
        return;
    }

    BeginDrawing();
    ClearBackground(SKYBLUE);

    /* Draw pipes */
    if (game->pipes != NULL && game->pipes->items != NULL) {
        for (size_t i = 0; i < game->pipes->count; i++) {
            const PipePair *p = &game->pipes->items[i];
            float lower_y = p->gap_y + p->gap_height;
            DrawRectangle((int)p->x, 0, (int)p->width, (int)p->gap_y, DARKGREEN);
            DrawRectangle((int)p->x, (int)lower_y, (int)p->width,
                          SCREEN_HEIGHT - (int)lower_y, DARKGREEN);
        }
    }

    /* Draw bird */
    if (game->bird != NULL) {
        DrawCircle((int)game->bird->pos.x, (int)game->bird->pos.y,
                   game->bird->radius, YELLOW);
        DrawCircleLines((int)game->bird->pos.x, (int)game->bird->pos.y,
                        game->bird->radius, ORANGE);
    }

    /* HUD */
    char hud[64];
    snprintf(hud, sizeof(hud), "Score: %d  Best: %d", game->score, game->best_score);
    DrawText(hud, 20, 16, 24, BLACK);

    char diff[64];
    snprintf(diff, sizeof(diff), "Speed: %.0f  Gap: %.0f", game->current_speed, game->current_gap);
    DrawText(diff, 20, 44, 18, DARKGRAY);

    /* State overlays */
    if (game->state == STATE_READY) {
        DrawText("FLAPPY BIRD", SCREEN_WIDTH / 2 - 140, 200, 40, BLACK);
        DrawText("Press SPACE to start and flap", SCREEN_WIDTH / 2 - 165, 260, 20, DARKGRAY);
        DrawText("Press P to pause during play", SCREEN_WIDTH / 2 - 145, 290, 20, DARKGRAY);
    } else if (game->state == STATE_PAUSED) {
        DrawText("PAUSED", SCREEN_WIDTH / 2 - 80, 240, 40, BLACK);
        DrawText("Press P to resume", SCREEN_WIDTH / 2 - 95, 295, 20, DARKGRAY);
    } else if (game->state == STATE_GAME_OVER) {
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 125, 200, 40, RED);
        char over_score[64];
        snprintf(over_score, sizeof(over_score), "Score: %d   Best: %d",
                 game->score, game->best_score);
        DrawText(over_score, SCREEN_WIDTH / 2 - 115, 255, 24, BLACK);
        if (game->new_best) {
            DrawText("New high score!", SCREEN_WIDTH / 2 - 85, 290, 20, DARKGREEN);
        }
        if (game->save_failed) {
            DrawText("Warning: failed to save high score", SCREEN_WIDTH / 2 - 175, 320, 18, MAROON);
        }
        DrawText("Press R to restart", SCREEN_WIDTH / 2 - 95, 355, 20, DARKGRAY);
    }

    EndDrawing();
}
