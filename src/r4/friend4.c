#include "../equ.h"
#include "friend4.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"
#include "../suicide.h"
#include "playsub4.h"

#if defined(R41A)
#define SPRITE_FRIEND4_BASE 494
#elif defined(R41B)
#define SPRITE_FRIEND4_BASE 455
#elif defined(R41C)
#define SPRITE_FRIEND4_BASE 472
#elif defined(R41D)
#define SPRITE_FRIEND4_BASE 462
#elif defined(R42A)
#define SPRITE_FRIEND4_BASE 500
#elif defined(R42B)
#define SPRITE_FRIEND4_BASE 453
#elif defined(R42C) || defined(R42D)
#define SPRITE_FRIEND4_BASE 457
#else
#define SPRITE_FRIEND4_BASE 435
#endif

static void m_init(sprite_status *pActwk);
static void m0move(sprite_status *pActwk);
static void m1move(sprite_status *pActwk);

static Uint8 pchg0[30] = {0, 0, 0, 2, 0, 0, 2, 1, 1, 2, 1, 1, 2, 0, 0,
                          2, 2, 0, 0, 2, 2, 1, 1, 2, 2, 1, 1, 2, 2, 255};
static Uint8 pchg1[4] = {19, 0, 1, 255};
static Uint8 *pchg[2] = {pchg0, pchg1};
static sprite_pattern spr_friend4_00 = {1, {{-8, -12, 0, SPRITE_FRIEND4_BASE}}};
static sprite_pattern spr_friend4_01 = {
    1, {{-8, -12, 0, SPRITE_FRIEND4_BASE + 1}}};
static sprite_pattern spr_friend4_10 = {
    1, {{-8, -12, 0, SPRITE_FRIEND4_BASE + 2}}};
static sprite_pattern spr_friend4_11 = {
    1, {{-8, -12, 0, SPRITE_FRIEND4_BASE + 3}}};
static sprite_pattern spr_friend4_99 = {
    0, {{-8, -12, 0, SPRITE_FRIEND4_BASE + 3}}};
sprite_pattern *pat_friend0[3] = {&spr_friend4_00, &spr_friend4_01,
                                  &spr_friend4_99};
sprite_pattern *pat_friend1[3] = {&spr_friend4_10, &spr_friend4_11,
                                  &spr_friend4_99};
static Uint16 tbl0sproffset[11] = {1104, 1104, 1104, 0, 1104, 1104,
                                   1104, 0,    0,    0, 1104};

void friend4(sprite_status *pActwk) {
    if (!friend_suicide(pActwk)) {
        if ((char)pActwk->r_no0 < 0) {
            m0move(pActwk);
            return;
        }

        if (pActwk->r_no0 != 0) {
            m1move(pActwk);
            return;
        }
        m_init(pActwk);
    }
}

static void m_init(sprite_status *pActwk) {

    pActwk->actflg |= 4;
    pActwk->sprpri = 5;
    pActwk->sprhs = 8;
    pActwk->sprhsize = 8;
    pActwk->sprvsize = 12;

    pActwk->sproffset = tbl0sproffset[stageno.b.l * 4 + (time_flag & 127)];
    if (pActwk->userflag.b.h & 1) {
        pActwk->sproffset += 8192;
    }

    pActwk->patbase = pat_friend0;
    if (pActwk->userflag.b.h & 1)
        pActwk->patbase = pat_friend1;
    pActwk->state.water_animal.origin_y = pActwk->yposi.w.h;
    if (pActwk->userflag.b.h < 0) {

        pActwk->r_no0 -= 2;
        pActwk->actflg ^= 1;
        pActwk->cddat ^= 1;
        pActwk->state.water_animal.origin_x = pActwk->xposi.w.h;
        pActwk->state.water_animal.phase_step = 512;
        if (pActwk->userflag.b.h & 1) {

            pActwk->actflg ^= 1;
            pActwk->cddat ^= 1;
            pActwk->state.water_animal.phase_step *= -1;
            pActwk->state.water_animal.phase.l = 12288;
        }
    } else {

        pActwk->r_no0 += 2;
        pActwk->mstno.b.h = 1;
        pActwk->state.water_animal.velocity_x = 65536;
        pActwk->state.water_animal.phase_step = 256;
    }
}

static void m0move(sprite_status *pActwk) {
    sprite_status *tempact;
    Uint16 sin, cos;
    Sint32 sinl, cosl;

    tempact = &actwk[pActwk->movie_child.parent_slot];
    if (tempact->actno != 82) {

        frameout(pActwk);
        return;
    }
    if (tempact->movie_parent.destroyed) {

        frameout(pActwk);
        return;
    }

    sinset(pActwk->state.water_animal.phase.b.b3, (Sint16 *)&sin, (Sint16 *)&cos);
    cosl = 0, sinl = 0;
    cosl = cos;
    sinl = sin;
    cosl = (Uint32)cosl >> 16 & 65535 | cosl << 16 & -65536;
    sinl = (Uint32)sinl >> 16 & 65535 | sinl << 16 & -65536;
    cosl >>= 3;
    sinl >>= 4;
    cosl = cosl + 32768;
    sinl = sinl + 32768;
    cosl = (Uint32)cosl >> 16 & 65535 | cosl << 16 & -65536;
    sinl = (Uint32)sinl >> 16 & 65535 | sinl << 16 & -65536;
    pActwk->xposi.w.h = pActwk->state.water_animal.origin_x + (Sint16)(cosl & 65535);
    pActwk->yposi.w.h = pActwk->state.water_animal.origin_y + (Sint16)(sinl & 65535);

    pActwk->state.water_animal.phase.l += pActwk->state.water_animal.phase_step;
    if (!(pActwk->state.water_animal.phase.l & 32767)) {

        pActwk->actflg ^= 1;
        pActwk->cddat ^= 1;
        if (pActwk->sprpri != 5) {

            pActwk->sprpri = 5;
        } else {

            pActwk->sprpri = 3;
        }
    }

    patchg(pActwk, pchg);
    actionsub(pActwk);
}

static void m1move(sprite_status *pActwk) {
    Uint16 sin, cos;
    Sint32 sinl;

    pActwk->xposi.l += pActwk->state.water_animal.velocity_x;

    sinset(pActwk->state.water_animal.phase.b.b3, (Sint16 *)&sin, (Sint16 *)&cos);
    sinl = 0;
    sinl = sin;
    sinl = (Uint32)sinl >> 16 & 65535 | sinl << 16 & -65536;
    sinl >>= 3;
    sinl = sinl + 32768;
    sinl = (Uint32)sinl >> 16 & 65535 | sinl << 16 & -65536;
    pActwk->yposi.w.h = pActwk->state.water_animal.origin_y + (Sint16)(sinl & 65535);

    pActwk->state.water_animal.phase.l += pActwk->state.water_animal.phase_step;
    if (pActwk->state.water_animal.phase.l < 0) {

        pActwk->state.water_animal.phase_step *= -1;
        pActwk->state.water_animal.velocity_x *= -1;
        pActwk->actflg ^= 1;
        pActwk->cddat ^= 1;
    } else {

        if (pActwk->state.water_animal.phase.l >= 65536) {

            pActwk->state.water_animal.phase_step *= -1;
            pActwk->state.water_animal.velocity_x *= -1;
            pActwk->actflg ^= 1;
            pActwk->cddat ^= 1;
        }
    }

    patchg(pActwk, pchg);
    actionsub(pActwk);
    frameout_s(pActwk);
}
