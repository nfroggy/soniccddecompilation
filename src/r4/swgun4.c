#include "../equ.h"
#include "swgun4.h"
#include "../action.h"
#include "../actset.h"
#include "../dircol.h"
#include "../loader2.h"
#include "../ridechk.h"
#include "../ring.h"
#include "../score.h"
#include "playsub4.h"

static void swgun4_init(sprite_status *pActwk);
static void swgun4_move(sprite_status *pActwk);
static void swgun4_move1(sprite_status *pActwk);
static void switch_move(sprite_status *pActwk);
static void hariset(sprite_status *pActwk);
static void awaset(sprite_status *pActwk);
static void ring4set(sprite_status *pActwk);
static void bp1000(sprite_status *pActwk);
static void ring4_init(sprite_status *pActwk);
static void ring4_move(sprite_status *pActwk);
static void ring4_get(sprite_status *pActwk);
static void ring4_die(sprite_status *pActwk);
static void ring4_erase(sprite_status *pActwk);
static void tensu4_init(sprite_status *pActwk);
static void tensu4_move(sprite_status *pActwk);

static sprite_pattern pat0 = {1, {{-16, -8, 0, 481}}};
static sprite_pattern pat1 = {1, {{-16, 0, 0, 482}}};
static sprite_pattern pat2 = {1, {{-16, 0, 0, 483}}};
sprite_pattern *swgun4pat[3] = {&pat0, &pat1, &pat2};

void swgun4(sprite_status *pActwk) {
    void (*tbl[3])(sprite_status *) = {&swgun4_init, &swgun4_move,
                                       &swgun4_move1};

    tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
    frameout_s00(pActwk, pActwk->state.switch_gun.origin_x);
}

static void swgun4_init(sprite_status *pActwk) {
    sprite_status *pNewActwk;
    Sint16 *a2;
    Sint16 i;
    Uint8 d1;
    Sint16 tbl[12] = {0, 0, -64, 64, -128, 128, 64, -64, 96, -128, 128, -128};

    pActwk->r_no0 += 2;
    pActwk->actflg |= 4;
    pActwk->sproffset = 1290;
    pActwk->sprpri = 3;
    pActwk->patbase = swgun4pat;
    pActwk->sprhsize = 14;
    pActwk->sprvsize = 8;

    if (pActwk->state.switch_gun.part == 0) {
        pActwk->state.switch_gun.origin_x = pActwk->xposi.w.h;
        pActwk->state.switch_gun.origin_y = pActwk->yposi.w.h;
        pActwk->state.switch_gun.owner_slot = (Uint16)(pActwk - actwk);

        d1 = 1;
        for (i = 0; i <= 4; ++i) {
            if (actwkchk(&pNewActwk) == 0) {
                pNewActwk->actno = 63;

                pNewActwk->state.switch_gun.origin_x = pActwk->state.switch_gun.origin_x;

                pNewActwk->state.switch_gun.owner_slot = (Uint16)(pActwk - actwk);
                pNewActwk->state.switch_gun.part = d1;
                a2 = &tbl[d1 * 2];
                pNewActwk->xposi.w.h = pActwk->xposi.w.h + *a2++;
                pNewActwk->yposi.w.h = pActwk->yposi.w.h + *a2++;
                pNewActwk->state.switch_gun.origin_y = pNewActwk->yposi.w.h;
            }
            ++d1;
        }
    }
}

static void swgun4_move(sprite_status *pActwk) {
    sprite_status *a1;
    Sint16 d0;

    switch_move(pActwk);

    a1 = &actwk[pActwk->state.switch_gun.owner_slot];
    d0 = a1->state.switch_gun.switch_slot;
    if (d0 == 0)
        return;

    if (pActwk->state.switch_gun.active == 0) {
        soundset(191);
        pActwk->state.switch_gun.active = 255;
    }

    if ((Uint16)((Uint16)pActwk->state.switch_gun.timer + 16) < 256) {
        pActwk->state.switch_gun.timer += 16;
        return;
    }
    pActwk->state.switch_gun.timer += 16;

    pActwk->r_no0 += 2;
    ride_on_clr(pActwk, &actwk[0]);
    pActwk->state.switch_gun.delay = pActwk->state.switch_gun.count = 0;
    pActwk->patno = 2;
}

