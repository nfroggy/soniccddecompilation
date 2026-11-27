#include "../equ.h"
#include "boss_1.h"
#include "../action.h"
#include "../actset.h"
#include "../dircol.h"
#include "../etc.h"
#include "../goal.h"
#include "../loader2.h"
#include "../playsub.h"
#include "../score.h"
#include "col1c.h"

Uint8 egg1_pchg0[3] = {59, 0, 255};
Uint8 egg1_pchg1[4] = {7, 2, 3, 255};
Uint8 egg1_pchg2[6] = {3, 1, 5, 4, 6, 255};
Uint8 egg1_pchg3[4] = {3, 7, 8, 255};
Uint8 egg1_pchg4[4] = {3, 9, 10, 255};
Uint8 *egg1_pchg[5] = {egg1_pchg0, egg1_pchg1, egg1_pchg2, egg1_pchg3,
                       egg1_pchg4};
sprite_pattern spr_egg1_pat0 = {1, {{-28, -24, 0, 512}}};
sprite_pattern spr_egg1_pat1 = {1, {{-28, -40, 0, 513}}};
sprite_pattern spr_egg1_pat2 = {1, {{-28, -24, 0, 514}}};
sprite_pattern spr_egg1_pat3 = {1, {{-28, -24, 0, 515}}};
sprite_pattern spr_egg1_pat4 = {1, {{-28, -40, 0, 516}}};
sprite_pattern spr_egg1_pat5 = {1, {{-28, -24, 0, 517}}};
sprite_pattern spr_egg1_pat6 = {1, {{-28, -24, 0, 518}}};
sprite_pattern spr_egg1_pat7 = {1, {{-28, -24, 0, 519}}};
sprite_pattern spr_egg1_pat8 = {1, {{-28, -24, 0, 520}}};
sprite_pattern spr_egg1_pat9 = {1, {{-28, -24, 0, 521}}};
sprite_pattern spr_egg1_pat10 = {1, {{-28, -24, 0, 522}}};
sprite_pattern *egg1_pat[11] = {&spr_egg1_pat0, &spr_egg1_pat1, &spr_egg1_pat2,
                                &spr_egg1_pat3, &spr_egg1_pat4, &spr_egg1_pat5,
                                &spr_egg1_pat6, &spr_egg1_pat7, &spr_egg1_pat8,
                                &spr_egg1_pat9, &spr_egg1_pat10};
sprite_pattern spr_egg1body_pat0 = {2, {{0, 8, 0, 511}, {-36, -31, 0, 498}}};
sprite_pattern *egg1body_pat[1] = {&spr_egg1body_pat0};
sprite_pattern spr_egg1leg1_pat0 = {1, {{-8, -8, 0, 499}}};
sprite_pattern *egg1leg1_pat[1] = {&spr_egg1leg1_pat0};
sprite_pattern spr_egg1leg2_pat0 = {1, {{-12, -20, 0, 500}}};
sprite_pattern *egg1leg2_pat[1] = {&spr_egg1leg2_pat0};
sprite_pattern spr_egg1leg3_pat0 = {1, {{-32, -20, 0, 501}}};
sprite_pattern *egg1leg3_pat[1] = {&spr_egg1leg3_pat0};
sprite_pattern spr_egg1arm1_pat0 = {1, {{-24, -12, 0, 502}}};
sprite_pattern *egg1arm1_pat[1] = {&spr_egg1arm1_pat0};
sprite_pattern spr_egg1arm2_pat0 = {1, {{-8, -8, 0, 503}}};
sprite_pattern *egg1arm2_pat[1] = {&spr_egg1arm2_pat0};
sprite_pattern spr_egg1arm3_pat10 = {2, {{-14, -8, 0, 504}, {10, -8, 0, 523}}};
sprite_pattern spr_egg1arm3_pat11 = {2, {{-6, -8, 0, 505}, {10, -8, 0, 523}}};
sprite_pattern spr_egg1arm3_pat12 = {2, {{2, -8, 0, 506}, {10, -8, 0, 523}}};
sprite_pattern *egg1arm3_pat1[3] = {&spr_egg1arm3_pat10, &spr_egg1arm3_pat11,
                                    &spr_egg1arm3_pat12};
sprite_pattern spr_egg1arm3_pat20 = {1, {{-14, -8, 0, 507}}};
sprite_pattern spr_egg1arm3_pat21 = {1, {{-6, -8, 0, 508}}};
sprite_pattern spr_egg1arm3_pat22 = {1, {{2, -8, 0, 509}}};
sprite_pattern *egg1arm3_pat2[3] = {&spr_egg1arm3_pat20, &spr_egg1arm3_pat21,
                                    &spr_egg1arm3_pat22};
sprite_pattern spr_egg1arm4_pat0 = {1, {{-20, -16, 0, 510}}};
sprite_pattern *egg1arm4_pat[1] = {&spr_egg1arm4_pat0};
extern Sint16 scr_dir_tbl[6];

void egg1(sprite_status *pActwk) {
    Sint32 (*tbl[8])(sprite_status *) = {&egg1_ini, &egg1_01,  &egg1_02,
                                         &egg1_03,  &egg1_04,  &egg1_05,
                                         &egg1_06,  &egg1_wait};

    egg1_anime(pActwk);
    egg1_jisin(pActwk);
    egg1_warai_chk(pActwk);
    egg1_hit_chk(pActwk);
    if (tbl[pActwk->r_no0 / 2](pActwk) != 0) {
        patchg(pActwk, egg1_pchg);
        actionsub(pActwk);
    }
}

void egg1_anime(sprite_status *pActwk) {
    if (!pActwk->state.egg1.pilot.animation_timer)
        return;
    --pActwk->state.egg1.pilot.animation_timer;
    if (pActwk->state.egg1.pilot.animation_timer)
        return;
    pActwk->patno = 0;
    pActwk->patcnt = 0;
    pActwk->pattim = 0;
    pActwk->pattimm = 0;
    pActwk->mstno.b.h = 0;
}

void egg1_jisin(sprite_status *pActwk) {
    Sint16 temp0 = 784;
    Sint16 temp1 = 1;

    if (bossflag) {
        temp0 = 256;
        if (pActwk->state.egg1.pilot.shake_timer) {
            --pActwk->state.egg1.pilot.shake_timer;
            if (pActwk->state.egg1.pilot.shake_timer & 1)
                temp1 *= -1;

            temp0 += temp1;
        }
    }
    scralim_down = temp0;
    scralim_n_down = temp0;
}

void sonic_hajiku(sprite_status *subact) {
    Sint16 temp1 = 1024, temp2 = -1024;

    actwk[0].mspeed.w = 1024;
    if (!(actwk[0].cddat & 2)) {
        actwk[0].direc.b.h ^= -128;
        temp2 = 0;
    }
    if (actwk[0].xposi.w.h < subact->xposi.w.h)
        temp1 *= -1;
    actwk[0].xspeed.w = temp1;
    actwk[0].yspeed.w = temp2;
}

void egg1_coliude(sprite_status *subact, sprite_status *pActwk) {

    subact->state.egg1.flags |= 16;
    sonic_hajiku(subact);
    egg1coli_set(pActwk);
    soundset(152);
    egg1_warai_chk(pActwk);
}

void egg1_hit_chk(sprite_status *pilot) {
    egg1_state *boss = &pilot->state.egg1;
    if (boss->pilot.hit_cooldown) {
        if (--boss->pilot.hit_cooldown == 0)
            egg1coli_set(pilot);
        return;
    }
    if (!(boss->flags & 8))
        return;
    if (!pilot->colino) {
        egg1_coli(pilot, pilot);
        return;
    }

    egg1_state *body = &boss->child->state.egg1;
    sprite_status *hips[] = {body->child, body->other_child};
    for (int i = 0; i < 2; ++i) {
        sprite_status *knee = hips[i]->state.egg1.child;
        sprite_status *foot = knee->state.egg1.child;
        if (!knee->colino || !foot->colino) {
            egg1_coli(knee->colino ? foot : knee, pilot);
            return;
        }
    }

    egg1_state *shoulders = &boss->other_child->state.egg1;
    if (boss->pilot.hit_points == 3) {
        sprite_status *right_hand = shoulders->other_child->state.egg1.child->state.egg1.child;
        if (!right_hand->colino) {
            egg1_coliude(right_hand, pilot);
            return;
        }
    }
    if (boss->pilot.hit_points >= 2) {
        sprite_status *left_hand = shoulders->child->state.egg1.child->state.egg1.child;
        if (!left_hand->colino)
            egg1_coliude(left_hand, pilot);
    }
}

