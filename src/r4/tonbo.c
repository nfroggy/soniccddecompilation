#include "../equ.h"
#include "tonbo.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"
#include "../suicide.h"
#include "playsub4.h"

#if defined(R41A)
#define SPRITE_TONBO_BASE 473
#elif defined(R41B)
#define SPRITE_TONBO_BASE 434
#elif defined(R41C)
#define SPRITE_TONBO_BASE 451
#elif defined(R42A)
#define SPRITE_TONBO_BASE 479
#elif defined(R42B)
#define SPRITE_TONBO_BASE 432
#elif defined(R43C) || defined(R43D)
#define SPRITE_TONBO_BASE 429
#else
#define SPRITE_TONBO_BASE 436
#endif

static void act_init(sprite_status *pActwk);
static void act_lr(sprite_status *pActwk);

static Uint8 pchg0[4] = {2, 0, 1, 255};
static Uint8 pchg1[4] = {4, 0, 2, 255};
static Uint8 *pchg[2] = {pchg0, pchg1};
static sprite_pattern spr_tonbo_e_00 = {1,
                                        {{-29, -17, 0, SPRITE_TONBO_BASE + 3}}};
static sprite_pattern spr_tonbo_e_01 = {1,
                                        {{-29, -13, 0, SPRITE_TONBO_BASE + 4}}};
static sprite_pattern spr_tonbo_e_02 = {1,
                                        {{-29, -17, 0, SPRITE_TONBO_BASE + 5}}};
static sprite_pattern spr_tonbo_b_00 = {1, {{-29, -17, 0, SPRITE_TONBO_BASE}}};
static sprite_pattern spr_tonbo_b_01 = {1,
                                        {{-29, -13, 0, SPRITE_TONBO_BASE + 1}}};
static sprite_pattern spr_tonbo_b_02 = {1,
                                        {{-29, -17, 0, SPRITE_TONBO_BASE + 2}}};
sprite_pattern *pat_tonbo_e[3] = {&spr_tonbo_e_00, &spr_tonbo_e_01,
                                  &spr_tonbo_e_02};
sprite_pattern *pat_tonbo_b[3] = {&spr_tonbo_b_00, &spr_tonbo_b_01,
                                  &spr_tonbo_b_02};

void tonbo(sprite_status *pActwk) {
    Sint16 temp;
    static void (*act_tbl[2])(sprite_status *) = {&act_init, &act_lr};

    if (enemy_suicide(pActwk))
        return;
    act_tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    temp = pActwk->state.dragonfly.origin_x;
    frameout_s00(pActwk, temp);
}

static void act_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->actflg = 4;
    pActwk->colino = 44;
    pActwk->sprpri = 1;
    pActwk->sprhs = 28;
    pActwk->sprhsize = 28;
    pActwk->sprvsize = 16;
    pActwk->sproffset = 9238;
    pActwk->state.dragonfly.origin_x = pActwk->xposi.w.h;
    pActwk->state.dragonfly.origin_y = pActwk->yposi.l;

    if (!pActwk->userflag.b.h) {
        pActwk->patbase = pat_tonbo_e;
        pActwk->state.dragonfly.velocity_x = -65536;
        pActwk->state.dragonfly.step = 4;
        pActwk->state.dragonfly.period = 256;
    } else {
        pActwk->patbase = pat_tonbo_b;
        pActwk->state.dragonfly.velocity_x = -32768;
        pActwk->state.dragonfly.step = 1;
        pActwk->state.dragonfly.period = 512;
    }
    pActwk->state.dragonfly.timer = pActwk->state.dragonfly.period;
    pActwk->state.dragonfly.timer >>= 1;
}

static void act_lr(sprite_status *pActwk) {
    Sint16 sin;
    Sint16 cos;
    int_union sinl;

    pActwk->xposi.l += pActwk->state.dragonfly.velocity_x;
    sinset(pActwk->state.dragonfly.angle.b.l, &sin, &cos);
    sinl.l = 0;
    sinl.w.h = sin;

    sinl.l >>= 4;
    pActwk->yposi.l = pActwk->state.dragonfly.origin_y + sinl.l;

    pActwk->state.dragonfly.angle.w += pActwk->state.dragonfly.step;

    --pActwk->state.dragonfly.timer;
    if (!pActwk->state.dragonfly.timer) {
        pActwk->state.dragonfly.timer = pActwk->state.dragonfly.period;
        pActwk->state.dragonfly.velocity_x *= -1;
        pActwk->actflg ^= 1;
        pActwk->cddat ^= 1;
    }

    patchg(pActwk, pchg);
}
