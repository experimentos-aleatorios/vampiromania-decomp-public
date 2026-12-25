#ifndef VOG_BB_TYPES_H
#define VOG_BB_TYPES_H

#include "bb_core.h"

/* Forward declarations for all 87 Blitz3D Types decoded from RT_RCDATA/1111. */
typedef struct _tgameskeleton _tgameskeleton;
typedef struct _ttangles _ttangles;
typedef struct _ttparticle_range _ttparticle_range;
typedef struct _ttparticle_color _ttparticle_color;
typedef struct _ttparticle_vector _ttparticle_vector;
typedef struct _ttparticle_def _ttparticle_def;
typedef struct _ttparticle _ttparticle;
typedef struct _ttemitter _ttemitter;
typedef struct _tgmesh _tgmesh;
typedef struct _tgentfield _tgentfield;
typedef struct _tgentframe _tgentframe;
typedef struct _tgentity _tgentity;
typedef struct _tgenv _tgenv;
typedef struct _tglworld _tglworld;
typedef struct _tguid8 _tguid8;
typedef struct _tguid16 _tguid16;
typedef struct _tguid32 _tguid32;
typedef struct _tuntweenparams _tuntweenparams;
typedef struct _tphrase _tphrase;
typedef struct _tsoundgroup _tsoundgroup;
typedef struct _tsoundparams _tsoundparams;
typedef struct _tsound _tsound;
typedef struct _tsoundchannel _tsoundchannel;
typedef struct _thqimage _thqimage;
typedef struct _thqsound _thqsound;
typedef struct _thqtext _thqtext;
typedef struct _tmapsound _tmapsound;
typedef struct _tgentusr _tgentusr;
typedef struct _ttplayer_spawn _ttplayer_spawn;
typedef struct _ttfunc_skyplane _ttfunc_skyplane;
typedef struct _ttparticle_emitter _ttparticle_emitter;
typedef struct _tttrigger_touch _tttrigger_touch;
typedef struct _ttmana_fountain _ttmana_fountain;
typedef struct _ttfunc_animate _ttfunc_animate;
typedef struct _ttmessage _ttmessage;
typedef struct _ttfunc_item _ttfunc_item;
typedef struct _ttfunc_button _ttfunc_button;
typedef struct _ttmonster_eyes _ttmonster_eyes;
typedef struct _ttfunc_changelevel _ttfunc_changelevel;
typedef struct _ttfunc_waterplane _ttfunc_waterplane;
typedef struct _ttfunc_sound _ttfunc_sound;
typedef struct _tttrigger_hurt _tttrigger_hurt;
typedef struct _ttmonster_spitplant _ttmonster_spitplant;
typedef struct _ttmonster_magictree _ttmonster_magictree;
typedef struct _ttfunc_looserocks _ttfunc_looserocks;
typedef struct _ttfunc_keyfit _ttfunc_keyfit;
typedef struct _ttmonster_ghost _ttmonster_ghost;
typedef struct _ttmonster_zombie _ttmonster_zombie;
typedef struct _tttrigger_count _tttrigger_count;
typedef struct _ttfunc_coltype _ttfunc_coltype;
typedef struct _ttmonster_vlad _ttmonster_vlad;
typedef struct _ttpath_point _ttpath_point;
typedef struct _twaypoint _twaypoint;
typedef struct _ttfunc_env _ttfunc_env;
typedef struct _ttfunc_glass _ttfunc_glass;
typedef struct _ttfunc_portal _ttfunc_portal;
typedef struct _ttmonster_batdemon _ttmonster_batdemon;
typedef struct _ttfunc_endgame _ttfunc_endgame;
typedef struct _tttrigger_spawnlevel _tttrigger_spawnlevel;
typedef struct _tavataraction _tavataraction;
typedef struct _tavatar _tavatar;
typedef struct _tplayer _tplayer;
typedef struct _tmanabolt _tmanabolt;
typedef struct _tfirebolt _tfirebolt;
typedef struct _tspitslime _tspitslime;
typedef struct _tfallingrock _tfallingrock;
typedef struct _tfireball _tfireball;
typedef struct _thomingbat _thomingbat;
typedef struct _tgame _tgame;
typedef struct _tscrmessage _tscrmessage;
typedef struct _tinterface _tinterface;
typedef struct _ttsavegame _ttsavegame;
typedef struct _ttscrolltext _ttscrolltext;
typedef struct _ttscrollsets _ttscrollsets;
typedef struct _ttvideocardlist _ttvideocardlist;
typedef struct _ttvideomodelist _ttvideomodelist;
typedef struct _ttmenuinfo _ttmenuinfo;
typedef struct _ttmenuroot _ttmenuroot;
typedef struct _ttmenuimage _ttmenuimage;
typedef struct _ttmenubutton _ttmenubutton;
typedef struct _ttmenucheckbox _ttmenucheckbox;
typedef struct _ttmenuprogressbar _ttmenuprogressbar;
typedef struct _ttmenuitembox _ttmenuitembox;
typedef struct _ttcreditsimage _ttcreditsimage;
typedef struct _tresources _tresources;
typedef struct _tvcr _tvcr;
typedef struct _tcontrols _tcontrols;

/* _tgameskeleton @ 0x06c1c0 (14 fields) */
struct _tgameskeleton {
    BBObj _hdr;
    int32_t target_fps; /* +0x00 (int) */
    float game_speed; /* +0x04 (float) */
    int32_t frame_period; /* +0x08 (int) */
    int32_t use_tween; /* +0x0c (int) */
    int32_t use_update_world; /* +0x10 (int) */
    int32_t use_render_world; /* +0x14 (int) */
    float fps_timer; /* +0x18 (float) */
    int32_t frame_count; /* +0x1c (int) */
    float avg_fps; /* +0x20 (float) */
    float cur_fps; /* +0x24 (float) */
    float tween; /* +0x28 (float) */
    int32_t frame_time; /* +0x2c (int) */
    int32_t resume_flag; /* +0x30 (int) */
    int32_t end_game; /* +0x34 (int) */
};
extern BBObjType _tgameskeleton_type;

/* _ttangles @ 0x06c24c (3 fields) */
struct _ttangles {
    BBObj _hdr;
    float x[2]; /* +0x00 (float[2]) */
    float y[2]; /* +0x04 (float[2]) */
    float z[2]; /* +0x08 (float[2]) */
};
extern BBObjType _ttangles_type;

/* _ttparticle_range @ 0x06c288 (2 fields) */
struct _ttparticle_range {
    BBObj _hdr;
    float min_val; /* +0x00 (float) */
    float max_val; /* +0x04 (float) */
};
extern BBObjType _ttparticle_range_type;

/* _ttparticle_color @ 0x06c2c0 (3 fields) */
struct _ttparticle_color {
    BBObj _hdr;
    float r; /* +0x00 (float) */
    float g; /* +0x04 (float) */
    float b; /* +0x08 (float) */
};
extern BBObjType _ttparticle_color_type;

/* _ttparticle_vector @ 0x06c2fc (3 fields) */
struct _ttparticle_vector {
    BBObj _hdr;
    float x; /* +0x00 (float) */
    float y; /* +0x04 (float) */
    float z; /* +0x08 (float) */
};
extern BBObjType _ttparticle_vector_type;

