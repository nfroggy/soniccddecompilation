#include "../equ.h"
#include "piston6.h"
#include "../action.h"
#include "../actset.h"
#include "../ridechk.h"

#if defined(R61B) || defined(R62B)
#define SPRITE_PISTON6_BASE 464
#elif defined(R63C) || defined(R63D)
#define SPRITE_PISTON6_BASE 447
#else
#define SPRITE_PISTON6_BASE 470
#endif

static sprite_pattern nullpat = {1, {{0, 0, 0, 0}}};
static sprite_pattern piston6pat0 = {1, {{-32, -40, 0, SPRITE_PISTON6_BASE}}};
sprite_pattern *piston6pat[2] = {&piston6pat0, &nullpat};

void piston6(sprite_status *actionwk) {
    if (actionwk->userflag.b.h < 0) {
        piston6_side(actionwk);
        return;
    }
    switch (actionwk->r_no0) {
    case 0:
        piston6_init(actionwk);
    case 2:
        piston6_move(actionwk);
        break;
    }
    actionsub(actionwk);
    frameout_s(actionwk);
}

void piston6_ridechk(sprite_status *actionwk) { ridechk(actionwk, &actwk[0]); }

void piston6_init(sprite_status *actionwk) {
    sprite_status *a1;

    actionwk->r_no0 += 2;
    actionwk->actflg |= 4;

    actionwk->sproffset = 832;
    actionwk->patbase = piston6pat;
    actionwk->sprvsize = 40;
    actionwk->sprhsize = 32;
    actionwk->state.piston.origin_x = actionwk->xposi.w.h;
    actionwk->state.piston.origin_y = actionwk->yposi.w.h;
    if (actwkchk(&a1) == 0)
        pis6_setdata(actionwk, a1, 32);
    if (actwkchk(&a1) == 0)
        pis6_setdata(actionwk, a1, -32);
}

void piston6_move(sprite_status *actionwk) {
    Sint16 d0;

    piston6_sub(actionwk);
    d0 = actionwk->state.piston.extension;
    d0 = -d0;
    d0 += actionwk->state.piston.origin_y;
    actionwk->yposi.w.h = d0;

    if (actionwk->state.piston.retracting != 0) {
        if (actionwk->state.piston.timer == 0)
            goto label1;
    }

    if (actionwk->state.piston.extension >= 33) {
        ride_on_clr(actionwk, &actwk[0]);
        return;
    }
label1:
    piston6_ridechk(actionwk);
}

void piston6_sub(sprite_status *actionwk) {
    if (actionwk->state.piston.timer != 0) {
        if (--actionwk->state.piston.timer != 0)
            return;
    }

    if (actionwk->state.piston.retracting != 0) {
        --actionwk->state.piston.extension;
        if ((Sint8)actionwk->state.piston.extension > 0)
            return;
        actionwk->state.piston.extension = actionwk->state.piston.retracting = 0;

        actionwk->state.piston.timer = 60;
    } else {

        actionwk->state.piston.extension += 8;
        if (actionwk->state.piston.extension < 80)
            return;
        actionwk->state.piston.extension = 80;
        actionwk->state.piston.retracting = 1;
        actionwk->state.piston.timer = 60;
    }
}

void pis6_setdata(sprite_status *actionwk, sprite_status *a1, Sint16 d0) {
    a1->actno = 32;
    a1->state.piston.parent_slot = actionwk - actwk;
    a1->userflag.b.h = -1;
    a1->xposi.w.h = actionwk->xposi.w.h + d0;
    a1->yposi.w.h = actionwk->yposi.w.h;
    a1->actflg |= 4;
    a1->patbase = piston6pat;
    a1->sprvsize = 40;

    a1->patno = 1;
}

void piston6_side(sprite_status *actionwk) {
    sprite_status *a1;

    a1 = &actwk[actionwk->state.piston.parent_slot];
    if (a1->actno != 32) {
        frameout(actionwk);
        return;
    }
    actionwk->yposi.w.h = a1->yposi.w.h;

    hitchk(actionwk, &actwk[0]);
    actionsub(actionwk);
}
