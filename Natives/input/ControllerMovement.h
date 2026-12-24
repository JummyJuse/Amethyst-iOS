#ifndef AMETHYST_CONTROLLER_MOVEMENT_H
#define AMETHYST_CONTROLLER_MOVEMENT_H
#include <math.h>
#include <stdint.h>

enum { MOVE_W = 1, MOVE_A = 2, MOVE_S = 4, MOVE_D = 8 };

/* Hysteresis prevents jitter around the neutral zone. */
static inline uint8_t controllerMovementMask(float x, float y, uint8_t previous) {
    const float threshold = previous ? 0.12f : 0.18f;
    if (!isfinite(x) || !isfinite(y) || hypotf(x, y) < threshold) return 0;
    const float pi = 3.14159265358979323846f;
    int sector = ((int)floorf(atan2f(y,x) * (4.0f/pi) + 0.5f) + 8) % 8;
    static const uint8_t masks[8] = {
        MOVE_D, MOVE_D|MOVE_W, MOVE_W, MOVE_W|MOVE_A,
        MOVE_A, MOVE_A|MOVE_S, MOVE_S, MOVE_S|MOVE_D
    };
    return masks[sector];
}
#endif
