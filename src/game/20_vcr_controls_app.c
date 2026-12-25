/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 20_vcr_controls_app (functions 621..638) */
#include "vog_funcs.h"

/* _fvcrplaying @ 0x067680 (64 B) */
int32_t _fvcrplaying(void) {
    return (_vg_vcr)->state == 2;
}

/* _fvcr_record @ 0x0676c0 (864 B) */
int32_t _fvcr_record(BBStr * file_path, int32_t level, int32_t game_time_ms, int32_t flags) {
    (void)file_path;
    (void)level;
    (void)game_time_ms;
    (void)flags;
    int32_t _ret = 0;
    if ((_vg_vcr)->state == 0) {
        (_vg_vcr)->file = _fwritefile(__bbStrLoad(&file_path));
        if ((_vg_vcr)->file != 0) {
            (_vg_vcr)->state = 1;
            (_vg_vcr)->flags = flags;
            _fwritebyte((_vg_vcr)->file, _fasc(__bbStrConst("V")));
            _fwritebyte((_vg_vcr)->file, _fasc(__bbStrConst("M")));
            _fwritebyte((_vg_vcr)->file, _fasc(__bbStrConst("N")));
            _fwritebyte((_vg_vcr)->file, _fasc(__bbStrConst("D")));
            _fwriteint((_vg_vcr)->file, 3);
            _fwriteint((_vg_vcr)->file, (_vg_vcr)->flags);
            _fwriteint((_vg_vcr)->file, _vg_iscrwidth);
            _fwriteint((_vg_vcr)->file, _vg_iscrheight);
            _fwritebyte((_vg_vcr)->file, level);
            _fwriteint((_vg_vcr)->file, game_time_ms);
            _fwriteint((_vg_vcr)->file, (_vg_game)->rng_seed);
            _ret = 1;
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(file_path);
    return _ret;
}

/* _fvcr_play @ 0x067a20 (1376 B) */
int32_t _fvcr_play(BBStr * file_path) {
    (void)file_path;
    int32_t _ret = 0;
    BBStr * magic = NULL;
    (void)magic;
    int32_t version = 0;
    (void)version;
    int32_t scr_width = 0;
    (void)scr_width;
    int32_t scr_height = 0;
    (void)scr_height;
    int32_t level = 0;
    (void)level;
    int32_t game_time_ms = 0;
    (void)game_time_ms;
    int32_t rng_seed = 0;
    (void)rng_seed;
    if ((_vg_vcr)->state == 0) {
        (_vg_vcr)->file = _freadfile(__bbStrLoad(&file_path));
        if ((_vg_vcr)->file != 0) {
            __bbStrStore(&magic, __bbStrConst(""));
            __bbStrStore(&magic, __bbStrConcat(__bbStrLoad(&magic), _fchr(_freadbyte((_vg_vcr)->file))));
            __bbStrStore(&magic, __bbStrConcat(__bbStrLoad(&magic), _fchr(_freadbyte((_vg_vcr)->file))));
            __bbStrStore(&magic, __bbStrConcat(__bbStrLoad(&magic), _fchr(_freadbyte((_vg_vcr)->file))));
            __bbStrStore(&magic, __bbStrConcat(__bbStrLoad(&magic), _fchr(_freadbyte((_vg_vcr)->file))));
            version = _freadint((_vg_vcr)->file);
            if (((__bbStrCompare(__bbStrLoad(&magic), __bbStrConst("VMND")) != 0) | (version != 3)) != 0) {
                _fclosefile((_vg_vcr)->file);
                _ret = 0;
                goto L_leave;
            }
            (_vg_vcr)->state = 2;
            (_vg_vcr)->flags = _freadint((_vg_vcr)->file);
            scr_width = _freadint((_vg_vcr)->file);
            scr_height = _freadint((_vg_vcr)->file);
            level = _freadbyte((_vg_vcr)->file);
            game_time_ms = _freadint((_vg_vcr)->file);
            rng_seed = _freadint((_vg_vcr)->file);
            (void)_freadpreferences();
            _vg_iscrwidth = scr_width;
            _vg_iscrheight = scr_height;
            (void)_fapplypreferences();
            _fcreategame(level, game_time_ms, rng_seed);
            _ret = 1;
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(file_path);
    __bbStrRelease(magic);
    return _ret;
}

/* _fvcr_startframe @ 0x067f80 (4400 B) */
int32_t _fvcr_startframe(void) {
    int32_t _ret = 0;
    int32_t cheat_matched = 0;
    (void)cheat_matched;
    BBStr * cheat_code = NULL;
    (void)cheat_code;
    int32_t avatar_idx = 0;
    (void)avatar_idx;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    if ((_vg_vcr)->state == 2) {
        if (_feof((_vg_vcr)->file) == 0) {
            _floadcontrols((_vg_vcr)->file, ((_vg_vcr)->flags & 1));
        } else {
            _fvcr_stop();
            _ret = 0;
            goto L_leave;
        }
    } else {
        (void)_fgrabcontrols();
    }
    if ((_vg_controls)->key_char != 0) {
        __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConcat(__bbStrLoad(&(_vg_controls)->cheat_buffer), _flower(_fchr((_vg_controls)->key_char))));
        cheat_matched = 0;
        if (_finstr(__bbStrConst("\\soumuitotanga"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
            cheat_matched = 1;
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\mulhersuperpoderosa"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\aimeucalo"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\ajudapapainoel"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\pipocosnaomeafetam"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\querotomarpipocos"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched == 0) {
            if (_finstr(__bbStrConst("\\jesusmeacuda"), __bbStrLoad(&(_vg_controls)->cheat_buffer), 1) != 0) {
                cheat_matched = 1;
            }
        }
        if (cheat_matched != 0) {
            __bbStrStore(&cheat_code, __bbStrLoad(&(_vg_controls)->cheat_buffer));
            if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\soumuitotanga")) == 0) {
                if ((_vg_game)->current_level != 10) {
                    (void)_fgamequeuelevelchange(((_vg_game)->current_level + 1), 1);
                    __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
                }
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\mulhersuperpoderosa")) == 0) {
                (((_vg_game)->local_player)->avatars[1])->mana = 100.0f;
                (void)_fspawneffectent((((_vg_game)->local_player)->avatars[1])->entity);
                (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (((_vg_game)->local_player)->avatars[1])->entity, 0.0f, 1.0f, 0.0f, 0);
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\aimeucalo")) == 0) {
                for (avatar_idx = 0; avatar_idx <= 2; avatar_idx = avatar_idx + 1) {
                    __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[avatar_idx]));
                    if ((cur_avatar)->selected != 0) {
                        (((_vg_game)->local_player)->avatars[avatar_idx])->health = 100.0f;
                        (void)_fspawneffectent((((_vg_game)->local_player)->avatars[avatar_idx])->entity);
                        (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (((_vg_game)->local_player)->avatars[avatar_idx])->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\ajudapapainoel")) == 0) {
                for (avatar_idx = 0; avatar_idx <= 2; avatar_idx = avatar_idx + 1) {
                    __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[avatar_idx]));
                    if ((cur_avatar)->selected != 0) {
                        if ((cur_avatar)->avatar_class == 1) {
                            (void)_favatarpetrugetcrossbow(cur_avatar);
                        }
                        if ((cur_avatar)->avatar_class == 3) {
                            (void)_favatarteodorgetshield(cur_avatar);
                        }
                        (void)_ffunc_item_pick(cur_avatar, 3);
                        (void)_ffunc_item_pick(cur_avatar, 4);
                        (void)_ffunc_item_pick(cur_avatar, 5);
                        (void)_ffunc_item_pick(cur_avatar, 6);
                        (void)_fspawneffectent((((_vg_game)->local_player)->avatars[avatar_idx])->entity);
                        (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (((_vg_game)->local_player)->avatars[avatar_idx])->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\pipocosnaomeafetam")) == 0) {
                for (avatar_idx = 0; avatar_idx <= 2; avatar_idx = avatar_idx + 1) {
                    __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[avatar_idx]));
                    if ((cur_avatar)->selected != 0) {
                        (cur_avatar)->invulnerable = 1;
                        (void)_fspawneffectent((((_vg_game)->local_player)->avatars[avatar_idx])->entity);
                        (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (((_vg_game)->local_player)->avatars[avatar_idx])->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\querotomarpipocos")) == 0) {
                for (avatar_idx = 0; avatar_idx <= 2; avatar_idx = avatar_idx + 1) {
                    __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[avatar_idx]));
                    if ((cur_avatar)->selected != 0) {
                        (cur_avatar)->invulnerable = 0;
                        (void)_fspawneffectent((((_vg_game)->local_player)->avatars[avatar_idx])->entity);
                        (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (((_vg_game)->local_player)->avatars[avatar_idx])->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            } else if (__bbStrCompare(__bbStrLoad(&cheat_code), __bbStrConst("\\jesusmeacuda")) == 0) {
                if (_fmenu_showeastermovie() != 0) {
                    (void)_fresumegame();
                } else {
                    (void)_fendgame();
                }
                __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
            }
        } else {
            __bbStrStore(&(_vg_controls)->cheat_buffer, __bbStrConst(""));
        }
    }
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(cheat_code);
    __bbObjRelease((BBObj *)cur_avatar);
    return _ret;
}

/* _fvcr_endframe @ 0x0690b0 (128 B) */
int32_t _fvcr_endframe(void) {
    if ((_vg_vcr)->state == 1) {
        _fsavecontrols((_vg_vcr)->file, ((_vg_vcr)->flags & 1));
    }
    return 0;
}

/* _fvcr_stop @ 0x069130 (128 B) */
void _fvcr_stop(void) {
    if ((_vg_vcr)->state != 0) {
        _fclosefile((_vg_vcr)->file);
        (_vg_vcr)->file = 0;
        (_vg_vcr)->state = 0;
    }
    return;
}

/* _fgrabcontrols @ 0x0691b0 (1968 B) */
int32_t _fgrabcontrols(void) {
    float cam_yaw = 0.0f;
    (void)cam_yaw;
    float cam_pitch = 0.0f;
    (void)cam_pitch;
    int32_t mouse_x = 0;
    (void)mouse_x;
    int32_t mouse_y = 0;
    (void)mouse_y;
    int32_t key_up = 0;
    (void)key_up;
    int32_t key_down = 0;
    (void)key_down;
    int32_t key_left = 0;
    (void)key_left;
    int32_t key_right = 0;
    (void)key_right;
    int32_t t_16;
    int32_t t_18;
    int32_t t_20;
    (_vg_controls)->mouse_x = _fmousex();
    (_vg_controls)->mouse_y = _fmousey();
    (_vg_controls)->mouse_left_hit = _fmousehit(1);
    (_vg_controls)->mouse_right_hit = _fmousehit(2);
    if (_fkeyhit(58) != 0) {
        (_vg_controls)->always_run = (_vg_controls)->always_run == 0;
    }
    if ((_vg_controls)->always_run != 0) {
        if ((_fkeydown(42) | _fkeydown(54)) != 0) {
            (_vg_controls)->walk_mode = 2;
        } else if ((_fkeydown(29) | _fkeydown(157)) != 0) {
            (_vg_controls)->walk_mode = 1;
        } else {
            (_vg_controls)->walk_mode = 3;
        }
    } else if ((_fkeydown(42) | _fkeydown(54)) != 0) {
        (_vg_controls)->walk_mode = 3;
    } else if ((_fkeydown(29) | _fkeydown(157)) != 0) {
        (_vg_controls)->walk_mode = 1;
    } else {
        (_vg_controls)->walk_mode = 2;
    }
    (_vg_controls)->jump = _fkeyhit(57);
    (_vg_controls)->select_next_avatar = _fkeyhit(15);
    t_16 = _fkeyhit(2);
    (void)t_16;
    (_vg_controls)->select_avatar_1 = t_16 | _fkeyhit(211);
    t_18 = _fkeyhit(3);
    (void)t_18;
    (_vg_controls)->select_avatar_2 = t_18 | _fkeyhit(207);
    t_20 = _fkeyhit(4);
    (void)t_20;
    (_vg_controls)->select_avatar_3 = t_20 | _fkeyhit(209);
    (_vg_controls)->multi_select = _fkeydown(42) | _fkeydown(54);
    cam_yaw = 0.0f;
    cam_pitch = 0.0f;
    mouse_x = (_vg_controls)->mouse_x;
    mouse_y = (_vg_controls)->mouse_y;
    if (((float)(_vg_iscrwidth) - 30.0f) < (float)(mouse_x)) {
        cam_yaw = (-((((float)(mouse_x) - ((float)(_vg_iscrwidth) - 30.0f)) / 30.0f))) * 150.0f;
    }
    if ((float)(mouse_x) < 30.0f) {
        cam_yaw = ((30.0f - (float)(mouse_x)) / 30.0f) * 150.0f;
    }
    if (((float)(_vg_iscrheight) - 30.0f) < (float)(mouse_y)) {
        cam_pitch = (((float)(mouse_y) - ((float)(_vg_iscrheight) - 30.0f)) / 30.0f) * 150.0f;
    }
    if ((float)(mouse_y) < 30.0f) {
        cam_pitch = (-(((30.0f - (float)(mouse_y)) / 30.0f))) * 150.0f;
    }
    key_up = _fkeydown(200);
    key_down = _fkeydown(208);
    key_left = _fkeydown(203);
    key_right = _fkeydown(205);
    cam_yaw = ((float)((key_left - key_right)) * 150.0f) + cam_yaw;
    cam_pitch = ((float)((key_up - key_down)) * 150.0f) + cam_pitch;
    (_vg_controls)->cam_yaw = cam_yaw;
    (_vg_controls)->cam_pitch = cam_pitch;
    (_vg_controls)->cam_zoom_in = _fkeydown(30);
    (_vg_controls)->cam_zoom_out = _fkeydown(44);
    (_vg_controls)->cam_height_up = _fkeydown(31);
    (_vg_controls)->cam_height_down = _fkeydown(45);
    (_vg_controls)->key_char = _fgetkey();
    return 0;
}

/* _floadcontrols @ 0x069960 (800 B) */
void _floadcontrols(int32_t file_handle, int32_t enabled) {
    (void)file_handle;
    (void)enabled;
    int32_t packed_bits = 0;
    (void)packed_bits;
    int32_t bit_pos = 0;
    (void)bit_pos;
    if (enabled != 0) {
        (_vg_controls)->mouse_x = _freadint(file_handle);
        (_vg_controls)->mouse_y = _freadint(file_handle);
        packed_bits = _freadint(file_handle);
        bit_pos = 0;
        (_vg_controls)->mouse_left_hit = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->mouse_right_hit = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->walk_mode = (int32_t)((uint32_t)((packed_bits & (int32_t)((uint32_t)(3) << ((bit_pos) & 31)))) >> ((bit_pos) & 31));
        bit_pos = bit_pos + 2;
        (_vg_controls)->jump = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->select_next_avatar = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->select_avatar_1 = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->select_avatar_2 = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->select_avatar_3 = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->multi_select = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->cam_zoom_in = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->cam_zoom_out = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->cam_height_up = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->cam_height_down = packed_bits & (int32_t)((uint32_t)(1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        (_vg_controls)->key_char = _freadbyte(file_handle);
        (_vg_controls)->cam_yaw = _freadfloat(file_handle);
        (_vg_controls)->cam_pitch = _freadfloat(file_handle);
    }
    return;
}

/* _fsavecontrols @ 0x069c80 (736 B) */
void _fsavecontrols(int32_t file_handle, int32_t enabled) {
    (void)file_handle;
    (void)enabled;
    int32_t bit_pos = 0;
    (void)bit_pos;
    int32_t packed_bits = 0;
    (void)packed_bits;
    if (enabled != 0) {
        _fwriteint(file_handle, (_vg_controls)->mouse_x);
        _fwriteint(file_handle, (_vg_controls)->mouse_y);
        bit_pos = 0;
        packed_bits = 0;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->mouse_left_hit) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->mouse_right_hit) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->walk_mode) << ((bit_pos) & 31));
        bit_pos = bit_pos + 2;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->jump) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->select_next_avatar) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->select_avatar_1) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->select_avatar_2) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->select_avatar_3) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->multi_select) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->cam_zoom_in) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->cam_zoom_out) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->cam_height_up) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        packed_bits = packed_bits | (int32_t)((uint32_t)((_vg_controls)->cam_height_down) << ((bit_pos) & 31));
        bit_pos = bit_pos + 1;
        _fwriteint(file_handle, packed_bits);
        _fwritebyte(file_handle, (_vg_controls)->key_char);
        _fwritefloat(file_handle, (_vg_controls)->cam_yaw);
        _fwritefloat(file_handle, (_vg_controls)->cam_pitch);
    }
    return;
}

