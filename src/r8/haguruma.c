#include "../equ.h"
#include "haguruma.h"
#include "../actset.h"

static void hagurumainit(sprite_status *wheelwk);
static void hagurumamove(sprite_status *wheelwk);
static void hagurumasub(sprite_status *wheelwk);

void haguruma(sprite_status *wheelwk) {
    void (*haguruma_move_tbl[2])(sprite_status *) = {&hagurumainit,
                                                     &hagurumamove};
    haguruma_move_tbl[wheelwk->r_no0 / 2](wheelwk);
}

void hagurumainit(sprite_status *wheelwk) {
    wheelwk->r_no0 += 2;
    wheelwk->actflg |= 4;
    wheelwk->state.gear.origin_x = wheelwk->xposi.w.h;
    wheelwk->state.gear.origin_y = wheelwk->yposi.w.h;
    wheelwk->state.gear.inner_radius = 24;
    wheelwk->state.gear.radius = 72;
    if (wheelwk->userflag.b.h & 15) {
        wheelwk->state.gear.inner_radius = 16;
        wheelwk->state.gear.radius = 48;
    }
    wheelwk->state.gear.speed = (Sint16)(wheelwk->userflag.b.h & -16) * 8;

    wheelwk->direc.b.h = wheelwk->cddat << 6 & 192;
    hagurumamove(wheelwk);
}

void hagurumamove(sprite_status *wheelwk) {
    hagurumasub(wheelwk);
    frameout_s(wheelwk);
}

void hagurumasub(sprite_status *wheelwk) {
    Uint16 cal_posi;

    cal_posi = actwk[0].xposi.w.h - wheelwk->state.gear.origin_x +
               (Sint16)wheelwk->state.gear.radius;

    if (cal_posi < (Uint16)(wheelwk->state.gear.radius * 2)) {
        cal_posi = actwk[0].yposi.w.h - wheelwk->state.gear.origin_y +
                   (Sint16)wheelwk->state.gear.radius;

        if (cal_posi < (Uint16)(wheelwk->state.gear.radius * 2)) {
            if (!(actwk[0].cddat & 2))
                goto label1;

            wheelwk->state.gear.engaged = 0;
            return;
        }
    }
    if (wheelwk->state.gear.engaged)
        actwk[0].player.stick_to_floor = wheelwk->state.gear.engaged = 0;
    return;

label1:
    if (!wheelwk->state.gear.engaged) {
        wheelwk->state.gear.engaged = 1;
        if (!(actwk[0].cddat & 4))
            actwk[0].mstno.b.h = 0;
        actwk[0].cddat &= 223;
        actwk[0].mstno.b.l = 1;
        actwk[0].player.stick_to_floor = 1;
    }
    if (wheelwk->state.gear.speed < 0) {
        if (actwk[0].mspeed.w > -1024)
            actwk[0].mspeed.w = -1024;
        else if (actwk[0].mspeed.w < -3840)
            actwk[0].mspeed.w = -3840;
        return;
    }
    if (actwk[0].mspeed.w < 1024)
        actwk[0].mspeed.w = 1024;
    else if (actwk[0].mspeed.w > 3840)
        actwk[0].mspeed.w = 3840;
}