void egg1_warai_chk(sprite_status *pActwk) {

    if (!pActwk->mstno.b.h) {
        if (actwk[1].patno != 0 || actwk[0].r_no0 == 6) {

            pActwk->patno = 0;
            pActwk->patcnt = 0;
            pActwk->pattim = 0;
            pActwk->pattimm = 0;
            pActwk->mstno.b.h = 1;
            pActwk->state.egg1.pilot.animation_timer = 60;
        }
    }
}

static void detach_leg(sprite_status *hip) {
    sprite_status *knee = hip->state.egg1.child;
    sprite_status *foot = knee->state.egg1.child;

    /* The hip's angle step originally occupied the top byte of its debris velocity. */
    hip->state.egg1.limb.velocity_x = (Sint32)hip->state.egg1.limb.angle_step * 0x1000000;
    hip->r_no0 = 24;
    knee->r_no0 = 14;
    knee->colino = knee->colicnt = 0;
    foot->r_no0 = 12;
    foot->colino = foot->colicnt = 0;
}

void egg1_coli(sprite_status *subact, sprite_status *pActwk) {

    pActwk->state.egg1.pilot.hit_cooldown = 20;

    sonic_hajiku(subact);

    pActwk->patno = 0;
    pActwk->patcnt = 0;
    pActwk->pattim = 0;
    pActwk->pattimm = 0;
    pActwk->mstno.b.h = 2;
    pActwk->state.egg1.pilot.animation_timer = 120;
    --pActwk->state.egg1.pilot.hit_points;
    if (!pActwk->state.egg1.pilot.hit_points) {

        pActwk->patno = 0;
        pActwk->patcnt = 0;
        pActwk->pattim = 0;
        pActwk->pattimm = 0;
        pActwk->mstno.b.h = 2;
        pActwk->state.egg1.pilot.animation_timer = 0;

        pActwk->state.egg1.flags &= 247;
        pActwk->r_no1 = 0;

        pActwk->r_no0 = 6;
        pActwk->state.egg1.pilot.timer = 0;
        pActwk->colino = 0;
        pActwk->colicnt = 0;
        pActwk->state.egg1.other_child->r_no0 = 4;

        sprite_status *body = pActwk->state.egg1.child;
        body->r_no0 = 14;
        detach_leg(body->state.egg1.child);
        detach_leg(body->state.egg1.other_child);
    } else {
        if (pActwk->state.egg1.pilot.hit_points != 2) {

            subact = pActwk->state.egg1.other_child;
            subact->state.egg1.flags |= 64;
            egg1coli_set_body(pActwk);
        } else {

            subact = pActwk->state.egg1.other_child;
            subact->state.egg1.flags |= 32;
            egg1coli_set_arm_l(pActwk);
        }
    }
}

void egg1coli_set_body(sprite_status *pilot) {
    egg1_state *body = &pilot->state.egg1.child->state.egg1;
    sprite_status *hips[] = {body->child, body->other_child};

    pilot->colino = 252;
    pilot->colicnt = 2;
    for (int i = 0; i < 2; ++i) {
        sprite_status *knee = hips[i]->state.egg1.child;
        sprite_status *foot = knee->state.egg1.child;
        knee->colino = 189;
        knee->colicnt = 2;
        foot->colino = 190;
        foot->colicnt = 2;
    }
}

void egg1coli_set_arm(sprite_status *subact) {
    subact = subact->state.egg1.child->state.egg1.child;
    subact->colino = 255;
    subact->colicnt = 2;
}

void egg1coli_set_arm_l(sprite_status *pActwk) {
    egg1coli_set_arm(pActwk->state.egg1.other_child->state.egg1.child);
    egg1coli_set_body(pActwk);
}

void egg1coli_set_arm_r(sprite_status *pActwk) {
    egg1coli_set_arm(pActwk->state.egg1.other_child->state.egg1.other_child);
    egg1coli_set_arm_l(pActwk);
}

void egg1coli_set(sprite_status *pActwk) {
    if (pActwk->state.egg1.pilot.hit_points == 3)
        egg1coli_set_arm_r(pActwk);
    if (pActwk->state.egg1.pilot.hit_points == 2)
        egg1coli_set_arm_l(pActwk);
    if (pActwk->state.egg1.pilot.hit_points == 1)
        egg1coli_set_body(pActwk);
}

Sint32 egg1_ini(sprite_status *pActwk) {
    bossstart = 1;

    pActwk->cddat = 0;
    pActwk->r_no0 = 2;
    pActwk->actflg = 4;
    pActwk->sprpri = 6;
    pActwk->sprhsize = 20;
    pActwk->sprvsize = 8;
    pActwk->sproffset = 1021;
    pActwk->patbase = egg1_pat;

    pActwk->mstno.b.h = 1;
    pActwk->patno = 0;
    pActwk->patcnt = 0;
    pActwk->pattim = 0;
    pActwk->pattimm = 0;

    pActwk->xposi.w.h = 3154;
    pActwk->yposi.w.h = 120;

    colorset2(5);
    return 1;
}

/* Each foot and hand also links back to the torso for grounded movement. */
static void link_limb(sprite_status *anchor, sprite_status *joint,
                      sprite_status *segment, sprite_status *tip,
                      sprite_status *body) {
    joint->state.egg1.parent = anchor;
    joint->state.egg1.child = segment;
    segment->state.egg1.parent = joint;
    segment->state.egg1.child = tip;
    tip->state.egg1.parent = segment;
    tip->state.egg1.child = body;
}

static int egg1_make_act(sprite_status *pilot) {
    enum {
        BODY, HIP_L, KNEE_L, FOOT_L, HIP_R, KNEE_R, FOOT_R, SHOULDERS,
        ARM_L, FOREARM_L, HAND_L, ARM_R, FOREARM_R, HAND_R, PART_COUNT
    };
    static const struct { Uint8 actor, priority, flags; } layout[PART_COUNT] = {
        {43, 6, 0},
        {44, 6, 0}, {45, 3, 0}, {46, 2, 0},
        {44, 7, 4}, {45, 6, 4}, {46, 5, 4},
        {47, 3, 0},
        {48, 5, 0}, {49, 4, 0}, {50, 3, 0},
        {48, 7, 4}, {49, 7, 4}, {50, 6, 4}
    };
    sprite_status *parts[PART_COUNT];

    /* Reserve the entire assembly before any part can enter its update routine. */
    for (int i = 0; i < PART_COUNT; ++i) {
        if (actwkchk(&parts[i]) != 0) {
            while (i > 0)
                parts[--i]->actno = 0;
            return 0;
        }
        parts[i]->actno = layout[i].actor;
    }
    for (int i = 0; i < PART_COUNT; ++i) {
        parts[i]->xposi.w.h = pilot->xposi.w.h;
        parts[i]->yposi.w.h = pilot->yposi.w.h;
        parts[i]->sprpri = layout[i].priority;
        parts[i]->state.egg1.flags = layout[i].flags;
    }

    sprite_status *body = parts[BODY];
    sprite_status *shoulders = parts[SHOULDERS];
    pilot->state.egg1.child = body;
    pilot->state.egg1.other_child = shoulders;
    body->state.egg1.parent = pilot;
    body->state.egg1.child = parts[HIP_L];
    body->state.egg1.other_child = parts[HIP_R];
    shoulders->state.egg1.parent = body;
    shoulders->state.egg1.child = parts[ARM_L];
    shoulders->state.egg1.other_child = parts[ARM_R];
    link_limb(body, parts[HIP_L], parts[KNEE_L], parts[FOOT_L], body);
    link_limb(body, parts[HIP_R], parts[KNEE_R], parts[FOOT_R], body);
    link_limb(shoulders, parts[ARM_L], parts[FOREARM_L], parts[HAND_L], body);
    link_limb(shoulders, parts[ARM_R], parts[FOREARM_R], parts[HAND_R], body);
    parts[ARM_L]->state.egg1.limb.angle = 128;
    parts[FOREARM_L]->patbase = egg1arm3_pat1;
    parts[FOREARM_R]->patbase = egg1arm3_pat2;

    pilot->state.egg1.pilot.hit_points = 3;
    egg1coli_set(pilot);
    return 1;
}

Sint32 egg1_01(sprite_status *pActwk) {
    scralim_right = 2752;
    scralim_n_right = 2752;

    if (actwk[0].xposi.w.h < 2666)
        return 1;
    if (actwk[0].xposi.w.h - 160 < scralim_left)
        return 1;

    if (actwk[0].xposi.w.h >= 2912) {
        pActwk->r_no0 = 12;
        scralim_right = 2752;
        scralim_n_right = 2752;
        scralim_left = 2752;
        scralim_n_left = 2752;
    } else {
        scralim_left = actwk[0].xposi.w.h - 160;
        scralim_n_left = actwk[0].xposi.w.h - 160;
    }
    return 1;
}

