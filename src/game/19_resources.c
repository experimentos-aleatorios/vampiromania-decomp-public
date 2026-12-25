/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 19_resources (functions 601..620) */
#include "vog_funcs.h"

/* _fsetupcamera @ 0x061b30 (176 B) */
void _fsetupcamera(void) {
    _vg_camtarget = _fcreatepivot(0);
    _fentitytype(_vg_camtarget, 1, 0);
    _fentityradius(_vg_camtarget, 0.5f);
    _vg_fcamheight = 0.80000001f;
    _vg_fcamdist = 2.0f;
    _vg_bdirtyangle = 0;
    _vg_bcancenter = 0;
    return;
}

/* _ffreecamera @ 0x061be0 (80 B) */
void _ffreecamera(void) {
    if (_vg_camtarget != 0) {
        _ffreeentity(_vg_camtarget);
        _vg_camtarget = 0;
    }
    return;
}

/* _fsetupcollisions @ 0x061c30 (688 B) */
int32_t _fsetupcollisions(void) {
    _fclearcollisions();
    _fcollisions(1, 2, 2, 2);
    _fcollisions(3, 2, 2, 3);
    _fcollisions(3, 3, 1, 2);
    _fcollisions(3, 4, 3, 2);
    _fcollisions(3, 8, 3, 1);
    _fcollisions(4, 2, 2, 3);
    _fcollisions(4, 3, 3, 2);
    _fcollisions(4, 4, 3, 2);
    _fcollisions(4, 10, 2, 2);
    _fcollisions(6, 2, 2, 1);
    _fcollisions(6, 3, 2, 1);
    _fcollisions(6, 4, 2, 1);
    _fcollisions(6, 7, 2, 1);
    _fcollisions(6, 9, 3, 1);
    _fcollisions(6, 10, 2, 1);
    _fcollisions(9, 8, 3, 1);
    _fcollisions(9, 9, 1, 2);
    _fcollisions(11, 4, 2, 1);
    return 0;
}

