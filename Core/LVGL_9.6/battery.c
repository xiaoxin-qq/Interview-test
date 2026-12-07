#include "battery.h"

unsigned battery_segments(const Battery *b)
{
    return b->percent / 20;
}

void battery_update(Battery *b, uint32_t now)
{
    /* Viewing is a five-second screen timeout, including time spent paused. */
    if (b->active == VIEW && now - b->mode_at >= 5000u) {
        b->active = OFF;
        b->selected = OFF;
        b->paused = 0;
        b->step_at = b->mode_at = now;
        return;
    }
    /* Charge: +2%/s. Discharge: -2%/3s. Combined: +4%/3s. */
    if (b->paused) return;
    unsigned period;
    if (b->active == CHARGE) period = 500;
    else if (b->active == DISCHARGE) period = 1500;
    else if (b->active == MIXED) period = 750;
    else return;
    unsigned steps = (now - b->step_at) / period;
    unsigned room = b->active == DISCHARGE ? b->percent : 100 - b->percent;
    if (steps > room) steps = room;
    b->percent = b->active == DISCHARGE ? b->percent - steps : b->percent + steps;
    b->step_at += steps * period;
}

void battery_key(Battery *b, unsigned key, uint32_t held, uint32_t now)
{
    Mode before = b->active;
    battery_update(b, now);
    if (before == VIEW && b->active == OFF) return;
    if (key == 1) b->selected = (Mode)((b->selected + MODE_COUNT - 1) % MODE_COUNT);
    if (key == 2) b->selected = (Mode)((b->selected + 1) % MODE_COUNT);
    if (key != 0) return;
    if (b->selected == b->active) {
        if (b->paused) {
            b->step_at += now - b->paused_at;
            if (b->active != VIEW) b->mode_at += now - b->paused_at;
        } else b->paused_at = now;
        b->paused = !b->paused;
        return;
    }
    if (b->selected == VIEW && held < 200) return;
    b->paused = 0;
    b->active = b->selected;
    b->step_at = now;
    b->mode_at = now;
}
