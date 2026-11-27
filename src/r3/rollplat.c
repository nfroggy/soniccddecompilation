#include "../equ.h"
#include "rollplat.h"
#include "../action.h"
#include "../actset.h"
#include "../playsub.h"

static void act_init(sprite_status *banwk);
static void act_move(sprite_status *banwk);
static void act_check(sprite_status *banwk);

static Uint8 pchg00[6] = {3, 1, 2, 3, 0, 255};
static Uint8 pchg01[6] = {3, 3, 2, 1, 0, 255};
Uint8 *pchg[2] = {pchg00, pchg01};
static sprite_pattern kpat00 = {1, {{-16, -8, 0, 316}}};
static sprite_pattern kpat01 = {1, {{-16, -16, 0, 317}}};
static sprite_pattern kpat02 = {1, {{-16, -16, 0, 318}}};
static sprite_pattern kpat03 = {1, {{-16, -16, 0, 319}}};
sprite_pattern *kaitenban_pat[4] = {&kpat00, &kpat01, &kpat02, &kpat03};

void kaitenban(sprite_status *banwk) {
    void (*act_tbl[2])(sprite_status *) = {&act_init, &act_move};

    act_tbl[banwk->r_no0 / 2](banwk);
    actionsub(banwk);
    frameout_s(banwk);
}

static void act_init(sprite_status *banwk) {
    sprite_status *new_actwk;

    banwk->r_no0 += 2;
    banwk->actflg |= 4;
    banwk->sprpri = 3;
    banwk->sprhsize = 16;
    banwk->sprvsize = 16;

    banwk->patbase = kaitenban_pat;
    banwk->state.pinball_board.light_phase = -2;
    if (banwk->userflag.b.h == -1) {
        banwk->state.pinball_board.cooldown = 128;
        banwk->state.pinball_board.pressed = 255;
    }
    if (actwkchk(&new_actwk) == 0) {
        banwk->state.pinball_board.stopper_slot = new_actwk - actwk;
        new_actwk->state.pinball_board.parent_slot = banwk - actwk;
        new_actwk->actno = banwk->actno;
        new_actwk->userflag.b.h = 1;
        new_actwk->xposi.w.h = 896;
        new_actwk->yposi.w.h = 1272;
    }
    act_move(banwk);
}

static void act_move(sprite_status *banwk) {
    act_check(banwk);

    if (banwk->state.pinball_board.cooldown != 0) {
        --banwk->state.pinball_board.cooldown;
        patchg(banwk, pchg);
    }
}

static void act_check(sprite_status *banwk) {
    Sint16 tbl[3] = {1176, 1200, 1224};
    Sint16 cal_d0;
    sprite_status *new_actwk;

    if ((Uint16)(banwk->yposi.w.h - actwk[0].yposi.w.h + 16) >= 32) {
        banwk->state.pinball_board.pressed = 0;
        return;
    }
    if ((Uint16)(banwk->xposi.w.h - actwk[0].xposi.w.h + 16) >= 32) {
        banwk->state.pinball_board.pressed = 0;
        return;
    }
    if (banwk->state.pinball_board.pressed != 0)
        return;
    banwk->state.pinball_board.pressed = 255;
    if (actwk[0].yspeed.w >= 0)
        banwk->mstno.w = 255;
    else
        banwk->mstno.w = 511;

    cal_d0 = banwk->state.pinball_board.cooldown;
    banwk->state.pinball_board.cooldown = 128;
    if (cal_d0 != 0)
        return;

    if (banwk->state.pinball_board.light_phase != 4) {
        banwk->state.pinball_board.light_phase += 2;
        banwk->state.pinball_board.light_slot[2] = banwk->state.pinball_board.light_slot[1];

        banwk->state.pinball_board.light_slot[1] = banwk->state.pinball_board.light_slot[0];

        if (actwkchk(&new_actwk) == 0) {
            banwk->state.pinball_board.light_slot[0] = new_actwk - actwk;
            new_actwk->state.pinball_board.parent_slot = banwk - actwk;
            new_actwk->actno = banwk->actno;
            new_actwk->xposi.w.h = 896;
            new_actwk->yposi.w.h = tbl[banwk->state.pinball_board.light_phase / 2];
        }

        if (banwk->state.pinball_board.light_phase == 4)
            actwk[banwk->state.pinball_board.stopper_slot].r_no0 = 4;
        return;
    }

    banwk->state.pinball_board.light_phase = -2;
    actwk[banwk->state.pinball_board.light_slot[0]].r_no0 = 4;
    actwk[banwk->state.pinball_board.light_slot[1]].r_no0 = 4;
    actwk[banwk->state.pinball_board.light_slot[2]].r_no0 = 4;
    actwk[banwk->state.pinball_board.stopper_slot].r_no0 = 6;
}