Sint32 egg1_06(sprite_status *pActwk) {

    scra_vline += 6;
    if (scra_vline >= 200) {

        sub_sync(103);

        bossflag = 1;
        pActwk->r_no0 = 14;
    }
    return 1;
}

Sint32 egg1_wait(sprite_status *pActwk) {
    ++pActwk->state.egg1.pilot.timer;
    if (pActwk->state.egg1.pilot.timer == 60) {
        pActwk->xposi.w.h = 3026;
        pActwk->yposi.w.h = 120;
        if (egg1_make_act(pActwk)) {
            pActwk->state.egg1.pilot.timer = 0;
            pActwk->r_no0 = 4;
        } else {
            --pActwk->state.egg1.pilot.timer;
        }
    }
    return 1;
}

Sint32 egg1_02(sprite_status *pActwk) {
    sprite_status *subact;
    Sint16 egg1acttbl[20] = {2,  0,  4, 0,  6,  0,  8,  5,  10, 6,
                             12, 10, 8, 10, 16, 50, 10, 10, -1, -1};

    subact = pActwk->state.egg1.child;
    if (!(subact->state.egg1.flags & 1))
        return 1;
    subact->state.egg1.flags &= 254;
    if (pActwk->r_no1 == 2) {

        pActwk->mstno.w = 0;
        pActwk->patno = 0;
        pActwk->patcnt = 0;
        pActwk->pattim = 0;
        pActwk->pattimm = 0;

        pActwk->state.egg1.pilot.hit_points = 3;
        pActwk->state.egg1.flags |= 8;
        egg1coli_set(pActwk);
        subact = pActwk->state.egg1.child;
    }

    pActwk->r_no1 += 2;
    subact->state.egg1.flags &= 253;
    while (egg1acttbl[pActwk->r_no1] < 0)
        pActwk->r_no1 = 6;
    subact->r_no0 = egg1acttbl[pActwk->r_no1];
    subact->state.egg1.limb.remaining_steps = egg1acttbl[pActwk->r_no1 + 1];
    return 1;
}

Sint32 egg1_03(sprite_status *pActwk) {
    sprite_status *subact;

    ++pActwk->state.egg1.pilot.timer;

    bom_set(pActwk);

    if (pActwk->state.egg1.pilot.timer == 94) {

        pActwk->state.egg1.pilot.explosion_x = pActwk->xposi.w.h;
        pActwk->state.egg1.pilot.explosion_y = pActwk->yposi.w.h;

        pActwk->mstno.b.h = 3;
        pActwk->patno = 0;
        pActwk->patcnt = 0;
        pActwk->pattim = 0;
        pActwk->pattimm = 0;
        subact = pActwk->state.egg1.child;
        subact->state.egg1.flags |= 1;
    }
    if (pActwk->state.egg1.pilot.timer >= 120) {
        pActwk->state.egg1.pilot.timer = 0;
        pActwk->r_no0 = 8;
        pActwk->sprhsize = 32;
        pActwk->sprvsize = 32;
        scoreup(100);
    }
    return 1;
}

Sint32 egg1_04(sprite_status *pActwk) {
    Sint32 ret = 1;
    Sint16 sin, cos;
    int_union sinl, cosl;
    Sint16 xposi_bak, yposi_bak;

    if (pActwk->r_no1 != 0) {
        pActwk->yposi.w.h -= pActwk->state.egg1.pilot.hover_offset;

        pActwk->state.egg1.pilot.timer += 3;
        sinset(pActwk->state.egg1.pilot.timer, &sin, &cos);
        sinl.l = sin;
        cosl.l = cos;
        sinl.w.l /= 32;
        pActwk->state.egg1.pilot.hover_offset = sinl.w.l;
        pActwk->yposi.w.h += sinl.w.l;

        pActwk->xposi.l += 163840;
        if (pActwk->xposi.w.h >= 3200) {

            pActwk->state.egg1.pilot.timer = 0;
            if (generate_flag == 0)
                sub_sync(17);
            else
                sub_sync(16);
            genecolor();

            bossflag = 0;
            bossstart = 0;
            pActwk->r_no0 = 10;
            ret = egg1_05(pActwk);
        }
    } else {

        ++pActwk->state.egg1.pilot.timer;

        xposi_bak = pActwk->xposi.w.h;
        yposi_bak = pActwk->yposi.w.h;
        pActwk->xposi.w.h = pActwk->state.egg1.pilot.explosion_x;
        pActwk->yposi.w.h = pActwk->state.egg1.pilot.explosion_y;
        bom_set(pActwk);
        pActwk->xposi.w.h = xposi_bak;
        pActwk->yposi.w.h = yposi_bak;

        pActwk->xposi.l += 32768;
        pActwk->yposi.l -= 0x20000;
        if (pActwk->yposi.w.h <= 344) {
            ++pActwk->r_no1;
            pActwk->patno = 0;
            pActwk->patcnt = 0;
            pActwk->pattim = 0;
            pActwk->pattimm = 0;
            pActwk->mstno.b.h = 4;
            pActwk->state.egg1.pilot.timer = 64;
            pActwk->state.egg1.pilot.hover_offset = 8;
        }
    }
    return ret;
}

Sint32 egg1_05(sprite_status *pActwk) {
    Sint16 temp0, temp1;
    Sint32 ret = 1;

    temp0 = scr_dir_tbl[1];
    temp1 = scr_dir_tbl[2];
    scralim_right += 6;
    scralim_n_right += 6;
    if (temp1 > scralim_right)
        ret = 0;
    else {
        scralim_right = temp1;
        scralim_n_right = temp1;
        ret = 0;
        frameout(pActwk);
    }
    return ret;
}

void egg1body(sprite_status *pActwk) {
    Sint32 (*tbl[9])(sprite_status *) = {
        &egg1body_ini, &egg1body_01, &egg1body_02, &egg1body_03, &egg1body_04,
        &egg1body_05,  &egg1body_06, &egg1body_07, &egg1body_08};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

void spd_normal(sprite_status *pActwk) {
    sprite_status *subact1, *subact2;

    subact1 = pActwk->state.egg1.child;
    subact1->state.egg1.limb.angle_step = 2;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 32768;
    subact1->state.egg1.limb.velocity_y = 16384;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 16384;
    subact1->state.egg1.limb.velocity_y = 32768;

    subact1 = pActwk->state.egg1.other_child;
    subact1->state.egg1.limb.angle_step = 2;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 32768;
    subact1->state.egg1.limb.velocity_y = 16384;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 16384;
    subact1->state.egg1.limb.velocity_y = 32768;

    subact1 = pActwk->state.egg1.parent;
    subact2 = subact1->state.egg1.other_child;
    subact1 = subact2->state.egg1.other_child;
    if (subact1) {
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags &= 127;
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags &= 127;
    }

    subact1 = subact2->state.egg1.child;
    if (subact1) {
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags &= 127;
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags &= 127;
    }
}

Sint32 egg1body_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->r_no0 = 2;
    pActwk->actflg = 4;
    pActwk->sprhsize = 36;
    pActwk->sprvsize = 32;
    pActwk->sproffset = 857;
    pActwk->patbase = egg1body_pat;
    spd_normal(pActwk);
    return 1;
}

Sint32 egg1body_08(sprite_status *pActwk) {
    --pActwk->state.egg1.limb.remaining_steps;
    if (!pActwk->state.egg1.limb.remaining_steps) {
        spd_normal(pActwk);
        pActwk->state.egg1.flags |= 1;
        pActwk->state.egg1.flags &= 253;
    }
    return 1;
}

void bup_set(sprite_status *legActwk) {
    sprite_status *subact;

    legActwk->state.egg1.flags |= 32;
    subact = legActwk->state.egg1.child;
    subact->state.egg1.flags |= 32;
    subact = subact->state.egg1.child;
    subact->state.egg1.flags |= 32;
}

void bup_clr(sprite_status *legActwk) {
    sprite_status *subact;

    legActwk->state.egg1.flags &= 223;
    subact = legActwk->state.egg1.child;
    subact->state.egg1.flags &= 223;
    subact = subact->state.egg1.child;
    subact->state.egg1.flags &= 223;
}

void grd_set(sprite_status *legActwk) {
    sprite_status *subact;

    legActwk->state.egg1.flags |= 16;
    subact = legActwk->state.egg1.child;
    subact->state.egg1.flags |= 16;
    subact = subact->state.egg1.child;
    subact->state.egg1.flags |= 16;
}

void grd_clr(sprite_status *legActwk) {
    sprite_status *subact;

    legActwk->state.egg1.flags &= 239;
    subact = legActwk->state.egg1.child;
    subact->state.egg1.flags &= 239;
    subact = subact->state.egg1.child;
    subact->state.egg1.flags &= 239;
}

