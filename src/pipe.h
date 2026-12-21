#ifndef PIPE_H
#define PIPE_H

#include "types.h"

PipePool *pipe_pool_create(size_t capacity, float spacing, float speed, float gap_height);
void pipe_pool_destroy(PipePool *pool);
void pipe_pool_update(PipePool *pool, float dt, float current_gap);

#endif /* PIPE_H */
