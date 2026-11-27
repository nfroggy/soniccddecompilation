#include "../equ.h"
#include "../action.h"
#include "../actset.h"
#include "../ridechk.h"
#include "baneiwa.h"

typedef struct {
    Uint8 a;
    char b;
    Sint16 c;
} move_data;

static void baneiwa_init(sprite_status *pActwk);
static void baneiwa_move(sprite_status *pActwk);

static sprite_pattern pat0 = {1, {{-16, -32, 0, 500}}};
sprite_pattern *baneiwapat[1] = {&pat0};

void baneiwa(sprite_status *pActwk) {
    sprite_status *pRideAct;
    void (*tbl[2])(sprite_status *) = {&baneiwa_init, &baneiwa_move};

    tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    if (pActwk->state.block4.part) {
        pRideAct = &actwk[pActwk->state.block4.linked_slot];
        if (pRideAct->actno != 72) {
            frameout(pActwk);
        }
    } else {
        frameout_s(pActwk);
    }
}

static void baneiwa_init(sprite_status *pActwk) {
    sprite_status *pNewActwk;

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sproffset = 17514;
    pActwk->sprpri = 3;
    pActwk->patbase = baneiwapat;
    pActwk->sprhsize = 16;
    pActwk->sprvsize = 32;

    if (pActwk->state.block4.part == 0) {
        if (actwkchk(&pNewActwk) == 0) {
            pNewActwk->actno = 72;
            pNewActwk->xposi.w.h = pActwk->xposi.w.h + 32;
            pNewActwk->yposi.w.h = pActwk->yposi.w.h;
            pNewActwk->state.block4.part = 1;

            pNewActwk->state.block4.linked_slot = (Uint16)(pActwk - actwk);
        }
    }
}

static void baneiwa_move(sprite_status *pActwk) {
    Sint16 d0;
    Sint16 d1;
    Uint8 index;

    move_data baneiwa_mvtbl[4] = {
        {128, -4, 512}, {128, -4, 0}, {128, 4, -512}, {128, 4, 0}};

    if (pActwk->yspeed.w < 0) {

        ride_on_chk(pActwk, &actwk[0]);
    }
    if (pActwk->state.block4.phase) {
        pActwk->yposi.l += pActwk->yspeed.w << 8;
        pActwk->yspeed.w += pActwk->state.block4.motion_speed;
        --pActwk->state.block4.phase;
        if (pActwk->state.block4.phase)
            goto label1;

        ++pActwk->state.block4.step;
        if (pActwk->state.block4.step != 4)
            goto label1;

        pActwk->state.block4.step = 0;
        goto label1;
    }

    index = pActwk->state.block4.step;
    pActwk->state.block4.phase = baneiwa_mvtbl[index].a;
    d0 = baneiwa_mvtbl[index].b;
    d1 = baneiwa_mvtbl[index].c;
    if (pActwk->state.block4.part) {
        d0 *= -1;
        d1 *= -1;
    }
    pActwk->state.block4.motion_speed = d0;
    pActwk->yspeed.w = d1;
label1:
    if (pActwk->yspeed.w >= 0) {

        ride_on_chk(pActwk, &actwk[0]);
    }
}