/* _ttparticle_def @ 0x06c35c (10 fields) */
struct _ttparticle_def {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    struct _ttparticle_range * sizes[2]; /* +0x04 (_ttparticle_range*[2]) */
    struct _ttparticle_color * colors[2]; /* +0x08 (_ttparticle_color*[2]) */
    struct _ttparticle_range * life_range; /* +0x0c (_ttparticle_range*) */
    float alphas[2]; /* +0x10 (float[2]) */
    float damping; /* +0x14 (float) */
    float chaos; /* +0x18 (float) */
    float bounce; /* +0x1c (float) */
    float stretch; /* +0x20 (float) */
    int32_t rotate; /* +0x24 (int) */
};
extern BBObjType _ttparticle_def_type;

/* _ttparticle @ 0x06c3b4 (9 fields) */
struct _ttparticle {
    BBObj _hdr;
    int32_t active; /* +0x00 (int) */
    int32_t entity; /* +0x04 (int) */
    float vel_x; /* +0x08 (float) */
    float vel_y; /* +0x0c (float) */
    float vel_z; /* +0x10 (float) */
    float max_life; /* +0x14 (float) */
    float life; /* +0x18 (float) */
    float start_size; /* +0x1c (float) */
    float end_size; /* +0x20 (float) */
};
extern BBObjType _ttparticle_type;

/* _ttemitter @ 0x06c414 (22 fields) */
struct _ttemitter {
    BBObj _hdr;
    float rate; /* +0x00 (float) */
    int32_t num_particles; /* +0x04 (int) */
    int32_t pool_size; /* +0x08 (int) */
    float spawn_accum; /* +0x0c (float) */
    float time_left; /* +0x10 (float) */
    int32_t auto_free; /* +0x14 (int) */
    int32_t state; /* +0x18 (int) */
    int32_t owns_parent; /* +0x1c (int) */
    int32_t parent; /* +0x20 (int) */
    int32_t spawn_pivot; /* +0x24 (int) */
    struct _ttparticle_def * particle_def; /* +0x28 (_ttparticle_def*) */
    struct _ttparticle_vector * pos_offset; /* +0x2c (_ttparticle_vector*) */
    struct _ttparticle_vector * pos_spread; /* +0x30 (_ttparticle_vector*) */
    struct _ttparticle_vector * speed_offset; /* +0x34 (_ttparticle_vector*) */
    struct _ttparticle_vector * speed_spread; /* +0x38 (_ttparticle_vector*) */
    struct _ttparticle_vector * velocity; /* +0x3c (_ttparticle_vector*) */
    struct _ttparticle_vector * global_speed; /* +0x40 (_ttparticle_vector*) */
    int32_t seek_entity; /* +0x44 (int) */
    float seek_force; /* +0x48 (float) */
    struct _ttparticle_vector * prev_pos; /* +0x4c (_ttparticle_vector*) */
    struct _ttparticle * particles[201]; /* +0x50 (_ttparticle*[201]) */
    int32_t auto_velocity; /* +0x54 (int) */
};
extern BBObjType _ttemitter_type;

/* _tgmesh @ 0x06c49c (5 fields) */
struct _tgmesh {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    BBStr * name; /* +0x04 (string) */
    int32_t mesh_type; /* +0x08 (int) */
    int32_t detail_texture; /* +0x0c (int) */
    struct _tgmesh * next_mesh; /* +0x10 (_tgmesh*) */
};
extern BBObjType _tgmesh_type;

/* _tgentfield @ 0x06c4e0 (3 fields) */
struct _tgentfield {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * value; /* +0x04 (string) */
    struct _tgentfield * next_field; /* +0x08 (_tgentfield*) */
};
extern BBObjType _tgentfield_type;

/* _tgentframe @ 0x06c51c (11 fields) */
struct _tgentframe {
    BBObj _hdr;
    float pos_x; /* +0x00 (float) */
    float pos_y; /* +0x04 (float) */
    float pos_z; /* +0x08 (float) */
    float pitch; /* +0x0c (float) */
    float yaw; /* +0x10 (float) */
    float roll; /* +0x14 (float) */
    float scale_x; /* +0x18 (float) */
    float scale_y; /* +0x1c (float) */
    float scale_z; /* +0x20 (float) */
    float frame_time; /* +0x24 (float) */
    struct _tgentframe * next_frame; /* +0x28 (_tgentframe*) */
};
extern BBObjType _tgentframe_type;

/* _tgentity @ 0x06c584 (26 fields) */
struct _tgentity {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    int32_t entity; /* +0x04 (int) */
    int32_t mesh_type; /* +0x08 (int) */
    int32_t detail_texture; /* +0x0c (int) */
    int32_t parent; /* +0x10 (int) */
    struct _tgentframe * base_frame; /* +0x14 (_tgentframe*) */
    struct _tgentframe * keyframes; /* +0x18 (_tgentframe*) */
    float anim_time; /* +0x1c (float) */
    int32_t anim_playing; /* +0x20 (int) */
    int32_t anim_forward; /* +0x24 (int) */
    int32_t anim_mode; /* +0x28 (int) */
    float anim_speed; /* +0x2c (float) */
    float anim_length; /* +0x30 (float) */
    float shininess; /* +0x34 (float) */
    float alpha; /* +0x38 (float) */
    float color_r; /* +0x3c (float) */
    float color_g; /* +0x40 (float) */
    float color_b; /* +0x44 (float) */
    int32_t blend; /* +0x48 (int) */
    int32_t fx; /* +0x4c (int) */
    int32_t visible; /* +0x50 (int) */
    BBStr * params[6]; /* +0x54 (string[6]) */
    struct _tgentfield * fields; /* +0x58 (_tgentfield*) */
    struct _tgentusr * user_data; /* +0x5c (_tgentusr*) */
    struct _tglworld * world; /* +0x60 (_tglworld*) */
    struct _tgentity * next_entity; /* +0x64 (_tgentity*) */
};
extern BBObjType _tgentity_type;

/* _tgenv @ 0x06c61c (19 fields) */
struct _tgenv {
    BBObj _hdr;
    float ambient_r; /* +0x00 (float) */
    float ambient_g; /* +0x04 (float) */
    float ambient_b; /* +0x08 (float) */
    int32_t skybox_enabled; /* +0x0c (int) */
    BBStr * skybox_path; /* +0x10 (string) */
    float skybox_scale; /* +0x14 (float) */
    float skybox_offset_y; /* +0x18 (float) */
    int32_t fog_mode; /* +0x1c (int) */
    float fog_r; /* +0x20 (float) */
    float fog_g; /* +0x24 (float) */
    float fog_b; /* +0x28 (float) */
    float fog_near; /* +0x2c (float) */
    float fog_far; /* +0x30 (float) */
    float cls_r; /* +0x34 (float) */
    float cls_g; /* +0x38 (float) */
    float cls_b; /* +0x3c (float) */
    float cam_near; /* +0x40 (float) */
    float cam_far; /* +0x44 (float) */
    int32_t skybox_entity; /* +0x48 (int) */
};
extern BBObjType _tgenv_type;

/* _tglworld @ 0x06c698 (4 fields) */
struct _tglworld {
    BBObj _hdr;
    BBStr * filename; /* +0x00 (string) */
    struct _tgentity * entities; /* +0x04 (_tgentity*) */
    struct _tgenv * env; /* +0x08 (_tgenv*) */
    int32_t camera; /* +0x0c (int) */
};
extern BBObjType _tglworld_type;

