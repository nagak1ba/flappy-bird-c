#include "pipe.h"

#include "raylib.h"
#include <stdlib.h>

static float random_gap_y(float gap_height) {
    int min_y = (int)GAP_MARGIN;
    int max_y = (int)((float)SCREEN_HEIGHT - GAP_MARGIN - gap_height);
    if (max_y < min_y) {
        max_y = min_y;
    }
    return (float)GetRandomValue(min_y, max_y);
}

static float find_rightmost_x(const PipePool *pool) {
    if (pool == NULL || pool->count == 0) {
        return PIPE_START_OFFSET;
    }
    float rightmost = pool->items[0].x;
    for (size_t i = 1; i < pool->count; i++) {
        if (pool->items[i].x > rightmost) {
            rightmost = pool->items[i].x;
        }
    }
    return rightmost;
}

PipePool *pipe_pool_create(size_t capacity, float spacing, float speed, float gap_height) {
    if (capacity == 0) {
        return NULL;
    }
    PipePool *pool = (PipePool *)malloc(sizeof(PipePool));
    if (pool == NULL) {
        return NULL;
    }
    pool->items = (PipePair *)calloc(capacity, sizeof(PipePair));
    if (pool->items == NULL) {
        free(pool);
        return NULL;
    }
    pool->capacity = capacity;
    pool->count = capacity;
    pool->spacing = spacing;
    pool->speed = speed;

    for (size_t i = 0; i < pool->count; i++) {
        pool->items[i].x = PIPE_START_OFFSET + (float)i * spacing;
        pool->items[i].gap_height = gap_height;
        pool->items[i].gap_y = random_gap_y(gap_height);
        pool->items[i].width = PIPE_WIDTH;
        pool->items[i].scored = false;
    }
    return pool;
}

void pipe_pool_destroy(PipePool *pool) {
    if (pool == NULL) {
        return;
    }
    free(pool->items);
    pool->items = NULL;
    pool->capacity = 0;
    pool->count = 0;
    free(pool);
}

void pipe_pool_update(PipePool *pool, float dt, float current_gap) {
    if (pool == NULL || pool->items == NULL) {
        return;
    }
    for (size_t i = 0; i < pool->count; i++) {
        pool->items[i].x -= pool->speed * dt;
    }
    for (size_t i = 0; i < pool->count; i++) {
        if (pool->items[i].x + pool->items[i].width < 0.0f) {
            float rightmost = find_rightmost_x(pool);
            pool->items[i].x = rightmost + pool->spacing;
            pool->items[i].gap_height = current_gap;
            pool->items[i].gap_y = random_gap_y(current_gap);
            pool->items[i].scored = false;
        }
    }
}
