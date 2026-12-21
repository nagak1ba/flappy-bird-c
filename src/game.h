#ifndef GAME_H
#define GAME_H

#include "types.h"

Game *game_create(const char *highscore_path);
void game_destroy(Game *game);
bool game_reset(Game *game);
void game_handle_input(Game *game);
void game_update(Game *game, float frame_dt);
void game_draw(const Game *game);

#endif /* GAME_H */
