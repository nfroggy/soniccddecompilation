#ifndef TYPES_H
#define TYPES_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

#ifndef SONICCD_BIG_ENDIAN
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define SONICCD_BIG_ENDIAN 1
#else
#define SONICCD_BIG_ENDIAN 0
#endif
#endif

typedef int8_t Sint8;
typedef uint8_t Uint8;
typedef int16_t Sint16;
typedef uint16_t Uint16;
typedef int32_t Sint32;
typedef uint32_t Uint32;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Sint8 h, l;
#else
    Sint8 l;
    Sint8 h;
#endif
} short_chars;

typedef union {
    Sint16 w;
    short_chars b;
} short_union;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Sint16 h, l;
#else
    Sint16 l;
    Sint16 h;
#endif
} int_shorts;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Sint8 b1, b2, b3, b4;
#else
    Sint8 b4;
    Sint8 b3;
    Sint8 b2;
    Sint8 b1;
#endif
} int_chars;

typedef union {
    Sint32 l;
    int_shorts w;
    int_chars b;
} int_union;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Uint8 h, l;
#else
    Uint8 l;
    Uint8 h;
#endif
} ushort_uchars;

typedef union {
    Uint16 w;
    ushort_uchars b;
} ushort_union;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Uint16 h, l;
#else
    Uint16 l;
    Uint16 h;
#endif
} uint_ushorts;

typedef struct {
#if SONICCD_BIG_ENDIAN
    Uint8 b1, b2, b3, b4;
#else
    Uint8 b4;
    Uint8 b3;
    Uint8 b2;
    Uint8 b1;
#endif
} uint_uchars;

typedef union {
    Uint32 l;
    uint_ushorts w;
    uint_uchars b;
} uint_union;

typedef struct {
    Sint8 xoff;
    Sint8 yoff;
    Uint8 etc;
    Uint16 index;
} sprite_data;

typedef struct {
    Uint8 cnt;
    sprite_data spra[20];
} sprite_pattern;

typedef struct {
    Sint16 plring;
    Sint32 plscore;
    short_union stageno;
    Uint32 TimeWarp;
    void *pSprBmp;
    Uint32 GamePass;
    Uint8 play_start;
    Uint8 pl_suu;
    Uint8 generate_flag;
    Uint8 time_flag;
    Uint8 special_flag;
    Sint32 pltime_sb;
    Sint16 plxposi_sb;
    Sint16 plyposi_sb;
    Sint16 scralim_down_sb;
    Sint16 scra_h_posit_sb;
    Sint16 scra_v_posit_sb;
    Sint16 scrb_h_posit_sb;
    Sint16 scrb_v_posit_sb;
    Sint16 scrc_h_posit_sb;
    Sint16 scrc_v_posit_sb;
    Sint16 scrz_h_posit_sb;
    Sint16 scrz_v_posit_sb;
    Sint16 waterposi_m_sb;
    Sint16 plmspd_sb;
    Sint16 plxspd_sb;
    Sint16 plyspd_sb;
    Uint8 plflag_sb;
    Uint8 cddat_sb;
    Uint8 water_flag_sb;
    Uint8 waterflag_sb;
    Uint8 chibi_sb;
    Uint8 prio_sb;
    Sint16 plring_s;
    Uint8 plring_f2_s;
    Uint8 plflag;
    short_union demoflag;
    short_union hintposi;
    Uint8 waterflag;
    Uint16 *ptv_adr;
    Uint16 *sm_adr0;
    Sint32 SPEMode;
    Uint8 stagenm;
    Uint8 clrspflg_save;
    Uint8 ta_flag;
    Uint8 gf_flag;
    Uint8 projector_flag;
    Uint8 flagworkcnt;
    Uint8 flagworkcnt2;
    Uint8 flagwork[766];
    Uint32 ta_time;
    Uint8 ta_Menu1;
    Uint8 ta_Round;
    Uint8 ta_Zone;
    Uint8 EndingMesType;
    Sint32 extrascore;
    Uint8 emie3end;
    Uint8 SpecialTime;
    Uint8 bRestart;
    Uint8 User;
    Uint16 wReserved1;
    Uint16 wReserved2;
} game_info;