/* _floadresources @ 0x061ee0 (9712 B) */
int32_t _floadresources(void) {
    int32_t _ret = 0;
    int32_t temp_tex = 0;
    (void)temp_tex;
    int32_t shield_energy_mesh = 0;
    (void)shield_energy_mesh;
    int32_t shield_col_pivot = 0;
    (void)shield_col_pivot;
    BBStr * prev_dir = NULL;
    (void)prev_dir;
    if (__bbObjCompare((BBObj *)(_vg_res), NULL) != 0) {
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&_vg_res, (BBObj *)((struct _tresources *)__bbObjNew(&_tresources_type)));
    (_vg_res)->petru_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\petru.b3d"), 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 1, 145, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 146, 166, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 167, 207, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 208, 220, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 226, 240, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 242, 245, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 250, 260, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 261, 271, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 272, 285, 0);
    (void)_fextractanimseq((_vg_res)->petru_mesh, 286, 354, 0);
    _fentitytype((_vg_res)->petru_mesh, 4, 0);
    _fentityradius((_vg_res)->petru_mesh, 0.5f);
    _fentitybox((_vg_res)->petru_mesh, -0.15666699f, -0.39333299f, -0.123333f, 0.2f, 0.91666597f, 0.2f);
    _fhideentity((_vg_res)->petru_mesh);
    (_vg_res)->petru_pain_sounds[0] = _floadgsound(__bbStrConst("sfx\\petru\\pain1.wav"), 1, 1);
    (_vg_res)->petru_pain_sounds[1] = _floadgsound(__bbStrConst("sfx\\petru\\pain2.wav"), 1, 1);
    (_vg_res)->petru_pain_sounds[2] = _floadgsound(__bbStrConst("sfx\\petru\\pain3.wav"), 1, 1);
    (_vg_res)->petru_dead_sound = _floadgsound(__bbStrConst("sfx\\petru\\dead.wav"), 1, 1);
    (_vg_res)->petru_breath_sound = _floadgsound(__bbStrConst("sfx\\petru\\breath.wav"), 1, 1);
    (_vg_res)->petru_jump_up_sounds[0] = _floadgsound(__bbStrConst("sfx\\petru\\jumpshortup.wav"), 1, 1);
    (_vg_res)->petru_jump_up_sounds[1] = _floadgsound(__bbStrConst("sfx\\petru\\jumpnormalup.wav"), 1, 1);
    (_vg_res)->petru_jump_up_sounds[2] = _floadgsound(__bbStrConst("sfx\\petru\\jumplongup.wav"), 1, 1);
    (_vg_res)->petru_jump_down_sounds[0] = _floadgsound(__bbStrConst("sfx\\petru\\jumpnormaldown.wav"), 1, 1);
    (_vg_res)->petru_jump_down_sounds[1] = _floadgsound(__bbStrConst("sfx\\petru\\jumpshortdown.wav"), 1, 1);
    (_vg_res)->petru_jump_down_sounds[2] = _floadgsound(__bbStrConst("sfx\\petru\\jumplongdown.wav"), 1, 1);
    (_vg_res)->petru_respawn_sounds[0] = _floadgsound(__bbStrConst("sfx\\petru\\respawn1.wav"), 1, 1);
    (_vg_res)->petru_respawn_sounds[1] = _floadgsound(__bbStrConst("sfx\\petru\\respawn2.wav"), 1, 1);
    (_vg_res)->petru_respawn_sounds[2] = _floadgsound(__bbStrConst("sfx\\petru\\respawn3.wav"), 1, 1);
    (_vg_res)->petru_crossbow_mesh = _floadmesh(__bbStrConst("gfx\\avatars\\crossbow.b3d"), 0);
    _fentityshininess((_vg_res)->petru_crossbow_mesh, 0.60000002f);
    _fnameentity((_vg_res)->petru_crossbow_mesh, __bbStrConst("weapon"));
    _fhideentity((_vg_res)->petru_crossbow_mesh);
    (_vg_res)->petru_fire_sound = _floadgsound(__bbStrConst("sfx\\petru\\fire.wav"), 1, 1);
    (_vg_res)->firebolt_mesh = _floadmesh(__bbStrConst("gfx\\flecha.3ds"), 0);
    _fscaleentity((_vg_res)->firebolt_mesh, 2.0f, 2.0f, 2.0f, 0);
    _frotatemesh((_vg_res)->firebolt_mesh, 0.0f, 90.0f, 0.0f);
    _fentityblend((_vg_res)->firebolt_mesh, 3);
    _fentityalpha((_vg_res)->firebolt_mesh, 0.5f);
    _fentitytype((_vg_res)->firebolt_mesh, 6, 0);
    _fhideentity((_vg_res)->firebolt_mesh);
    _fentityradius((_vg_res)->firebolt_mesh, 0.1f);
    (_vg_res)->ecaterina_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\ecaterina.b3d"), 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 1, 240, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 241, 261, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 262, 302, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 303, 319, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 325, 339, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 339, 346, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 347, 357, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 358, 373, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 373, 412, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 413, 448, 0);
    (void)_fextractanimseq((_vg_res)->ecaterina_mesh, 458, 528, 0);
    _fentitytype((_vg_res)->ecaterina_mesh, 4, 0);
    _fentityradius((_vg_res)->ecaterina_mesh, 0.85000002f);
    _fentitybox((_vg_res)->ecaterina_mesh, -0.16f, -0.64999998f, -0.2f, 0.30000001f, 1.42f, 0.30000001f);
    _fupdatenormals((_vg_res)->ecaterina_mesh);
    _fhideentity((_vg_res)->ecaterina_mesh);
    (_vg_res)->ecaterina_pain_sounds[0] = _floadgsound(__bbStrConst("sfx\\ecaterina\\pain1.wav"), 1, 1);
    (_vg_res)->ecaterina_pain_sounds[1] = _floadgsound(__bbStrConst("sfx\\ecaterina\\pain2.wav"), 1, 1);
    (_vg_res)->ecaterina_pain_sounds[2] = _floadgsound(__bbStrConst("sfx\\ecaterina\\pain3.wav"), 1, 1);
    (_vg_res)->ecaterina_dead_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\dead.wav"), 1, 1);
    (_vg_res)->ecaterina_breath_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\breath.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_up_sounds[0] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumpshortup.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_up_sounds[1] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumpnormalup.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_up_sounds[2] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumplongup.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_down_sounds[0] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumpshortdown.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_down_sounds[1] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumpnormaldown.wav"), 1, 1);
    (_vg_res)->ecaterina_jump_down_sounds[2] = _floadgsound(__bbStrConst("sfx\\ecaterina\\jumplongdown.wav"), 1, 1);
    (_vg_res)->ecaterina_respawn_sounds[0] = _floadgsound(__bbStrConst("sfx\\ecaterina\\respawn1.wav"), 1, 1);
    (_vg_res)->ecaterina_respawn_sounds[1] = _floadgsound(__bbStrConst("sfx\\ecaterina\\respawn2.wav"), 1, 1);
    (_vg_res)->ecaterina_respawn_sounds[2] = _floadgsound(__bbStrConst("sfx\\ecaterina\\respawn3.wav"), 1, 1);
    (_vg_res)->mana_sprite = _floadsprite(__bbStrConst("gfx\\mana.png"), 1, 0);
    _fentityfx((_vg_res)->mana_sprite, 9);
    _fentityblend((_vg_res)->mana_sprite, 3);
    _fhideentity((_vg_res)->mana_sprite);
    (_vg_res)->manabolt_mesh = _fcreatesphere(4, 0);
    temp_tex = _floadtexture(__bbStrConst("gfx\\energia.jpg"), 9);
    _fentitycolor((_vg_res)->manabolt_mesh, 10.0f, 10.0f, 255.0f);
    _fentitytexture((_vg_res)->manabolt_mesh, temp_tex, 0, 0);
    _fscalemesh((_vg_res)->manabolt_mesh, 0.15000001f, 0.15000001f, 0.15000001f);
    _fentityfx((_vg_res)->manabolt_mesh, 1);
    _fentityradius((_vg_res)->manabolt_mesh, 0.15000001f);
    _fentityalpha((_vg_res)->manabolt_mesh, 0.2f);
    _fentityblend((_vg_res)->manabolt_mesh, 3);
    _fhideentity((_vg_res)->manabolt_mesh);
    _fentitytype((_vg_res)->manabolt_mesh, 6, 0);
    _ffreetexture(temp_tex);
    (_vg_res)->ecaterina_fire_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\fire.wav"), 1, 1);
    (_vg_res)->ecaterina_hit_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\hit.wav"), 1, 1);
    (_vg_res)->ecaterina_charge_life_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\chargelife.wav"), 1, 1);
    (_vg_res)->ecaterina_mana_charge_sound = _floadgsound(__bbStrConst("sfx\\ecaterina\\manacharge.wav"), 1, 1);
    (void)_floopgsound((_vg_res)->ecaterina_mana_charge_sound);
    (_vg_res)->teodor_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\teodor.b3d"), 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 1, 60, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 61, 81, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 82, 122, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 123, 135, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 141, 157, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 159, 169, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 170, 180, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 181, 194, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 195, 205, 0);
    (void)_fextractanimseq((_vg_res)->teodor_mesh, 206, 242, 0);
    _fentitytype((_vg_res)->teodor_mesh, 4, 0);
    _fentityradius((_vg_res)->teodor_mesh, 0.85000002f);
    _fentitybox((_vg_res)->teodor_mesh, -0.338833f, -0.64999998f, -0.44999999f, 0.44549999f, 1.1833301f, 0.55000001f);
    _fhideentity((_vg_res)->teodor_mesh);
    (_vg_res)->teodor_pain_sounds[0] = _floadgsound(__bbStrConst("sfx\\teodor\\pain1.wav"), 1, 1);
    (_vg_res)->teodor_pain_sounds[1] = _floadgsound(__bbStrConst("sfx\\teodor\\pain2.wav"), 1, 1);
    (_vg_res)->teodor_pain_sounds[2] = _floadgsound(__bbStrConst("sfx\\teodor\\pain3.wav"), 1, 1);
    (_vg_res)->teodor_dead_sound = _floadgsound(__bbStrConst("sfx\\teodor\\dead.wav"), 1, 1);
    (_vg_res)->teodor_breath_sound = _floadgsound(__bbStrConst("sfx\\teodor\\breath.wav"), 1, 1);
    (_vg_res)->teodor_jump_up_sounds[0] = _floadgsound(__bbStrConst("sfx\\teodor\\jumpshortup.wav"), 1, 1);
    (_vg_res)->teodor_jump_up_sounds[1] = _floadgsound(__bbStrConst("sfx\\teodor\\jumpnormalup.wav"), 1, 1);
    (_vg_res)->teodor_jump_up_sounds[2] = _floadgsound(__bbStrConst("sfx\\teodor\\jumplongup.wav"), 1, 1);
    (_vg_res)->teodor_jump_down_sounds[0] = _floadgsound(__bbStrConst("sfx\\teodor\\jumpshortdown.wav"), 1, 1);
    (_vg_res)->teodor_jump_down_sounds[1] = _floadgsound(__bbStrConst("sfx\\teodor\\jumpnormaldown.wav"), 1, 1);
    (_vg_res)->teodor_jump_down_sounds[2] = _floadgsound(__bbStrConst("sfx\\teodor\\jumplongdown.wav"), 1, 1);
    (_vg_res)->teodor_respawn_sounds[0] = _floadgsound(__bbStrConst("sfx\\teodor\\respawn1.wav"), 1, 1);
    (_vg_res)->teodor_respawn_sounds[1] = _floadgsound(__bbStrConst("sfx\\teodor\\respawn2.wav"), 1, 1);
    (_vg_res)->teodor_respawn_sounds[2] = _floadgsound(__bbStrConst("sfx\\teodor\\respawn3.wav"), 1, 1);
    (_vg_res)->teodor_shield_up_sound = _floadgsound(__bbStrConst("sfx\\teodor\\ShieldUp.wav"), 1, 1);
    (_vg_res)->teodor_shield_mesh = _floadmesh(__bbStrConst("gfx\\avatars\\shield.b3d"), 0);
    _fentityshininess((_vg_res)->teodor_shield_mesh, 0.60000002f);
    _fnameentity((_vg_res)->teodor_shield_mesh, __bbStrConst("shield"));
    shield_energy_mesh = _floadmesh(__bbStrConst("gfx\\avatars\\shield_energy.b3d"), (_vg_res)->teodor_shield_mesh);
    _fentityalpha(shield_energy_mesh, 0.60000002f);
    _fentityfx(shield_energy_mesh, 17);
    _fentityblend(shield_energy_mesh, 3);
    temp_tex = _floadtexture(__bbStrConst("gfx\\avatars\\shield_energy.jpg"), 73);
    _fentitytexture(shield_energy_mesh, temp_tex, 0, 0);
    _fnameentity(shield_energy_mesh, __bbStrConst("shieldenergy"));
    _fentitytype(shield_energy_mesh, 7, 0);
    _ffreetexture(temp_tex);
    shield_col_pivot = _fcreatepivot(shield_energy_mesh);
    _fnameentity(shield_col_pivot, __bbStrConst("shieldcol"));
    _frotateentity(shield_col_pivot, -10.0f, 0.0f, -25.0f, 1);
    _fentitytype(shield_col_pivot, 8, 0);
    _fentitybox(shield_col_pivot, 0.016000001f, -0.766666f, -0.73666602f, 0.62f, 1.20667f, 1.72333f);
    _fhideentity((_vg_res)->teodor_shield_mesh);
    __bbStrStore(&prev_dir, _fcurrentdir());
    _fchangedir(__bbStrConst("gfx"));
    (_vg_res)->font_bold = _floadfont(__bbStrConst("flora.ttf"), 20, 1, 0, 0);
    _fchangedir(__bbStrLoad(&prev_dir));
    (_vg_res)->font_regular = _floadfont(__bbStrConst("flora.ttf"), 18, 0, 0, 0);
    _fsetfont((_vg_res)->font_regular);
    (_vg_res)->screen_message_sound = _floadgsound(__bbStrConst("sfx\\shared\\scrmessage.wav"), 0, 1);
    (_vg_res)->eyes_sprite = _floadsprite(__bbStrConst("gfx\\eyes.png"), 1, 0);
    _fentityfx((_vg_res)->eyes_sprite, 1);
    _fentityblend((_vg_res)->eyes_sprite, 3);
    _fentityautofade((_vg_res)->eyes_sprite, 25.0f, 30.0f);
    _fhideentity((_vg_res)->eyes_sprite);
    (_vg_res)->move_target_sprite = _floadsprite(__bbStrConst("gfx\\mvtarget.png"), 9, 0);
    _fscalesprite((_vg_res)->move_target_sprite, 0.5f, 0.5f);
    _fspriteviewmode((_vg_res)->move_target_sprite, 2);
    _fentityblend((_vg_res)->move_target_sprite, 3);
    _fentityfx((_vg_res)->move_target_sprite, 9);
    (_vg_res)->anchor_sprite = _floadsprite(__bbStrConst("gfx\\anchor.png"), 9, 0);
    _fentityfx((_vg_res)->anchor_sprite, 9);
    _fscalesprite((_vg_res)->anchor_sprite, 0.2f, 0.2f);
    _fentityalpha((_vg_res)->anchor_sprite, 0.0f);
    _fhandlesprite((_vg_res)->anchor_sprite, 0.0f, -2.0f);
    (_vg_res)->select_avatar_sound = _floadgsound(__bbStrConst("sfx\\shared\\selavatar.wav"), 0, 1);
    (_vg_res)->end_level_sound = _floadgsound(__bbStrConst("sfx\\shared\\endlevel.wav"), 0, 1);
    (_vg_res)->walk_run_sound = _floadgsound(__bbStrConst("sfx\\shared\\walk_run.wav"), 1, 1);
    (void)_floopgsound((_vg_res)->walk_run_sound);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(prev_dir);
    return _ret;
}

