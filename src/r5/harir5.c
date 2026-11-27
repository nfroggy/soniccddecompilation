#include "../equ.h"
#include "harir5.h"
#include "../action.h"
#include "../ridechk.h"
#include "coli5.h"

static void harir3_init(sprite_status *pActwk);
static void harir3_move(sprite_status *pActwk);
static void harir3_kind(sprite_status *pActwk);
static void harir3_ymv1(sprite_status *pActwk);
static void harir3_ymv2(sprite_status *pActwk);
static void harir3_xmv1(sprite_status *pActwk);
static void harir3_xmv2(sprite_status *pActwk);
static void harir3_sub(sprite_status *pActwk);

static sprite_pattern harir5_pat1 = {1, {{-16, -16, 0, 417}}};
static sprite_pattern harir5_pat2 = {1, {{-16, -16, 0, 418}}};
static sprite_pattern harir5_pat3 = {1, {{-16, -16, 0, 419}}};
static sprite_pattern harir5_pat4 = {1, {{-16, -16, 0, 420}}};
sprite_pattern *harir5pat[4] = {&harir5_pat1, &harir5_pat2, &harir5_pat3,
                                &harir5_pat4};

void harir5(sprite_status *pActwk) {
    sprite_status *pRideactwk;

    void (*harir3_acttbl[2])(sprite_status *) = {&harir3_init, &harir3_move};

    harir3_acttbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);

    if (pActwk->state.block4.linked_slot) {
        pRideactwk = &actwk[pActwk->state.block4.linked_slot];
        pActwk->xposi.w.h =
            pRideactwk->xposi.w.h + pActwk->state.block4.offset_x;
        pActwk->yposi.w.h =
            pRideactwk->yposi.w.h + pActwk->state.block4.offset_y;
    }

    if ((Uint16)((pActwk->state.block4.origin_x & 65408) -
                 ((Uint16)(scra_h_posit.w.h - 128) & 65408)) > 640) {
        if (pActwk->cdsts) {
            flagwork[time_flag + pActwk->cdsts * 3] &= 127;
        }
        frameout(pActwk);
    }
}

static void harir3_init(sprite_status *pActwk) {
    Uint8 bD0;

    Uint8 harir3sztbl[12] = {18, 12, 0, 18, 12, 131, 10, 14, 130, 10, 14, 130};

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sproffset = 1099;
    pActwk->sprpri = 3;
    pActwk->patbase = harir5pat;

    pActwk->state.block4.origin_x = pActwk->xposi.w.h;
    pActwk->state.block4.origin_y = pActwk->yposi.w.h;

    bD0 = pActwk->userflag.b.h & 3;
    pActwk->patno = bD0;
    pActwk->sprhsize = harir3sztbl[bD0 * 3];
    pActwk->sprvsize = harir3sztbl[bD0 * 3 + 1];
    pActwk->colino = harir3sztbl[bD0 * 3 + 2];

    harir3_move(pActwk);
}

static void harir3_move(sprite_status *pActwk) {
    harir3_kind(pActwk);

    if (pActwk->patno) {
        hitchk(pActwk, &actwk[0]);
    } else {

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
}

static void harir3_kind(sprite_status *pActwk) {
    void (*harir3_kndtbl[4])(sprite_status *) = {&harir3_ymv1, &harir3_ymv2,
                                                 &harir3_xmv1, &harir3_xmv2};

    if (pActwk->userflag.b.h & 4)
        harir3_kndtbl[pActwk->userflag.b.h & 3](pActwk);
}

static void harir3_ymv1(sprite_status *pActwk) {
    harir3_sub(pActwk);
    pActwk->yposi.w.h =
        (Sint16)(Uint16)pActwk->state.block4.travel + pActwk->state.block4.origin_y;
}

static void harir3_ymv2(sprite_status *pActwk) {
    harir3_sub(pActwk);
    pActwk->yposi.w.h =
        -(Sint16)(Uint16)pActwk->state.block4.travel + pActwk->state.block4.origin_y;
}

static void harir3_xmv1(sprite_status *pActwk) {
    harir3_sub(pActwk);
    pActwk->xposi.w.h =
        -(Sint16)(Uint16)pActwk->state.block4.travel + pActwk->state.block4.origin_x;
}

static void harir3_xmv2(sprite_status *pActwk) {
    harir3_sub(pActwk);
    pActwk->xposi.w.h =
        (Sint16)(Uint16)pActwk->state.block4.travel + pActwk->state.block4.origin_x;
}

static void harir3_sub(sprite_status *pActwk) {
    if (pActwk->state.block4.phase) {
        if (--pActwk->state.block4.phase)
            return;
    }

    if (pActwk->state.block4.part) {
        if (pActwk->state.block4.travel >= 8) {
            pActwk->state.block4.travel -= 8;
            return;
        }
        pActwk->state.block4.travel = 0;
        pActwk->state.block4.part = 0;
        pActwk->state.block4.phase = 60;
    } else {

        pActwk->state.block4.travel += 8;
        if (pActwk->state.block4.travel >= 32) {
            pActwk->state.block4.travel = 32;
            pActwk->state.block4.part = 1;
            pActwk->state.block4.phase = 60;
        }
    }
}
