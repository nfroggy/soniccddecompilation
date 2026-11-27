#ifndef EGG4_SPEED_H
#define EGG4_SPEED_H

#include "../types.h"

/* This boss also uses the regular x/y speeds as the low/high words of one value. */
static Sint32 egg4_speed(const sprite_status *actor) {
    int_union speed;
    speed.w.l = actor->xspeed.w;
    speed.w.h = actor->yspeed.w;
    return speed.l;
}

static void egg4_set_speed(sprite_status *actor, Sint32 value) {
    int_union speed;
    speed.l = value;
    actor->xspeed.w = speed.w.l;
    actor->yspeed.w = speed.w.h;
}

#endif