/* _ffreeresources @ 0x0644d0 (1856 B) */
void _ffreeresources(void) {
    if (__bbObjCompare((BBObj *)(_vg_res), NULL) != 0) {
        _ffreeentity((_vg_res)->petru_mesh);
        (void)_ffreegsound((_vg_res)->petru_pain_sounds[0]);
        (void)_ffreegsound((_vg_res)->petru_pain_sounds[1]);
        (void)_ffreegsound((_vg_res)->petru_pain_sounds[2]);
        (void)_ffreegsound((_vg_res)->petru_dead_sound);
        (void)_ffreegsound((_vg_res)->petru_breath_sound);
        (void)_ffreegsound((_vg_res)->petru_jump_up_sounds[0]);
        (void)_ffreegsound((_vg_res)->petru_jump_up_sounds[1]);
        (void)_ffreegsound((_vg_res)->petru_jump_up_sounds[2]);
        (void)_ffreegsound((_vg_res)->petru_jump_down_sounds[0]);
        (void)_ffreegsound((_vg_res)->petru_jump_down_sounds[1]);
        (void)_ffreegsound((_vg_res)->petru_jump_down_sounds[2]);
        (void)_ffreegsound((_vg_res)->petru_respawn_sounds[0]);
        (void)_ffreegsound((_vg_res)->petru_respawn_sounds[1]);
        (void)_ffreegsound((_vg_res)->petru_respawn_sounds[2]);
        _ffreeentity((_vg_res)->petru_crossbow_mesh);
        _ffreeentity((_vg_res)->firebolt_mesh);
        (void)_ffreegsound((_vg_res)->petru_fire_sound);
        _ffreeentity((_vg_res)->ecaterina_mesh);
        (void)_ffreegsound((_vg_res)->ecaterina_pain_sounds[0]);
        (void)_ffreegsound((_vg_res)->ecaterina_pain_sounds[1]);
        (void)_ffreegsound((_vg_res)->ecaterina_pain_sounds[2]);
        (void)_ffreegsound((_vg_res)->ecaterina_dead_sound);
        (void)_ffreegsound((_vg_res)->ecaterina_breath_sound);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_up_sounds[0]);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_up_sounds[1]);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_up_sounds[2]);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_down_sounds[0]);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_down_sounds[1]);
        (void)_ffreegsound((_vg_res)->ecaterina_jump_down_sounds[2]);
        (void)_ffreegsound((_vg_res)->ecaterina_respawn_sounds[0]);
        (void)_ffreegsound((_vg_res)->ecaterina_respawn_sounds[1]);
        (void)_ffreegsound((_vg_res)->ecaterina_respawn_sounds[2]);
        _ffreeentity((_vg_res)->mana_sprite);
        _ffreeentity((_vg_res)->manabolt_mesh);
        (void)_ffreegsound((_vg_res)->ecaterina_fire_sound);
        (void)_ffreegsound((_vg_res)->ecaterina_hit_sound);
        (void)_ffreegsound((_vg_res)->ecaterina_charge_life_sound);
        (void)_ffreegsound((_vg_res)->ecaterina_mana_charge_sound);
        _ffreeentity((_vg_res)->teodor_mesh);
        (void)_ffreegsound((_vg_res)->teodor_pain_sounds[0]);
        (void)_ffreegsound((_vg_res)->teodor_pain_sounds[1]);
        (void)_ffreegsound((_vg_res)->teodor_pain_sounds[2]);
        (void)_ffreegsound((_vg_res)->teodor_dead_sound);
        (void)_ffreegsound((_vg_res)->teodor_breath_sound);
        (void)_ffreegsound((_vg_res)->teodor_jump_up_sounds[0]);
        (void)_ffreegsound((_vg_res)->teodor_jump_up_sounds[1]);
        (void)_ffreegsound((_vg_res)->teodor_jump_up_sounds[2]);
        (void)_ffreegsound((_vg_res)->teodor_jump_down_sounds[0]);
        (void)_ffreegsound((_vg_res)->teodor_jump_down_sounds[1]);
        (void)_ffreegsound((_vg_res)->teodor_jump_down_sounds[2]);
        (void)_ffreegsound((_vg_res)->teodor_respawn_sounds[0]);
        (void)_ffreegsound((_vg_res)->teodor_respawn_sounds[1]);
        (void)_ffreegsound((_vg_res)->teodor_respawn_sounds[2]);
        (void)_ffreegsound((_vg_res)->teodor_shield_up_sound);
        _ffreeentity((_vg_res)->teodor_shield_mesh);
        _ffreefont((_vg_res)->font_regular);
        _ffreefont((_vg_res)->font_bold);
        (void)_ffreegsound((_vg_res)->screen_message_sound);
        _ffreeentity((_vg_res)->eyes_sprite);
        _ffreeentity((_vg_res)->move_target_sprite);
        _ffreeentity((_vg_res)->anchor_sprite);
        (void)_ffreegsound((_vg_res)->select_avatar_sound);
        (void)_ffreegsound((_vg_res)->end_level_sound);
        __bbObjDelete((BBObj *)(_vg_res));
        __bbObjStore(&_vg_res, NULL);
    }
    return;
}

