#include "../equ.h"
#include "friend3.h"
#include "../action.h"
#include "../actset.h"
#include "../dircol.h"
#include "../etc.h"
#include "../playsub.h"
#include "../suicide.h"

#if defined(R31A) || defined(R31B) || defined(R32A)
#define SPRITE_FRIEND3_BASE 538
#elif defined(R33C) || defined(R33D)
#define SPRITE_FRIEND3_BASE 542
#else
#define SPRITE_FRIEND3_BASE 491
#endif

static void t_init(sprite_status *actionwk);
static void t_move(sprite_status *actionwk);
static void t_movie(sprite_status *actionwk);
static void t_roll(sprite_status *actionwk, Sint16 d2, Sint16 d3);
static void p_init(sprite_status *actionwk);
static void p_move(sprite_status *actionwk);
static void p_movie(sprite_status *actionwk);
static void set_sproffset(sprite_status *actionwk);

static sprite_pattern patnull = {1, {{0, 0, 0, 0}}};
static sprite_pattern pat00 = {1, {{-8, -8, 0, SPRITE_FRIEND3_BASE}}};
static sprite_pattern pat01 = {1, {{-8, -8, 0, SPRITE_FRIEND3_BASE + 1}}};
static sprite_pattern pat02 = {1, {{-8, -12, 0, SPRITE_FRIEND3_BASE + 2}}};
static sprite_pattern pat03 = {1, {{-8, -12, 0, SPRITE_FRIEND3_BASE + 3}}};
static sprite_pattern pat04 = {1, {{-8, -12, 0, SPRITE_FRIEND3_BASE + 4}}};
static sprite_pattern pat05 = {1, {{-8, -4, 0, SPRITE_FRIEND3_BASE + 5}}};
static sprite_pattern *pat_friend0[3] = {&pat00, &pat01, &patnull};
static sprite_pattern *pat_friend1[5] = {&pat02, &pat03, &patnull, &pat04,
                                         &pat05};
static char p00[4] = {3, 0, 1, -1};
static char p01[30] = {0, 0, 0, 2, 0, 0, 2, 1, 1, 2, 2, 1, 1, 2, 2,
                       0, 0, 2, 0, 0, 2, 1, 1, 2, 2, 1, 1, 2, 2, -1};
static char p10[58] = {0, 3, 3, 2, 3, 3, 2, 3, 3, 2, 3, 3, 2, 3, 3,
                       2, 2, 3, 3, 2, 2, 3, 3, 2, 2, 3, 3, 2, 2, 4,
                       4, 2, 4, 4, 2, 4, 4, 2, 4, 4, 2, 4, 4, 2, 2,
                       4, 4, 2, 2, 4, 4, 2, 2, 4, 4, 2, 2, -1};
static char *pchg0[2] = {p00, p01};
static char *pchg1[1] = {p10};
static const Uint16 tbl0sproffset[11] = {1943, 986, 986, 0, 1943, 986,
                                   986,  0,   0,   0, 986};

void friend(sprite_status *actionwk) {

    if (friend_suicide(actionwk) == -1)
        return;

    if (actionwk->userflag.b.h & 127)
        pocky(actionwk);
    else
        inco(actionwk);
}

void inco(sprite_status *actionwk) {
    switch (actionwk->r_no0) {
    case 0:
        t_init(actionwk);
        break;
    case 2:
        t_move(actionwk);
        break;
    case 4:
        t_movie(actionwk);
        break;
    }
}

static void t_init(sprite_status *actionwk) {
    actionwk->r_no0 += 2;
    actionwk->actflg = 4;

    actionwk->sprvsize = 8;
    actionwk->sprhs = 8;
    actionwk->sprpri = 1;
    actionwk->sprhsize = 8;
    actionwk->patbase = pat_friend0;
    actionwk->state.animal.origin_x = actionwk->xposi.w.h;
    actionwk->state.animal.origin_y = actionwk->yposi.w.h;
    actionwk->actflg ^= 1, actionwk->cddat ^= 1;
    set_sproffset(actionwk);

    if (actionwk->userflag.b.h < 0) {
        actionwk->r_no0 += 2;
        actionwk->mstno.b.h = 1;
        actionwk->sprpri = 3;
    } else {
        actionwk->sprpri = 1;
        actionwk->sproffset |= 32768;
        actionwk->state.animal.angle = 1;
        actionwk->state.animal.angle_step = 1;
    }
}