static void swgun4_move1(sprite_status *pActwk) {
    sprite_status *a1;
    void (*tbl[4])(sprite_status *) = {&hariset, &bp1000, &awaset, &ring4set};

    a1 = &actwk[pActwk->state.switch_gun.owner_slot];
    tbl[a1->state.switch_gun.action](pActwk);
}

static void switch_move(sprite_status *pActwk) {
    sprite_status *pPlayerwk;
    sprite_status *pActwk_m;
    Uint16 d0, d1;
    Sint16 r;
    Uint8 tbl[42] = {2, 1, 0, 3, 3, 2, 1, 0, 3, 3, 2, 2, 0, 3,
                     3, 2, 2, 1, 2, 2, 1, 0, 3, 3, 3, 2, 2, 1,
                     0, 3, 3, 3, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0};

    pActwk->state.switch_gun.previously_pressed = pActwk->state.switch_gun.pressed;

    pPlayerwk = &actwk[0];
    r = hitchk_u(pActwk, pPlayerwk);
    if (r) {
        pActwk->state.switch_gun.pressed = 255;
    } else {
        pActwk->state.switch_gun.pressed = 0;
        goto label1;
    }
    if (pPlayerwk->yspeed.w < 0)
        goto label1;
    if (pActwk->state.switch_gun.active)
        goto label1;
    pActwk_m = &actwk[pActwk->state.switch_gun.owner_slot];
    pActwk_m->state.switch_gun.switch_slot = (Uint16)(pActwk - actwk);

    d0 = pActwk->state.switch_gun.part;
    d0 *= 6;
    d1 = pltime.b.b3;
    d1 &= 255;
    d1 /= 10;
    d1 &= 7;
    d0 += d1;
    pActwk->state.switch_gun.action = tbl[d0];

    pActwk_m->state.switch_gun.action = pActwk->state.switch_gun.action;

label1:
    if (pActwk->state.switch_gun.previously_pressed == 0 && pActwk->state.switch_gun.pressed == 255) {
        pPlayerwk->yposi.w.h += 8;
        pActwk->yposi.w.h += 4;
        pActwk->patno = 1;
        pActwk->sprvsize -= 4;
    }

    if (pActwk->state.switch_gun.previously_pressed == 255 && pActwk->state.switch_gun.pressed == 0) {
        pPlayerwk->yposi.w.h -= 8;
        pActwk->yposi.w.h -= 4;
        pActwk->patno = 0;
        pActwk->sprvsize += 4;
    }
}

static void hariset(sprite_status *pActwk) {
    sprite_status *pMaster;
    sprite_status *pSlave;
    sprite_status *pNewActwk;

    if (pActwk->state.switch_gun.count) {
        frameout(pActwk);
        return;
    }
    pMaster = &actwk[pActwk->state.switch_gun.owner_slot];
    pSlave = &actwk[pMaster->state.switch_gun.switch_slot];
    if (pActwk != pSlave) {
        if (pActwk->state.switch_gun.part != 4) {
            if (actwkchk(&pNewActwk) == 0) {
                pNewActwk->actno = 34;
                pNewActwk->xposi.w.h = pActwk->xposi.w.h;

                pNewActwk->state.block4.origin_x = pActwk->state.switch_gun.origin_x;
                pNewActwk->yposi.w.h = pActwk->state.switch_gun.origin_y;
            }
        }
    }
    ++pActwk->state.switch_gun.count;
}