/* _ffreemapresources @ 0x064c10 (1952 B) */
void _ffreemapresources(void) {
    if ((_vg_res)->spitplant_mesh != 0) {
        _ffreeentity((_vg_res)->spitplant_mesh);
        (_vg_res)->spitplant_mesh = 0;
        _ffreeentity((_vg_res)->spitslime_mesh);
        _ffreeentity((_vg_res)->spitslime_sprite);
        (void)_ffreegsound((_vg_res)->spitplant_shot_sounds[0]);
        (void)_ffreegsound((_vg_res)->spitplant_shot_sounds[1]);
        (void)_ffreegsound((_vg_res)->spitplant_fire_sounds[0]);
        (void)_ffreegsound((_vg_res)->spitplant_fire_sounds[1]);
        (void)_ffreegsound((_vg_res)->spitplant_laugh_sound);
    }
    if ((_vg_res)->magic_tree_mesh != 0) {
        _ffreeentity((_vg_res)->magic_tree_mesh);
        (_vg_res)->magic_tree_mesh = 0;
        (void)_ffreegsound((_vg_res)->magic_tree_hit_sound);
    }
    if ((_vg_res)->falling_rock_mesh != 0) {
        _ffreeentity((_vg_res)->falling_rock_mesh);
        (void)_ffreegsound((_vg_res)->falling_rock_hit_sound);
        (_vg_res)->falling_rock_mesh = 0;
    }
    if ((_vg_res)->ghost_mesh != 0) {
        (void)_ffreegsound((_vg_res)->ghost_spawn_sound);
        (void)_ffreegsound((_vg_res)->ghost_die_sound);
        (void)_ffreegsound((_vg_res)->ghost_hurt_sound);
        (void)_ffreegsound((_vg_res)->ghost_attack_sound);
        (_vg_res)->ghost_mesh = 0;
    }
    if ((_vg_res)->zombie_mesh != 0) {
        _ffreeentity((_vg_res)->zombie_mesh);
        (void)_ffreegsound((_vg_res)->zombie_spawn_sound);
        (void)_ffreegsound((_vg_res)->zombie_die_sound);
        (void)_ffreegsound((_vg_res)->zombie_hurt_sound);
        (void)_ffreegsound((_vg_res)->zombie_attack_sound);
        (_vg_res)->zombie_mesh = 0;
    }
    if ((_vg_res)->glass_piece_sprite != 0) {
        _ffreeentity((_vg_res)->glass_piece_sprite);
        (void)_ffreegsound((_vg_res)->glass_break_sound);
        (_vg_res)->glass_piece_sprite = 0;
    }
    if ((_vg_res)->batdemon_mesh != 0) {
        _ffreeentity((_vg_res)->batdemon_mesh);
        (void)_ffreegsound((_vg_res)->batdemon_idle_sounds[0]);
        (void)_ffreegsound((_vg_res)->batdemon_idle_sounds[0]);
        (void)_ffreegsound((_vg_res)->batdemon_die_sound);
        (void)_ffreegsound((_vg_res)->batdemon_hurt_sounds[0]);
        (void)_ffreegsound((_vg_res)->batdemon_hurt_sounds[1]);
        (void)_ffreegsound((_vg_res)->batdemon_hurt_sounds[2]);
        (void)_ffreegsound((_vg_res)->batdemon_attack_sounds[0]);
        (void)_ffreegsound((_vg_res)->batdemon_attack_sounds[1]);
        (_vg_res)->batdemon_mesh = 0;
    }
    if ((_vg_res)->vlad_mesh != 0) {
        _ffreeentity((_vg_res)->vlad_mesh);
        (void)_ffreegsound((_vg_res)->vlad_idle_sounds[0]);
        (void)_ffreegsound((_vg_res)->vlad_idle_sounds[0]);
        (void)_ffreegsound((_vg_res)->vlad_die_sound);
        (void)_ffreegsound((_vg_res)->vlad_hurt_sounds[0]);
        (void)_ffreegsound((_vg_res)->vlad_hurt_sounds[1]);
        (void)_ffreegsound((_vg_res)->vlad_hurt_sounds[2]);
        (void)_ffreegsound((_vg_res)->vlad_fire_sounds[0]);
        (void)_ffreegsound((_vg_res)->vlad_fire_sounds[1]);
        (_vg_res)->vlad_mesh = 0;
    }
    if ((_vg_res)->fireball_mesh != 0) {
        _ffreeentity((_vg_res)->fireball_mesh);
        (void)_ffreegsound((_vg_res)->fireball_hit_sound);
        (void)_ffreegsound((_vg_res)->fireball_shot_sound);
        (_vg_res)->fireball_mesh = 0;
    }
    if ((_vg_res)->smoke_sprite != 0) {
        _ffreeentity((_vg_res)->smoke_sprite);
        (_vg_res)->smoke_sprite = 0;
    }
    if ((_vg_res)->fire_sprite != 0) {
        _ffreeentity((_vg_res)->fire_sprite);
        (_vg_res)->fire_sprite = 0;
    }
    if ((_vg_res)->homing_bat_texture != 0) {
        _ffreetexture((_vg_res)->homing_bat_texture);
        (_vg_res)->homing_bat_texture = 0;
    }
    return;
}

