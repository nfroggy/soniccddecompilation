#include "../equ.h"
#include "sasori.h"
#include "../action.h"
#include "../actset.h"
#include "../dircol.h"
#include "../loader2.h"
#include "../playsub.h"
#include "../suicide.h"

static void body_init(sprite_status *pActwk);
static void init_sub(sprite_status *pActwk0, sprite_status *pActwk1);
static void body_fall(sprite_status *pActwk);
static void body_move(sprite_status *pActwk);
static void body_waita(sprite_status *pActwk);
static void body_waita1(sprite_status *pActwk);
static void body_waitb(sprite_status *pActwk);
static void body_waitb1(sprite_status *pActwk);
static void body_waitc(sprite_status *pActwk);
static void body_waitc1(sprite_status *pActwk);
static void body_waitd(sprite_status *pActwk);
static void body_waitd1(sprite_status *pActwk);

static sprite_pattern pat00 = {
    3, {{-21, -3, 0, 493}, {-24, -16, 0, 494}, {-32, -4, 0, 495}}};
static sprite_pattern pat01 = {
    3, {{-25, -3, 0, 496}, {-24, -16, 0, 497}, {-28, -4, 0, 498}}};
static sprite_pattern pat02 = {
    3, {{-23, -3, 0, 499}, {-24, -16, 0, 500}, {-31, -4, 0, 501}}};
static sprite_pattern pat03 = {
    3, {{-24, -3, 0, 502}, {-24, -16, 0, 503}, {-30, -4, 0, 504}}};
static sprite_pattern pat04 = {1, {{-12, -8, 0, 505}}};
static sprite_pattern pat05 = {1, {{-8, -8, 0, 506}}};
static sprite_pattern pat06 = {1, {{-8, -8, 0, 507}}};
static sprite_pattern pat07 = {1, {{-8, -8, 0, 508}}};
sprite_pattern *pat_sasori_e[2] = {&pat00, &pat01};
sprite_pattern *pat_sasori_b[2] = {&pat02, &pat03};
sprite_pattern *pat_tail[2] = {&pat04, &pat05};
static sprite_pattern *pat_tama[2] = {&pat06, &pat07};
static Uint8 pchg00[4] = {29, 0, 1, 255};
static Uint8 *pchg[1] = {pchg00};
static Uint8 pchg_tama00[4] = {1, 0, 1, 255};
static Uint8 *pchg_tama[1] = {pchg_tama00};

void sasori(sprite_status *pActwk) {
    sprite_status *pMainwk;

    void (*tbl[11])(sprite_status *) = {
        &body_init,   &body_fall,  &body_move,   &body_waita,
        &body_waita1, &body_waitb, &body_waitb1, &body_waitc,
        &body_waitc1, &body_waitd, &body_waitd1};

    if (pActwk->userflag.b.l == 0) {
        if (enemy_suicide(pActwk))
            return;
        tbl[pActwk->r_no0 / 2](pActwk);
        patchg(pActwk, pchg);
        actionsub(pActwk);
        frameout_s00(pActwk, pActwk->state.scorpion.origin_x);
    } else {
        pMainwk = &actwk[pActwk->state.scorpion.parent_slot];
        if (pMainwk->actno != 33) {
            frameout(pActwk);
            return;
        }
        if (!(pActwk->userflag.b.l & 128)) {
            actionsub(pActwk);
            return;
        }

        pActwk->xposi.l += pActwk->state.scorpion.velocity_x;
        patchg(pActwk, pchg_tama);
        actionsub(pActwk);
        frameout_s(pActwk);
    }
}

