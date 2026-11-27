#include "../equ.h"
#include "tekkyu7.h"
#include "../action.h"
#include "../actset.h"

#if defined(R71) || defined(R72)
#define SPRITE_TEKKYU7_BASE 427
#elif defined(R73C) || defined(R73D)
#define SPRITE_TEKKYU7_BASE 410
#else
#define SPRITE_TEKKYU7_BASE 462
#endif

static void tekkyu7_init(sprite_status *pActwk);
static void tekkyu7_move(sprite_status *pActwk);
static void tekkyu7_stop(sprite_status *pActwk);

static sprite_pattern tekkyu7_pat0 = {1, {{-16, -16, 0, SPRITE_TEKKYU7_BASE}}};
sprite_pattern *pat_tekkyu7[1] = {&tekkyu7_pat0};

void tekkyu7(sprite_status *pActwk) {
    void (*tekkyu7_acttbl[3])(sprite_status *) = {&tekkyu7_init, &tekkyu7_move,
                                                  &tekkyu7_stop};

    tekkyu7_acttbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s00(pActwk, pActwk->state.moving_spike.origin_x);
}

void tekkyu7_init(sprite_status *pActwk) {
    Sint16 tekkyu7_tbl0[24] = {1024, 0, 24, 12, 0, 1024, 16, 8,
                               512,  0, 48, 24, 0, 512,  32, 16,
                               256,  0, 96, 48, 0, 256,  64, 32};

    Sint16 tekkyu7_tbl1[3] = {60, 40, 20};
    Uint8 period = time_flag & 127;
    const Sint16 *motion = &tekkyu7_tbl0[period * 8 + pActwk->userflag.b.h * 4];

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->colino = 181;
    pActwk->sprhs = 16;
    pActwk->sprhsize = 16;
    pActwk->sprvsize = 16;
    pActwk->sproffset = 902;
    pActwk->patbase = pat_tekkyu7;
    pActwk->state.moving_spike.origin_x = pActwk->xposi.w.h;
    pActwk->state.moving_spike.wait_time = tekkyu7_tbl1[period];

    pActwk->state.moving_spike.velocity_x = motion[0] << 8;
    pActwk->state.moving_spike.velocity_y = motion[1] << 8;
    pActwk->state.moving_spike.move_time = motion[2];
    pActwk->state.moving_spike.timer = motion[3];

    tekkyu7_move(pActwk);
}

void tekkyu7_move(sprite_status *pActwk) {
    pActwk->xposi.l += pActwk->state.moving_spike.velocity_x;
    pActwk->yposi.l += pActwk->state.moving_spike.velocity_y;
    if (!(--pActwk->state.moving_spike.timer)) {
        pActwk->r_no0 += 2;
        pActwk->state.moving_spike.timer = pActwk->state.moving_spike.wait_time;
        pActwk->state.moving_spike.velocity_x *= -1;
        pActwk->state.moving_spike.velocity_y *= -1;
    }
}

void tekkyu7_stop(sprite_status *pActwk) {
    if (!(--pActwk->state.moving_spike.timer)) {
        pActwk->r_no0 -= 2;
        pActwk->state.moving_spike.timer = pActwk->state.moving_spike.move_time;
    }
}