/* _fgetspitplantmesh @ 0x0653b0 (1152 B) */
int32_t _fgetspitplantmesh(void) {
    if ((_vg_res)->spitplant_mesh == 0) {
        (_vg_res)->spitplant_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\spitplant.b3d"), 0);
        (void)_fextractanimseq((_vg_res)->spitplant_mesh, 1, 131, 0);
        (void)_fextractanimseq((_vg_res)->spitplant_mesh, 132, 174, 0);
        _fentitytype((_vg_res)->spitplant_mesh, 3, 0);
        _fentityradius((_vg_res)->spitplant_mesh, 0.5f);
        _fhideentity((_vg_res)->spitplant_mesh);
        (_vg_res)->spitslime_mesh = _floadmesh(__bbStrConst("gfx\\avatars\\spitslime.b3d"), 0);
        _fentityalpha((_vg_res)->spitslime_mesh, 0.80000001f);
        _fentitytype((_vg_res)->spitslime_mesh, 6, 0);
        _fhideentity((_vg_res)->spitslime_mesh);
        _fentityradius((_vg_res)->spitslime_mesh, 0.40000001f);
        (_vg_res)->spitslime_sprite = _floadsprite(__bbStrConst("gfx\\avatars\\spitslimesprite.png"), 11, 0);
        _fspriteviewmode((_vg_res)->spitslime_sprite, 4);
        _fentityfx((_vg_res)->spitslime_sprite, 1);
        _fhideentity((_vg_res)->spitslime_sprite);
        (_vg_res)->spitplant_shot_sounds[0] = _floadgsound(__bbStrConst("sfx\\spitplant\\shot_1.wav"), 1, 1);
        (_vg_res)->spitplant_shot_sounds[1] = _floadgsound(__bbStrConst("sfx\\spitplant\\shot_2.wav"), 1, 1);
        (_vg_res)->spitplant_fire_sounds[0] = _floadgsound(__bbStrConst("sfx\\spitplant\\fire_1.wav"), 1, 1);
        (_vg_res)->spitplant_fire_sounds[1] = _floadgsound(__bbStrConst("sfx\\spitplant\\fire_2.wav"), 1, 1);
        (_vg_res)->spitplant_laugh_sound = _floadgsound(__bbStrConst("sfx\\spitplant\\laugh.wav"), 1, 1);
    }
    return (_vg_res)->spitplant_mesh;
}

