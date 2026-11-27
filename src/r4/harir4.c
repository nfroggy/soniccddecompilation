#include "../equ.h"
#include "harir4.h"
#include "../action.h"
#include "../actset.h"
#include "../loader2.h"
#include "../ridechk.h"
#include "coli4.h"

#if defined(R41A) || defined(R42A)
#define SPRITE_HARIR4_BASE 443
#elif defined(R41B) || defined(R41C)
#define SPRITE_HARIR4_BASE 431
#elif defined(R41D)
#define SPRITE_HARIR4_BASE 466
#else
#define SPRITE_HARIR4_BASE 429
#endif

sprite_pattern harir4_pat0 = {1, {{-16, -16, 0, SPRITE_HARIR4_BASE}}};
sprite_pattern harir4_pat1 = {1, {{-16, -16, 0, SPRITE_HARIR4_BASE + 1}}};
sprite_pattern *harir4pat[2] = {&harir4_pat0, &harir4_pat1};

void harir4(sprite_status *pActwk) {
    sprite_status *pRideactwk;

    void (*harir4_acttbl[2])(sprite_status *) = {&harir4_init, &harir4_move};

    harir4_acttbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);

    if (pActwk->state.block4.linked_slot) {
        pRideactwk = &actwk[pActwk->state.block4.linked_slot];
        if (!pRideactwk->actno) {
            frameout(pActwk);
            return;
        }

        pActwk->xposi.w.h = pRideactwk->xposi.w.h + (Uint8)pActwk->state.block4.offset_x;
        pActwk->yposi.w.h = pRideactwk->yposi.w.h + (Uint8)pActwk->state.block4.offset_y;
    }

    frameout_s00(pActwk, pActwk->state.block4.origin_x);
}

void harir4_ridechk(sprite_status *pActwk) {
    if (pActwk->patno) {
        hitchk(pActwk, &actwk[0]);
        return;
    }

    if (hitchk(pActwk, &actwk[0])) {
        if (pActwk->cddat & 8) {
            if (!plpower_a) {
                if (!plpower_m) {
                    if (actwk[0].r_no0 < 4) {
                        if (!actwk[0].player.hurt_timer) {
                            actwk[0].yposi.l -= actwk[0].yspeed.w << 8;
                            playdamageset(&actwk[0], pActwk);
                        }
                    }
                }
            }
        }
    }
}

void harir4_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sproffset = 928;
    pActwk->sprpri = 4;
    pActwk->patbase = harir4pat;
    if (!pActwk->state.block4.origin_x) {
        pActwk->state.block4.origin_x = pActwk->xposi.w.h;
    }
    pActwk->state.block4.origin_y = pActwk->yposi.w.h;
    pActwk->sprhsize = 18;
    pActwk->sprvsize = 12;
    if (pActwk->userflag.b.h) {
        pActwk->patno = 1;
        pActwk->colino = 131;
    }

    harir4_move(pActwk);
}

void harir4_move(sprite_status *pActwk) {
    if (pActwk->userflag.b.h != 1) {
        harir4_sub(pActwk);
        pActwk->yposi.w.h = pActwk->state.block4.travel + pActwk->state.block4.origin_y;
    }

    harir4_ridechk(pActwk);
}

void harir4_sub(sprite_status *pActwk) {
    if (pActwk->state.block4.phase) {
        if (--pActwk->state.block4.phase)
            return;
        if (pActwk->actflg & 128)
            soundset(183);
    }

    if (pActwk->state.block4.step) {

        if (pActwk->state.block4.travel < 8) {
            pActwk->state.block4.travel = 0;
            pActwk->state.block4.step = 0;
            pActwk->state.block4.phase = 60;
        } else
            pActwk->state.block4.travel -= 8;
    } else {
        if ((char)(pActwk->state.block4.travel += 8) >= 32) {
            pActwk->state.block4.travel = 32;
            pActwk->state.block4.step = 1;
            pActwk->state.block4.phase = 60;
        }
    }
}