Sint32 egg1body_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.other_child;
    subact->r_no0 = 16;
    subact = subact->state.egg1.child;
    subact->r_no0 = 4;
    subact = subact->state.egg1.child;
    subact->r_no0 = 10;

    subact = pActwk->state.egg1.child;
    bup_set(subact);
    if (!(subact->state.egg1.flags & 16)) {
        pActwk->yposi.l += 98304;
        subact = pActwk->state.egg1.parent;
        subact->yposi.l += 98304;
    } else
        pActwk->state.egg1.flags |= 1;
    return 1;
}

Sint32 egg1body_02(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.other_child;
    subact->state.egg1.flags &= 254;
    subact = pActwk->state.egg1.child;
    if (!(subact->state.egg1.flags & 1)) {
        subact->state.egg1.flags &= 254;
        return 1;
    }
    subact->state.egg1.flags &= 254;
    if (subact->r_no0 == 12) {

        subact->r_no0 = 10;
        return 1;
    }
    if (subact->r_no0 == 10) {

        subact->r_no0 = 14;
        return 1;
    }

    subact->r_no0 = 2;
    bup_clr(subact);
    grd_clr(subact);

    subact = pActwk->state.egg1.other_child;
    subact->r_no0 = 8;
    bup_set(subact);
    grd_set(subact);
    subact = subact->state.egg1.child;
    subact->r_no0 = 2;
    subact = subact->state.egg1.child;
    subact->r_no0 = 4;

    pActwk->state.egg1.flags |= 1;
    return 1;
}

Sint32 egg1body_03(sprite_status *pActwk) {
    sprite_status *subact;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;
        armset_2(pActwk);
    }
    subact = pActwk->state.egg1.child;
    if (!(subact->state.egg1.flags & 1))
        return 1;
    subact = pActwk->state.egg1.other_child;
    if (!(subact->state.egg1.flags & 1))
        return 1;

    pActwk->state.egg1.flags &= 253;
    pActwk->state.egg1.flags |= 64;
    pActwk->state.egg1.flags |= 1;
    return 1;
}

Sint32 egg1body_04(sprite_status *pActwk) {
    sprite_status *subact1;
    sprite_status *subact2;
    sprite_status *subact3;
    sprite_status *subact4;

    if (!(pActwk->state.egg1.flags & 64)) {

        subact1 = pActwk->state.egg1.child;
        subact2 = pActwk->state.egg1.other_child;
    } else {

        subact1 = pActwk->state.egg1.other_child;
        subact2 = pActwk->state.egg1.child;
    }
    if (!(subact1->state.egg1.flags & 1))
        return 1;
    if (!(subact2->state.egg1.flags & 1))
        return 1;

    subact3 = subact1->state.egg1.child;
    subact3 = subact3->state.egg1.child;
    subact4 = subact2->state.egg1.child;
    subact1->state.egg1.flags &= 254;
    subact3->state.egg1.flags &= 254;
    subact2->state.egg1.flags &= 254;
    subact4->state.egg1.flags &= 254;

    if (pActwk->xposi.w.h <= 2904) {

        pActwk->state.egg1.limb.remaining_steps = 1;
    }

    --pActwk->state.egg1.limb.remaining_steps;
    if (!pActwk->state.egg1.limb.remaining_steps) {
        pActwk->state.egg1.flags |= 1;
        pActwk->state.egg1.flags &= 253;
        return 1;
    }

    if (pActwk->state.egg1.flags & 64) {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->r_no0 = 8;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;

        subact1 = pActwk->state.egg1.other_child;
        subact1->r_no0 = 2;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;

        armset_1(pActwk);
    } else {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->r_no0 = 2;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;

        subact1 = pActwk->state.egg1.other_child;
        subact1->r_no0 = 8;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;

        armset_2(pActwk);
    }
    return 1;
}

void armset_1(sprite_status *pActwk) {
    sprite_status *subact1, *subact2;

    subact1 = pActwk->state.egg1.parent;
    subact2 = subact1->state.egg1.other_child;
    subact1 = subact2->state.egg1.other_child;
    if (subact1) {
        subact1->r_no0 = 2;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;
        subact1->patno = 0;
    }

    subact1 = subact2->state.egg1.child;
    if (subact1) {
        subact1->r_no0 = 6;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;
        subact1->patno = 0;
    }
}

void armset_2(sprite_status *pActwk) {
    sprite_status *subact1, *subact2;

    subact1 = pActwk->state.egg1.parent;
    subact2 = subact1->state.egg1.other_child;
    subact1 = subact2->state.egg1.other_child;
    if (subact1) {
        subact1->r_no0 = 6;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;
        subact1->patno = 0;
    }

    subact1 = subact2->state.egg1.child;
    if (subact1) {
        subact1->r_no0 = 2;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;
        subact1->patno = 0;
    }
}

void armset_3(sprite_status *pActwk) {
    sprite_status *subact1, *subact2;

    subact1 = pActwk->state.egg1.parent;
    subact2 = subact1->state.egg1.other_child;
    subact1 = subact2->state.egg1.other_child;
    if (subact1) {
        subact1->r_no0 = 2;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 10;
        subact1->patno = 1;
    }

    subact1 = subact2->state.egg1.child;
    if (subact1) {
        subact1->r_no0 = 2;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 10;
        subact1->patno = 1;
    }
}

void spd_up(sprite_status *pActwk) {
    sprite_status *subact1, *subact2;

    subact1 = pActwk->state.egg1.child;
    subact1->state.egg1.limb.angle_step = 8;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 65536;
    subact1->state.egg1.limb.velocity_y = 32768;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 49152;
    subact1->state.egg1.limb.velocity_y = 98304;

    subact1 = pActwk->state.egg1.other_child;
    subact1->state.egg1.limb.angle_step = 8;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 65536;
    subact1->state.egg1.limb.velocity_y = 32768;
    subact1 = subact1->state.egg1.child;
    subact1->state.egg1.limb.velocity_x = 49152;
    subact1->state.egg1.limb.velocity_y = 98304;

    subact1 = pActwk->state.egg1.parent;
    subact2 = subact1->state.egg1.other_child;
    subact1 = subact2->state.egg1.other_child;
    if (subact1) {
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags |= 128;
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags |= 128;
    }

    subact1 = subact2->state.egg1.child;
    if (subact1) {
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags |= 128;
        subact1 = subact1->state.egg1.child;
        subact1->state.egg1.flags |= 128;
    }
}

Sint32 egg1body_05(sprite_status *pActwk) {
    sprite_status *subact1;
    sprite_status *subact2;
    sprite_status *subact3;
    sprite_status *subact4;

    if (!(pActwk->state.egg1.flags & 64)) {

        subact1 = pActwk->state.egg1.child;
        subact2 = pActwk->state.egg1.other_child;
    } else {

        subact1 = pActwk->state.egg1.other_child;
        subact2 = pActwk->state.egg1.child;
    }

    if (!(subact1->state.egg1.flags & 1))
        return 1;
    if (!(subact2->state.egg1.flags & 1))
        return 1;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;
        spd_normal(pActwk);
    } else {

        subact3 = subact1->state.egg1.child;
        subact3 = subact3->state.egg1.child;
        subact4 = subact2->state.egg1.child;
        subact1->state.egg1.flags &= 254;
        subact3->state.egg1.flags &= 254;
        subact2->state.egg1.flags &= 254;
        subact4->state.egg1.flags &= 254;

        if (pActwk->xposi.w.h >= 2976)
            pActwk->state.egg1.limb.remaining_steps = 1;

        --pActwk->state.egg1.limb.remaining_steps;
        if (!pActwk->state.egg1.limb.remaining_steps) {
            pActwk->state.egg1.flags &= 253;
            pActwk->state.egg1.flags |= 1;
            return 1;
        }
    }

    if (pActwk->state.egg1.flags & 64) {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->r_no0 = 22;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;

        subact1 = pActwk->state.egg1.other_child;
        subact1->r_no0 = 18;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;

        armset_2(pActwk);
    } else {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->r_no0 = 18;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 6;

        subact1 = pActwk->state.egg1.other_child;
        subact1->r_no0 = 22;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 8;

        armset_1(pActwk);
    }
    return 1;
}

