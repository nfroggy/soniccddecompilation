#include "../equ.h"
#include "tekkyu4.h"
#include "../action.h"
#include "../actset.h"
#include "../etc.h"

#if defined(R41C)
#define SPRITE_TEKKYU4_BASE 449
#elif defined(R41D)
#define SPRITE_TEKKYU4_BASE 435
#elif defined(R42A)
#define SPRITE_TEKKYU4_BASE 469
#else
#define SPRITE_TEKKYU4_BASE 474
#endif

sprite_pattern tekkyu4_pat0 = {1, {{-16, -16, 0, SPRITE_TEKKYU4_BASE}}};
sprite_pattern *pat_tekkyu4[1] = {&tekkyu4_pat0};

void tekkyu4(sprite_status *pActwk) {
    sprite_status *pMainactwk;

    void (*tekkyu4_acttbl[2])(sprite_status *) = {&tekkyu4init, &tekkyu4move};

    if (pActwk->state.orbiting_spike.parent_slot) {
        pMainactwk = &actwk[pActwk->state.orbiting_spike.parent_slot];
        if (pMainactwk->actno != 56) {
            frameout(pActwk);
            return;
        }
    }
    tekkyu4_acttbl[pActwk->r_no0 / 2](pActwk);
}

void tekkyu4init(sprite_status *pActwk) {
    sprite_status *pNewactwk1, *pNewactwk2, *pNewactwk3;
    Sint16 wD0;

    pActwk->state.orbiting_spike.center_x = pActwk->xposi.w.h;

    if (actwkchk(&pNewactwk3) != 0) {
        frameout(pActwk);
        return;
    }

    pNewactwk3->actno = pActwk->actno;
    pNewactwk3->r_no0 = 2;
    pNewactwk3->state.orbiting_spike.parent_slot = pActwk - actwk;

    if (actwkchk(&pNewactwk2) != 0) {
        frameout(pActwk);
        return;
    }

    pNewactwk2->actno = pActwk->actno;
    pNewactwk2->r_no0 = 2;
    pNewactwk2->state.orbiting_spike.parent_slot = pActwk - actwk;

    if (actwkchk(&pNewactwk1) != 0) {
        frameout(pActwk);
        return;
    }

    pNewactwk1->actno = pActwk->actno;
    pNewactwk1->r_no0 = 2;
    pNewactwk1->state.orbiting_spike.parent_slot = pActwk - actwk;

    wD0 = -2048;

    if (pActwk->userflag.b.h & 128)
        wD0 *= -1;

    pNewactwk1->state.orbiting_spike.angle = (Sint32)wD0;
    pNewactwk2->state.orbiting_spike.angle = wD0 * 2;
    pNewactwk3->state.orbiting_spike.angle = wD0 * 3;

    pActwk->state.orbiting_spike.angle_step = 256;
    if (pActwk->userflag.b.h & 128)
        pActwk->state.orbiting_spike.angle_step *= -1;

    if ((wD0 = pActwk->userflag.b.h) & 128)
        wD0 *= -1;

    pActwk->state.orbiting_spike.shift = wD0 & 127;

    pActwk->sprpri = 1;
    pNewactwk1->sprpri = 2;
    pNewactwk2->sprpri = 3;
    pNewactwk3->sprpri = 4;

    act_init_sub(pActwk, pActwk);
    act_init_sub(pActwk, pNewactwk1);
    act_init_sub(pActwk, pNewactwk2);
    act_init_sub(pActwk, pNewactwk3);
}

void act_init_sub(sprite_status *pActwk, sprite_status *pNewactwk) {
    pNewactwk->actflg |= 4;
    pNewactwk->colino = 169;
    pNewactwk->sprhs = 16;
    pNewactwk->sprhsize = 16;
    pNewactwk->sprvsize = 16;
    pNewactwk->sproffset = 880;
    pNewactwk->patbase = pat_tekkyu4;
    pNewactwk->r_no0 = 2;
    pNewactwk->state.orbiting_spike.origin_x = pActwk->xposi.w.h;
    pNewactwk->state.orbiting_spike.origin_y = pActwk->yposi.w.h;
    pNewactwk->state.orbiting_spike.angle_step = pActwk->state.orbiting_spike.angle_step;
    pNewactwk->state.orbiting_spike.shift = pActwk->state.orbiting_spike.shift;
}

void tekkyu4move(sprite_status *pActwk) {
    Uint16 wD0, wD1;

    pActwk->state.orbiting_spike.angle += pActwk->state.orbiting_spike.angle_step;

    sinset(pActwk->state.orbiting_spike.angle >> 8, (Sint16 *)&wD0, (Sint16 *)&wD1);

    wD0 = (Sint16)wD0 >> pActwk->state.orbiting_spike.shift;
    wD1 = (Sint16)wD1 >> pActwk->state.orbiting_spike.shift;

    pActwk->xposi.w.h = pActwk->state.orbiting_spike.origin_x + (Sint16)wD1;
    pActwk->yposi.w.h = pActwk->state.orbiting_spike.origin_y + (Sint16)wD0;

    actionsub(pActwk);

    if (!pActwk->state.orbiting_spike.parent_slot)
        frameout_s(pActwk);
}
