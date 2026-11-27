#include "../equ.h"
#include "tekkyu.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"

#if defined(R41A) || defined(R42A)
#define SPRITE_TEKKYU_BASE 467
#elif defined(R42C) || defined(R42D)
#define SPRITE_TEKKYU_BASE 472
#else
#define SPRITE_TEKKYU_BASE 493
#endif

static void tekkyu_main(sprite_status *pActwk);
static void act_init(sprite_status *pActwk);
static void act_move(sprite_status *pActwk);
static void tekkyu_opt(sprite_status *pActwk);
static void opt_act_init(sprite_status *pActwk);
static void opt_act_move(sprite_status *pActwk);

static sprite_pattern tekkyu_pat00 = {1, {{-8, -8, 0, SPRITE_TEKKYU_BASE}}};
sprite_pattern *pat_tekkyu[1] = {&tekkyu_pat00};
sprite_pattern **pat_tyuusin = {pat_tekkyu};
static void (*act_tbl[2])(sprite_status *) = {&act_init, &act_move};
static sprite_pattern kusari_pat00 = {1, {{-8, -8, 0, SPRITE_TEKKYU_BASE + 1}}};
sprite_pattern *pat_kusari[1] = {&kusari_pat00};
static sprite_pattern tekkyu1_pat00 = {1,
                                       {{-16, -16, 0, SPRITE_TEKKYU_BASE + 2}}};
sprite_pattern *pat_tekkyu1[1] = {&tekkyu1_pat00};
static void (*opt_act_tbl[2])(sprite_status *) = {&opt_act_init, &opt_act_move};

void tekkyu(sprite_status *pActwk) {
    if (pActwk->userflag.b.h & 128) {
        tekkyu_opt(pActwk);
    } else {
        tekkyu_main(pActwk);
    }
}

static void tekkyu_main(sprite_status *pActwk) {
    act_tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s(pActwk);
}

static void act_init(sprite_status *pActwk) {
    sprite_status *pNewact;
    Uint16 *pActidx;
    Sint32 i;

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->sprhsize = 8;
    pActwk->sprvsize = 8;
    pActwk->patbase = pat_tyuusin;
    pActwk->sproffset = 872;

    if (pActwk->userflag.b.h == 0) {
        pActwk->state.spike_chain.angle_step = 256;
    } else {
        pActwk->state.spike_chain.angle_step = -256;
    }

    pActidx = pActwk->state.spike_chain.child_slot;
    for (i = 0; i < 6; ++i) {
        if (actwkchk(&pNewact) != 0) {
            frameout(pActwk);
            return;
        }

        *pActidx++ = pNewact - actwk;
        pNewact->actno = pActwk->actno;
        pNewact->userflag.b.h = -1;
        pNewact->sprhsize = 8;
        pNewact->sprvsize = 8;
        pNewact->state.spike_ball.parent_slot = pActwk - actwk;
    }

    pNewact->userflag.b.h = -2;
    act_move(pActwk);
}

static void act_move(sprite_status *pActwk) {
    int_union ldSin, ldCos;
    Sint32 sinsv1, sinsv2, cossv1, cossv2;
    sprite_status *pSubact;

    pActwk->state.spike_chain.angle += pActwk->state.spike_chain.angle_step;

    sinset(pActwk->state.spike_chain.angle >> 8, &ldSin.w.h, &ldCos.w.h);
    ldSin.w.l = ldCos.w.l = 0;

    ldSin.l >>= 2;
    ldCos.l >>= 2;
    sinsv1 = ldSin.l;
    cossv1 = ldCos.l;

    ldSin.l >>= 1;
    ldCos.l >>= 1;
    sinsv2 = ldSin.l;
    cossv2 = ldCos.l;

    ldSin.l >>= 1;
    ldCos.l >>= 1;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[0]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + ldSin.l;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + ldCos.l;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[1]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + sinsv2;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + cossv2;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[2]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + ldSin.l + sinsv2;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + ldCos.l + cossv2;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[3]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + sinsv1;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + cossv1;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[4]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + ldSin.l + sinsv1;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + ldCos.l + cossv1;

    pSubact = &actwk[pActwk->state.spike_chain.child_slot[5]];
    pSubact->state.spike_ball.target_y.l = pActwk->yposi.l + sinsv2 + sinsv1;
    pSubact->state.spike_ball.target_x.l = pActwk->xposi.l + cossv2 + cossv1;
}

static void tekkyu_opt(sprite_status *pActwk) {
    opt_act_tbl[pActwk->r_no0 / 2](pActwk);
    if (actwk[pActwk->state.spike_ball.parent_slot].actno != 54) {

        frameout(pActwk);
    } else {
        actionsub(pActwk);
    }
}

static void opt_act_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;

    if (pActwk->userflag.b.h == -1) {
        pActwk->sprpri = 3;
        pActwk->patbase = pat_kusari;
        pActwk->sproffset = 872;
    } else {
        pActwk->sprpri = 2;
        pActwk->patbase = pat_tekkyu1;
        pActwk->sproffset = 880;
        pActwk->colino = 169;
    }

    opt_act_move(pActwk);
}

static void opt_act_move(sprite_status *pActwk) {
    pActwk->xposi.w.h = pActwk->state.spike_ball.target_x.w.h;
    pActwk->yposi.w.h = pActwk->state.spike_ball.target_y.w.h;
}
