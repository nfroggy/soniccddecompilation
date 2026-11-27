#include "../equ.h"
#include "hachi8.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"
#include "../suicide.h"

extern void patchg(sprite_status *patchgwk, Uint8 **pat_dat);

static void ball(sprite_status *actionwk);
static void ball_move(sprite_status *actionwk);

static char p00[4] = {2, 0, 1, -1};
static char *pchg[1] = {p00};
static sprite_pattern body_pat0 = {1, {{-19, -20, 0, 469}}};
static sprite_pattern body_pat1 = {1, {{-19, -20, 0, 470}}};
static sprite_pattern kusari_00 = {1, {{-8, -8, 0, 471}}};
static sprite_pattern ball_pat0 = {1, {{-12, -12, 0, 472}}};
static sprite_pattern kusari_01 = {1, {{-8, -8, 0, 473}}};
static sprite_pattern ball_pat1 = {1, {{-12, -12, 0, 474}}};
sprite_pattern *pat_hachi8_e[4] = {&body_pat0, &body_pat1, &kusari_00,
                                   &ball_pat0};
sprite_pattern *pat_hachi8_b[4] = {&body_pat0, &body_pat1, &kusari_01,
                                   &ball_pat1};

void hachi8(sprite_status *actionwk) {
    if (actionwk->userflag.b.l == 0) {
        body(actionwk);
        return;
    }
    if (actionwk->userflag.b.l > 0) {
        kusari(actionwk);
        return;
    }
    ball(actionwk);
}

void body(sprite_status *actionwk) {
    sprite_status *a1;

    if (enemy_suicide(actionwk) == -1)
        return;

    if (actionwk->r_no0 != 0) {
        body_move(actionwk);
        return;
    }

    actionwk->r_no0 += 2;
    actionwk->actflg |= 4;
    actionwk->sprpri = 3;
    actionwk->sprhs = 16;
    actionwk->sprhsize = 16;
    actionwk->sprvsize = 16;
    actionwk->colino = 46;
    actionwk->sproffset = 9301;
    actionwk->state.bee.origin_x = actionwk->xposi.w.h;
    actionwk->state.bee.origin_y = actionwk->yposi.w.h;
    actionwk->state.bee.timer = 0;
    if (actionwk->userflag.b.h == 0) {
        actionwk->patbase = pat_hachi8_e;
        actionwk->state.bee.velocity_x = -65536;
        actionwk->state.bee.period = 128;
        actionwk->state.bee.phase_step = 1024;
        actionwk->state.bee.amplitude_shift = 3;
    } else {
        actionwk->patbase = pat_hachi8_b;
        actionwk->state.bee.velocity_x = -32768;
        actionwk->state.bee.period = 256;
        actionwk->state.bee.phase_step = 768;
        actionwk->state.bee.amplitude_shift = 4;
    }

    if (actwkchk2(actionwk, &a1) != 0) {
        frameout(actionwk);
        return;
    }
    a1->actno = actionwk->actno;
    actionwk->state.bee.first_ball = a1 - actwk;
    a1->state.bee_chain.body_slot = actionwk - actwk;
    a1->actflg = actionwk->actflg;
    a1->sproffset = actionwk->sproffset;
    a1->patbase = actionwk->patbase;
    a1->userflag.b.h = actionwk->userflag.b.h;
    a1->userflag.b.l = -1;
    a1->xposi.w.h = actionwk->xposi.w.h;
    a1->yposi.w.h = actionwk->yposi.w.h;

    if (actionwk->userflag.b.h != 0) {
        body_move(actionwk);
        return;
    }
    if (actwkchk2(actionwk, &a1) != 0) {
        frameout(actionwk);
        return;
    }

    a1->actno = actionwk->actno;
    actionwk->state.bee.second_ball = a1 - actwk;
    a1->state.bee_chain.body_slot = actionwk - actwk;
    a1->actflg = actionwk->actflg;
    a1->sproffset = actionwk->sproffset;
    a1->patbase = actionwk->patbase;
    a1->userflag.b.h = actionwk->userflag.b.h;
    a1->userflag.b.l = -2;
    a1->xposi.w.h = actionwk->xposi.w.h;
    a1->yposi.w.h = actionwk->yposi.w.h;
}

void body_move(sprite_status *actionwk) {
    Uint16 d0, sin, cos;
    Sint32 d0l;
    Sint16 t;

    actionwk->xposi.l += actionwk->state.bee.velocity_x;
    --actionwk->state.bee.timer;
    t = actionwk->state.bee.timer;
    if (t < 0) {
        actionwk->state.bee.timer = actionwk->state.bee.period;
        actionwk->state.bee.phase = 0;

        actionwk->state.bee.velocity_x = -actionwk->state.bee.velocity_x;

        actionwk->actflg ^= 1;
        actionwk->cddat ^= 1;
    }

    actionwk->yposi.w.h = actionwk->state.bee.origin_y;
    actionwk->yposi.w.l = 0;
    actionwk->state.bee.phase += actionwk->state.bee.phase_step;

    d0 = actionwk->state.bee.phase >> 8;
    sinset(d0, (Sint16 *)&sin, (Sint16 *)&cos);
    d0l = sin << 16;
    d0l >>= actionwk->state.bee.amplitude_shift;
    actionwk->yposi.l += d0l;
    patchg(actionwk, (Uint8 **)pchg);
    actionsub(actionwk);
    frameout_s00(actionwk, actionwk->state.bee.origin_x);
}

