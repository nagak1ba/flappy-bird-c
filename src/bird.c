#include "bird.h"

#include <stdlib.h>

Bird *bird_create(float start_x, float start_y, float radius) {
    Bird *bird = (Bird *)malloc(sizeof(Bird));
    if (bird == NULL) {
        return NULL;
    }
    bird->pos.x = start_x;
    bird->pos.y = start_y;
    bird->radius = radius;
    bird->vel_y = 0.0f;
    return bird;
}

void bird_destroy(Bird *bird) {
    free(bird);
}

void bird_flap(Bird *bird) {
    if (bird == NULL) {
        return;
    }
    bird->vel_y = FLAP_VELOCITY;
}

void bird_update(Bird *bird, float dt) {
    if (bird == NULL) {
        return;
    }
    bird->vel_y += GRAVITY * dt;
    if (bird->vel_y > MAX_FALL_SPEED) {
        bird->vel_y = MAX_FALL_SPEED;
    }
    bird->pos.y += bird->vel_y * dt;
}