typedef struct sprite_status sprite_status;

typedef struct {
    sprite_status *parent;
    Sint16 center_x;
    Sint16 center_y;
    Uint8 activated;
    Uint8 angle;
} marker_state;

typedef struct {
    Sint16 pivot_x, pivot_y;
    Uint16 angle;
    Sint16 angular_speed, acceleration;
    Sint16 forward_limit, return_limit;
    Uint8 link_count, link_index;
    Uint8 returning;
} swing_state;

typedef struct {
    sprite_status *parent, *child, *other_child;
    Uint8 flags;
    union {
        struct {
            Uint8 animation_timer, hit_points, timer, hit_cooldown, shake_timer;
            Sint16 explosion_x, explosion_y, hover_offset;
        } pilot;
        struct {
            int_union offset_x, offset_y;
            Sint32 velocity_x, velocity_y;
            Uint8 angle, angle_step, remaining_steps;
            ushort_union explosion_timer;
        } limb;
    };
} egg1_state;

struct sprite_status {
    Uint8 actno;
    Uint8 actflg;
    Uint16 sproffset;
    sprite_pattern **patbase;
    int_union xposi;
    int_union yposi;
    short_union xspeed;
    short_union yspeed;
    short_union mspeed;
    Uint8 sprhsize;
    Uint8 sprvsize;
    Uint8 sprhs;
    Uint8 sprpri;
    Uint8 patno;
    short_union mstno;
    Uint8 patcnt;
    Uint8 pattim;
    Uint8 pattimm;
    Uint8 colino;
    Uint8 colicnt;
    Uint8 cddat;
    Uint8 cdsts;
    Uint8 r_no0;
    Uint8 r_no1;
    short_union direc;
    short_union userflag;
    Uint8 dummy[2];
    /* These fields also have legacy producers in other stage modules. */
    union {
        Uint8 actfree[22];
        struct {
            Uint8 charge;
            Uint8 orbit_angle;
            Uint8 movement_flags;
            Uint8 reserved[3];
            Uint16 hurt_timer;
            Uint16 invincible_timer;
            Uint16 speed_shoes_timer;
            Uint8 floor_angle_left;
            Uint8 floor_angle_right;
            Uint8 stick_to_floor;
            Uint8 orbit_radius;
            Uint16 restart_timer;
            Uint8 jumping;
            Uint8 ride_slot;
            union {
                Uint16 control_lock_timer;
                Sint16 orbit_center_x;
            };
        } player;
        struct {
            Uint8 reserved[6];
            Sint16 impulse;
            Sint16 ground_y;
            Uint16 parent_slot;
            Sint16 origin_x;
            Sint8 offset_x;
            Sint8 offset_y;
        } spring;
        struct {
            Uint8 reserved[20];
            Uint16 combo;
        } explosion;
        struct {
            Uint8 reserved[20];
            Uint16 parent_slot;
        } movie_child;
        struct {
            Uint8 reserved[21];
            Uint8 destroyed;
        } movie_parent;
        struct {
            Sint16 target_x;
            Uint8 reserved[6];
            Uint16 timer;
        } results;
    };
    union {
        marker_state marker;
        swing_state swing;
        egg1_state egg1;
        struct {
            Sint16 origin_x, origin_y;
            Uint8 phase, step, depression, delay;
            Sint8 amplitude;
        } platform;
        struct {
            Sint16 origin_x;
            Uint8 phase, heart_phase, flags, cycle;
        } amy;
        struct {
            Uint8 age, stopped;
        } heart;
        struct {
            Sint32 velocity_x;
            Sint16 origin_x, shot_timer;
            Uint8 **animation;
        } patrolling_enemy;
        struct {
            Sint32 origin_y, velocity_x;
            Sint16 origin_x, phase_step, amplitude_shift;
            Uint16 phase;
        } butterfly;
        struct {
            Sint32 velocity_x, velocity_y, acceleration_x, acceleration_y;
            Uint8 direction;
        } projectile;
        struct {
            Uint8 **animation;
            Sint32 jump_speed, velocity_y, acceleration_y;
            Sint16 origin_x, origin_y;
        } jumping_enemy;
        struct {
            const Sint8 *explosions;
            Uint16 hover_phase;
            Sint16 explosion_index, origin_y, hover_step;
            Uint8 explosion_timer;
        } capsule;
        struct {
            Sint16 origin_x;
            Uint8 number;
        } ring;
        struct {
            Sint16 origin_x, base_x;
            Uint8 cooldown;
        } tree;
        struct {
            Sint16 target_x, exit_x, target_y, exit_y;
        } title_card;
        struct {
            Sint32 velocity_x, velocity_y;
        } debris;
        struct {
            Sint32 velocity_y;
            Sint16 delay;
            Uint8 rideable, actor_type;
        } collapsing_platform;
        struct {
            Uint16 *path;
            Sint16 target_x, target_y;
            Uint8 travel_frames, path_offset, path_end;
        } shooter;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 origin_x, origin_y;
            Uint8 angle;
            Sint8 angle_step;
        } animal;
        struct {
            const Sint8 *explosions;
            Uint16 timer;
        } projector;
        struct {
            Sint32 velocity;
            Sint16 origin_x, travel_timer, travel_period, hits_left;
        } bumper;
        struct {
            Sint16 acceleration_y, origin_x;
            Uint16 timer, parent_slot, return_timer;
            Uint8 facing;
        } mantis;
        struct {
            Sint32 velocity_x, velocity_y, ground_y;
            Uint16 cycle;
            Sint16 timer;
            Uint8 can_shoot;
        } ladybug;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 timer;
            Uint8 can_shoot;
        } moth;
        struct {
            Uint16 angle, child_slot[6];
            Sint16 angle_step;
        } spike_chain;
        struct {
            int_union target_x, target_y;
            Uint16 parent_slot;
        } spike_ball;
        struct {
            Sint16 timer;
            Uint16 child_slot, parent_slot, rings_left;
            Uint8 captured;
        } pocket;
        struct {
            Sint16 origin_y, acceleration;
            Uint16 partner_slot;
            Uint8 timer, phase, duration, variant, captured, started;
        } metal_scene;
        struct {
            Sint32 velocity_y;
            Sint16 target_position, acceleration_x, acceleration_y, speed_limit, timer;
            Uint16 linked_slot, platform_slot;
            Uint8 animation_timer, flash_timer, flags, pillar_index, phase;
        } boss3;
        struct {
            Sint16 cooldown, light_phase;
            Uint16 stopper_slot, light_slot[3], parent_slot;
            Uint8 pressed;
        } pinball_board;
        struct {
            Sint16 origin_x, origin_y, velocity, acceleration;
            Uint8 timer, phase, travel, retracting, motion, sag_angle, sag_enabled;
        } trap;
        struct {
            Sint16 origin_x, acceleration;
            Uint8 direction, timer;
        } cannon_shot;
        struct {
            Sint16 origin_x, origin_y;
            short_union speed;
            Uint8 timer, phase;
        } drum;
        struct {
            Sint32 velocity_x, acceleration, deceleration;
            Sint16 timer, shot_timer, origin_x;
            Uint8 fires_shots;
        } strider;
        struct {
            short_union burst;
            Sint16 origin_x, timer, spawn_timer;
            Uint16 drown_timer;
            Uint8 breathable, group_count, group_period, remaining, pattern_offset;
        } air_bubble;
        struct {
            Sint16 origin_x, origin_y, motion_speed, motion_origin;
            Uint16 linked_slot, switch_slot;
            Sint8 offset_x, offset_y;
            Uint8 phase, step, part, subtype, travel;
        } block4;
        struct {
            Sint16 origin_y;
            Sint32 velocity_y;
        } sinking_platform;
        struct {
            Sint32 velocity_x, phase_step;
            int_union phase;
            Sint16 origin_x, origin_y;
        } water_animal;
        struct {
            Sint32 velocity, remaining_distance, acceleration;
            Sint16 timer;
            Uint16 child_slot, parent_slot;
        } sliding_spike;
        struct {
            int_union velocity_x, velocity_y;
        } breakable_block;
        struct {
            Sint16 timer, step_x;
            Sint32 velocity_y;
        } crumbling_floor;
        struct {
            Sint32 velocity_x;
            Sint16 timer, outlet_x;
        } water_jet;
        struct {
            Uint16 rider_slot, linked_slot;
            Sint16 origin_x;
            Uint8 timer, step, part, pattern, pressed, latched;
        } rotating_block;
        struct {
            Sint16 origin_x, origin_y, speed;
            ushort_union angle;
            Uint8 part, pressed;
        } linked_platform;
        struct {
            Uint16 parent_slot;
            Uint8 parent_type, latched, spinning;
        } screw;
        struct {
            Sint16 origin_x, origin_y, speed;
            Uint16 owner_slot, switch_slot;
            Uint8 part, action, active, timer, pressed, previously_pressed, count, delay, lifetime, release_delay;
        } switch_gun;
        struct {
            Sint32 velocity_x, velocity_y, acceleration_x, acceleration_y;
            Sint16 timer, period, origin_x;
            Uint16 spike_slot[3], parent_slot;
            Uint8 placement;
        } water_bug;
        struct {
            Sint16 origin_x, origin_y, center_x, angle_step;
            Uint16 angle, shift, parent_slot;
        } orbiting_spike;
        struct {
            Sint16 origin_x, origin_y, player_x, player_y;
            Uint8 switch_id, direction, travel, limit, closing;
        } door4;
        struct {
            Uint8 *flag;
            Sint32 velocity;
            Sint16 timer;
        } switch_wall;
        struct {
            Sint32 origin_y, velocity_x;
            ushort_union angle;
            Sint16 origin_x, step, timer, period;
        } dragonfly;
        struct {
            Sint16 timer;
            Uint16 flag_index;
            Uint8 triggered;
        } boss_gate;
        struct {
            Sint32 velocity_x;
            Sint16 timer, origin_x, pattern_offset;
            Uint16 parent_slot;
            Uint8 child_slot[8];
        } wall_parts;
        struct {
            Sint32 coast_timer, velocity_x, jet_x, jet_y;
            Sint16 timer, origin_x;
        } water_skimmer;
        struct {
            int_union motion, offset;
            ushort_union angle, counters;
            Sint16 angle_step;
            Uint16 parent_slot, child_slot, gate_slot[2];
            Uint8 flags, bubbles, wobble_angle, next_bubble, formation, flight_flags, speed_timer, flash_timer;
        } egg4;
        struct {
            Uint8 timer, direction, turning;
        } belt_switch;
        struct {
            Sint32 velocity_y;
            Uint8 falling;
        } falling_spike;
        struct {
            Sint32 velocity_x;
            Sint16 origin_x;
            Uint16 partner_slot;
        } snail;
        struct {
            Sint32 velocity_x;
            Sint16 origin_x, tail_offset, timer;
            Uint16 tail_slot, parent_slot;
        } scorpion;
        struct {
            Uint8 **animation;
            Sint32 jump_speed, velocity;
            Sint16 timer;
        } spider;
        struct {
            Sint32 left_limit, right_limit;
            Sint16 origin_x, origin_y, saved_speed;
            Uint16 angle, parent_slot;
        } wave_platform;
        struct {
            int_union center_x, center_y;
            ushort_union angle;
            Sint16 angle_step;
            Uint16 parent_slot;
        } orbit_platform;
        struct {
            Sint16 phase, period, timer, stride, distance, origin_x, landed;
            Uint16 link[3];
        } caterpillar;
        struct {
            int_union angle, limit, speed;
            Uint16 parent_slot;
            Sint16 link_count;
            Uint8 link[8];
        } chain_swing;
        struct {
            Sint16 origin_x, origin_y;
            Uint16 parent_slot;
            Uint8 link[8], depression, rider_position, is_segment;
        } bridge;
        struct {
            short_union displacement;
            Sint16 origin_x, origin_y, velocity, acceleration;
            Uint8 delay, returning, phase, dip_angle, flags;
        } conveyor_platform;
        struct {
            Sint32 velocity_x;
            Sint16 hit_points, belt_speed, belt_travel, saved_xspeed, saved_yspeed, rise_y, drop_y, bob_y;
            ushort_union angle;
            Uint16 parent_slot, child_slot, belt_slot;
            Uint8 timer, animation_tick, flags, phase, spark_side, flash_timer, palette_phase;
        } egg5;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 probe_x, floor_distance, timer;
            Sint8 jumps_left;
            Uint8 jump_count, direction;
        } grasshopper;
        struct {
            Sint16 timer, warning_timer;
            Uint8 phase, flash, color_index, glow_index;
        } electric_floor;
        struct {
            const Sint8 *path;
            Sint32 velocity_x, velocity_y;
            Uint16 root_slot, parent_slot, pattern;
            Sint16 timer, ride_speed;
            Uint8 ready;
        } extending_block;
        struct {
            const Sint8 *explosions;
            Sint32 velocity_y;
            Sint16 floor_y;
            Uint8 timer;
        } bomb_machine;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 timer, shot_offset, cooldown;
        } wasp;
        struct {
            Sint32 velocity_y;
            Sint16 timer, origin_y, bottom_y;
            Uint16 parent_slot;
        } bagworm;
        struct {
            Sint16 origin_x, origin_y;
            Uint16 parent_slot;
            Uint8 timer, extension, retracting;
        } piston;
        struct {
            Uint16 upper_slot, lower_slot, parent_slot;
            Sint16 timer;
            Uint8 ridden;
        } seesaw;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 timer, player_offset;
        } cicada;
        struct {
            ushort_union contact;
            Uint8 index;
        } floor_switch;
        struct {
            Sint16 acceleration, saved_speed;
            Uint8 ride_offset;
        } launch_platform;
        struct {
            Sint16 origin_y, acceleration;
            Uint8 timer, phase, returning;
        } transfer_block;
        struct {
            sprite_status *parent;
            Sint16 origin_x;
            Uint8 timer, lifetime, fragment_type;
        } carrier;
        struct {
            Uint8 timer, remaining;
        } ring_dispenser;
        struct {
            Sint16 timer, acceleration_x, acceleration_y, limit, offset_x, offset_y, hover_offset;
            Uint16 linked_slot;
            Sint8 rotor_command;
            Uint8 rotor_animation, flags, floor, lift_platforms, invulnerability, quake_timer, hits, hover_angle, drop_side, fade_timer, fade_index;
            Uint8 cycle, ticks;
        } egg6;
        struct {
            Uint16 linked_slot, player_slot, side_slot[2];
            Sint16 origin_x;
            Uint8 timer, remove;
        } rotating_spring;
        struct {
            Sint16 origin_x;
            Uint8 timer;
        } launcher;
        struct {
            Sint32 velocity_x;
            Uint8 variant;
        } pillbug;
        struct {
            Uint8 goal_countdown;
            Sint16 origin_x, rescue_timer;
            Uint8 phase, heart_phase, flags, approach_delay;
            Sint8 landed, finished;
        } race_amy;
        struct {
            Uint16 linked_slot;
            Sint16 screen_x, screen_y;
        } streetlight;
        struct {
            Uint16 metal_slot;
            Sint16 acceleration_x, acceleration_y;
            Uint8 blink_timer, ridden;
        } race_spike;
        struct {
            Uint8 *flags;
            Sint16 *formation;
            Uint8 **animation;
            Sint32 velocity_x;
            Uint16 linked_slot, other_slot, child_slot[2];
            Sint16 origin_x;
            Uint8 parent_placement;
        } firefly;
        struct {
            int_union center_x, center_y;
            Sint16 angle_x, angle_y, step_x, step_y, shot_timer;
            Uint16 parent_slot;
        } gnat;
        struct {
            Uint8 **animation;
            int_union center_y;
            Sint32 velocity_x;
            Sint16 origin_x, phase_step;
            Uint16 phase;
        } beetle;
        struct {
            Sint16 origin_x;
            Uint8 period, timer, frame, frame_count;
        } spotlight;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 origin_x, move_time, wait_time, timer;
        } moving_spike;
        struct {
            Sint32 velocity, acceleration;
            Sint16 boundary, timer, spawn_timer;
            Uint8 vertical, reversed;
        } jumping_spike;
        struct {
            ushort_union timer;
            Uint16 linked_slot, ship_slot;
            Sint16 race_timer;
            Sint16 acceleration_x, acceleration_y, target_speed, offset_x, offset_y, lead_timer, attack_timer, boost_timer;
            Uint8 flags, phase, boost, camera_mode, winner;
        } race;
        Sint16 race_wall_target_y;
        Uint8 priority_wall_ridden;
        struct {
            sprite_status *impact;
            Uint8 timer, missing_impact;
        } shrink_beam;
        struct {
            Sint32 velocity_x;
            Sint16 timer, origin_x, animation_timer;
            Uint16 child_slot, parent_slot;
            Uint8 collision_type;
        } bomb_platform;
        struct {
            Sint16 timer, origin_x, origin_y;
            Uint16 parent_slot;
            Uint8 ridden;
        } timed_platform;
        struct {
            Uint8 timer, cycles, player_phase, shake_timer;
        } ending_amy;
        struct {
            Sint16 origin_x, origin_y, speed;
            Uint8 inner_radius, radius, engaged;
        } gear;
        struct {
            Sint32 velocity_x;
            Sint16 timer, origin_x;
            Uint8 collision_type;
        } patrol_spike;
        struct {
            Sint32 velocity_x;
            Sint16 origin_x, timer, sound_timer, offset_x, offset_y;
            Uint16 parent_slot;
        } horn_beetle;
        struct {
            Sint16 origin_x, origin_y, travel;
        } spinning_top;
        struct {
            int_union path;
            Sint16 timer, origin_x, origin_y, roll_timer;
            Uint16 parent_slot;
            Uint8 ridden;
        } belt8;
        struct {
            Sint32 velocity_x, velocity_y;
            Sint16 timer, steps, origin_x, sound_timer;
            Uint16 bar_slot, parent_slot;
        } saw;
        struct {
            Uint16 parent_slot;
            Sint16 origin_y;
            Sint8 phase, timer;
            Uint8 flags;
        } weighted_platform;
        struct {
            Uint16 parent_slot;
            Sint16 origin_x, timer;
        } pipe_door;
        struct {
            Sint16 origin_y, angle, step, radius;
            Uint8 delay, timer, flags;
        } oscillating_piston;
        struct {
            Sint32 velocity_x;
            Sint16 timer, origin_x, offset_y;
            Uint16 parent_slot;
        } propeller;
        struct {
            Uint16 angle;
            Sint16 angular_speed, acceleration, last_link;
            Uint16 body_slot;
            Uint8 links[10];
        } bee_chain;
        struct {
            Sint32 velocity_x;
            Sint16 period, timer, phase, phase_step, amplitude_shift, origin_x, origin_y;
            Uint16 first_ball, second_ball;
        } bee;
        struct {
            Sint16 target_x, target_y, origin_x, origin_y;
            Uint16 firefly_slot, door_slot;
            Uint8 waypoint, timer, step, color_phase, flash;
        } firefly_room;
        struct {
            short_union angle;
            Uint16 links[9];
            Uint8 phase, timer;
        } walking_leg;
        struct {
            Uint8 *placement_flags, **animation;
            Sint32 velocity_x;
            Uint16 parent_slot, enemy_slot, item_slot, child_slot;
            Sint16 origin_x, captive_slot, patrol_timer, hold_timer;
        } scarab;
        struct {
            Sint16 origin_x;
            Uint8 phase, angle, opposite_angle;
        } shutter;
        struct {
            Uint16 parent_slot, child_slot;
            Sint16 origin_y, closed_y, open_y;
            Uint8 open_request;
        } paired_door;
        struct {
            Sint16 timer, origin_x, origin_y;
            Uint16 linked_slot;
            Sint8 offset_x, offset_y;
            Uint8 delay, next_plate, pattern, part, secondary, detached;
        } trap8;
        struct {
            Sint32 velocity_x;
            Uint16 linked_slot;
            Sint16 offset_x, offset_y;
            union {
                Sint16 w;
                ushort_uchars b;
            } timer, parameter;
            Uint8 flags, phase, wing_count, action_index, laugh_timer, palette_timer, palette_index;
            Uint8 wing_shape, first_wing_pattern, target_pattern, roll_period, roll_flags, broken_wing;
            Uint8 hit_cooldown, wings_ready, wings_fired, fire_pattern, spark_index, wing_index;
        } egg8;
        Sint16 escalator_timer, bar_timer;
        Uint8 gate_final_pattern;
        struct {
            Sint32 velocity_x, velocity_y;
            Uint8 lifetime;
        } warp_atom;
        Uint8 countdown;
        Uint8 trail_offset;
        Sint16 waterfall_bottom;
        Uint16 test_origin_x;
    } state;
};

