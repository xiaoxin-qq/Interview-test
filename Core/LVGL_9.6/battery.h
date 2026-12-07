#ifndef BATTERY_H
#define BATTERY_H
#include <stdint.h>
typedef enum { CHARGE, DISCHARGE, MIXED, IDLE, OFF, VIEW, MODE_COUNT } Mode;
typedef struct {
    Mode active, selected;
    unsigned percent;
    uint32_t step_at, mode_at, paused_at;
    unsigned paused;
} Battery;
void battery_update(Battery *b, uint32_t now);
void battery_key(Battery *b, unsigned key, uint32_t held, uint32_t now);
unsigned battery_segments(const Battery *b);
#endif
