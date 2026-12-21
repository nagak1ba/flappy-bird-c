#ifndef SCORE_H
#define SCORE_H

#include <stdbool.h>

int score_load(const char *path);
bool score_save(const char *path, int best_score);

#endif /* SCORE_H */
