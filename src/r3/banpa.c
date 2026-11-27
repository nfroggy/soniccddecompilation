#include "../equ.h"
#include "banpa.h"
#include "../action.h"
#include "../actset.h"
#include "../loader2.h"

static void act_init(sprite_status *bumperwk);
static void act_move(sprite_status *bumperwk);

static sprite_pattern bmp00 = {1, {{-32, -16, 0, 315}}};
sprite_pattern *banpa_pat[1] = {&bmp00};

void banpa(sprite_status *bumperwk) {
    void (*act_tbl[2])(sprite_status *) = {&act_init, &act_move};

    act_tbl[bumperwk->r_no0 / 2](bumperwk);
    actionsub(bumperwk);
    frameout_s00(bumperwk, bumperwk->state.bumper.origin_x);
}

static void act_init(sprite_status *bumperwk) {
    bumperwk->state.bumper.origin_x = bumperwk->xposi.w.h;

    bumperwk->r_no0 += 2;
    bumperwk->patbase = banpa_pat;

    bumperwk->actflg = 4;
    bumperwk->sprhsize = 32;
    bumperwk->sprvsize = 16;
    bumperwk->sprpri = 1;
    bumperwk->colino = 231;

    bumperwk->state.bumper.travel_period = 192;
    bumperwk->state.bumper.travel_timer = 96;
    if (!((Uint8)bumperwk->userflag.b.h & 128)) {
        bumperwk->state.bumper.travel_period = 160;
        bumperwk->state.bumper.travel_timer = 80;
    }
    if (bumperwk->userflag.b.h & 64)
        bumperwk->state.bumper.velocity = 65536;
    else
        bumperwk->state.bumper.velocity = -65536;
}

static void act_move(sprite_status *bumperwk) {
    if (bumperwk->colicnt != 0) {
        if ((char)bumperwk->actflg < 0)
            soundset(181);

        bumperwk->colicnt = 0;

        if ((Uint16)(actwk[0].yposi.w.h - bumperwk->yposi.w.h + 8) < 16) {
            actwk[0].xspeed.w = 0;
        } else {

            if ((Uint16)(actwk[0].xposi.w.h - bumperwk->xposi.w.h + 24) < 48) {
                if (actwk[0].yposi.w.h >= bumperwk->yposi.w.h)
                    actwk[0].yspeed.w = 1792;
                else
                    actwk[0].yspeed.w = -1792;
            } else {

                if (actwk[0].xposi.w.h >= bumperwk->xposi.w.h)
                    actwk[0].xspeed.w = 1267;
                else
                    actwk[0].xspeed.w = -1267;
                if (actwk[0].yposi.w.h >= bumperwk->yposi.w.h)
                    actwk[0].yspeed.w = 1267;
                else
                    actwk[0].yspeed.w = -1267;
            }

            actwk[0].cddat |= 2;
            actwk[0].cddat &= 207;
        }
    }
    if (bumperwk->userflag.b.h < 0)
        bumperwk->xposi.l += bumperwk->state.bumper.velocity;
    else
        bumperwk->yposi.l += bumperwk->state.bumper.velocity;

    if (--bumperwk->state.bumper.travel_timer == 0) {
        bumperwk->state.bumper.travel_timer = bumperwk->state.bumper.travel_period;

        bumperwk->state.bumper.velocity *= -1;
    }
}