/* _fgetmagictreemesh @ 0x065830 (432 B) */
int32_t _fgetmagictreemesh(void) {
    if ((_vg_res)->magic_tree_mesh == 0) {
        (_vg_res)->magic_tree_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\magic_tree.b3d"), 0);
        (void)_fextractanimseq((_vg_res)->magic_tree_mesh, 1, 1, 0);
        (void)_fextractanimseq((_vg_res)->magic_tree_mesh, 12, 72, 0);
        _fentitytype((_vg_res)->magic_tree_mesh, 3, 0);
        _fentityradius((_vg_res)->magic_tree_mesh, 0.5f);
        _fhideentity((_vg_res)->magic_tree_mesh);
        (_vg_res)->magic_tree_hit_sound = _floadgsound(__bbStrConst("sfx\\magictree\\hit.wav"), 1, 1);
    }
    return (_vg_res)->magic_tree_mesh;
}

/* _fgetfallingrockmesh @ 0x0659e0 (480 B) */
int32_t _fgetfallingrockmesh(void) {
    if ((_vg_res)->falling_rock_mesh == 0) {
        (_vg_res)->falling_rock_mesh = _floadmesh(__bbStrConst("gfx\\fallingrock.b3d"), 0);
        _fentitytype((_vg_res)->falling_rock_mesh, 6, 0);
        _fentityradius((_vg_res)->falling_rock_mesh, 0.80000001f);
        _fhideentity((_vg_res)->falling_rock_mesh);
        (_vg_res)->rock_fragment_sprite = _floadsprite(__bbStrConst("gfx\\rockfragment.png"), 11, 0);
        _fspriteviewmode((_vg_res)->rock_fragment_sprite, 1);
        _fhideentity((_vg_res)->rock_fragment_sprite);
        (_vg_res)->falling_rock_hit_sound = _floadgsound(__bbStrConst("sfx\\mine\\fallingrock_hit.wav"), 1, 1);
    }
    return (_vg_res)->falling_rock_mesh;
}

/* _fgetghostmesh @ 0x065bc0 (944 B) */
int32_t _fgetghostmesh(void) {
    if ((_vg_res)->ghost_mesh == 0) {
        (_vg_res)->ghost_spawn_sound = _floadgsound(__bbStrConst("sfx\\ghost\\spawn.wav"), 1, 1);
        (_vg_res)->ghost_die_sound = _floadgsound(__bbStrConst("sfx\\ghost\\die.wav"), 1, 1);
        (_vg_res)->ghost_hurt_sound = _floadgsound(__bbStrConst("sfx\\ghost\\hurt.wav"), 1, 1);
        (_vg_res)->ghost_attack_sound = _floadgsound(__bbStrConst("sfx\\ghost\\attack.wav"), 1, 1);
    }
    (_vg_res)->ghost_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\ghost.b3d"), 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 1, 80, 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 81, 121, 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 122, 150, 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 151, 194, 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 195, 250, 0);
    (void)_fextractanimseq((_vg_res)->ghost_mesh, 251, 297, 0);
    _fentitytype((_vg_res)->ghost_mesh, 9, 0);
    _fentityradius((_vg_res)->ghost_mesh, 0.62f);
    _fentitypickmode((_vg_res)->ghost_mesh, 1, 0);
    _fentityblend((_vg_res)->ghost_mesh, 3);
    _fhideentity((_vg_res)->ghost_mesh);
    return (_vg_res)->ghost_mesh;
}