/* _freadpreferences @ 0x069f60 (3296 B) */
int32_t _freadpreferences(void) {
    int32_t _ret = 0;
    BBStr * ini_value = NULL;
    (void)ini_value;
    __bbStrStore(&ini_value, _freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mode"), __bbStrConst("640x480x16")));
    (void)_fparsestring(__bbStrLoad(&ini_value), __bbStrConst("x"));
    if (_fgetparsedstringcount() == 3) {
        _vg_iscrwidth = bb_f2i(_fval(_fgetparsedstring(0)));
        _vg_iscrheight = bb_f2i(_fval(_fgetparsedstring(1)));
        _vg_iscrdepth = bb_f2i(_fval(_fgetparsedstring(2)));
    } else {
        _vg_iscrwidth = 640;
        _vg_iscrheight = 480;
        _vg_iscrdepth = 16;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Windowed"), __bbStrConst("False"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_iscrmode = 2;
    } else {
        _vg_iscrmode = 0;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Info"), __bbStrConst("False"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_bscrinfo = 1;
    } else {
        _vg_bscrinfo = 0;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Wireframe"), __bbStrConst("False"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_bwire = 1;
    } else {
        _vg_bwire = 0;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("WBuffer"), __bbStrConst("True"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_bwbuffer = 1;
    } else {
        _vg_bwbuffer = 0;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("HWMultiTex"), __bbStrConst("True"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_bhwmultitex = 1;
    } else {
        _vg_bhwmultitex = 0;
    }
    __bbStrStore(&ini_value, _fupper(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Dither"), __bbStrConst("True"))));
    if (__bbStrCompare(__bbStrLoad(&ini_value), __bbStrConst("TRUE")) == 0) {
        _vg_bdither = 1;
    } else {
        _vg_bdither = 0;
    }
    __bbStrStore(&_vg_playername, _fleft(_ftrim(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Network"), __bbStrConst("Nick"), __bbStrConst("Tanga"))), 30));
    _vg_voiceon = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Voice"), __bbStrConst("1")));
    _vg_musicon = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Music"), __bbStrConst("1")));
    _vg_sfxon = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Effects"), __bbStrConst("1")));
    _vg_imusicvolume = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("MusicVolume"), __bbStrConst("100")));
    _vg_isfxvolume = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("EffectsVolume"), __bbStrConst("100")));
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(ini_value);
    return _ret;
}

/* _fapplysubprefs @ 0x06ac40 (1040 B) */
int32_t _fapplysubprefs(void) {
    int32_t _ret = 0;
    struct _tgentity * world_ent = NULL;
    (void)world_ent;
    int32_t mirror_ent = 0;
    (void)mirror_ent;
    _vg_mirror = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mirror"), __bbStrConst("1")));
    _vg_detail = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("DetailMap"), __bbStrConst("1")));
    if (__bbObjCompare((BBObj *)(_vg_game), NULL) == 0) {
        _ret = 0;
        goto L_leave;
    }
    if (__bbObjCompare((BBObj *)((_vg_game)->world), NULL) != 0) {
        __bbObjStore(&world_ent, (BBObj *)(((_vg_game)->world)->entities));
        while (__bbObjCompare((BBObj *)(world_ent), NULL) != 0) {
            mirror_ent = _ffindchild((world_ent)->entity, __bbStrConst("mirror"));
            if (mirror_ent != 0) {
                if (_vg_mirror != 0) {
                    _fshowentity(mirror_ent);
                } else {
                    _fhideentity(mirror_ent);
                }
            }
            if ((((world_ent)->mesh_type == 1) & ((world_ent)->detail_texture != 0)) != 0) {
                if (_vg_detail != 0) {
                    _ftextureblend((world_ent)->detail_texture, 2);
                } else {
                    _ftextureblend((world_ent)->detail_texture, 0);
                }
                _fentitytexture((world_ent)->entity, (world_ent)->detail_texture, 0, 1);
            }
            __bbObjStore(&world_ent, (BBObj *)((world_ent)->next_entity));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)world_ent);
    return _ret;
}

/* _fapplypreferences @ 0x06b050 (448 B) */
int32_t _fapplypreferences(void) {
    _fgraphics3d(_vg_iscrwidth, _vg_iscrheight, _vg_iscrdepth, _vg_iscrmode);
    _fhidepointer();
    _floadermatrix(__bbStrConst("3ds"), -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f);
    if (_vg_voiceon != 0) {
        (void)_fgsoundgroupon(2);
    } else {
        _fgsoundgroupoff(2);
    }
    if (_vg_sfxon != 0) {
        (void)_fgsoundgroupon(1);
        _fgsoundgroupvolume(1, ((float)(_vg_isfxvolume) / 100.0f));
    } else {
        _fgsoundgroupoff(1);
    }
    if (_vg_musicon != 0) {
        _fgmusicvolume(((float)(_vg_imusicvolume) / 100.0f));
    }
    return 0;
}

/* _fcdrom_exists @ 0x06b210 (912 B) */
int32_t _fcdrom_exists(BBStr * volume_label, BBStr * check_file) {
    (void)volume_label;
    (void)check_file;
    int32_t _ret = 0;
    int32_t drive_ascii = 0;
    (void)drive_ascii;
    BBStr * drive_root = NULL;
    (void)drive_root;
    if (_fdllblitzsysinitialise() < 104) {
        (void)_fglruntimeerror(__bbStrConst("blitzsys.dll not found or incorrect version!"));
    }
    for (drive_ascii = 67; drive_ascii <= 90; drive_ascii = drive_ascii + 1) {
        __bbStrStore(&drive_root, __bbStrConcat(_fchr(drive_ascii), __bbStrConst(":\\")));
        __bbStrStore(&_vg_drive_letter, _fleft(__bbStrLoad(&drive_root), 2));
        if (__bbStrCompare(_fdllgetvolumeinfo(__bbStrLoad(&drive_root), 2, 512), __bbStrConst("0")) == 0) {
            _ret = 0;
            goto L_leave;
        }
        if (__bbStrCompare(_fdllgetvolumeinfo(__bbStrLoad(&drive_root), 1, 512), __bbStrConst("CDFS")) == 0) {
            if (__bbStrCompare(_fdllgetvolumeinfo(__bbStrLoad(&drive_root), 0, 512), __bbStrLoad(&volume_label)) != 0) {
                _ret = 0;
                goto L_leave;
            }
            if (_ffiletype(__bbStrConcat(__bbStrLoad(&drive_root), __bbStrLoad(&check_file))) == 0) {
                _ret = 0;
                goto L_leave;
            }
            _ret = 1;
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(volume_label);
    __bbStrRelease(check_file);
    __bbStrRelease(drive_root);
    return _ret;
}

/* _fiscd_inserted @ 0x06b5a0 (1152 B) */
int32_t _fiscd_inserted(void) {
    int32_t bg_img = 0;
    (void)bg_img;
    BBStr * t_7;
    if (_fcdrom_exists(__bbStrConst("VAMPIROMANIA"), __bbStrConst("vog_instalar.exe")) != 0) {
        if (_fcdrom_exists(__bbStrConst("VAMPIROMANIA"), __bbStrConst("setup.glp")) != 0) {
            if (_ffilesize(__bbStrConcat(__bbStrLoad(&_vg_drive_letter), __bbStrConst("\\setup.glp"))) == 32793648) {
                return 1;
            }
        }
    }
    bg_img = _floadimage(__bbStrConst("gfx\\menus\\common\\bg_cdrom.jpg"));
    if (bg_img == 0) {
        t_7 = __bbStrConcat(_fmsg(__bbStrConst("imagenotfound")), __bbStrConst("BG_CDROM"));
        (void)t_7;
        (void)_fglruntimeerror(t_7);
    }
    _fcolor(252, 168, 76);
    while (1) {
        if (_fkeyhit(28) != 0) {
            if (_fcdrom_exists(__bbStrConst("VAMPIROMANIA"), __bbStrConst("vog_instalar.exe")) != 0) {
                if (_fcdrom_exists(__bbStrConst("VAMPIROMANIA"), __bbStrConst("setup.glp")) != 0) {
                    if (_ffilesize(__bbStrConcat(__bbStrLoad(&_vg_drive_letter), __bbStrConst("\\setup.glp"))) == 32793648) {
                        _ffreeimage(bg_img);
                        return 1;
                    }
                }
            }
        }
        if (_fkeyhit(1) != 0) {
            _ffreeimage(bg_img);
            return 0;
        }
        _fcls();
        _fdrawimage(bg_img, ((_fgraphicswidth() - 640) >> 1), ((_fgraphicsheight() - 480) >> 1), 0);
        _ftext((((_fgraphicswidth() - 640) >> 1) + 320), (((_fgraphicsheight() - 480) >> 1) + 345), __bbStrLoad(&_vg_drive_letter), 1, 0);
        _fflip(1);
    }
    return 0;
}

/* _fshowimage @ 0x06ba20 (352 B) */
void _fshowimage(BBStr * image_path, int32_t duration_ms) {
    (void)image_path;
    (void)duration_ms;
    int32_t sfx_handle = 0;
    (void)sfx_handle;
    int32_t start_time_ms = 0;
    (void)start_time_ms;
    int32_t t_2;
    sfx_handle = _floadgsound(__bbStrConst("sfx\\shared\\beatit.wav"), 0, 1);
    t_2 = _ffrontbuffer();
    (void)t_2;
    (void)_floadbuffer(t_2, __bbStrLoad(&image_path));
    (void)_fplaygsound(sfx_handle, 0, 0.0f, 1.0f, 0.0f, 0);
    start_time_ms = _fmillisecs();
    while ((_fmillisecs() - start_time_ms) < duration_ms) {
        if (_fkeydown(1) != 0) {
            break;
        }
    }
    (void)_ffreegsound(sfx_handle);
    goto L_leave;
L_leave:;
    __bbStrRelease(image_path);
}

/* _fupdateappnotween @ 0x06bb80 (64 B) */
int32_t _fupdateappnotween(void) {
    (void)_fprocessuntweened();
    _fupdateparticlesnotween(_vg_fdeltatime);
    return 0;
}

/* _fupdateapp @ 0x06bbc0 (688 B) */
int32_t _fupdateapp(int32_t is_tween_tick) {
    (void)is_tween_tick;
    int32_t _ret = 0;
    BBStr * menu_result = NULL;
    (void)menu_result;
    BBStr * menu_action = NULL;
    (void)menu_action;
    if (_fkeyhit(88) != 0) {
        _fsavescreenshot();
    }
    if (_fkeyhit(87) != 0) {
        _vg_bscrinfo = _vg_bscrinfo == 0;
    }
    if (is_tween_tick != 0) {
        _vg_mousex = (_vg_controls)->mouse_x;
        _vg_mousey = (_vg_controls)->mouse_y;
    }
    (void)_fupdategame();
    if (_fkeyhit(1) != 0) {
        (void)_fmenu_initialize();
        (void)_fmenu_charge(__bbStrConst("ingame_options_menu"));
        __bbStrStore(&menu_result, _fmenu_show(__bbStrConst("ingame_options_menu")));
        (void)_fmenu_finalize();
        __bbStrStore(&menu_action, __bbStrLoad(&menu_result));
        if (__bbStrCompare(__bbStrLoad(&menu_action), __bbStrConst("_abandon")) == 0) {
            (void)_fendgame();
        } else if (__bbStrCompare(__bbStrLoad(&menu_action), __bbStrConst("_resume")) == 0) {
            (void)_fapplysubprefs();
            (void)_fresumegame();
        }
        _fflushkeys();
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(menu_result);
    __bbStrRelease(menu_action);
    return _ret;
}

/* _fupdatescreen @ 0x06be70 (128 B) */
int32_t _fupdatescreen(void) {
    _fgameupdatescreen();
    _fdisplaybbox();
    if (_vg_showcredits != 0) {
        _fsetfont((_vg_res)->font_bold);
        if (_fscrolltext_update() != 0) {
            _vg_showcredits = 0;
        }
    }
    return 0;
}