typedef struct {
    Sint32 cnt;
    sprite_status *pActwk[63];
} sprite_statuses;

typedef struct {
    Uint16 x;
    Uint16 y;
    Uint8 a;
    Uint8 b;
    Uint8 c;
    Uint8 d;
} aset_info;

typedef struct {
    Uint16 x;
    Uint16 y;
    Uint8 a;
    Uint8 b;
} asetz_info;

typedef struct {
    Uint8 xs;
    Uint8 ys;
    Uint8 ofs;
} bmp_info;

typedef struct brankodata {
    Sint16 angle;
    Sint16 accel;
    Sint16 area1;
    Sint16 area2;
} brankodata;

typedef struct dlink_export {
    void (*game_init)(void);
    void (*game)(void);
    void (*dll_meminit)(char ***, void **);
    void (*dll_memfree)(void);
    void (*SWdataSet)(Sint16, Sint16);
    Sint32 (*Get_vscroll)(void);
    Sint32 (*Get_scra_h_posiw)(void);
    Sint32 (*Get_scrb_h_posiw)(void);
    Sint32 (*FadeProc)(void);
    void (*SetDebugFlag)(Uint32);
    void (*GetRoundStr)(Uint16, Uint8, char *);
    void (*Special_block_chg)(Uint16 *, Uint16 *, Uint16 *, Uint16 *);
} dlink_export;