static void awaset(sprite_status *pActwk) {
    sprite_status *pMaster;
    sprite_status *pSlave;
    sprite_status *pNewActwk;

    pMaster = &actwk[pActwk->state.switch_gun.owner_slot];
    pSlave = &actwk[pMaster->state.switch_gun.switch_slot];
    if (pActwk == pSlave) {
        if ((Uint16)((Uint16)pActwk->state.switch_gun.count + 1) > 255) {
            frameout(pActwk);
        }
        ++pActwk->state.switch_gun.count;
        return;
    }
    if ((Uint16)((Uint16)pActwk->state.switch_gun.delay + 4) <= 255) {
        pActwk->state.switch_gun.delay += 4;
        return;
    }
    pActwk->state.switch_gun.delay += 4;
    if (actwkchk(&pNewActwk) == 0) {
        pNewActwk->actno = 32;
        pNewActwk->xposi.w.h = pActwk->xposi.w.h;
        pNewActwk->yposi.w.h = pActwk->state.switch_gun.origin_y;
        pNewActwk->userflag.b.h = 2;
    }
    ++pActwk->state.switch_gun.count;
    if (pActwk->state.switch_gun.count >= 2) {
        frameout(pActwk);
    }
}

static void ring4set(sprite_status *pActwk) {
    sprite_status *pMaster;
    sprite_status *pNewActwk;
    Sint16 d0;
    char tbl[22] = {-32, 0, 32, 64, 96, 127, 96, 64, 32, 0, -32,
                    -32, 0, 32, 64, 96, 127, 96, 64, 32, 0, -32};

    pMaster = &actwk[pActwk->state.switch_gun.owner_slot];
    if (pActwk != pMaster) {
        frameout(pActwk);
        return;
    }
    if ((Uint16)pActwk->state.switch_gun.count + 16 < 256) {
        pActwk->state.switch_gun.count += 16;
        return;
    }
    pActwk->state.switch_gun.count += 16;
    if (pActwk->state.switch_gun.delay >= 21) {
        frameout(pActwk);
        return;
    }

    if (actwkchk(&pNewActwk) == 0) {
        pNewActwk->actno = 64;
        d0 = pActwk->yposi.w.h;
        d0 -= 384;
        pNewActwk->yposi.w.h = d0;
        d0 = tbl[pActwk->state.switch_gun.delay];
        d0 += pActwk->xposi.w.h;
        pNewActwk->xposi.w.h = d0;
    }
    ++pActwk->state.switch_gun.delay;
}

static void bp1000(sprite_status *pActwk) {
    sprite_status *pMaster;
    sprite_status *pSlave;
    sprite_status *pNewActwk;

    if (pActwk->state.switch_gun.count) {
        frameout(pActwk);
        return;
    }
    pMaster = &actwk[pActwk->state.switch_gun.owner_slot];
    pSlave = &actwk[pMaster->state.switch_gun.switch_slot];
    if (pMaster != pSlave) {
        scoreup(100);
        if (actwkchk(&pNewActwk) == 0) {
            pNewActwk->actno = 65;
            pNewActwk->xposi.w.h = pActwk->xposi.w.h;
            pNewActwk->yposi.w.h = pActwk->yposi.w.h;
        }
    }
    ++pActwk->state.switch_gun.count;
}

static sprite_pattern ringsp0 = {1, {{-8, -8, 0, 362}}};
static sprite_pattern ringsp1 = {1, {{-8, -8, 0, 363}}};
static sprite_pattern ringsp2 = {1, {{-4, -8, 0, 364}}};
static sprite_pattern ringsp3 = {1, {{-8, -8, 0, 365}}};
static sprite_pattern ringsp4 = {1, {{-8, -8, 0, 366}}};
static sprite_pattern ringsp5 = {1, {{-8, -8, 0, 367}}};
static sprite_pattern ringsp6 = {1, {{-8, -8, 0, 368}}};
static sprite_pattern ringsp7 = {1, {{-8, -8, 0, 369}}};
static sprite_pattern ringsp8;
static sprite_pattern *ringpat[9] = {&ringsp0, &ringsp1, &ringsp2,
                                     &ringsp3, &ringsp4, &ringsp5,
                                     &ringsp6, &ringsp7, &ringsp8};
