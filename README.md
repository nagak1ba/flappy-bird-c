# Flappy Bird (C + raylib)

Minimal C11 implementation of Flappy Bird using raylib.

## Supported OS & Dependencies
- **OS:** Linux (Ubuntu/Debian tested)
- **Dependencies:** `gcc`, `make`, `raylib` (development headers and library)

On Ubuntu/Debian:
```bash
sudo apt update
sudo apt install build-essential libraylib-dev
```

## Build & Run
```bash
make
./flappy_bird
```

Memory-check build (AddressSanitizer + UBSan):
```bash
make asan
./flappy_bird_asan
```

Or with Valgrind:
```bash
valgrind --leak-check=full --show-leak-kinds=all ./flappy_bird
```

## Controls
- `SPACE` — Start game (from Ready screen) / Flap (single impulse per key press)
- `P` — Pause / Resume
- `R` — Restart (from Game Over screen)
- `ESC` or window close — Quit

## Difficulty Progression & Limits
Difficulty updates every 5 points and is clamped to keep the game playable:

| Score | Pipe Speed (px/s) | Gap Height (px) |
| --- | --- | --- |
| 0–4 | 200 | 170 |
| 5–9 | 225 | 160 |
| 10–14 | 250 | 150 |
| 15–19 | 275 | 140 |
| 20–24 | 300 | 130 |
| 25–29 | 325 | 120 |
| 30+ (limit) | 350 (max) | 110 (min) |

Bird diameter is `28 px` (`radius = 14 px`), so the minimum gap (`110 px`) remains nearly 4x the bird's height.

## Main Data Structures (`src/types.h`)
- `GameState` (`enum`): `STATE_READY`, `STATE_PLAYING`, `STATE_PAUSED`, `STATE_GAME_OVER`.
- `Vec2` (`struct`): 2D position (`x`, `y`), nested inside `Bird`.
- `Bird` (`struct`): Heap-allocated player entity holding `Vec2 pos`, `float radius`, and `float vel_y`.
- `PipePair` (`struct`): Represents one upper/lower pipe obstacle with `x`, `gap_y`, `gap_height`, `width`, and `scored` flag.
- `PipePool` (`struct`): Manages the heap-allocated `PipePair *items` array (`calloc`), explicit `capacity` (`4`) and `count` (`4`), `spacing`, and `speed`.
- `Game` (`struct`): Holds the entire game state on the heap and is passed by pointer to all functions (no globals).

## Memory Management
- `bird_create` / `bird_destroy` allocate and free `Bird` with `malloc`/`free`.
- `pipe_pool_create` / `pipe_pool_destroy` allocate `PipePool` with `malloc` and `items` with `calloc`, freeing both on exit and on every restart.
- `game_create` / `game_destroy` allocate and free the top-level `Game` struct.
- Every allocation is checked for `NULL`, and `game_reset` frees and recreates `bird` and `pipes` on restart.

## Author
Solo project — all modules, integration, and testing completed by one developer.

## Test Checklist (Record Observed Results Before Submitting)
- [ ] Hold `SPACE` and verify it produces only one flap (no repeated auto-flap).
- [ ] Hit upper pipe, lower pipe, floor, and ceiling; verify Game Over triggers once.
- [ ] Pass a pipe slowly and confirm exactly +1 point; collide before passing and confirm +0.
- [ ] Run under AddressSanitizer or Valgrind through several restarts and confirm zero leaks/invalid accesses.
- [ ] Let many pipes recycle and verify bounded count (`4`), valid gap positions, and stable spacing (`260 px`).
- [ ] Reach difficulty thresholds (5, 10, ..., 30+) and verify speed caps at `350` and gap floors at `110`.
- [ ] Pause mid-fall (`P`), resume (`P`), lose, and restart (`R`); verify clean initial state.
- [ ] Test missing `highscore.txt`, malformed `highscore.txt` (e.g., `abc`, `-5`), and normal restart persistence.
- **Known issues:** None after local verification.