/* _tguid8 @ 0x06c6d8 (1 fields) */
struct _tguid8 {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
};
extern BBObjType _tguid8_type;

/* _tguid16 @ 0x06c70c (1 fields) */
struct _tguid16 {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
};
extern BBObjType _tguid16_type;

/* _tguid32 @ 0x06c740 (1 fields) */
struct _tguid32 {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
};
extern BBObjType _tguid32_type;

/* _tuntweenparams @ 0x06c774 (7 fields) */
struct _tuntweenparams {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    int32_t command; /* +0x04 (int) */
    int32_t is_global; /* +0x08 (int) */
    int32_t delay_frames; /* +0x0c (int) */
    float param_1; /* +0x10 (float) */
    float param_2; /* +0x14 (float) */
    float param_3; /* +0x18 (float) */
};
extern BBObjType _tuntweenparams_type;

/* _tphrase @ 0x06c7c0 (2 fields) */
struct _tphrase {
    BBObj _hdr;
    BBStr * key; /* +0x00 (string) */
    BBStr * value; /* +0x04 (string) */
};
extern BBObjType _tphrase_type;

/* _tsoundgroup @ 0x06c7f8 (2 fields) */
struct _tsoundgroup {
    BBObj _hdr;
    float volume; /* +0x00 (float) */
    int32_t enabled; /* +0x04 (int) */
};
extern BBObjType _tsoundgroup_type;

/* _tsoundparams @ 0x06c83c (9 fields) */
struct _tsoundparams {
    BBObj _hdr;
    int32_t available; /* +0x00 (int) */
    int32_t enabled; /* +0x04 (int) */
    float master_volume; /* +0x08 (float) */
    int32_t music_enabled; /* +0x0c (int) */
    int32_t music_channel; /* +0x10 (int) */
    float music_volume; /* +0x14 (float) */
    struct _tsoundgroup * groups[3]; /* +0x18 (_tsoundgroup*[3]) */
    int32_t channel_count; /* +0x1c (int) */
    int32_t init_time_ms; /* +0x20 (int) */
};
extern BBObjType _tsoundparams_type;

/* _tsound @ 0x06c890 (4 fields) */
struct _tsound {
    BBObj _hdr;
    struct _tsoundgroup * group; /* +0x00 (_tsoundgroup*) */
    BBStr * filename; /* +0x04 (string) */
    int32_t is_3d; /* +0x08 (int) */
    int32_t sound_handle; /* +0x0c (int) */
};
extern BBObjType _tsound_type;

/* _tsoundchannel @ 0x06c8d0 (5 fields) */
struct _tsoundchannel {
    BBObj _hdr;
    int32_t channel_handle; /* +0x00 (int) */
    float priority; /* +0x04 (float) */
    float volume; /* +0x08 (float) */
    int32_t pitch; /* +0x0c (int) */
    struct _tsound * sound; /* +0x10 (_tsound*) */
};
extern BBObjType _tsoundchannel_type;

/* _thqimage @ 0x06c914 (4 fields) */
struct _thqimage {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
    int32_t image_handle; /* +0x04 (int) */
    int32_t x; /* +0x08 (int) */
    int32_t y; /* +0x0c (int) */
};
extern BBObjType _thqimage_type;

/* _thqsound @ 0x06c954 (4 fields) */
struct _thqsound {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
    int32_t sound_handle; /* +0x04 (int) */
    int32_t channel_handle; /* +0x08 (int) */
    float volume; /* +0x0c (float) */
};
extern BBObjType _thqsound_type;

/* _thqtext @ 0x06c994 (5 fields) */
struct _thqtext {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
    BBStr * content; /* +0x04 (string) */
    int32_t x; /* +0x08 (int) */
    int32_t y; /* +0x0c (int) */
    int32_t center_x; /* +0x10 (int) */
};
extern BBObjType _thqtext_type;

/* _tmapsound @ 0x06c9d8 (5 fields) */
struct _tmapsound {
    BBObj _hdr;
    BBStr * filename; /* +0x00 (string) */
    int32_t sound_handle; /* +0x04 (int) */
    int32_t ref_count; /* +0x08 (int) */
    int32_t is_3d; /* +0x0c (int) */
    struct _tmapsound * next_sound; /* +0x10 (_tmapsound*) */
};
extern BBObjType _tmapsound_type;

/* _tgentusr @ 0x06ca1c (39 fields) */
struct _tgentusr {
    BBObj _hdr;
    int32_t parsed; /* +0x00 (int) */
    int32_t usable; /* +0x04 (int) */
    int32_t class_id; /* +0x08 (int) */
    BBStr * target_name; /* +0x0c (string) */
    BBStr * target; /* +0x10 (string) */
    BBStr * kill_target; /* +0x14 (string) */
    int32_t killed; /* +0x18 (int) */
    float health; /* +0x1c (float) */
    int32_t dmg_types; /* +0x20 (int) */
    struct _ttplayer_spawn * player_spawn; /* +0x24 (_ttplayer_spawn*) */
    struct _ttfunc_skyplane * func_skyplane; /* +0x28 (_ttfunc_skyplane*) */
    struct _ttparticle_emitter * particle_emitter; /* +0x2c (_ttparticle_emitter*) */
    struct _tttrigger_touch * trigger_touch; /* +0x30 (_tttrigger_touch*) */
    struct _ttmana_fountain * mana_fountain; /* +0x34 (_ttmana_fountain*) */
    struct _ttfunc_animate * func_animate; /* +0x38 (_ttfunc_animate*) */
    struct _ttmessage * message; /* +0x3c (_ttmessage*) */
    struct _ttfunc_item * func_item; /* +0x40 (_ttfunc_item*) */
    struct _ttfunc_button * func_button; /* +0x44 (_ttfunc_button*) */
    struct _ttmonster_eyes * monster_eyes; /* +0x48 (_ttmonster_eyes*) */
    struct _ttfunc_changelevel * func_changelevel; /* +0x4c (_ttfunc_changelevel*) */
    struct _ttfunc_waterplane * func_waterplane; /* +0x50 (_ttfunc_waterplane*) */
    struct _ttfunc_sound * func_sound; /* +0x54 (_ttfunc_sound*) */
    struct _tttrigger_hurt * trigger_hurt; /* +0x58 (_tttrigger_hurt*) */
    struct _ttmonster_spitplant * monster_spitplant; /* +0x5c (_ttmonster_spitplant*) */
    struct _ttmonster_magictree * monster_magictree; /* +0x60 (_ttmonster_magictree*) */
    struct _ttfunc_looserocks * func_looserocks; /* +0x64 (_ttfunc_looserocks*) */
    struct _ttfunc_keyfit * func_keyfit; /* +0x68 (_ttfunc_keyfit*) */
    struct _ttmonster_ghost * monster_ghost; /* +0x6c (_ttmonster_ghost*) */
    struct _ttmonster_zombie * monster_zombie; /* +0x70 (_ttmonster_zombie*) */
    struct _tttrigger_count * trigger_count; /* +0x74 (_tttrigger_count*) */
    struct _ttfunc_coltype * func_coltype; /* +0x78 (_ttfunc_coltype*) */
    struct _ttmonster_vlad * monster_vlad; /* +0x7c (_ttmonster_vlad*) */
    struct _ttpath_point * path_point; /* +0x80 (_ttpath_point*) */
    struct _ttfunc_env * func_env; /* +0x84 (_ttfunc_env*) */
    struct _ttfunc_glass * func_glass; /* +0x88 (_ttfunc_glass*) */
    struct _ttfunc_portal * func_portal; /* +0x8c (_ttfunc_portal*) */
    struct _ttmonster_batdemon * monster_batdemon; /* +0x90 (_ttmonster_batdemon*) */
    struct _ttfunc_endgame * func_endgame; /* +0x94 (_ttfunc_endgame*) */
    struct _tttrigger_spawnlevel * trigger_spawnlevel; /* +0x98 (_tttrigger_spawnlevel*) */
};
extern BBObjType _tgentusr_type;