typedef struct {
    Uint8 actno;
    Uint8 sprpri;
    sprite_pattern **patbase;
    Uint16 offset;
    Uint8 userflag_h;
    Uint8 rludrv;
    Uint8 userflag_l;
    Uint8 patno;
} edit_data_entry;

#ifndef EDIT_DATA_ENTRY_COUNT
#define EDIT_DATA_ENTRY_COUNT 1
#endif

typedef struct {
    Sint8 num;
    Sint8 dummy;
    edit_data_entry dat[EDIT_DATA_ENTRY_COUNT];
} edit_data /* __attribute__((aligned(8))) */;

typedef struct {
    Uint8 *CGdata;
    Uint8 *Blkdata;
    Uint8 *Mapdata;
    Uint8 iniCGno1;
    Uint8 stCGno1;
    Uint8 iniCGno2;
    Uint8 stCGno2;
    Uint8 colorno1;
    Uint8 colorno2;
    Uint8 soundNo;
} map_init_data;

typedef struct tagPALETTEENTRY {
    Uint8 peRed;
    Uint8 peGreen;
    Uint8 peBlue;
    Uint8 peFlags;
} PALETTEENTRY;

typedef struct {
    PALETTEENTRY *PeSrc;
    Sint16 offset;
    Sint16 cnt;
} palette_part;

