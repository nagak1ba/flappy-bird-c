#ifndef BIRD_H
#define BIRD_H

#include "types.h"

Bird *bird_create(float start_x, float start_y, float radius);
void bird_destroy(Bird *bird);
void bird_flap(Bird *bird);
void bird_update(Bird *bird, float dt);

#endif /* BIRD_H */