/* _ttplayer_spawn @ 0x06cae8 (2 fields) */
struct _ttplayer_spawn {
    BBObj _hdr;
    int32_t avatar_type; /* +0x00 (int) */
    int32_t spawn_level; /* +0x04 (int) */
};
extern BBObjType _ttplayer_spawn_type;

/* _ttfunc_skyplane @ 0x06cb20 (2 fields) */
struct _ttfunc_skyplane {
    BBObj _hdr;
    float speed_x; /* +0x00 (float) */
    float speed_z; /* +0x04 (float) */
};
extern BBObjType _ttfunc_skyplane_type;

/* _ttparticle_emitter @ 0x06cb58 (2 fields) */
struct _ttparticle_emitter {
    BBObj _hdr;
    int32_t unused_0; /* +0x00 (int) */
    struct _ttemitter * emitter; /* +0x04 (_ttemitter*) */
};
extern BBObjType _ttparticle_emitter_type;

/* _tttrigger_touch @ 0x06cb90 (7 fields) */
struct _tttrigger_touch {
    BBObj _hdr;
    float wait_timer; /* +0x00 (float) */
    float wait_time; /* +0x04 (float) */
    int32_t retouch; /* +0x08 (int) */
    int32_t touched; /* +0x0c (int) */
    int32_t remaining_count; /* +0x10 (int) */
    int32_t no_sneak; /* +0x14 (int) */
    BBStr * msg_key; /* +0x18 (string) */
};
extern BBObjType _tttrigger_touch_type;

/* _ttmana_fountain @ 0x06cbdc (11 fields) */
struct _ttmana_fountain {
    BBObj _hdr;
    float amount; /* +0x00 (float) */
    float max_amount; /* +0x04 (float) */
    float recharge_rate; /* +0x08 (float) */
    float recharge_delay; /* +0x0c (float) */
    int32_t fountain_type; /* +0x10 (int) */
    int32_t beam_entity; /* +0x14 (int) */
    float beam_fade_timer; /* +0x18 (float) */
    struct _ttemitter * emitter; /* +0x1c (_ttemitter*) */
    float base_emit_rate; /* +0x20 (float) */
    float base_chaos; /* +0x24 (float) */
    int32_t active; /* +0x28 (int) */
};
extern BBObjType _ttmana_fountain_type;

/* _ttfunc_animate @ 0x06cc38 (7 fields) */
struct _ttfunc_animate {
    BBObj _hdr;
    int32_t anim_mode; /* +0x00 (int) */
    float anim_time; /* +0x04 (float) */
    float anim_speed; /* +0x08 (float) */
    struct _tgentity * target_entity; /* +0x0c (_tgentity*) */
    struct _tmapsound * map_sound; /* +0x10 (_tmapsound*) */
    int32_t sound_channel; /* +0x14 (int) */
    int32_t volume; /* +0x18 (int) */
};
extern BBObjType _ttfunc_animate_type;

/* _ttmessage @ 0x06cc84 (3 fields) */
struct _ttmessage {
    BBObj _hdr;
    BBStr * msg_key; /* +0x00 (string) */
    float wait_time; /* +0x04 (float) */
    int32_t broadcast; /* +0x08 (int) */
};
extern BBObjType _ttmessage_type;

/* _ttfunc_item @ 0x06ccc0 (4 fields) */
struct _ttfunc_item {
    BBObj _hdr;
    int32_t item_id; /* +0x00 (int) */
    int32_t picked_up; /* +0x04 (int) */
    BBStr * msg_key; /* +0x08 (string) */
    struct _tmapsound * pickup_sound; /* +0x0c (_tmapsound*) */
};
extern BBObjType _ttfunc_item_type;

/* _ttfunc_button @ 0x06cd00 (1 fields) */
struct _ttfunc_button {
    BBObj _hdr;
    struct _tmapsound * activate_sound; /* +0x00 (_tmapsound*) */
};
extern BBObjType _ttfunc_button_type;

/* _ttmonster_eyes @ 0x06cd34 (2 fields) */
struct _ttmonster_eyes {
    BBObj _hdr;
    struct _ttemitter * emitter; /* +0x00 (_ttemitter*) */
    float cooldown_timer; /* +0x04 (float) */
};
extern BBObjType _ttmonster_eyes_type;

/* _ttfunc_changelevel @ 0x06cd6c (3 fields) */
struct _ttfunc_changelevel {
    BBObj _hdr;
    int32_t target_level; /* +0x00 (int) */
    int32_t remain_msg_count; /* +0x04 (int) */
    BBStr * remain_msg_key; /* +0x08 (string) */
};
extern BBObjType _ttfunc_changelevel_type;

/* _ttfunc_waterplane @ 0x06cda8 (9 fields) */
struct _ttfunc_waterplane {
    BBObj _hdr;
    float anim_speed; /* +0x00 (float) */
    float depth; /* +0x04 (float) */
    float frame_accum; /* +0x08 (float) */
    int32_t cur_frame; /* +0x0c (int) */
    int32_t anim_texture; /* +0x10 (int) */
    int32_t last_frame; /* +0x14 (int) */
    int32_t forward_dir; /* +0x18 (int) */
    int32_t anim_mode; /* +0x1c (int) */
    int32_t has_anim_tex; /* +0x20 (int) */
};
extern BBObjType _ttfunc_waterplane_type;

/* _ttfunc_sound @ 0x06cdfc (4 fields) */
struct _ttfunc_sound {
    BBObj _hdr;
    float volume; /* +0x00 (float) */
    struct _tmapsound * map_sound; /* +0x04 (_tmapsound*) */
    struct _tgentity * source_entity; /* +0x08 (_tgentity*) */
    int32_t sound_channel; /* +0x0c (int) */
};
extern BBObjType _ttfunc_sound_type;

/* _tttrigger_hurt @ 0x06ce3c (3 fields) */
struct _tttrigger_hurt {
    BBObj _hdr;
    float damage; /* +0x00 (float) */
    float wait_time; /* +0x04 (float) */
    float wait_timer; /* +0x08 (float) */
};
extern BBObjType _tttrigger_hurt_type;

/* _ttmonster_spitplant @ 0x06ce78 (0 fields) */
struct _ttmonster_spitplant {
    BBObj _hdr;
};
extern BBObjType _ttmonster_spitplant_type;

/* _ttmonster_magictree @ 0x06cea8 (0 fields) */
struct _ttmonster_magictree {
    BBObj _hdr;
};
extern BBObjType _ttmonster_magictree_type;

/* _ttfunc_looserocks @ 0x06ced8 (6 fields) */
struct _ttfunc_looserocks {
    BBObj _hdr;
    struct _tgentity * trigger_box; /* +0x00 (_tgentity*) */
    float spawn_rate; /* +0x04 (float) */
    float spawn_accum; /* +0x08 (float) */
    float half_extent_x; /* +0x0c (float) */
    float half_extent_y; /* +0x10 (float) */
    float half_extent_z; /* +0x14 (float) */
};
extern BBObjType _ttfunc_looserocks_type;