static void body_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->sprpri = 3;
    pActwk->sprhs = 24;
    pActwk->sprhsize = 24;
    pActwk->sprvsize = 12;
    pActwk->colino = 49;
    pActwk->state.scorpion.origin_x = pActwk->xposi.w.h;
    pActwk->patbase = pat_sasori_e;
    pActwk->state.scorpion.velocity_x = -65536;
    pActwk->state.scorpion.tail_offset = 3;
    if (pActwk->userflag.b.h) {
        pActwk->patbase = pat_sasori_b;
        pActwk->state.scorpion.velocity_x = -32768;
        pActwk->state.scorpion.tail_offset = 7;
    }

    pActwk->actflg |= 4;
    pActwk->sproffset = 9142;
}

static void init_sub(sprite_status *pActwk0, sprite_status *pActwk1) {
    pActwk1->actno = pActwk0->actno;
    pActwk1->xposi.w.h = pActwk0->xposi.w.h;
    pActwk1->yposi.w.h = pActwk0->yposi.w.h;
    pActwk1->sprpri = pActwk0->sprpri;
    pActwk1->state.scorpion.parent_slot = (Uint16)(pActwk0 - actwk);

    pActwk1->actflg |= 4;
    pActwk1->sproffset = 9142;
}

static void body_fall(sprite_status *pActwk) {
    sprite_status *pNewActwk;
    Sint16 d1;

    ++pActwk->yposi.w.h;
    d1 = emycol_d(pActwk);
    if (d1 < 0) {
        pActwk->yposi.w.h += d1;
        pActwk->r_no0 += 2;
        if (actwkchk2(pActwk, &pNewActwk) != 0) {
            frameout(pActwk);
            return;
        }
        pActwk->state.scorpion.tail_slot = (Uint16)(pNewActwk - actwk);
        pNewActwk->userflag.b.l = 1;
        pNewActwk->sprhs = 24;
        pNewActwk->sprhsize = 24;
        pNewActwk->sprvsize = 16;
        pNewActwk->patbase = pat_tail;
        pNewActwk->patno = pActwk->userflag.b.h;
        init_sub(pActwk, pNewActwk);
        --pNewActwk->sprpri;
    }
}

static void body_move(sprite_status *pActwk) {
    sprite_status *pTailwk;
    sprite_status *pPlayerwk;
    Sint16 d0, d1;
    Sint16 carry_flag;
    Uint8 bd0, bd1;

    pActwk->xposi.l += pActwk->state.scorpion.velocity_x;
    d0 = pActwk->xposi.w.h;
    d0 -= pActwk->state.scorpion.origin_x;
    if (d0 < 0) {
        d0 *= -1;
    }
    if (d0 >= 80)
        goto label1;
    d1 = emycol_d(pActwk);
    d0 = d1;
    d0 += 7;
    if ((Uint16)d0 >= 14)
        goto label1;
    d0 -= 14;
    pActwk->yposi.w.h += d1;
    pTailwk = &actwk[pActwk->state.scorpion.tail_slot];
    pTailwk->xposi.w.h = pActwk->xposi.w.h;
    pTailwk->yposi.w.h = pActwk->yposi.w.h;
    pTailwk->xposi.w.h += pActwk->state.scorpion.tail_offset;
    pTailwk->yposi.w.h -= 16;
    pPlayerwk = &actwk[0];

    d0 = pPlayerwk->yposi.w.h;
    d0 -= pActwk->yposi.w.h;
    d0 += 40;
    if ((Uint16)d0 >= 80) {
        carry_flag = 0;
        d0 -= 80;
    } else {
        carry_flag = 1;
        d0 = pPlayerwk->xposi.w.h;
        d0 -= pActwk->xposi.w.h;
        d1 = d0;
        d1 += 80;
        if ((Uint16)d1 >= 160) {
            carry_flag = 0;
        } else {
            carry_flag = 1;
        }
    }

    if (carry_flag) {
        pActwk->r_no0 += 2;
        if (d0 < 0)
            bd0 = 255;
        else
            bd0 = 0;
        if (pActwk->state.scorpion.velocity_x < 0)
            bd1 = 255;
        else
            bd1 = 0;
        bd0 ^= bd1;
        if (bd0)
            goto label1;
    }
    return;
label1:
    pActwk->xposi.l -= pActwk->state.scorpion.velocity_x;
    pActwk->state.scorpion.velocity_x *= -1;
    pActwk->state.scorpion.tail_offset *= -1;
    pTailwk = &actwk[pActwk->state.scorpion.tail_slot];
    pActwk->actflg ^= 1;
    pTailwk->actflg ^= 1;
    pActwk->cddat ^= 1;
    pTailwk->cddat ^= 1;
}