Sint32 egg1body_06(sprite_status *pActwk) {
    sprite_status *subact1;
    sprite_status *subact2;
    sprite_status *subact3;
    sprite_status *subact4;

    if (!(pActwk->state.egg1.flags & 64)) {

        subact1 = pActwk->state.egg1.child;
        subact2 = pActwk->state.egg1.other_child;
    } else {

        subact1 = pActwk->state.egg1.other_child;
        subact2 = pActwk->state.egg1.child;
    }

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;
        spd_up(pActwk);
    }
    if (subact1->r_no0 == 4) {

        subact3 = subact1->state.egg1.child;
        subact3->r_no0 = 10;
        subact3 = subact2->state.egg1.child;
        subact3->r_no0 = 12;
    }

    if (!(subact1->state.egg1.flags & 1))
        return 1;

    if (!(subact2->state.egg1.flags & 1))
        return 1;

    subact3 = subact1->state.egg1.child;
    subact3 = subact3->state.egg1.child;
    subact4 = subact2->state.egg1.child;
    subact1->state.egg1.flags &= 254;
    subact3->state.egg1.flags &= 254;
    subact2->state.egg1.flags &= 254;
    subact4->state.egg1.flags &= 254;

    --pActwk->state.egg1.limb.remaining_steps;
    if (!pActwk->state.egg1.limb.remaining_steps) {
        pActwk->state.egg1.flags |= 1;
        pActwk->state.egg1.flags &= 253;
        return 1;
    }

    if (pActwk->state.egg1.flags & 64) {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->state.egg1.flags &= 253;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 10;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 2;

        subact1 = pActwk->state.egg1.other_child;
        subact1->state.egg1.flags &= 253;
        subact1->r_no0 = 2;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 12;

        armset_3(pActwk);

    } else {
        pActwk->state.egg1.flags ^= 64;

        subact1 = pActwk->state.egg1.child;
        subact1->state.egg1.flags &= 253;
        subact1->r_no0 = 2;
        bup_clr(subact1);
        grd_clr(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 12;

        subact1 = pActwk->state.egg1.other_child;
        subact1->state.egg1.flags &= 253;
        bup_set(subact1);
        grd_set(subact1);
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 10;
        subact1 = subact1->state.egg1.child;
        subact1->r_no0 = 2;

        armset_3(pActwk);
    }

    return 1;
}

Sint32 egg1body_07(sprite_status *pActwk) {
    Sint32 ret = 1;
    sprite_status *subact;

    if (!(pActwk->state.egg1.flags & 1)) {
        if (emycol_d(pActwk) > 0) {
            subact = pActwk->state.egg1.parent;
            pActwk->yposi.w.h += 2;
            subact->yposi.w.h += 2;
        }
    } else {

        ret = 0;
        frameout(pActwk);
    }
    return ret;
}

void arm_bom(sprite_status *pActwk) {
    sprite_status *subActwk;

    if (actwkchk(&subActwk) == 0) {
        subActwk->r_no1 = 255;
        subActwk->actno = 24;
        subActwk->xposi.w.h = pActwk->xposi.w.h;
        subActwk->yposi.w.h = pActwk->yposi.w.h;
        soundset(158);
    }
}

void egg1arm1(sprite_status *pActwk) {
    Sint32 (*tbl[3])(sprite_status *) = {&egg1arm1_ini, &egg1arm1_01,
                                         &egg1arm1_02};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

Sint32 egg1arm1_ini(sprite_status *pActwk) {
    Sint32 ret = 1;

    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 16;
    pActwk->sprvsize = 12;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1arm1_pat;
    pActwk->r_no0 = 2;
    ret = egg1arm1_01(pActwk);
    return ret;
}

Sint32 egg1arm1_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = subact->xposi.w.h + 24;
    pActwk->yposi.w.h = subact->yposi.w.h - 12;

    if (pActwk->state.egg1.flags & 64) {
        pActwk->state.egg1.flags &= 191;

        subact = pActwk->state.egg1.child;
        subact->r_no0 = 10;
        pActwk->state.egg1.child = 0;
        return 1;
    }
    if (pActwk->state.egg1.flags & 32) {
        pActwk->state.egg1.flags &= 223;

        subact = pActwk->state.egg1.other_child;
        subact->r_no0 = 10;
        pActwk->state.egg1.other_child = 0;
        subact->patno = 0;
        return 1;
    }
    return 1;
}

Sint32 egg1arm1_02(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (!(pActwk->state.egg1.flags & 2)) {

        pActwk->state.egg1.limb.velocity_x = -65536;
        pActwk->state.egg1.limb.velocity_y = -0x20000;
    } else {

        pActwk->state.egg1.limb.velocity_x -= 1536;
        pActwk->state.egg1.limb.velocity_y += 6144;
    }
    pActwk->state.egg1.flags |= 2;
    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void egg1arm2(sprite_status *pActwk) {
    Sint32 (*tbl[6])(sprite_status *) = {&egg1arm2_ini, &egg1arm2_01,
                                         &egg1arm2_02,  &egg1arm2_03,
                                         &egg1arm2_04,  &egg1arm2_05};

    if (tbl[pActwk->r_no0 / 2](pActwk) != 0) {
        if (!(pActwk->state.egg1.flags & 4))
            actionsub(pActwk);
    }
}

Sint32 egg1arm2_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 8;
    pActwk->sprvsize = 8;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1arm2_pat;
    pActwk->r_no0 = 6;
    egg1arm2_01(pActwk);
    return 1;
}

Sint32 egg1arm2_01(sprite_status *pActwk) {
    pActwk->state.egg1.limb.angle -= 2;
    if ((Sint8)pActwk->state.egg1.limb.angle > 0)
        egg1arm2_set(pActwk);
    else {
        pActwk->r_no0 = 4;
        pActwk->state.egg1.limb.angle = 0;
        pActwk->state.egg1.flags |= 1;
        egg1arm2_set(pActwk);
    }
    return 1;
}

Sint32 egg1arm2_03(sprite_status *pActwk) {
    pActwk->state.egg1.limb.angle += 2;
    if ((Sint8)pActwk->state.egg1.limb.angle < 48)
        egg1arm2_set(pActwk);
    else {
        pActwk->r_no0 = 8;
        pActwk->state.egg1.limb.angle = 48;
        pActwk->state.egg1.flags |= 1;
        egg1arm2_set(pActwk);
    }
    return 1;
}

Sint32 egg1arm2_02(sprite_status *pActwk) {
    egg1arm2_set(pActwk);
    return 1;
}

Sint32 egg1arm2_04(sprite_status *pActwk) {
    egg1arm2_set(pActwk);
    return 1;
}

Sint32 egg1arm2_05(sprite_status *pActwk) {
    Sint32 ret = 1;
    sprite_status *subact;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;

        pActwk->state.egg1.limb.velocity_x = 65536;
        pActwk->state.egg1.limb.velocity_y = -0x20000;
        subact = pActwk->state.egg1.child;
        subact->r_no0 = 4;
    } else {

        pActwk->state.egg1.limb.velocity_x += 1536;
        pActwk->state.egg1.limb.velocity_y += 7936;
    }
    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->yposi.l >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void egg1arm2_set(sprite_status *pActwk) {
    sprite_status *subact;
    Sint16 sin, cos;
    int_union sinl, cosl;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = subact->xposi.w.h;
    pActwk->yposi.w.h = subact->yposi.w.h;

    sinset(pActwk->state.egg1.limb.angle + 64, &sin, &cos);
    sinl.l = sin;
    cosl.l = cos;
    sinl.w.l /= 16;
    cosl.w.l /= 16;
    pActwk->xposi.w.h += cosl.w.l;
    pActwk->yposi.w.h += sinl.w.l;

    if (pActwk->state.egg1.flags & 4)
        pActwk->xposi.w.h -= 10;
}

void egg1arm3(sprite_status *pActwk) {
    Sint32 (*tbl[6])(sprite_status *) = {&egg1arm3_ini, &egg1arm3_01,
                                         &egg1arm3_02,  &egg1arm3_03,
                                         &egg1arm3_04,  &egg1arm3_05};

    if (tbl[pActwk->r_no0 / 2](pActwk) != 0) {
        actionsub(pActwk);
    }
}

Sint32 egg1arm3_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 32;
    pActwk->sprvsize = 8;
    pActwk->sproffset = 9049;
    pActwk->r_no0 = 2;
    egg1arm3_01(pActwk);
    return 1;
}

Sint32 egg1arm3_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = pActwk->state.egg1.limb.offset_x.w.h + (subact->xposi.w.h - 36);

    pActwk->yposi.w.h = (Sint32)subact->yposi.w.h;

    if (!(pActwk->state.egg1.flags & 128)) {
        if (actwk[0].yposi.w.h <= pActwk->yposi.w.h) {

            if (pActwk->state.egg1.limb.offset_y.w.h > -8)
                pActwk->state.egg1.limb.offset_y.l -= 65536;
        } else {

            if (pActwk->state.egg1.limb.offset_y.w.h < 8)
                pActwk->state.egg1.limb.offset_y.l += 65536;
        }
        pActwk->yposi.w.h += pActwk->state.egg1.limb.offset_y.w.h;
    }
    return 1;
}

Sint32 egg1arm3_03(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (pActwk->state.egg1.limb.offset_x.w.h > 0)
        pActwk->state.egg1.limb.offset_x.l -= 32768;
    ret = egg1arm3_01(pActwk);
    return ret;
}

