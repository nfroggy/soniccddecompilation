#include "../equ.h"
#include "branko7.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"
#include "../ridechk.h"

#if defined(R73C) || defined(R73D)
#define SPRITE_BRANKO7_BASE 403
#else
#define SPRITE_BRANKO7_BASE 404
#endif

static void branko7_ridechk(sprite_status *pActwk);
static void branko7_init(sprite_status *pActwk);
static void branko7_move(sprite_status *pActwk);
static void branko7_posiset(sprite_status *pActwk);
static void branko7_posiset2(sprite_status *pActwk, Uint8 dirwk);

static Sint16 branko7_initbl[32] = {
    -16384, 2,  256,  -256, -16384, 2,  256,  -256, -16384, -2, -256, 256,
    -24576, 3,  384,  -384, -32768, -2, -256, 256,  -32768, 2,  256,  -256,
    -32768, -1, -256, 0,    -32768, 1,  256,  0};
static sprite_pattern pat0 = {1, {{-8, -8, 0, SPRITE_BRANKO7_BASE}}};
static sprite_pattern pat1 = {1, {{-32, -8, 0, SPRITE_BRANKO7_BASE + 1}}};
static sprite_pattern pat2 = {1, {{-8, -8, 0, SPRITE_BRANKO7_BASE + 2}}};
sprite_pattern *branko7pat[3] = {&pat0, &pat1, &pat2};
static void (*branko7_act_tbl[2])(sprite_status *) = {&branko7_init,
                                                      &branko7_move};

void branko7(sprite_status *pActwk) {
    branko7_act_tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s00(pActwk, pActwk->state.swing.pivot_x);
}

void branko7_ridechk(sprite_status *pActwk) {
    pActwk->sprvsize = 8;

    if (!hitchk(pActwk, &actwk[0])) {
        pActwk->sprvsize = 12;

        if (!hitchk(pActwk, &actwk[0])) {
            pActwk->sprvsize = 8;
            return;
        }
    }

    pActwk->sprvsize = 8;

    if (pActwk->yposi.w.h >= actwk[0].yposi.w.h) {
        actwk[0].yposi.w.h = pActwk->yposi.w.h -
                             (Sint16)(char)pActwk->sprvsize -
                             (Sint16)(char)actwk[0].sprvsize + 2;
    }
}

void branko7_init(sprite_status *pActwk) {
    Sint32 flagwk, flagcnt;
    sprite_status *pNewact;
    Sint16 *pIniTbl;

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->patbase = branko7pat;
    pActwk->sproffset = 870;
    pActwk->sprhsize = 32;
    pActwk->sprvsize = 8;

    if (!pActwk->state.swing.link_index) {
        pActwk->state.swing.pivot_x = pActwk->xposi.w.h;
        pActwk->state.swing.pivot_y = pActwk->yposi.w.h;

        flagwk = flagcnt = 0;
        flagwk = pActwk->userflag.b.h & 15;
        pActwk->state.swing.link_count = flagwk;

        for (flagcnt = flagwk - 1; flagcnt >= 0; --flagcnt, --flagwk) {

            if (actwkchk(&pNewact) == 0) {
                pNewact->actno = 32;
                pNewact->state.swing.pivot_x = pActwk->state.swing.pivot_x;

                pNewact->state.swing.pivot_y = pActwk->state.swing.pivot_y;

                pNewact->userflag.b.h = pActwk->userflag.b.h;
                pNewact->state.swing.link_count = pActwk->state.swing.link_count;
                pNewact->state.swing.link_index = flagwk;
                pNewact->patno = 2;

                if (pActwk->state.swing.link_count == flagwk) {
                    pNewact->patno = 1;
                    pNewact->colino = 169;
                }
            }
        }
    }

    flagwk = pActwk->userflag.b.h & 240;
    flagwk >>= 1;
    pIniTbl = &branko7_initbl[flagwk / 2];
    pActwk->state.swing.angle = *pIniTbl++;
    pActwk->state.swing.acceleration = *pIniTbl++;
    pActwk->state.swing.forward_limit = *pIniTbl++;
    pActwk->state.swing.return_limit = *pIniTbl++;

    branko7_move(pActwk);
}

void branko7_move(sprite_status *pActwk) {
    Sint32 lXpos, lYpos;

    lXpos = pActwk->xposi.l;
    lYpos = pActwk->yposi.l;

    branko7_posiset(pActwk);

    if (pActwk->state.swing.link_count == pActwk->state.swing.link_index) {
        pActwk->xspeed.w = pActwk->xposi.l - lXpos >> 8;
        pActwk->yspeed.w = pActwk->yposi.l - lYpos >> 8;
        branko7_ridechk(pActwk);
    }
}

void branko7_posiset(sprite_status *pActwk) {
    Sint16 spdwk;

    if (!pActwk->state.swing.returning) {
        spdwk = pActwk->state.swing.angular_speed + pActwk->state.swing.acceleration;

        pActwk->state.swing.angular_speed = spdwk;
        pActwk->state.swing.angle += spdwk;
        if (spdwk == pActwk->state.swing.forward_limit) {
            pActwk->state.swing.returning = 1;
        }
    } else {
        spdwk = pActwk->state.swing.angular_speed - pActwk->state.swing.acceleration;

        pActwk->state.swing.angular_speed = spdwk;
        pActwk->state.swing.angle += spdwk;
        if (spdwk == pActwk->state.swing.return_limit) {
            pActwk->state.swing.returning = 0;
        }
    }

    branko7_posiset2(pActwk, pActwk->state.swing.angle >> 8);
}

void branko7_posiset2(sprite_status *pActwk, Uint8 dirwk) {
    Sint16 usrwk;
    int_union sinwk, coswk;

    sinwk.l = coswk.l = 0;
    sinset(dirwk, &sinwk.w.l, &coswk.w.l);
    usrwk = pActwk->state.swing.link_index;
    usrwk <<= 4;
    sinwk.l *= usrwk;
    coswk.l *= usrwk;

    sinwk.l >>= 4;
    sinwk.w.l >>= 4;
    coswk.l >>= 4;
    coswk.w.l >>= 4;
    pActwk->yposi.w.h = coswk.w.l + pActwk->state.swing.pivot_y;
    pActwk->xposi.w.h = sinwk.w.l + pActwk->state.swing.pivot_x;
}