static Uint8 pchg0[6] = {5, 4, 5, 6, 7, 252};
static Uint8 *ringchg[1] = {pchg0};

void ring4(sprite_status *pActwk) {
    void (*tbl[5])(sprite_status *) = {&ring4_init, &ring4_move, &ring4_get,
                                       &ring4_die, &ring4_erase};

    tbl[pActwk->r_no0 / 2](pActwk);
}

static void ring4_init(sprite_status *pActwk) {

    pActwk->r_no0 += 2;
    pActwk->sprvsize = 8;
    pActwk->sprhs = 8;
    pActwk->patbase = ringpat;
    pActwk->sproffset = 42926;
    pActwk->actflg |= 4;
    pActwk->sprpri = 3;
    pActwk->colino = 71;
    pActwk->sprhsize = 8;
    pActwk->state.switch_gun.speed = 2048;
    pActwk->yspeed.w = 256;
    pActwk->state.switch_gun.lifetime = 255;
    pActwk->state.switch_gun.release_delay = 48;

    ring4_move(pActwk);
}

static void ring4_move(sprite_status *pActwk) {
    Sint16 d0, d1;

    speedset2(pActwk);
    pActwk->yspeed.w += 24;

    if (pActwk->state.switch_gun.release_delay) {
        --pActwk->state.switch_gun.release_delay;
        if (pActwk->state.switch_gun.release_delay)
            goto label1;
    }

    d1 = emycol_d(pActwk);
    if (d1 < 0) {
        pActwk->yposi.w.h += d1;
        d0 = pActwk->yspeed.w;
        d0 >>= 2;
        pActwk->yspeed.w -= d0;
        pActwk->yspeed.w *= -1;
    }
label1:
    d0 = pActwk->state.switch_gun.origin_x;
    d0 += pActwk->state.switch_gun.speed;
    pActwk->state.switch_gun.origin_x = d0;
    d0 >>= 12;
    d0 &= 3;
    pActwk->patno = d0;
    pActwk->state.switch_gun.speed -= 8;

    --pActwk->state.switch_gun.lifetime;
    if (pActwk->state.switch_gun.lifetime == 0) {
        ring4_erase(pActwk);
        return;
    }
    d0 = scralim_down;
    d0 += 224;
    if (d0 < pActwk->yposi.w.h) {
        ring4_erase(pActwk);
        return;
    }
    actionsub(pActwk);
}

static void ring4_get(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->colino = 0;
    pActwk->sprpri = 1;
    ringgetsub();

    ring4_die(pActwk);
}

static void ring4_die(sprite_status *pActwk) {
    patchg(pActwk, ringchg);
    actionsub(pActwk);
}

static void ring4_erase(sprite_status *pActwk) { frameout(pActwk); }

static sprite_pattern pat00 = {1, {{-8, -4, 0, 484}}};
sprite_pattern *tensu4pat[1] = {&pat00};

void tensu4(sprite_status *pActwk) {
    void (*tbl[2])(sprite_status *) = {&tensu4_init, &tensu4_move};

    tbl[pActwk->r_no0 / 2](pActwk);
    actionsub(pActwk);
}

static void tensu4_init(sprite_status *pActwk) {
    pActwk->r_no0 += 2;
    pActwk->patbase = tensu4pat;
    pActwk->sproffset = 878;
    pActwk->actflg = 4;
    pActwk->sprpri = 1;
    pActwk->sprhsize = 8;
    pActwk->yspeed.w = -768;

    tensu4_move(pActwk);
}

static void tensu4_move(sprite_status *pActwk) {
    if (pActwk->yspeed.w >= 0) {
        frameout(pActwk);
    } else {
        speedset2(pActwk);
        pActwk->yspeed.w += 24;
    }
}