static void ball(sprite_status *actionwk) {
    sprite_status *a1;
    Sint16 i, d6;

    if (actionwk->r_no0 != 0) {
        ball_move(actionwk);
        return;
    }

    actionwk->r_no0 += 2;
    actionwk->sprhs = 12;
    actionwk->sprhsize = 12;
    actionwk->sprvsize = 12;
    actionwk->sprpri = 2;
    actionwk->patno = 3;
    actionwk->colino = 175;
    if (actionwk->userflag.b.l == -1) {
        actionwk->state.bee_chain.angle = 2048;
        actionwk->state.bee_chain.acceleration = 8;
        actionwk->state.bee_chain.last_link = 9;
    } else {
        actionwk->state.bee_chain.angle = 4096;
        actionwk->state.bee_chain.acceleration = 8;
        actionwk->state.bee_chain.last_link = 3;
    }

    d6 = actionwk->state.bee_chain.last_link;

    for (i = 0; i <= d6; ++i) {
        if (actwkchk2(actionwk, &a1) != 0) {

            frameout(actionwk);
            return;
        }

        a1->actno = actionwk->actno;
        actionwk->state.bee_chain.links[i] = a1 - actwk;
        a1->state.bee_chain.body_slot = actionwk->state.bee_chain.body_slot;

        a1->actflg = actionwk->actflg;
        a1->sproffset = actionwk->sproffset;
        a1->patbase = actionwk->patbase;
        a1->userflag.b.h = actionwk->userflag.b.h;
        a1->userflag.b.l = 1;
        a1->xposi.w.h = actionwk->xposi.w.h;
        a1->yposi.w.h = actionwk->yposi.w.h;
    }
    ball_move(actionwk);
}

static void ball_move(sprite_status *actionwk) {
    int_union d2, d3;
    Sint16 d0, d6, i, ano;
    Uint16 sin, cos;
    Sint32 d4, d5;

    actionwk->state.bee_chain.angular_speed += actionwk->state.bee_chain.acceleration;

    actionwk->state.bee_chain.angle += actionwk->state.bee_chain.angular_speed;

    if ((actionwk->state.bee_chain.acceleration >= 0 && (Uint16)actionwk->state.bee_chain.angular_speed < 16384 &&
         actionwk->state.bee_chain.angle >= 16384) ||
        (actionwk->state.bee_chain.acceleration < 0 && (Uint16)actionwk->state.bee_chain.angular_speed >= 16384 &&
         actionwk->state.bee_chain.angle < 16384)) {
        actionwk->state.bee_chain.acceleration = -actionwk->state.bee_chain.acceleration;
    }

    d6 = actionwk->state.bee_chain.last_link;
    ano = actionwk->state.bee_chain.body_slot;
    d5 = actwk[ano].yposi.l + 786432;
    d4 = actwk[ano].xposi.l;
    d0 = actionwk->state.bee_chain.angle >> 8;
    sinset(d0, (Sint16 *)&sin, (Sint16 *)&cos);
    d3.l = sin;
    d2.l = cos;
    d3.l = (Uint32)d3.l >> 16 & 65535 | d3.l << 16 & -65536;
    d2.l = (Uint32)d2.l >> 16 & 65535 | d2.l << 16 & -65536;
    d3.w.l = 0;
    d2.w.l = 0;
    d3.l >>= 5;
    d2.l >>= 5;

    for (i = 0; i <= d6; ++i) {
        d5 += d3.l;
        d4 += d2.l;
        ano = actionwk->state.bee_chain.links[i];
        actwk[ano].yposi.l = d5;
        actwk[ano].xposi.l = d4;
    }
    d5 += d3.l;
    d4 += d2.l;
    actionwk->yposi.l = d5;
    actionwk->xposi.l = d4;
    kusari_move(actionwk);
}

void kusari(sprite_status *actionwk) {
    if (actionwk->r_no0 != 0) {
        kusari_move(actionwk);
        return;
    }

    actionwk->r_no0 += 2;
    actionwk->sprhs = 8;
    actionwk->sprhsize = 8;
    actionwk->sprvsize = 8;
    actionwk->sprpri = 3;
    actionwk->patno = 2;
    kusari_move(actionwk);
}

void kusari_move(sprite_status *actionwk) {
    Sint16 ano;

    ano = actionwk->state.bee_chain.body_slot;
    if (actwk[ano].actno != 46) {
        frameout(actionwk);
        return;
    }
    actionsub(actionwk);
}
