#include "../equ.h"
#include "batta.h"
#include "../action.h"
#include "../actset.h"
#include "../dircol.h"
#include "../suicide.h"

#if defined(R61B) || defined(R62B)
#define SPRITE_BATTA_BASE 477
#else
#define SPRITE_BATTA_BASE 483
#endif

void (*batta_tbl[4])(sprite_status *) = {&batta_init, &batta_down, &batta_wait,
                                         &batta_up};
sprite_pattern ep_batta0 = {1, {{-16, -18, 0, SPRITE_BATTA_BASE}}};
sprite_pattern ep_batta1 = {1, {{-16, -29, 0, SPRITE_BATTA_BASE + 1}}};
sprite_pattern *pat_batta_e[2] = {&ep_batta0, &ep_batta1};
sprite_pattern bp_batta0 = {1, {{-16, -18, 0, SPRITE_BATTA_BASE + 2}}};
sprite_pattern bp_batta1 = {1, {{-16, -29, 0, SPRITE_BATTA_BASE + 3}}};
sprite_pattern *pat_batta_b[2] = {&bp_batta0, &bp_batta1};

void batta(sprite_status *pActwk) {
    if (enemy_suicide(pActwk))
        return;
    batta_tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s(pActwk);
}

void batta_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->sproffset = 9272;
    pActwk->sprhs = 16;
    pActwk->sprhsize = 16;
    pActwk->state.grasshopper.velocity_y = 458752;
    pActwk->state.grasshopper.direction = 255;
    pActwk->state.grasshopper.probe_x = -16;
    pActwk->patno = 1;

    batta_patexg(pActwk);
    if (pActwk->userflag.b.h == 0) {
        pActwk->patbase = pat_batta_e;
        pActwk->state.grasshopper.velocity_x = -40960;
        pActwk->state.grasshopper.jumps_left = 7;
        pActwk->state.grasshopper.jump_count = 7;
    } else {
        pActwk->patbase = pat_batta_b;
        pActwk->state.grasshopper.velocity_x = -32768;
        pActwk->state.grasshopper.jumps_left = 3;
        pActwk->state.grasshopper.jump_count = 3;
    }

    ++pActwk->state.grasshopper.jumps_left;
}

Sint16 emylr_jump(sprite_status *pActwk, Uint8 byD3) {
    if (pActwk->state.grasshopper.direction == 255)
        return emycol_r(pActwk, byD3);
    return emycol_l(pActwk, byD3);
}

void batta_down(sprite_status *pActwk) {
    Sint16 iD1, iD3;

    pActwk->xposi.l += pActwk->state.grasshopper.velocity_x;
    pActwk->yposi.l += pActwk->state.grasshopper.velocity_y;

    iD1 = emycol_d(pActwk);
    pActwk->state.grasshopper.floor_distance = iD1;
    iD3 = pActwk->state.grasshopper.probe_x;
    iD1 = emylr_jump(pActwk, iD3);
    if (iD1 < 0) {
        if (pActwk->state.grasshopper.floor_distance >= 0) {
            batta_wall(pActwk);
            return;
        }
        if (iD1 <= pActwk->state.grasshopper.floor_distance)
            batta_wall(pActwk);
        else
            batta_floor(pActwk);
        return;
    }

    if (pActwk->state.grasshopper.floor_distance < 0) {
        batta_floor(pActwk);
        return;
    }
    pActwk->state.grasshopper.velocity_y += 8192;
    if (pActwk->state.grasshopper.velocity_y >= 458752)
        pActwk->state.grasshopper.velocity_y = 458752;
}

void batta_floor(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->yposi.w.h += pActwk->state.grasshopper.floor_distance;
    if (pActwk->userflag.b.h == 0)
        pActwk->state.grasshopper.timer = 1;
    else
        pActwk->state.grasshopper.timer = 20;
}

void batta_wait(sprite_status *pActwk) {
    Sint16 iD6;

    if (pActwk->userflag.b.h != 0) {
        iD6 = 7;
        switch (pActwk->state.grasshopper.timer) {
        case 11:
        case 18:
            iD6 = -iD6;
        case 6:
        case 15:
            pActwk->yposi.w.h += iD6;
            batta_patexg(pActwk);
            break;
        }
    }

    --pActwk->state.grasshopper.timer;
    if (pActwk->state.grasshopper.timer == 0) {
        pActwk->r_no0 += 2;
        pActwk->yposi.w.h -= 7;
        batta_patexg(pActwk);
        if (pActwk->userflag.b.h == 0)
            pActwk->state.grasshopper.velocity_y = -393216;
        else
            pActwk->state.grasshopper.velocity_y = -327680;
        --pActwk->state.grasshopper.jumps_left;
        if (pActwk->state.grasshopper.jumps_left < 0)
            batta_wall(pActwk);
    }
}

void batta_up(sprite_status *pActwk) {
    Sint16 iD1, iD3;

    pActwk->xposi.l += pActwk->state.grasshopper.velocity_x;
    pActwk->yposi.l += pActwk->state.grasshopper.velocity_y;
    iD1 = emycol_u(pActwk);
    pActwk->state.grasshopper.floor_distance = iD1;
    iD3 = pActwk->state.grasshopper.probe_x;
    iD1 = emylr_jump(pActwk, iD3);
    if (iD1 < 0) {
        if (pActwk->state.grasshopper.floor_distance >= 0 ||
            iD1 <= pActwk->state.grasshopper.floor_distance) {

            batta_wall(pActwk);
        } else
            batta_ceiling(pActwk);
        return;
    }

    if (pActwk->state.grasshopper.floor_distance < 0) {
        batta_ceiling(pActwk);
        return;
    }
    pActwk->state.grasshopper.velocity_y += 8192;
    if (pActwk->state.grasshopper.velocity_y >= 0)
        batta_fall(pActwk);
}

void batta_ceiling(sprite_status *pActwk) {
    pActwk->yposi.w.h -= pActwk->state.grasshopper.floor_distance;
    pActwk->state.grasshopper.velocity_y = 0;
    batta_fall(pActwk);
}

void batta_fall(sprite_status *pActwk) {
    pActwk->r_no0 -= 4;
    pActwk->yposi.w.h -= 11;
    batta_patexg(pActwk);
}

void batta_wall(sprite_status *pActwk) {
    pActwk->state.grasshopper.jumps_left = pActwk->state.grasshopper.jump_count;
    pActwk->actflg ^= 1;
    pActwk->cddat ^= 1;
    pActwk->state.grasshopper.velocity_x = -(pActwk->state.grasshopper.velocity_x);
    pActwk->state.grasshopper.probe_x = -pActwk->state.grasshopper.probe_x;
    if (pActwk->state.grasshopper.direction == 255)
        pActwk->state.grasshopper.direction = 1;
    else
        pActwk->state.grasshopper.direction = 255;
}

void batta_patexg(sprite_status *pActwk) {
    if (pActwk->patno != 0) {
        pActwk->patno = 0;
        pActwk->sprvsize = 19;
        pActwk->colino = 47;
    } else {
        pActwk->patno = 1;
        pActwk->sprvsize = 28;
        pActwk->colino = 48;
    }
}