static void t_move(sprite_status *actionwk) {
    char d0, d1;

    t_roll(actionwk, 1, 1);
    d1 = d0 = (char)actionwk->state.animal.angle + (char)actionwk->state.animal.angle_step;
    d1 += 126;
    if (d1 >= 0) {
        d0 = actionwk->state.animal.angle;
        actionwk->state.animal.angle_step = -actionwk->state.animal.angle_step;
        actionwk->actflg ^= 1, actionwk->cddat ^= 1;
    }

    actionwk->state.animal.angle = d0;
    patchg(actionwk, (Uint8 **)pchg0);
    actionsub(actionwk);
    frameout_s00(actionwk, actionwk->state.animal.origin_x);
}

static void t_movie(sprite_status *actionwk) {
    sprite_status *a1;

    a1 = &actwk[actionwk->movie_child.parent_slot];
    if (a1->actno != 56 || a1->movie_parent.destroyed) {
        frameout(actionwk);
        return;
    }
    t_roll(actionwk, 3, 4);
    actionwk->state.animal.angle += 4;
    if (!(actionwk->state.animal.angle & 127))
        actionwk->actflg ^= 1, actionwk->cddat ^= 1;

    patchg(actionwk, (Uint8 **)pchg0);
    actionsub(actionwk);
}

static void t_roll(sprite_status *actionwk, Sint16 d2, Sint16 d3) {
    Sint16 sin, cos;

    sinset(actionwk->state.animal.angle, &sin, &cos);
    cos >>= d2;
    sin >>= d3;
    actionwk->xposi.w.h = cos + actionwk->state.animal.origin_x;
    actionwk->yposi.w.h = sin + actionwk->state.animal.origin_y;
}

void pocky(sprite_status *actionwk) {
    switch (actionwk->r_no0) {
    case 0:
        p_init(actionwk);
        break;
    case 2:
        p_move(actionwk);
        break;
    case 4:
        p_move(actionwk);
        break;
    case 6:
        p_rev(actionwk);
        break;
    case 8:
        p_movie(actionwk);
        break;
    }
}

static void p_init(sprite_status *actionwk) {
    actionwk->r_no0 += 2;
    actionwk->actflg |= 4;
    actionwk->sprvsize = 12;
    actionwk->sprhs = 8;
    actionwk->sprpri = 4;
    actionwk->sprhsize = 8;
    actionwk->patbase = pat_friend1;

    set_sproffset(actionwk);
    if (actionwk->userflag.b.h < 0) {
        actionwk->r_no0 = 8;
        actionwk->actflg ^= 1, actionwk->cddat ^= 1;
    } else {
        actionwk->state.animal.velocity_x = 65536;
        actionwk->state.animal.velocity_y = -0x40000;
    }
}

static void p_move(sprite_status *actionwk) {
    Sint16 d1;

    actionwk->xposi.l += actionwk->state.animal.velocity_x;
    actionwk->yposi.l += actionwk->state.animal.velocity_y;

    actionwk->state.animal.velocity_y += 8192;
    if (actionwk->state.animal.velocity_y < 0)
        actionwk->patno = 0;
    else
        actionwk->patno = 1;
    d1 = emycol_d(actionwk);
    if (d1 < 0) {
        actionwk->r_no0 += 2;
        actionwk->yposi.w.h += d1;
        actionwk->state.animal.velocity_y = -0x40000;
    }
    p_end(actionwk);
}

void p_end(sprite_status *actionwk) {
    actionsub(actionwk);
    frameout_s(actionwk);
}

void p_rev(sprite_status *actionwk) {
    actionwk->r_no0 = 2;
    actionwk->state.animal.velocity_x = -actionwk->state.animal.velocity_x;

    actionwk->actflg ^= 1, actionwk->cddat ^= 1;
    p_end(actionwk);
}

static void p_movie(sprite_status *actionwk) {
    sprite_status *a1;

    a1 = &actwk[actionwk->movie_child.parent_slot];
    if (a1->actno != 56 || a1->movie_parent.destroyed) {
        frameout(actionwk);
        return;
    }
    patchg(actionwk, (Uint8 **)pchg1);
    actionsub(actionwk);
}

static void set_sproffset(sprite_status *actionwk) {
    Uint16 d0;

    d0 = stageno.b.l * 4 + (time_flag & 127);
    actionwk->sproffset = tbl0sproffset[d0];
}