/* _fgetzombiemesh @ 0x065f70 (976 B) */
int32_t _fgetzombiemesh(void) {
    if ((_vg_res)->zombie_mesh == 0) {
        (_vg_res)->zombie_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\zombie.b3d"), 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 1, 200, 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 201, 241, 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 242, 257, 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 258, 314, 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 315, 358, 0);
        (void)_fextractanimseq((_vg_res)->zombie_mesh, 359, 395, 0);
        _fentitytype((_vg_res)->zombie_mesh, 3, 0);
        _fentityradius((_vg_res)->zombie_mesh, 0.62f);
        _fentitybox((_vg_res)->zombie_mesh, -0.166667f, -0.57999998f, -0.2f, 0.313333f, 0.86333299f, 0.33000001f);
        _fentitypickmode((_vg_res)->zombie_mesh, 1, 0);
        _fhideentity((_vg_res)->zombie_mesh);
        (_vg_res)->zombie_spawn_sound = _floadgsound(__bbStrConst("sfx\\zombie\\spawn.wav"), 1, 1);
        (_vg_res)->zombie_die_sound = _floadgsound(__bbStrConst("sfx\\zombie\\die.wav"), 1, 1);
        (_vg_res)->zombie_hurt_sound = _floadgsound(__bbStrConst("sfx\\zombie\\hurt.wav"), 1, 1);
        (_vg_res)->zombie_attack_sound = _floadgsound(__bbStrConst("sfx\\zombie\\attack.wav"), 1, 1);
    }
    return (_vg_res)->zombie_mesh;
}

/* _fgetbatdemonmesh @ 0x066340 (1216 B) */
int32_t _fgetbatdemonmesh(void) {
    if ((_vg_res)->batdemon_mesh == 0) {
        (_vg_res)->batdemon_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\batmonster.b3d"), 0);
        (void)_fextractanimseq((_vg_res)->batdemon_mesh, 1, 48, 0);
        (void)_fextractanimseq((_vg_res)->batdemon_mesh, 49, 97, 0);
        (void)_fextractanimseq((_vg_res)->batdemon_mesh, 98, 110, 0);
        (void)_fextractanimseq((_vg_res)->batdemon_mesh, 111, 135, 0);
        (void)_fextractanimseq((_vg_res)->batdemon_mesh, 136, 245, 0);
        _fentitytype((_vg_res)->batdemon_mesh, 3, 0);
        _fentityradius((_vg_res)->batdemon_mesh, 1.2f);
        _fentitypickmode((_vg_res)->batdemon_mesh, 1, 0);
        _fhideentity((_vg_res)->batdemon_mesh);
        (_vg_res)->batdemon_idle_sounds[0] = _floadgsound(__bbStrConst("sfx\\batdemon\\attack_1.wav"), 1, 1);
        (_vg_res)->batdemon_idle_sounds[1] = _floadgsound(__bbStrConst("sfx\\batdemon\\attack_2.wav"), 1, 1);
        (_vg_res)->batdemon_die_sound = _floadgsound(__bbStrConst("sfx\\batdemon\\die.wav"), 1, 1);
        (_vg_res)->batdemon_hurt_sounds[0] = _floadgsound(__bbStrConst("sfx\\batdemon\\hurt_1.wav"), 1, 1);
        (_vg_res)->batdemon_hurt_sounds[1] = _floadgsound(__bbStrConst("sfx\\batdemon\\hurt_2.wav"), 1, 1);
        (_vg_res)->batdemon_hurt_sounds[2] = _floadgsound(__bbStrConst("sfx\\batdemon\\hurt_3.wav"), 1, 1);
        (_vg_res)->batdemon_attack_sounds[0] = _floadgsound(__bbStrConst("sfx\\batdemon\\attack_1.wav"), 1, 1);
        (_vg_res)->batdemon_attack_sounds[1] = _floadgsound(__bbStrConst("sfx\\batdemon\\attack_2.wav"), 1, 1);
    }
    return (_vg_res)->batdemon_mesh;
}

