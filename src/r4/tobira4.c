#include "../equ.h"
#include "tobira4.h"
#include "../action.h"
#include "../actset.h"
#include "../ridechk.h"

#if defined(R41A)
#define SPRITE_TOBIRA4_BASE 512
#elif defined(R42A)
#define SPRITE_TOBIRA4_BASE 513
#else
#define SPRITE_TOBIRA4_BASE 506
#endif

static sprite_pattern pat0 = {1, {{-8, -64, 0, SPRITE_TOBIRA4_BASE}}};
static sprite_pattern pat1 = {1, {{-8, -32, 0, SPRITE_TOBIRA4_BASE + 1}}};
static sprite_pattern pat2 = {1, {{-64, -8, 0, SPRITE_TOBIRA4_BASE + 2}}};
sprite_pattern *tobira4pat[3] = {&pat0, &pat1, &pat2};

void tobira4(sprite_status *pActwk) {
    void (*tbl[4])(sprite_status *) = {&tobira4_init, &tobira4_move,
                                       &tobira4_chek, &tobira4_clse};

    tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s(pActwk);
}

void tobira4_init(sprite_status *pActwk) {
    Uint8 d0, d1;
    Uint8 tbl[20] = {64, 8, 128, 2,  64,  8, 128, 2,  8,   32,
                     64, 1, 8,   64, 128, 0, 8,   64, 128, 0};

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sproffset = 17472;
    pActwk->sprpri = 2;
    pActwk->patbase = tobira4pat;
    pActwk->state.door4.origin_x = pActwk->xposi.w.h;
    pActwk->state.door4.origin_y = pActwk->yposi.w.h;

    d1 = d0 = pActwk->userflag.b.h;
    d1 &= 15;
    pActwk->state.door4.switch_id = d1;
    d0 >>= 4;
    d0 &= 15;
    pActwk->state.door4.direction = d0;
    d0 <<= 2;
    pActwk->sprhsize = tbl[d0];
    pActwk->sprvsize = tbl[d0 + 1];
    pActwk->state.door4.limit = tbl[d0 + 2];
    pActwk->patno = tbl[d0 + 3];
}

void tobira4_move(sprite_status *pActwk) {
    Uint8 d0;

    d0 = pActwk->state.door4.switch_id;
    if (!(switchflag[d0] & 128)) {
        pActwk->state.door4.closing = 255;
    } else {
        pActwk->state.door4.closing = 0;
    }

    if (pActwk->state.door4.direction != 4) {
        if (pActwk->state.door4.travel) {
            pActwk->state.door4.closing = 0;
        }
    }
    pActwk->state.door4.player_x = actwk[0].xposi.w.h;
    pActwk->state.door4.player_y = actwk[0].yposi.w.h;
    tobira4_cnt(pActwk);
    hitchk(pActwk, &actwk[0]);

    if (pActwk->state.door4.direction != 4) {
        if (pActwk->state.door4.travel == pActwk->state.door4.limit) {
            pActwk->r_no0 += 2;
        }
    }
}

void cl_type1(sprite_status *pActwk) {
    sprite_status *pPlayerwk;
    Sint16 d0;

    pPlayerwk = &actwk[0];
    d0 = pActwk->yposi.w.h;
    if (d0 < pActwk->state.door4.player_y) {
        d0 = pPlayerwk->sprvsize;
        d0 += pPlayerwk->yposi.w.h;
        if (d0 >= pActwk->yposi.w.h)
            return;
        d0 -= pActwk->yposi.w.h;
        d0 *= -1;
        if (d0 < 16)
            return;
    } else {
        d0 = -pPlayerwk->sprvsize;
        d0 += pPlayerwk->yposi.w.h;
        if (d0 < pPlayerwk->yposi.w.h)
            return;
        d0 -= pPlayerwk->yposi.w.h;
        if (d0 < 8)
            return;
    }
    pActwk->r_no0 += 2;
}

void cl_type2(sprite_status *pActwk) {
    sprite_status *pPlayerwk;
    Sint16 d0;

    pPlayerwk = &actwk[0];
    d0 = pActwk->xposi.w.h;
    if (d0 < pActwk->state.door4.player_x) {
        d0 = pPlayerwk->sprhs;
        d0 += pPlayerwk->xposi.w.h;
        if (d0 >= pActwk->xposi.w.h)
            return;
        d0 -= pActwk->xposi.w.h;
        d0 *= -1;
        if (d0 < 8)
            return;
    } else {
        d0 = -pPlayerwk->sprhs;
        d0 += pPlayerwk->xposi.w.h;
        if (d0 < pActwk->xposi.w.h)
            return;
        d0 -= pActwk->xposi.w.h;
        if (d0 < 8)
            return;
    }
    pActwk->r_no0 += 2;
}

void tobira4_chek(sprite_status *pActwk) {
    void (*tbl[5])(sprite_status *) = {&cl_type1, &cl_type1, &cl_type2,
                                       &cl_type2, &cl_type2};

    tbl[pActwk->state.door4.direction](pActwk);
    hitchk(pActwk, &actwk[0]);
}

void tobira4_clse(sprite_status *pActwk) {
    pActwk->state.door4.closing = 255;
    tobira4_cnt(pActwk);
    if (pActwk->state.door4.travel == 0) {
        pActwk->r_no0 = 2;
    }
    hitchk(pActwk, &actwk[0]);
}

void type1(sprite_status *pActwk) {
    Sint16 d0;

    tobira4_sub(pActwk);
    d0 = (Uint16)pActwk->state.door4.travel;
    d0 *= -1;
    d0 += pActwk->state.door4.origin_x;
    pActwk->xposi.w.h = d0;
}

void type2(sprite_status *pActwk) {
    Sint16 d0;

    tobira4_sub(pActwk);
    d0 = (Uint16)pActwk->state.door4.travel;
    d0 += pActwk->state.door4.origin_x;
    pActwk->xposi.w.h = d0;
}

void type3(sprite_status *pActwk) {
    Sint16 d0;

    tobira4_sub(pActwk);
    d0 = (Uint16)pActwk->state.door4.travel;
    d0 *= -1;
    d0 += pActwk->state.door4.origin_y;
    pActwk->yposi.w.h = d0;
}

void type4(sprite_status *pActwk) {
    Sint16 d0;

    tobira4_sub(pActwk);
    d0 = (Uint16)pActwk->state.door4.travel;
    d0 += pActwk->state.door4.origin_y;
    pActwk->yposi.w.h = d0;
}

void tobira4_cnt(sprite_status *pActwk) {
    void (*tbl[5])(sprite_status *) = {&type1, &type2, &type3, &type4, &type3};

    tbl[pActwk->state.door4.direction](pActwk);
}

void tobira4_sub(sprite_status *pActwk) {
    if (pActwk->state.door4.closing) {
        if (pActwk->state.door4.travel >= 8) {
            pActwk->state.door4.travel -= 8;
            return;
        }
        pActwk->state.door4.travel = 0;
    } else {
        pActwk->state.door4.travel += 8;
        if (pActwk->state.door4.travel < pActwk->state.door4.limit)
            return;

        pActwk->state.door4.travel = pActwk->state.door4.limit;
    }
}
