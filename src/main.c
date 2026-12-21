#include "game.h"

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Flappy Bird");
    SetTargetFPS(60);

    Game *game = game_create(HIGHSCORE_FILE);
    if (game == NULL) {
        fprintf(stderr, "Fatal: failed to allocate game state.\n");
        CloseWindow();
        return EXIT_FAILURE;
    }

    while (!WindowShouldClose()) {
        game_handle_input(game);
        game_update(game, GetFrameTime());
        game_draw(game);
    }

    game_destroy(game);
    CloseWindow();
    return EXIT_SUCCESS;
}
