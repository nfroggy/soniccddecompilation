#ifndef ACTOR_SPEED_H
#define ACTOR_SPEED_H

#include "types.h"

/* These bosses use the regular x/y speeds as the low/high words of one value. */
static Sint32 actor_packed_speed(const sprite_status *actor) {
    int_union speed;
    speed.w.l = actor->xspeed.w;
    speed.w.h = actor->yspeed.w;
    return speed.l;
}

static void actor_set_packed_speed(sprite_status *actor, Sint32 value) {
    int_union speed;
    speed.l = value;
    actor->xspeed.w = speed.w.l;
    actor->yspeed.w = speed.w.h;
}

#endif