/* _ttfunc_keyfit @ 0x06cf20 (6 fields) */
struct _ttfunc_keyfit {
    BBObj _hdr;
    int32_t item_id; /* +0x00 (int) */
    int32_t locked; /* +0x04 (int) */
    int32_t notify_on_fit; /* +0x08 (int) */
    BBStr * no_key_msg_key; /* +0x0c (string) */
    BBStr * clear_msg_key; /* +0x10 (string) */
    int32_t touched; /* +0x14 (int) */
};
extern BBObjType _ttfunc_keyfit_type;

/* _ttmonster_ghost @ 0x06cf68 (0 fields) */
struct _ttmonster_ghost {
    BBObj _hdr;
};
extern BBObjType _ttmonster_ghost_type;

/* _ttmonster_zombie @ 0x06cf98 (0 fields) */
struct _ttmonster_zombie {
    BBObj _hdr;
};
extern BBObjType _ttmonster_zombie_type;

/* _tttrigger_count @ 0x06cfc8 (2 fields) */
struct _tttrigger_count {
    BBObj _hdr;
    int32_t remaining_count; /* +0x00 (int) */
    int32_t triggered; /* +0x04 (int) */
};
extern BBObjType _tttrigger_count_type;

/* _ttfunc_coltype @ 0x06d000 (1 fields) */
struct _ttfunc_coltype {
    BBObj _hdr;
    int32_t col_type; /* +0x00 (int) */
};
extern BBObjType _ttfunc_coltype_type;

/* _ttmonster_vlad @ 0x06d034 (1 fields) */
struct _ttmonster_vlad {
    BBObj _hdr;
    BBStr * path_name; /* +0x00 (string) */
};
extern BBObjType _ttmonster_vlad_type;

/* _ttpath_point @ 0x06d068 (1 fields) */
struct _ttpath_point {
    BBObj _hdr;
    BBStr * path_type; /* +0x00 (string) */
};
extern BBObjType _ttpath_point_type;

/* _twaypoint @ 0x06d09c (4 fields) */
struct _twaypoint {
    BBObj _hdr;
    float x; /* +0x00 (float) */
    float y; /* +0x04 (float) */
    float z; /* +0x08 (float) */
    struct _twaypoint * next_waypoint; /* +0x0c (_twaypoint*) */
};
extern BBObjType _twaypoint_type;

/* _ttfunc_env @ 0x06d0dc (6 fields) */
struct _ttfunc_env {
    BBObj _hdr;
    float fog_r; /* +0x00 (float) */
    float fog_g; /* +0x04 (float) */
    float fog_b; /* +0x08 (float) */
    float fog_near; /* +0x0c (float) */
    float fog_far; /* +0x10 (float) */
    int32_t active; /* +0x14 (int) */
};
extern BBObjType _ttfunc_env_type;

/* _ttfunc_glass @ 0x06d124 (0 fields) */
struct _ttfunc_glass {
    BBObj _hdr;
};
extern BBObjType _ttfunc_glass_type;

/* _ttfunc_portal @ 0x06d160 (10 fields) */
struct _ttfunc_portal {
    BBObj _hdr;
    int32_t sprite_entity; /* +0x00 (int) */
    int32_t anim_texture; /* +0x04 (int) */
    int32_t cur_frame; /* +0x08 (int) */
    float frame_accum; /* +0x0c (float) */
    int32_t spawned_handles[5]; /* +0x10 (int[5]) */
    int32_t spawned_count; /* +0x14 (int) */
    float prev_health; /* +0x18 (float) */
    float spawn_timer; /* +0x1c (float) */
    float hurt_timer; /* +0x20 (float) */
    int32_t destroyed; /* +0x24 (int) */
};
extern BBObjType _ttfunc_portal_type;

/* _ttmonster_batdemon @ 0x06d1b8 (1 fields) */
struct _ttmonster_batdemon {
    BBObj _hdr;
    BBStr * path_name; /* +0x00 (string) */
};
extern BBObjType _ttmonster_batdemon_type;

/* _ttfunc_endgame @ 0x06d1ec (1 fields) */
struct _ttfunc_endgame {
    BBObj _hdr;
    int32_t state; /* +0x00 (int) */
};
extern BBObjType _ttfunc_endgame_type;

/* _tttrigger_spawnlevel @ 0x06d220 (1 fields) */
struct _tttrigger_spawnlevel {
    BBObj _hdr;
    int32_t spawn_level; /* +0x00 (int) */
};
extern BBObjType _tttrigger_spawnlevel_type;

/* _tavataraction @ 0x06d254 (19 fields) */
struct _tavataraction {
    BBObj _hdr;
    int32_t action_type; /* +0x00 (int) */
    int32_t started; /* +0x04 (int) */
    float timer; /* +0x08 (float) */
    float stuck_timer; /* +0x0c (float) */
    float last_dist; /* +0x10 (float) */
    struct _tgentity * target_gentity; /* +0x14 (_tgentity*) */
    struct _tavatar * target_avatar; /* +0x18 (_tavatar*) */
    struct _tmanabolt * mana_bolt; /* +0x1c (_tmanabolt*) */
    int32_t phase; /* +0x20 (int) */
    float fatigue_rate; /* +0x24 (float) */
    int32_t mode; /* +0x28 (int) */
    float speed; /* +0x2c (float) */
    float unused_12; /* +0x30 (float) */
    float unused_13; /* +0x34 (float) */
    float unused_14; /* +0x38 (float) */
    float target_x; /* +0x3c (float) */
    float target_y; /* +0x40 (float) */
    float target_z; /* +0x44 (float) */
    struct _tavataraction * next_action; /* +0x48 (_tavataraction*) */
};
extern BBObjType _tavataraction_type;

/* _tavatar @ 0x06d2dc (43 fields) */
struct _tavatar {
    BBObj _hdr;
    int32_t avatar_class; /* +0x00 (int) */
    float radius; /* +0x04 (float) */
    struct _tavataraction * cur_action; /* +0x08 (_tavataraction*) */
    struct _tplayer * owner; /* +0x0c (_tplayer*) */
    int32_t entity; /* +0x10 (int) */
    float vel_x; /* +0x14 (float) */
    float vel_y; /* +0x18 (float) */
    float vel_z; /* +0x1c (float) */
    float prev_x; /* +0x20 (float) */
    float prev_y; /* +0x24 (float) */
    float prev_z; /* +0x28 (float) */
    int32_t pos_reset; /* +0x2c (int) */
    float frame_vel_x; /* +0x30 (float) */
    float frame_vel_y; /* +0x34 (float) */
    float frame_vel_z; /* +0x38 (float) */
    int32_t is_dead; /* +0x3c (int) */
    int32_t on_ground; /* +0x40 (int) */
    int32_t is_parented; /* +0x44 (int) */
    float health; /* +0x48 (float) */
    float mana; /* +0x4c (float) */
    float fatigue; /* +0x50 (float) */
    int32_t items[4]; /* +0x54 (int[4]) */
    int32_t item_count; /* +0x58 (int) */
    int32_t has_shield; /* +0x5c (int) */
    float shield_scale; /* +0x60 (float) */
    int32_t has_crossbow; /* +0x64 (int) */
    int32_t spawn_level; /* +0x68 (int) */
    int32_t invulnerable; /* +0x6c (int) */
    int32_t state; /* +0x70 (int) */
    float fade_timer; /* +0x74 (float) */
    struct _tgentity * ai_gentity; /* +0x78 (_tgentity*) */
    struct _tgentity * box_gentity; /* +0x7c (_tgentity*) */
    struct _ttemitter * mana_emitter; /* +0x80 (_ttemitter*) */
    int32_t ai_counter; /* +0x84 (int) */
    int32_t sound_channel; /* +0x88 (int) */
    int32_t shield_channel; /* +0x8c (int) */
    int32_t footstep_channel; /* +0x90 (int) */
    int32_t delete_queued; /* +0x94 (int) */
    float cam_pitch; /* +0x98 (float) */
    float cam_yaw; /* +0x9c (float) */
    int32_t selected; /* +0xa0 (int) */
    struct _twaypoint * waypoints; /* +0xa4 (_twaypoint*) */
    struct _tavatar * next_avatar; /* +0xa8 (_tavatar*) */
};
extern BBObjType _tavatar_type;

