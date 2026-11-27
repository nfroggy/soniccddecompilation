#include "equ.h"
#include "branko1.h"
#include "action.h"
#include "actset.h"
#include "dummy.h"
#include "etc.h"
#include "ridechk.h"

static void branko1_init(sprite_status *pActwk);
static void branko1_move(sprite_status *pActwk);
static void branko1_posiset(sprite_status *pActwk);
static void branko1_ridechk(sprite_status *pActwk);

#if defined(R12A) || defined(R12B)
#define SPRITE_BRANKO1_BASE 524
#define SPRITE_BRANKO1_MIDDLE_XOFF -24
#define BRANKO1_INITBL_AREA1_2 -256
#elif defined(R12C) || defined(R12D)
#define SPRITE_BRANKO1_BASE 515
#define SPRITE_BRANKO1_MIDDLE_XOFF -24
#define BRANKO1_INITBL_AREA1_2 -256
#else
#define SPRITE_BRANKO1_BASE 515
#define SPRITE_BRANKO1_MIDDLE_XOFF -8
#define BRANKO1_INITBL_AREA1_2 -512
#endif

static sprite_pattern pat0 = {1, {{-8, -8, 0, SPRITE_BRANKO1_BASE}}};
static sprite_pattern pat1 = {
    1, {{SPRITE_BRANKO1_MIDDLE_XOFF, -8, 0, SPRITE_BRANKO1_BASE + 1}}};
static sprite_pattern pat2 = {1, {{-8, -8, 0, SPRITE_BRANKO1_BASE + 2}}};
sprite_pattern *branko1pat[3] = {&pat0, &pat1, &pat2};
static void (*branko1_move_tbl[2])(sprite_status *) = {&branko1_init,
                                                       &branko1_move};
static const brankodata branko1_initbl[8] = {
    {-16384, 8, 512, -512},
    {-16384, 2, 256, -256},
    {-16384, -2, BRANKO1_INITBL_AREA1_2, 256},
    {-24576, 3, 384, -384},
    {-32768, -2, -256, 256},
    {-32768, 2, 256, -256},
    {-32768, -1, -256, 0},
    {-32768, 1, 256, 0}};

void branko1(sprite_status *pActwk) {
    branko1_move_tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s00(pActwk, pActwk->state.swing.pivot_x);
}

static void branko1_init(sprite_status *pActwk) {
    swing_state *swing = &pActwk->state.swing;
    const brankodata *motion = &branko1_initbl[((Uint8)pActwk->userflag.b.h >> 4) & 7];
    sprite_status *pNewact;

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->patbase = branko1pat;

    pActwk->sprhsize = 24;
    pActwk->sprvsize = 8;

    if (swing->link_index == 0) {
        swing->pivot_x = pActwk->xposi.w.h;
        swing->pivot_y = pActwk->yposi.w.h;
        swing->link_count = (Uint8)pActwk->userflag.b.h & 15;

        for (Uint8 link = swing->link_count; link > 0; --link) {
            if (actwkchk(&pNewact) != 0)
                break;
            pNewact->actno = pActwk->actno;
            pNewact->userflag.b.h = pActwk->userflag.b.h;
            pNewact->state.swing.pivot_x = swing->pivot_x;
            pNewact->state.swing.pivot_y = swing->pivot_y;
            pNewact->state.swing.link_count = swing->link_count;
            pNewact->state.swing.link_index = link;
            pNewact->patno = link == swing->link_count ? 1 : 2;
        }
    }

    swing->angle = (Uint16)motion->angle;
    swing->acceleration = motion->accel;
    swing->forward_limit = motion->area1;
    swing->return_limit = motion->area2;

    branko1_move(pActwk);
}

static void branko1_move(sprite_status *pActwk) {
    Sint16 previous_x = pActwk->xposi.w.h;
    Sint16 previous_y = pActwk->yposi.w.h;

    branko1_posiset(pActwk);
    if (pActwk->state.swing.link_count == pActwk->state.swing.link_index) {
        pActwk->xspeed.w = ((Sint32)pActwk->xposi.w.h - previous_x) * 256;
        pActwk->yspeed.w = ((Sint32)pActwk->yposi.w.h - previous_y) * 256;
        branko1_ridechk(pActwk);
    }
}

static Sint16 link_offset(Sint16 direction, Uint8 link_index) {
    /* Links are 16 pixels apart. The original arithmetic shift rounds down. */
    Sint32 offset = (Sint32)direction * link_index;
    return offset / 16 - (offset % 16 < 0);
}

static void branko1_posiset(sprite_status *pActwk) {
    swing_state *swing = &pActwk->state.swing;
    Sint16 sinwk, coswk;
    Sint16 limit = swing->returning ? swing->return_limit : swing->forward_limit;

    swing->angular_speed += swing->returning ? -swing->acceleration : swing->acceleration;
    swing->angle += swing->angular_speed;
    if (swing->angular_speed == limit)
        swing->returning = !swing->returning;

    sinset(swing->angle >> 8, &sinwk, &coswk);
    pActwk->xposi.w.h = swing->pivot_x + link_offset(sinwk, swing->link_index);
    pActwk->yposi.w.h = swing->pivot_y + link_offset(coswk, swing->link_index);
}

static void branko1_ridechk(sprite_status *pActwk) {
    sprite_status *pPlayerwk;
    Sint32 i;

    for (i = 0; i < 2; ++i) {
        pPlayerwk = &actwk[i];
        pActwk->sprvsize = 8;

        if (ridechk(pActwk, pPlayerwk) == 0) {
            pActwk->sprvsize = 12;

            if (ridechk(pActwk, pPlayerwk) == 0)
                goto label1;
        }

        pActwk->sprvsize = 8;
        if (pActwk->yposi.w.h >= pPlayerwk->yposi.w.h) {

            pPlayerwk->yposi.w.h = pActwk->yposi.w.h -
                                   (Sint8)pActwk->sprvsize -
                                   (Sint8)pPlayerwk->sprvsize + 2;
        }

    label1:
        pActwk->sprvsize = 8;
    }
}