/* _fgetvladmesh @ 0x066800 (1216 B) */
int32_t _fgetvladmesh(void) {
    if ((_vg_res)->vlad_mesh == 0) {
        (_vg_res)->vlad_mesh = _floadanimmesh(__bbStrConst("gfx\\avatars\\vlad.b3d"), 0);
        (void)_fextractanimseq((_vg_res)->vlad_mesh, 1, 100, 0);
        (void)_fextractanimseq((_vg_res)->vlad_mesh, 101, 200, 0);
        (void)_fextractanimseq((_vg_res)->vlad_mesh, 210, 240, 0);
        (void)_fextractanimseq((_vg_res)->vlad_mesh, 241, 254, 0);
        (void)_fextractanimseq((_vg_res)->vlad_mesh, 255, 300, 0);
        _fentitytype((_vg_res)->vlad_mesh, 3, 0);
        _fentityradius((_vg_res)->vlad_mesh, 1.2f);
        _fentitypickmode((_vg_res)->vlad_mesh, 1, 0);
        _fhideentity((_vg_res)->vlad_mesh);
        (_vg_res)->vlad_idle_sounds[0] = _floadgsound(__bbStrConst("sfx\\vlad\\idle_1.wav"), 1, 1);
        (_vg_res)->vlad_idle_sounds[1] = _floadgsound(__bbStrConst("sfx\\vlad\\idle_2.wav"), 1, 1);
        (_vg_res)->vlad_die_sound = _floadgsound(__bbStrConst("sfx\\vlad\\die.wav"), 1, 1);
        (_vg_res)->vlad_hurt_sounds[0] = _floadgsound(__bbStrConst("sfx\\vlad\\hurt_1.wav"), 1, 1);
        (_vg_res)->vlad_hurt_sounds[1] = _floadgsound(__bbStrConst("sfx\\vlad\\hurt_2.wav"), 1, 1);
        (_vg_res)->vlad_hurt_sounds[2] = _floadgsound(__bbStrConst("sfx\\vlad\\hurt_3.wav"), 1, 1);
        (_vg_res)->vlad_fire_sounds[0] = _floadgsound(__bbStrConst("sfx\\vlad\\fire_1.wav"), 1, 1);
        (_vg_res)->vlad_fire_sounds[1] = _floadgsound(__bbStrConst("sfx\\vlad\\fire_2.wav"), 1, 1);
    }
    return (_vg_res)->vlad_mesh;
}

/* _fgetfireballmesh @ 0x066cc0 (656 B) */
int32_t _fgetfireballmesh(void) {
    int32_t fireball_tex = 0;
    (void)fireball_tex;
    if ((_vg_res)->fireball_mesh == 0) {
        (_vg_res)->fireball_mesh = _fcreatesphere(4, 0);
        fireball_tex = _floadtexture(__bbStrConst("gfx\\fireball.jpg"), 9);
        _fentitytexture((_vg_res)->fireball_mesh, fireball_tex, 0, 0);
        _fscalemesh((_vg_res)->fireball_mesh, 0.2f, 0.2f, 0.2f);
        _fentityfx((_vg_res)->fireball_mesh, 1);
        _fentityradius((_vg_res)->fireball_mesh, 0.2f);
        _fentityalpha((_vg_res)->fireball_mesh, 0.1f);
        _fentityblend((_vg_res)->fireball_mesh, 2);
        _fhideentity((_vg_res)->fireball_mesh);
        _fentitytype((_vg_res)->fireball_mesh, 6, 0);
        _ffreetexture(fireball_tex);
        (_vg_res)->fireball_hit_sound = _floadgsound(__bbStrConst("sfx\\shared\\fireballhit.wav"), 1, 1);
        (_vg_res)->fireball_shot_sound = _floadgsound(__bbStrConst("sfx\\shared\\fireballshot.wav"), 1, 1);
    }
    return (_vg_res)->fireball_mesh;
}

/* _fgetfiresprite1 @ 0x066f50 (192 B) */
int32_t _fgetfiresprite1(void) {
    if ((_vg_res)->fire_sprite == 0) {
        (_vg_res)->fire_sprite = _floadsprite(__bbStrConst("gfx\\fire.png"), 11, 0);
        _fhideentity((_vg_res)->fire_sprite);
    }
    return (_vg_res)->fire_sprite;
}

/* _fgetsmokesprite @ 0x067010 (192 B) */
int32_t _fgetsmokesprite(void) {
    if ((_vg_res)->smoke_sprite == 0) {
        (_vg_res)->smoke_sprite = _floadsprite(__bbStrConst("gfx\\smoke.png"), 11, 0);
        _fhideentity((_vg_res)->smoke_sprite);
    }
    return (_vg_res)->smoke_sprite;
}

/* _fgethomingbattexture @ 0x0670d0 (176 B) */
int32_t _fgethomingbattexture(void) {
    if ((_vg_res)->homing_bat_texture == 0) {
        (_vg_res)->homing_bat_texture = _floadanimtexture(__bbStrConst("gfx\\bat_fly.png"), 269, 64, 64, 0, 4);
    }
    return (_vg_res)->homing_bat_texture;
}

/* _fgetglasspiecesprite @ 0x067180 (304 B) */
int32_t _fgetglasspiecesprite(void) {
    if ((_vg_res)->glass_piece_sprite == 0) {
        (_vg_res)->glass_piece_sprite = _floadsprite(__bbStrConst("gfx\\glasspiece.png"), 11, 0);
        _fentityfx((_vg_res)->glass_piece_sprite, 17);
        _fhideentity((_vg_res)->glass_piece_sprite);
        (_vg_res)->glass_break_sound = _floadgsound(__bbStrConst("sfx\\bighall\\glassbreak.wav"), 1, 1);
    }
    return (_vg_res)->glass_piece_sprite;
}

/* _fspawneffectent @ 0x0672b0 (192 B) */
int32_t _fspawneffectent(int32_t entity) {
    (void)entity;
    (void)_fspawneffect(_fentityx(entity, 1), _fentityy(entity, 1), _fentityz(entity, 1));
    return 0;
}

/* _fspawneffect @ 0x067370 (784 B) */
int32_t _fspawneffect(float x, float y, float z) {
    (void)x;
    (void)y;
    (void)z;
    int32_t _ret = 0;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(0, 0)));
    _fpositionentity((emitter)->parent, x, y, z, 0);
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 1.2f, 1.4f, 0.5f, 0.80000001f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 10.0f);
    (void)_fparticledeflifes(particle_def, 1.0f, 1.2f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.30000001f);
    (void)_femittersetrate(emitter, 40.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.2f, 1.0f, 0.2f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.30000001f, 0.1f, 0.30000001f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 3.5f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    (void)_femitterplay(emitter, 0.5f, 0);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}