/* _tplayer @ 0x06d3c4 (5 fields) */
struct _tplayer {
    BBObj _hdr;
    int32_t id; /* +0x00 (int) */
    BBStr * name; /* +0x04 (string) */
    int32_t avatar_count; /* +0x08 (int) */
    struct _tavatar * avatars[4]; /* +0x0c (_tavatar*[4]) */
    struct _tplayer * next_player; /* +0x10 (_tplayer*) */
};
extern BBObjType _tplayer_type;

/* _tmanabolt @ 0x06d408 (6 fields) */
struct _tmanabolt {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    struct _ttemitter * trail_emitter; /* +0x04 (_ttemitter*) */
    struct _ttemitter * seek_emitter; /* +0x08 (_ttemitter*) */
    int32_t launched; /* +0x0c (int) */
    float life; /* +0x10 (float) */
    int32_t supercharged; /* +0x14 (int) */
};
extern BBObjType _tmanabolt_type;

/* _tfirebolt @ 0x06d450 (2 fields) */
struct _tfirebolt {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    float life; /* +0x04 (float) */
};
extern BBObjType _tfirebolt_type;

/* _tspitslime @ 0x06d488 (2 fields) */
struct _tspitslime {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    float life; /* +0x04 (float) */
};
extern BBObjType _tspitslime_type;

/* _tfallingrock @ 0x06d4c0 (3 fields) */
struct _tfallingrock {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    float life; /* +0x04 (float) */
    float vel_y; /* +0x08 (float) */
};
extern BBObjType _tfallingrock_type;

/* _tfireball @ 0x06d4fc (8 fields) */
struct _tfireball {
    BBObj _hdr;
    float vel_x; /* +0x00 (float) */
    float vel_y; /* +0x04 (float) */
    float vel_z; /* +0x08 (float) */
    int32_t entity; /* +0x0c (int) */
    struct _ttemitter * fire_emitter; /* +0x10 (_ttemitter*) */
    struct _ttemitter * smoke_emitter; /* +0x14 (_ttemitter*) */
    float life; /* +0x18 (float) */
    int32_t bounce_count; /* +0x1c (int) */
};
extern BBObjType _tfireball_type;

/* _thomingbat @ 0x06d54c (7 fields) */
struct _thomingbat {
    BBObj _hdr;
    int32_t entity; /* +0x00 (int) */
    float life; /* +0x04 (float) */
    float speed; /* +0x08 (float) */
    float anim_timer; /* +0x0c (float) */
    int32_t anim_frame; /* +0x10 (int) */
    float homing_timer; /* +0x14 (float) */
    int32_t target_entity; /* +0x18 (int) */
};
extern BBObjType _thomingbat_type;

/* _tgame @ 0x06d598 (14 fields) */
struct _tgame {
    BBObj _hdr;
    struct _tplayer * local_player; /* +0x00 (_tplayer*) */
    struct _tplayer * player_list; /* +0x04 (_tplayer*) */
    int32_t queued_level; /* +0x08 (int) */
    float level_fade_out; /* +0x0c (float) */
    float level_fade_in; /* +0x10 (float) */
    int32_t level_started; /* +0x14 (int) */
    int32_t current_level; /* +0x18 (int) */
    int32_t spawn_level; /* +0x1c (int) */
    int32_t fullhud_sprite; /* +0x20 (int) */
    int32_t fullhud_locked; /* +0x24 (int) */
    int32_t game_time_ms; /* +0x28 (int) */
    int32_t rng_seed; /* +0x2c (int) */
    struct _tavatar * avatar_list; /* +0x30 (_tavatar*) */
    struct _tglworld * world; /* +0x34 (_tglworld*) */
};
extern BBObjType _tgame_type;

/* _tscrmessage @ 0x06d600 (2 fields) */
struct _tscrmessage {
    BBObj _hdr;
    BBStr * message; /* +0x00 (string) */
    float time_left; /* +0x04 (float) */
};
extern BBObjType _tscrmessage_type;

/* _tinterface @ 0x06d644 (21 fields) */
struct _tinterface {
    BBObj _hdr;
    int32_t petru_portrait; /* +0x00 (int) */
    int32_t petru_life_icon; /* +0x04 (int) */
    int32_t petru_life_bar; /* +0x08 (int) */
    int32_t ecaterina_portrait; /* +0x0c (int) */
    int32_t ecaterina_life_icon; /* +0x10 (int) */
    int32_t ecaterina_life_bar; /* +0x14 (int) */
    int32_t ecaterina_mana_icon; /* +0x18 (int) */
    int32_t ecaterina_mana_bar; /* +0x1c (int) */
    int32_t teodor_portrait; /* +0x20 (int) */
    int32_t teodor_life_icon; /* +0x24 (int) */
    int32_t teodor_life_bar; /* +0x28 (int) */
    int32_t btn_sneak_off; /* +0x2c (int) */
    int32_t btn_walk_off; /* +0x30 (int) */
    int32_t btn_run_off; /* +0x34 (int) */
    int32_t btn_sneak_on; /* +0x38 (int) */
    int32_t btn_walk_on; /* +0x3c (int) */
    int32_t btn_run_on; /* +0x40 (int) */
    float button_spacing; /* +0x44 (float) */
    float scale_x; /* +0x48 (float) */
    float scale_y; /* +0x4c (float) */
    int32_t item_icons[7]; /* +0x50 (int[7]) */
};
extern BBObjType _tinterface_type;

/* _ttsavegame @ 0x06d6c8 (2 fields) */
struct _ttsavegame {
    BBObj _hdr;
    int32_t level; /* +0x00 (int) */
    int32_t game_time_ms; /* +0x04 (int) */
};
extern BBObjType _ttsavegame_type;

/* _ttscrolltext @ 0x06d700 (2 fields) */
struct _ttscrolltext {
    BBObj _hdr;
    BBStr * line_text; /* +0x00 (string) */
    int32_t y; /* +0x04 (int) */
};
extern BBObjType _ttscrolltext_type;

/* _ttscrollsets @ 0x06d738 (4 fields) */
struct _ttscrollsets {
    BBObj _hdr;
    int32_t loop_scroll; /* +0x00 (int) */
    int32_t text_x; /* +0x04 (int) */
    float step_delay_sec; /* +0x08 (float) */
    int32_t last_tick_ms; /* +0x0c (int) */
};
extern BBObjType _ttscrollsets_type;