Sint32 egg1arm3_04(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (pActwk->state.egg1.limb.offset_x.w.h < 16)
        pActwk->state.egg1.limb.offset_x.l += 32768;
    ret = egg1arm3_01(pActwk);
    return ret;
}

Sint32 egg1arm3_05(sprite_status *pActwk) {
    sprite_status *subact;

    if (pActwk->state.egg1.limb.offset_x.w.h < 8)
        pActwk->state.egg1.limb.offset_x.l += 32768;
    else
        pActwk->patno = 1;
    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = pActwk->state.egg1.limb.offset_x.w.h + (subact->xposi.w.h - 36);
    pActwk->yposi.w.h = (Sint32)subact->yposi.w.h;

    if (pActwk->state.egg1.limb.offset_y.w.h < 8)
        pActwk->state.egg1.limb.offset_y.l += 65536;
    pActwk->yposi.w.h += pActwk->state.egg1.limb.offset_y.w.h;
    return 1;
}

Sint32 egg1arm3_02(sprite_status *pActwk) {
    Sint32 ret = 1;
    sprite_status *subact;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;

        pActwk->state.egg1.limb.explosion_timer.w = 256;
        pActwk->state.egg1.limb.velocity_x = 0;
        pActwk->state.egg1.limb.velocity_y = 65536;
        subact = pActwk->state.egg1.child;
        subact->r_no0 = 4;
    } else {

        pActwk->state.egg1.limb.velocity_x -= 1568;
        pActwk->state.egg1.limb.velocity_y += 4640;
    }
    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else {
        ++pActwk->state.egg1.limb.explosion_timer.b.l;
        if (pActwk->state.egg1.limb.explosion_timer.w % 7 == 0)
            arm_bom(pActwk);
        tenmetu();
    }
    return ret;
}

void egg1arm4(sprite_status *pActwk) {
    Sint32 (*tbl[3])(sprite_status *) = {&egg1arm4_ini, &egg1arm4_01,
                                         &egg1arm4_02};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

Sint32 egg1arm4_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 12;
    pActwk->sprvsize = 16;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1arm4_pat;
    pActwk->r_no0 = 2;
    return 1;
}

Sint32 egg1arm4_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = subact->xposi.w.h - 12;
    pActwk->yposi.w.h = subact->yposi.w.h;

    if (subact->patno) {
        if (subact->patno != 1)
            pActwk->xposi.w.h += 8;
        else
            pActwk->xposi.w.h += 16;
    }

    if (pActwk->state.egg1.flags & 16)
        pActwk->xposi.w.h -= 4;
    pActwk->state.egg1.flags &= 239;
    return 1;
}

Sint32 egg1arm4_02(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;

        pActwk->state.egg1.limb.explosion_timer.b.h = 0;

        pActwk->colino = 0;
        pActwk->colicnt = 0;

        pActwk->state.egg1.limb.velocity_x = 0;
        pActwk->state.egg1.limb.velocity_y = -98304;
    } else {

        pActwk->state.egg1.limb.velocity_x -= 1280;
        pActwk->state.egg1.limb.velocity_y += 6144;
    }
    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void egg1leg1(sprite_status *pActwk) {
    Sint32 (*tbl[13])(sprite_status *) = {
        &egg1leg1_ini, &egg1leg1_01, &egg1leg1_02, &egg1leg1_03, &egg1leg1_04,
        &egg1leg1_05,  &egg1leg1_06, &egg1leg1_07, &egg1leg1_08, &egg1leg1_09,
        &egg1leg1_10,  &egg1leg1_11, &egg1leg1_12};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

Sint32 egg1leg1_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 8;
    pActwk->sprvsize = 8;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1leg1_pat;

    pActwk->r_no0 = 12;
    pActwk->state.egg1.limb.angle = 88;
    pActwk->state.egg1.limb.angle_step = 2;
    return 1;
}