typedef struct tagPOINT {
    Sint32 x;
    Sint32 y;
} POINT;

typedef struct {
    Sint8 tim;
    Sint8 no;
} tile_change_data;

typedef struct {
    Sint8 chgcnt;
    Sint8 dmy;
    tile_change_data dattbl[25];
    Sint32 *TileNoTbl[8];
    Sint32 TileStart;
} tile_changes;

/* SPECIAL STAGE */

typedef struct {
    Uint8 cnt;
    Sint8 timer;
    sprite_pattern *spr[64];
} sprite_patterns_sp;

typedef struct sprite_status_sp {
    Uint8 actno;
    Uint8 cgno;
    Uint8 actflg;
    Uint8 exeno;
    Uint16 sprcolor;
    sprite_patterns_sp **pattbl;
    Uint8 pattblno;
    Uint8 patno;
    Sint8 pctime;
    Sint8 pctime_b;
    Uint8 scno_ce;
    Uint8 scno_ul;
    Uint8 scno_ur;
    Uint8 scno_dr;
    Uint8 scno_dl;
    Uint8 scno_sdir;
    Sint16 spdcnt;
    Sint16 spdcnt_shock;
    Sint16 spdcnt_max;
    int_union x_posi;
    int_union y_posi;
    int_union z_posi;
    int_union sx_posi;
    int_union sy_posi;
    int_union x_speed;
    int_union y_speed;
    int_union z_speed;
    int_union sx_speed;
    int_union sy_speed;
    Uint8 colliflg;
    Uint16 timer;
    union {
        struct {
            int_union heading;
            Sint16 pitch;
            Sint16 boost_timer;
            Uint8 lean;
            Uint8 animation_timer;
        } player;
        struct {
            const Sint16 *path_start;
            const Sint16 *next_segment;
            struct sprite_status_sp *shadow;
            Uint16 segment_frames;
            Uint8 reward;
            Uint8 drift_direction;
            Uint8 hidden_frames;
        } ufo;
        struct sprite_status_sp *shadow_owner;
        Uint8 item_pattern;
    } state;
} sprite_status_sp;

typedef struct {
    Sint16 base;
    Sint16 data[4];
} damage_info;

typedef struct {
    Sint16 base;
    Sint16 data[3];
} hane_info;

typedef struct {
    Sint16 x;
    Sint16 y;
    Sint16 z;
    Sint16 ax;
    Sint16 sx;
    Sint16 cx;
    Sint16 az;
    Sint16 sz;
    Sint16 cz;
    Sint16 msz;
    Sint16 mcz;
    Sint16 h;
    Sint16 i;
    Sint32 hsxsz;
    Sint32 hsxcz;
    Sint32 hcxcz;
    Sint32 hcxsz;
    Sint32 hcx;
    Sint32 hzsx;
    int_union hsz;
    int_union hcz;
    int_union zcx;
    int_union hisxsz;
    int_union hisxcz;
    int_union cxsz;
    int_union cxcz;
    int_union sxsz;
    int_union sxcz;
} zoom_info;

typedef struct {
    Sint8 no;
    Sint16 *mv_tbl[6];
} mvtbl;

typedef struct {
    Uint16 *tbl;
    Uint16 vadr;
    Uint16 xsize;
    Uint16 ysize;
} bwrt_info;

#ifdef __cplusplus
}
#endif
#endif