/* _ttvideocardlist @ 0x06d778 (2 fields) */
struct _ttvideocardlist {
    BBObj _hdr;
    int32_t driver_index; /* +0x00 (int) */
    BBStr * driver_name; /* +0x04 (string) */
};
extern BBObjType _ttvideocardlist_type;

/* _ttvideomodelist @ 0x06d7b0 (5 fields) */
struct _ttvideomodelist {
    BBObj _hdr;
    int32_t list_index; /* +0x00 (int) */
    int32_t gfx_mode_index; /* +0x04 (int) */
    int32_t width; /* +0x08 (int) */
    int32_t height; /* +0x0c (int) */
    int32_t depth; /* +0x10 (int) */
};
extern BBObjType _ttvideomodelist_type;

/* _ttmenuinfo @ 0x06d7f4 (18 fields) */
struct _ttmenuinfo {
    BBObj _hdr;
    int32_t menu_count; /* +0x00 (int) */
    int32_t pointer_hit_img; /* +0x04 (int) */
    int32_t pointer_img; /* +0x08 (int) */
    BBStr * font_name; /* +0x0c (string) */
    int32_t font_handle; /* +0x10 (int) */
    int32_t font_height; /* +0x14 (int) */
    int32_t font_bold; /* +0x18 (int) */
    int32_t font_italic; /* +0x1c (int) */
    int32_t font_underline; /* +0x20 (int) */
    int32_t text_r; /* +0x24 (int) */
    int32_t text_g; /* +0x28 (int) */
    int32_t text_b; /* +0x2c (int) */
    int32_t video_mode_count; /* +0x30 (int) */
    int32_t origin_x; /* +0x34 (int) */
    int32_t origin_y; /* +0x38 (int) */
    int32_t current_driver; /* +0x3c (int) */
    int32_t unused_16; /* +0x40 (int) */
    int32_t unused_17; /* +0x44 (int) */
};
extern BBObjType _ttmenuinfo_type;

/* _ttmenuroot @ 0x06d86c (4 fields) */
struct _ttmenuroot {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    int32_t bg_img; /* +0x04 (int) */
    int32_t x; /* +0x08 (int) */
    int32_t y; /* +0x0c (int) */
};
extern BBObjType _ttmenuroot_type;

/* _ttmenuimage @ 0x06d8ac (6 fields) */
struct _ttmenuimage {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * parent_menu; /* +0x04 (string) */
    int32_t img; /* +0x08 (int) */
    int32_t x; /* +0x0c (int) */
    int32_t y; /* +0x10 (int) */
    int32_t visible; /* +0x14 (int) */
};
extern BBObjType _ttmenuimage_type;

/* _ttmenubutton @ 0x06d8f4 (9 fields) */
struct _ttmenubutton {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * parent_menu; /* +0x04 (string) */
    int32_t x; /* +0x08 (int) */
    int32_t y; /* +0x0c (int) */
    int32_t img_off; /* +0x10 (int) */
    int32_t img_on; /* +0x14 (int) */
    int32_t hovered; /* +0x18 (int) */
    BBStr * target_menu; /* +0x1c (string) */
    int32_t visible; /* +0x20 (int) */
};
extern BBObjType _ttmenubutton_type;

/* _ttmenucheckbox @ 0x06d948 (9 fields) */
struct _ttmenucheckbox {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * parent_menu; /* +0x04 (string) */
    int32_t x; /* +0x08 (int) */
    int32_t y; /* +0x0c (int) */
    int32_t img_off; /* +0x10 (int) */
    int32_t img_on; /* +0x14 (int) */
    int32_t checked; /* +0x18 (int) */
    int32_t enabled; /* +0x1c (int) */
    BBStr * linked_bar; /* +0x20 (string) */
};
extern BBObjType _ttmenucheckbox_type;

/* _ttmenuprogressbar @ 0x06d99c (25 fields) */
struct _ttmenuprogressbar {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * parent_menu; /* +0x04 (string) */
    int32_t dec_x; /* +0x08 (int) */
    int32_t dec_y; /* +0x0c (int) */
    int32_t dec_img_off; /* +0x10 (int) */
    int32_t dec_img_on; /* +0x14 (int) */
    int32_t dec_hovered; /* +0x18 (int) */
    int32_t inc_x; /* +0x1c (int) */
    int32_t inc_y; /* +0x20 (int) */
    int32_t inc_img_off; /* +0x24 (int) */
    int32_t inc_img_on; /* +0x28 (int) */
    int32_t inc_hovered; /* +0x2c (int) */
    int32_t min_value; /* +0x30 (int) */
    int32_t max_value; /* +0x34 (int) */
    int32_t value; /* +0x38 (int) */
    int32_t step_size; /* +0x3c (int) */
    int32_t show_value; /* +0x40 (int) */
    int32_t bar_r; /* +0x44 (int) */
    int32_t bar_g; /* +0x48 (int) */
    int32_t bar_b; /* +0x4c (int) */
    int32_t text_r; /* +0x50 (int) */
    int32_t text_g; /* +0x54 (int) */
    int32_t text_b; /* +0x58 (int) */
    BBStr * linked_checkbox; /* +0x5c (string) */
    int32_t unused_24; /* +0x60 (int) */
};
extern BBObjType _ttmenuprogressbar_type;

/* _ttmenuitembox @ 0x06da30 (17 fields) */
struct _ttmenuitembox {
    BBObj _hdr;
    BBStr * name; /* +0x00 (string) */
    BBStr * parent_menu; /* +0x04 (string) */
    int32_t dec_x; /* +0x08 (int) */
    int32_t dec_y; /* +0x0c (int) */
    int32_t dec_img_off; /* +0x10 (int) */
    int32_t dec_img_on; /* +0x14 (int) */
    int32_t dec_hovered; /* +0x18 (int) */
    int32_t inc_x; /* +0x1c (int) */
    int32_t inc_y; /* +0x20 (int) */
    int32_t inc_img_off; /* +0x24 (int) */
    int32_t inc_img_on; /* +0x28 (int) */
    int32_t inc_hovered; /* +0x2c (int) */
    int32_t text_x; /* +0x30 (int) */
    int32_t text_y; /* +0x34 (int) */
    int32_t min_index; /* +0x38 (int) */
    int32_t max_index; /* +0x3c (int) */
    int32_t selected_index; /* +0x40 (int) */
};
extern BBObjType _ttmenuitembox_type;

/* _ttcreditsimage @ 0x06daa4 (6 fields) */
struct _ttcreditsimage {
    BBObj _hdr;
    int32_t top_img; /* +0x00 (int) */
    int32_t top_x; /* +0x04 (int) */
    int32_t top_y; /* +0x08 (int) */
    int32_t bottom_img; /* +0x0c (int) */
    int32_t bottom_x; /* +0x10 (int) */
    int32_t bottom_y; /* +0x14 (int) */
};
extern BBObjType _ttcreditsimage_type;