Sint32 egg1leg1_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->r_no0 != 6) {
        if (subact->r_no0 != 8) {
            subact->state.egg1.flags &= 254;
            subact->r_no0 = 6;
        }
    }
    if ((Sint8)pActwk->state.egg1.limb.angle > 0) {
        pActwk->state.egg1.limb.angle -= pActwk->state.egg1.limb.angle_step;

        if ((Sint8)pActwk->state.egg1.limb.angle > 0) {

            egg1leg1_set(pActwk);
            return 1;
        }
    }
    pActwk->state.egg1.limb.angle = 0;
    if (subact->r_no0 != 8) {
        if (!(subact->state.egg1.flags & 1)) {

            subact->state.egg1.flags &= 254;
            egg1leg1_set(pActwk);
            return 1;
        }
        subact->state.egg1.flags &= 254;
    }

    pActwk->r_no0 = 4;
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_02(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    pActwk->state.egg1.limb.angle += pActwk->state.egg1.limb.angle_step;
    if ((Sint8)pActwk->state.egg1.limb.angle >= 88) {

        pActwk->state.egg1.limb.angle = 88;
        pActwk->r_no0 = 6;
        subact->r_no0 = 2;
    }
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_03(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->state.egg1.flags & 16)
        pActwk->state.egg1.flags |= 1;
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_04(sprite_status *pActwk) {
    if (!(pActwk->state.egg1.flags & 1)) {
        pActwk->state.egg1.limb.angle -= pActwk->state.egg1.limb.angle_step;
        if ((Sint8)pActwk->state.egg1.limb.angle < 24) {

            pActwk->state.egg1.limb.angle = 24;
            pActwk->state.egg1.flags |= 1;
        }
    }

    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_05(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->r_no0 != 8)
        subact->r_no0 = 6;
    else {

        if ((Sint8)pActwk->state.egg1.limb.angle == 0) {

            if (subact->state.egg1.flags & 1) {
                subact->state.egg1.flags &= 254;
                pActwk->state.egg1.flags |= 1;
            } else
                subact->state.egg1.flags &= 254;
            egg1leg1_set(pActwk);
        }
    }
    if ((Sint8)pActwk->state.egg1.limb.angle != 0)
        pActwk->state.egg1.limb.angle -= pActwk->state.egg1.limb.angle_step;
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_06(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->r_no0 != 4)
        subact->r_no0 = 2;
    else {

        if ((Sint8)pActwk->state.egg1.limb.angle >= 88) {

            if (subact->state.egg1.flags & 1)
                pActwk->state.egg1.flags |= 1;
            subact->state.egg1.flags &= 254;
            egg1leg1_set(pActwk);
            return 1;
        }
    }

    if ((Sint8)pActwk->state.egg1.limb.angle < 88)
        pActwk->state.egg1.limb.angle += pActwk->state.egg1.limb.angle_step;
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_07(sprite_status *pActwk) {
    Sint32 ret = 1;
    sprite_status *subact;

    if ((Sint8)pActwk->state.egg1.limb.angle < 24) {

        pActwk->state.egg1.limb.angle += pActwk->state.egg1.limb.angle_step;
        subact = pActwk->state.egg1.child;
        subact = subact->state.egg1.child;
        subact->state.egg1.flags |= 128;
        subact = pActwk->state.egg1.parent;
        subact = subact->state.egg1.other_child;
        subact = subact->state.egg1.child;
        subact = subact->state.egg1.child;
        subact->state.egg1.flags |= 128;
        ret = egg1leg1_06(pActwk);
        return ret;
    }
    if ((Sint8)pActwk->state.egg1.limb.angle > 24) {

        pActwk->state.egg1.limb.angle -= pActwk->state.egg1.limb.angle_step;
        ret = egg1leg1_05(pActwk);
        return ret;
    }

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->state.egg1.flags & 1)
        pActwk->state.egg1.flags |= 1;
    egg1leg1_set(pActwk);
    return ret;
}

Sint32 egg1leg1_08(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    subact = subact->state.egg1.child;
    pActwk->xposi.w.h = subact->xposi.w.h - 10;
    pActwk->yposi.w.h = subact->yposi.w.h;
    pActwk->state.egg1.limb.angle = subact->state.egg1.limb.angle;
    return 1;
}

Sint32 egg1leg1_09(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    if (subact->r_no0 != 6) {
        if (subact->r_no0 != 8) {
            subact->state.egg1.flags &= 254;
            subact->r_no0 = 6;
        } else {

            if ((Sint8)pActwk->state.egg1.limb.angle != 32) {
                pActwk->state.egg1.limb.angle -= pActwk->state.egg1.limb.angle_step;
                if (pActwk->state.egg1.limb.angle <= 0) {
                    pActwk->state.egg1.limb.angle = 32;
                    subact->state.egg1.flags &= 254;
                    pActwk->r_no0 = 20;
                }
            } else {

                pActwk->state.egg1.limb.angle = 32;
                subact->state.egg1.flags &= 254;
                pActwk->r_no0 = 20;
            }
        }
    }
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_10(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.child;
    subact = subact->state.egg1.child;
    pActwk->state.egg1.limb.angle += pActwk->state.egg1.limb.angle_step;
    if ((Sint8)pActwk->state.egg1.limb.angle >= 48) {

        pActwk->state.egg1.limb.angle = 48;
        pActwk->r_no0 = 6;
        subact->r_no0 = 2;
    }
    egg1leg1_set(pActwk);
    return 1;
}

Sint32 egg1leg1_11(sprite_status *pActwk) {
    sprite_status *subact;

    if (!(pActwk->state.egg1.flags & 1)) {
        subact = pActwk->state.egg1.child;
        subact = subact->state.egg1.child;
        if (subact->r_no0 != 2) {
            if (subact->r_no0 == 4) {

                pActwk->state.egg1.limb.angle += pActwk->state.egg1.limb.angle_step;
                if ((Sint8)pActwk->state.egg1.limb.angle >= 80) {
                    pActwk->state.egg1.flags |= 1;
                }
                egg1leg1_set(pActwk);
                return 1;
            }

            subact->r_no0 = 2;
        }
    }
    egg1leg1_set(pActwk);
    return 1;
}

void egg1leg1_set(sprite_status *pActwk) {
    Sint16 sin, cos;
    Sint16 sin2, cos2;
    int_union sinl, cosl;
    sprite_status *subact;

    sinset(pActwk->state.egg1.limb.angle, &sin, &cos);
    sinl.l = sin;
    cosl.l = cos;
    sinl.w.l /= 16;
    cosl.w.l /= 16;

    if (pActwk->state.egg1.flags & 16) {
        if (!(pActwk->state.egg1.flags & 32)) {

            subact = pActwk->state.egg1.parent;
            cos2 = cosl.w.l + (subact->xposi.w.h + 12);
            if (pActwk->state.egg1.flags & 4)
                cos2 -= 10;
            pActwk->xposi.w.h = cos2;
            pActwk->yposi.w.h = sinl.w.l + (subact->yposi.w.h + 20);
        } else {
            if (!(pActwk->state.egg1.flags & 2)) {
                pActwk->state.egg1.flags |= 2;
                pActwk->state.egg1.limb.offset_x.w.h = cosl.w.l;
                pActwk->state.egg1.limb.offset_y.w.h = sinl.w.l;
            }

            cos2 = cosl.w.l - pActwk->state.egg1.limb.offset_x.w.h;
            sin2 = sinl.w.l - pActwk->state.egg1.limb.offset_y.w.h;

            pActwk->state.egg1.limb.offset_x.w.h = cosl.w.l;
            pActwk->state.egg1.limb.offset_y.w.h = sinl.w.l;

            subact = pActwk->state.egg1.parent;
            subact->xposi.w.h -= cos2;
            subact->yposi.w.h -= sin2;
            subact = subact->state.egg1.parent;
            subact->xposi.w.h -= cos2;
            subact->yposi.w.h -= sin2;
        }
    } else {
        pActwk->state.egg1.flags &= 253;

        subact = pActwk->state.egg1.parent;
        cos2 = cosl.w.l + (subact->xposi.w.h + 12);
        if (pActwk->state.egg1.flags & 4)
            cos2 -= 10;
        pActwk->xposi.w.h = cos2;
        pActwk->yposi.w.h = sinl.w.l + (subact->yposi.w.h + 20);
    }
}

Sint32 egg1leg1_12(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;
        pActwk->state.egg1.limb.velocity_x = 0;
        pActwk->state.egg1.limb.velocity_y = -163840;
    } else {

        if (pActwk->state.egg1.flags & 16) {
            pActwk->state.egg1.limb.velocity_x -= 1536;
            pActwk->state.egg1.limb.velocity_y += 6240;
        } else {
            pActwk->state.egg1.limb.velocity_x += 1536;
            pActwk->state.egg1.limb.velocity_y += 6240;
        }
    }

    pActwk->xposi.l = (Uint32)pActwk->xposi.l + pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void egg1leg2(sprite_status *pActwk) {
    Sint32 (*tbl[8])(sprite_status *) = {
        &egg1leg2_ini, &egg1leg2_01, &egg1leg2_02, &egg1leg2_03,
        &egg1leg2_04,  &egg1leg2_05, &egg1leg2_06, &egg1leg2_07};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

Sint32 egg1leg2_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->r_no0 = 2;
    pActwk->actflg = 4;
    pActwk->sprvsize = 8;
    pActwk->sprhsize = 20;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1leg2_pat;
    pActwk->state.egg1.limb.velocity_x = 32768;
    pActwk->state.egg1.limb.velocity_y = 16384;
    return 1;
}

Sint32 egg1leg2_01(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = subact->xposi.w.h + 4;
    pActwk->yposi.w.h = subact->yposi.w.h + 16;
    return 1;
}

Sint32 egg1leg2_02(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    subact = subact->state.egg1.parent;
    subact = subact->state.egg1.child;
    subact = subact->state.egg1.child;
    pActwk->xposi.w.h = subact->xposi.w.h - 10;
    pActwk->yposi.w.h = subact->yposi.w.h;
    return 1;
}

Sint32 egg1leg2_03(sprite_status *pActwk) {
    Sint32 xs;

    if (pActwk->state.egg1.limb.offset_x.w.h < 8) {
        pActwk->state.egg1.limb.offset_x.l += pActwk->state.egg1.limb.velocity_x;
        if (pActwk->state.egg1.flags & 16) {
            xs = pActwk->state.egg1.limb.velocity_x;
            xs = -xs;
            leg2_set(xs, 0, pActwk);
            return 1;
        }
    }
    leg2_set2(pActwk);
    return 1;
}

Sint32 egg1leg2_04(sprite_status *pActwk) {
    pActwk->state.egg1.limb.offset_y.w.h = 0;
    if (pActwk->state.egg1.limb.offset_x.w.h > -8) {
        pActwk->state.egg1.limb.offset_x.l -= pActwk->state.egg1.limb.velocity_x;
        if (pActwk->state.egg1.flags & 16) {
            leg2_set(pActwk->state.egg1.limb.velocity_x, 0, pActwk);
            return 1;
        }
    }
    leg2_set2(pActwk);
    return 1;
}

Sint32 egg1leg2_05(sprite_status *pActwk) {
    Sint32 xs, ys;

    if (pActwk->state.egg1.limb.offset_x.w.h > -8) {
        pActwk->state.egg1.limb.offset_x.l -= pActwk->state.egg1.limb.velocity_x;
        xs = pActwk->state.egg1.limb.velocity_x;
    } else
        xs = 0;
    if (pActwk->state.egg1.limb.offset_y.w.h > -4) {
        pActwk->state.egg1.limb.offset_y.l -= pActwk->state.egg1.limb.velocity_y;
        ys = pActwk->state.egg1.limb.velocity_y;
    } else
        ys = 0;
    if (pActwk->state.egg1.flags & 16)
        leg2_set(xs, ys, pActwk);
    else
        leg2_set2(pActwk);
    return 1;
}

Sint32 egg1leg2_06(sprite_status *pActwk) {
    Sint32 xs, ys;

    if (pActwk->state.egg1.limb.offset_x.w.h > -8) {
        pActwk->state.egg1.limb.offset_x.l -= pActwk->state.egg1.limb.velocity_x;
        xs = pActwk->state.egg1.limb.velocity_x;
    } else
        xs = 0;
    if (pActwk->state.egg1.limb.offset_y.w.h < 4) {
        pActwk->state.egg1.limb.offset_y.l += pActwk->state.egg1.limb.velocity_y;
        ys = pActwk->state.egg1.limb.velocity_y;
    } else
        ys = 0;
    if (pActwk->state.egg1.flags & 16) {
        ys = -ys;
        leg2_set(xs, ys, pActwk);
    } else
        leg2_set2(pActwk);
    return 1;
}

void leg2_set(Sint32 xs, Sint32 ys, sprite_status *pActwk) {
    sprite_status *subact;

    if (pActwk->state.egg1.flags & 32) {
        subact = pActwk->state.egg1.parent;
        subact->xposi.l += xs;
        subact->yposi.l += ys;
        subact = subact->state.egg1.parent;
        subact->xposi.l += xs;
        subact->yposi.l += ys;
        subact = subact->state.egg1.parent;
        subact->xposi.l += xs;
        subact->yposi.l += ys;
    }
}

void leg2_set2(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = pActwk->state.egg1.limb.offset_x.w.h + (subact->xposi.w.h + 4);
    pActwk->yposi.w.h = pActwk->state.egg1.limb.offset_y.w.h + (subact->yposi.w.h + 16);
}

Sint32 egg1leg2_07(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (!(pActwk->state.egg1.flags & 2)) {

        pActwk->state.egg1.flags |= 2;
        if (!(pActwk->state.egg1.flags & 16)) {
            pActwk->state.egg1.limb.velocity_x = 0;
            pActwk->state.egg1.limb.velocity_y = -0x20000;
        } else {
            pActwk->state.egg1.limb.velocity_x = 0;
            pActwk->state.egg1.limb.velocity_y = -0x20000;
        }
    } else {

        if (!(pActwk->state.egg1.flags & 16)) {
            pActwk->state.egg1.limb.velocity_x -= 1536;
            pActwk->state.egg1.limb.velocity_y += 6752;
        } else {
            pActwk->state.egg1.limb.velocity_x += 1536;
            pActwk->state.egg1.limb.velocity_y += 6752;
        }
    }
    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;
    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void egg1leg3(sprite_status *pActwk) {
    Sint32 (*tbl[7])(sprite_status *) = {
        &egg1leg3_ini, &egg1leg3_01, &egg1leg3_02, &egg1leg3_03,
        &egg1leg3_04,  &egg1leg3_05, &egg1leg3_06};

    if (tbl[pActwk->r_no0 / 2](pActwk) == 0)
        return;
    actionsub(pActwk);
}

void leg3_set_not_grd(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    pActwk->xposi.w.h = pActwk->state.egg1.limb.offset_x.w.h + (subact->xposi.w.h - 11);
    pActwk->yposi.w.h = pActwk->state.egg1.limb.offset_y.w.h + (subact->yposi.w.h + 14);
}

Sint32 egg1leg3_ini(sprite_status *pActwk) {
    pActwk->cddat = 0;
    pActwk->actflg = 4;
    pActwk->sprhsize = 32;
    pActwk->sprvsize = 20;
    pActwk->sproffset = 9049;
    pActwk->patbase = egg1leg3_pat;

    pActwk->state.egg1.limb.velocity_x = 16384;
    pActwk->state.egg1.limb.velocity_y = 32768;

    pActwk->r_no0 = 4;
    pActwk->state.egg1.flags |= 1;
    pActwk->state.egg1.limb.offset_x.w.h = -8;
    pActwk->state.egg1.limb.offset_y.w.h = 16;
    leg3_set_not_grd(pActwk);
    return 1;
}

void leg3_on_the_ground(sprite_status *pActwk) {
    sprite_status *subact;

    pActwk->state.egg1.flags |= 16;
    subact = pActwk->state.egg1.parent;
    subact->state.egg1.flags |= 16;
    subact = subact->state.egg1.parent;
    subact->state.egg1.flags |= 16;

    subact = subact->state.egg1.parent;
    subact = subact->state.egg1.parent;
    subact->state.egg1.pilot.shake_timer = 8;
}

Sint32 egg1leg3_01(sprite_status *pActwk) {
    pActwk->state.egg1.limb.offset_x.l -= pActwk->state.egg1.limb.velocity_x;
    pActwk->state.egg1.limb.offset_y.l += pActwk->state.egg1.limb.velocity_y;

    if (pActwk->state.egg1.flags & 16) {
        if (pActwk->state.egg1.flags & 128) {

            if (pActwk->state.egg1.limb.offset_y.w.h < 12) {

                leg3_set(pActwk);
                if (0 >= emycol_d(pActwk)) {
                    leg3_on_the_ground(pActwk);
                }

                return 1;
            } else {

                pActwk->state.egg1.flags |= 1;
                pActwk->r_no0 = 4;
                return 1;
            }
        }
    }

    if (pActwk->state.egg1.limb.offset_y.w.h < 16) {

        leg3_set(pActwk);
        if (0 >= emycol_d(pActwk)) {
            leg3_on_the_ground(pActwk);
            sub_sync(126);
        }
    } else {

        pActwk->state.egg1.flags |= 1;
        pActwk->r_no0 = 4;
    }
    return 1;
}

Sint32 egg1leg3_03(sprite_status *pActwk) {
    pActwk->state.egg1.limb.offset_x.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->state.egg1.limb.offset_y.l -= pActwk->state.egg1.limb.velocity_y;
    if (pActwk->state.egg1.limb.offset_y.l <= 0) {

        pActwk->state.egg1.limb.offset_x.l = 0;
        pActwk->state.egg1.limb.offset_y.l = 0;
        pActwk->state.egg1.flags |= 1;
        pActwk->r_no0 = 8;
    }
    leg3_set(pActwk);
    return 1;
}

Sint32 egg1leg3_02(sprite_status *pActwk) {

    if (!(pActwk->state.egg1.flags & 16)) {
        leg3_set_not_grd(pActwk);
        if (0 >= emycol_d(pActwk)) {

            leg3_on_the_ground(pActwk);
            sub_sync(126);
        }
    }
    return 1;
}

Sint32 egg1leg3_04(sprite_status *pActwk) {
    leg3_set_not_grd(pActwk);
    return 1;
}

Sint32 egg1leg3_05(sprite_status *pActwk) {
    sprite_status *subact;

    subact = pActwk->state.egg1.parent;
    subact = subact->state.egg1.parent;
    subact = subact->state.egg1.parent;
    subact = subact->state.egg1.child;
    subact = subact->state.egg1.child;
    subact = subact->state.egg1.child;
    pActwk->xposi.w.h = subact->xposi.w.h - 10;
    pActwk->yposi.w.h = subact->yposi.w.h;
    pActwk->state.egg1.limb.offset_x.w.h = subact->state.egg1.limb.offset_x.w.h;
    pActwk->state.egg1.limb.offset_y.w.h = subact->state.egg1.limb.offset_y.w.h;
    return 1;
}

void leg3_set(sprite_status *pActwk) {
    sprite_status *subact;
    Sint32 xs, ys;

    if (!(pActwk->state.egg1.flags & 16)) {
        leg3_set_not_grd(pActwk);
    } else if (pActwk->state.egg1.flags & 32) {

        xs = pActwk->state.egg1.limb.velocity_x;
        ys = pActwk->state.egg1.limb.velocity_y;

        if (pActwk->r_no0 != 6) {
            xs = -xs;
            ys = -ys;
        }

        subact = pActwk->state.egg1.parent;
        subact->xposi.l -= xs;
        subact->yposi.l += ys;
        subact = subact->state.egg1.parent;
        subact->xposi.l -= xs;
        subact->yposi.l += ys;
        subact = subact->state.egg1.parent;
        subact->xposi.l -= xs;
        subact->yposi.l += ys;
        subact = subact->state.egg1.parent;
        subact->xposi.l -= xs;
        subact->yposi.l += ys;
    }
}

Sint32 egg1leg3_06(sprite_status *pActwk) {
    Sint32 ret = 1;

    if (!(pActwk->state.egg1.flags & 2)) {
        pActwk->state.egg1.flags |= 2;

        if (pActwk->state.egg1.flags & 16) {
            pActwk->state.egg1.limb.velocity_x = 0;
            pActwk->state.egg1.limb.velocity_y = -143360;
        } else {
            pActwk->state.egg1.limb.velocity_x = 0;
            pActwk->state.egg1.limb.velocity_y = -143360;
        }
    } else {

        if (!(pActwk->state.egg1.flags & 16)) {
            pActwk->state.egg1.limb.velocity_x -= 1632;
            pActwk->state.egg1.limb.velocity_y += 5728;
        } else {
            pActwk->state.egg1.limb.velocity_x += 1632;
            pActwk->state.egg1.limb.velocity_y += 5728;
        }
    }

    pActwk->xposi.l += pActwk->state.egg1.limb.velocity_x;
    pActwk->yposi.l += pActwk->state.egg1.limb.velocity_y;
    if (pActwk->yposi.w.h >= 576) {
        ret = 0;
        frameout(pActwk);
    } else
        tenmetu();
    return ret;
}

void bom_set(sprite_status *pActwk) {
    Sint16 temp;
    sprite_status *subActwk;

    Sint16 bom_tbl[20] = {-48, -16, 48,  16, -16, -16, 16, 16,  -32, 0,
                          48,  -16, -48, 16, -16, 16,  16, -16, 32,  0};

    if (pActwk->state.egg1.pilot.timer % 4 == 0) {
        temp = (Sint16)(pActwk->state.egg1.pilot.timer / 4) % 10 * 2;
        if (actwkchk(&subActwk) == 0) {
            subActwk->r_no1 = 255;

            subActwk->actno = 24;
            subActwk->xposi.w.h = pActwk->xposi.w.h + bom_tbl[temp];
            subActwk->yposi.w.h = pActwk->yposi.w.h + bom_tbl[temp + 1];
            soundset(158);
        }
    }
}

void tenmetu(void) {}