static void body_waita(sprite_status *pActwk) {
    sprite_status *pTailwk;

    pActwk->r_no0 += 2;
    pActwk->state.scorpion.timer = 30;
    pTailwk = &actwk[pActwk->state.scorpion.tail_slot];
    pTailwk->xposi.w.h = pActwk->xposi.w.h;
    pTailwk->yposi.w.h = pActwk->yposi.w.h;
    pTailwk->xposi.w.h += pActwk->state.scorpion.tail_offset;
    pTailwk->yposi.w.h -= 16;

    body_waita1(pActwk);
}

static void body_waita1(sprite_status *pActwk) {
    sprite_status *pTailwk;
    Sint16 d0;

    --pActwk->state.scorpion.timer;
    if (pActwk->state.scorpion.timer == 0) {
        pActwk->r_no0 += 2;
        pTailwk = &actwk[pActwk->state.scorpion.tail_slot];
        pTailwk->yposi.w.h -= 5;
        d0 = 5;
        if (pActwk->state.scorpion.velocity_x >= 0) {
            d0 *= -1;
        }
        pTailwk->xposi.w.h += d0;
    }
}

static void body_waitb(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->state.scorpion.timer = 10;

    body_waitb1(pActwk);
}

static void body_waitb1(sprite_status *pActwk) {
    sprite_status *pNewActwk;
    Sint32 d1;
    Sint16 d0;

    --pActwk->state.scorpion.timer;
    if (pActwk->state.scorpion.timer == 0) {
        pActwk->r_no0 += 2;
        if (pActwk->userflag.b.h == 0) {
            if (actwkchk(&pNewActwk) == 0) {
                pNewActwk->userflag.b.l = -1;
                pNewActwk->sprhs = 16;
                pNewActwk->sprhsize = 16;
                pNewActwk->sprvsize = 16;
                pNewActwk->colino = 178;
                pNewActwk->patbase = pat_tama;
                init_sub(pActwk, pNewActwk);
                pNewActwk->yposi.w.h -= 24;
                d0 = -4;
                d1 = -196608;
                if (pActwk->state.scorpion.velocity_x >= 0) {
                    d0 *= -1;
                    d1 *= -1;
                }
                pNewActwk->xposi.w.h += d0;
                pNewActwk->state.scorpion.velocity_x = d1;
                if (pActwk->actflg & 128) {
                    soundset(160);
                }
            }
        }
    }
}

static void body_waitc(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->state.scorpion.timer = 30;

    body_waitc1(pActwk);
}

static void body_waitc1(sprite_status *pActwk) {
    sprite_status *pTailwk;
    Sint16 d0;

    --pActwk->state.scorpion.timer;
    if (pActwk->state.scorpion.timer == 0) {
        pActwk->r_no0 += 2;
        pTailwk = &actwk[pActwk->state.scorpion.tail_slot];
        pTailwk->yposi.w.h += 5;
        d0 = 5;
        if (pActwk->state.scorpion.velocity_x >= 0) {
            d0 *= -1;
        }
        pTailwk->xposi.w.h -= d0;
    }
}

static void body_waitd(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->state.scorpion.timer = 30;

    body_waitd1(pActwk);
}

static void body_waitd1(sprite_status *pActwk) {
    --pActwk->state.scorpion.timer;
    if (pActwk->state.scorpion.timer == 0) {
        pActwk->r_no0 = 4;
    }
}