/* _tresources @ 0x06dbdc (81 fields) */
struct _tresources {
    BBObj _hdr;
    int32_t petru_mesh; /* +0x00 (int) */
    int32_t petru_pain_sounds[4]; /* +0x04 (int[4]) */
    int32_t petru_dead_sound; /* +0x08 (int) */
    int32_t petru_breath_sound; /* +0x0c (int) */
    int32_t petru_jump_up_sounds[4]; /* +0x10 (int[4]) */
    int32_t petru_jump_down_sounds[4]; /* +0x14 (int[4]) */
    int32_t petru_respawn_sounds[4]; /* +0x18 (int[4]) */
    int32_t petru_crossbow_mesh; /* +0x1c (int) */
    int32_t petru_fire_sound; /* +0x20 (int) */
    int32_t firebolt_mesh; /* +0x24 (int) */
    int32_t ecaterina_mesh; /* +0x28 (int) */
    int32_t ecaterina_pain_sounds[4]; /* +0x2c (int[4]) */
    int32_t ecaterina_dead_sound; /* +0x30 (int) */
    int32_t ecaterina_breath_sound; /* +0x34 (int) */
    int32_t ecaterina_jump_up_sounds[4]; /* +0x38 (int[4]) */
    int32_t ecaterina_jump_down_sounds[4]; /* +0x3c (int[4]) */
    int32_t ecaterina_respawn_sounds[4]; /* +0x40 (int[4]) */
    int32_t mana_sprite; /* +0x44 (int) */
    int32_t manabolt_mesh; /* +0x48 (int) */
    int32_t ecaterina_fire_sound; /* +0x4c (int) */
    int32_t ecaterina_hit_sound; /* +0x50 (int) */
    int32_t ecaterina_charge_life_sound; /* +0x54 (int) */
    int32_t ecaterina_mana_charge_sound; /* +0x58 (int) */
    int32_t teodor_mesh; /* +0x5c (int) */
    int32_t teodor_pain_sounds[4]; /* +0x60 (int[4]) */
    int32_t teodor_dead_sound; /* +0x64 (int) */
    int32_t teodor_breath_sound; /* +0x68 (int) */
    int32_t teodor_jump_up_sounds[4]; /* +0x6c (int[4]) */
    int32_t teodor_jump_down_sounds[4]; /* +0x70 (int[4]) */
    int32_t teodor_respawn_sounds[4]; /* +0x74 (int[4]) */
    int32_t teodor_shield_mesh; /* +0x78 (int) */
    int32_t teodor_shield_up_sound; /* +0x7c (int) */
    int32_t font_regular; /* +0x80 (int) */
    int32_t font_bold; /* +0x84 (int) */
    int32_t screen_message_sound; /* +0x88 (int) */
    int32_t eyes_sprite; /* +0x8c (int) */
    int32_t move_target_sprite; /* +0x90 (int) */
    int32_t anchor_sprite; /* +0x94 (int) */
    float anchor_alpha; /* +0x98 (float) */
    int32_t select_avatar_sound; /* +0x9c (int) */
    int32_t end_level_sound; /* +0xa0 (int) */
    int32_t walk_run_sound; /* +0xa4 (int) */
    int32_t spitplant_mesh; /* +0xa8 (int) */
    int32_t spitplant_laugh_sound; /* +0xac (int) */
    int32_t spitslime_mesh; /* +0xb0 (int) */
    int32_t spitplant_shot_sounds[3]; /* +0xb4 (int[3]) */
    int32_t spitplant_fire_sounds[3]; /* +0xb8 (int[3]) */
    int32_t spitslime_sprite; /* +0xbc (int) */
    int32_t magic_tree_mesh; /* +0xc0 (int) */
    int32_t magic_tree_hit_sound; /* +0xc4 (int) */
    int32_t falling_rock_mesh; /* +0xc8 (int) */
    int32_t falling_rock_hit_sound; /* +0xcc (int) */
    int32_t rock_fragment_sprite; /* +0xd0 (int) */
    int32_t ghost_mesh; /* +0xd4 (int) */
    int32_t ghost_spawn_sound; /* +0xd8 (int) */
    int32_t ghost_die_sound; /* +0xdc (int) */
    int32_t ghost_hurt_sound; /* +0xe0 (int) */
    int32_t ghost_attack_sound; /* +0xe4 (int) */
    int32_t zombie_mesh; /* +0xe8 (int) */
    int32_t zombie_spawn_sound; /* +0xec (int) */
    int32_t zombie_die_sound; /* +0xf0 (int) */
    int32_t zombie_hurt_sound; /* +0xf4 (int) */
    int32_t zombie_attack_sound; /* +0xf8 (int) */
    int32_t batdemon_mesh; /* +0xfc (int) */
    int32_t batdemon_idle_sounds[3]; /* +0x100 (int[3]) */
    int32_t batdemon_die_sound; /* +0x104 (int) */
    int32_t batdemon_hurt_sounds[4]; /* +0x108 (int[4]) */
    int32_t batdemon_attack_sounds[3]; /* +0x10c (int[3]) */
    int32_t vlad_mesh; /* +0x110 (int) */
    int32_t vlad_idle_sounds[3]; /* +0x114 (int[3]) */
    int32_t vlad_die_sound; /* +0x118 (int) */
    int32_t vlad_hurt_sounds[4]; /* +0x11c (int[4]) */
    int32_t vlad_fire_sounds[3]; /* +0x120 (int[3]) */
    int32_t glass_piece_sprite; /* +0x124 (int) */
    int32_t glass_break_sound; /* +0x128 (int) */
    int32_t fireball_mesh; /* +0x12c (int) */
    int32_t smoke_sprite; /* +0x130 (int) */
    int32_t fire_sprite; /* +0x134 (int) */
    int32_t fireball_hit_sound; /* +0x138 (int) */
    int32_t fireball_shot_sound; /* +0x13c (int) */
    int32_t homing_bat_texture; /* +0x140 (int) */
};
extern BBObjType _tresources_type;

/* _tvcr @ 0x06dd50 (3 fields) */
struct _tvcr {
    BBObj _hdr;
    int32_t file; /* +0x00 (int) */
    int32_t state; /* +0x04 (int) */
    int32_t flags; /* +0x08 (int) */
};
extern BBObjType _tvcr_type;

/* _tcontrols @ 0x06dd8c (20 fields) */
struct _tcontrols {
    BBObj _hdr;
    int32_t mouse_x; /* +0x00 (int) */
    int32_t mouse_y; /* +0x04 (int) */
    int32_t mouse_left_hit; /* +0x08 (int) */
    int32_t mouse_right_hit; /* +0x0c (int) */
    int32_t always_run; /* +0x10 (int) */
    int32_t walk_mode; /* +0x14 (int) */
    int32_t jump; /* +0x18 (int) */
    int32_t select_next_avatar; /* +0x1c (int) */
    int32_t select_avatar_1; /* +0x20 (int) */
    int32_t select_avatar_2; /* +0x24 (int) */
    int32_t select_avatar_3; /* +0x28 (int) */
    int32_t multi_select; /* +0x2c (int) */
    float cam_yaw; /* +0x30 (float) */
    float cam_pitch; /* +0x34 (float) */
    int32_t cam_zoom_in; /* +0x38 (int) */
    int32_t cam_zoom_out; /* +0x3c (int) */
    int32_t cam_height_up; /* +0x40 (int) */
    int32_t cam_height_down; /* +0x44 (int) */
    int32_t key_char; /* +0x48 (int) */
    BBStr * cheat_buffer; /* +0x4c (string) */
};
extern BBObjType _tcontrols_type;

#endif /* VOG_BB_TYPES_H */
