/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 13_world_entities (functions 252..387) */
#include "vog_funcs.h"

/* _fworldparse @ 0x01f850 (400 B) */
void _fworldparse(struct _tglworld * world) {
    (void)world;
    struct _tgentity * ent = NULL;
    (void)ent;
    struct _tgentusr * user_data = NULL;
    (void)user_data;
    struct _tgentity * t_5;
    __bbObjStore(&ent, (BBObj *)(_fglworldgetgentities(world)));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        __bbObjStore(&user_data, (BBObj *)((ent)->user_data));
        (void)_fparseentity(ent);
        __bbObjStore(&ent, (BBObj *)(_fglworldnextgentity(ent)));
    }
    t_5 = _fglworldgetgentities(world);
    (void)t_5;
    (void)_fentityshout(t_5, __bbStrConst("worldspawn"));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ent);
    __bbObjRelease((BBObj *)user_data);
}

/* _fworlddelete @ 0x01f9e0 (320 B) */
int32_t _fworlddelete(struct _tglworld * world) {
    (void)world;
    int32_t _ret = 0;
    struct _tgentity * ent = NULL;
    (void)ent;
    struct _tgentity * next_ent = NULL;
    (void)next_ent;
    __bbObjStore(&ent, (BBObj *)(_fglworldgetgentities(world)));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        __bbObjStore(&next_ent, (BBObj *)(_fglworldnextgentity(ent)));
        (void)_fdeleteentity(ent);
        __bbObjStore(&ent, (BBObj *)(next_ent));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ent);
    __bbObjRelease((BBObj *)next_ent);
    return _ret;
}

/* _fparseentity @ 0x01fb20 (4816 B) */
int32_t _fparseentity(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _tgentusr * user_data = NULL;
    (void)user_data;
    BBStr * class_name = NULL;
    (void)class_name;
    BBStr * parent_name = NULL;
    (void)parent_name;
    struct _tgentity * parent_ent = NULL;
    (void)parent_ent;
    BBStr * sel_class = NULL;
    (void)sel_class;
    __bbObjStore(&user_data, (BBObj *)((ent)->user_data));
    if (((ent)->user_data)->parsed == 0) {
        if ((((((ent)->mesh_type == 0) | ((ent)->mesh_type == 1)) | ((ent)->mesh_type == 3)) | ((ent)->mesh_type == 2)) != 0) {
            if ((ent)->mesh_type != 2) {
                _fentitypickmode((ent)->entity, 2, 1);
            }
            _fentitytype((ent)->entity, 2, 1);
        }
        __bbStrStore(&class_name, _flower(_fgentitygetfieldvalue(ent, __bbStrConst("class"))));
        __bbStrStore(&(user_data)->target, _flower(_fgentitygetfieldvalue(ent, __bbStrConst("target"))));
        __bbStrStore(&(user_data)->target_name, _flower(_fgentitygetfieldvalue(ent, __bbStrConst("targetname"))));
        __bbStrStore(&(user_data)->kill_target, _flower(_fgentitygetfieldvalue(ent, __bbStrConst("killtarget"))));
        __bbStrStore(&parent_name, _fgentitygetfieldvalue(ent, __bbStrConst("parent")));
        if (__bbStrCompare(__bbStrLoad(&parent_name), __bbStrConst("")) != 0) {
            __bbObjStore(&parent_ent, (BBObj *)(_ffindgentity((ent)->world, __bbStrLoad(&parent_name))));
            if (__bbObjCompare((BBObj *)(parent_ent), NULL) != 0) {
                (void)_fgentitysetparent(ent, (parent_ent)->entity);
            }
        }
        __bbStrStore(&sel_class, __bbStrLoad(&class_name));
        if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("player_spawn")) == 0) {
            _fplayer_spawn_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_skyplane")) == 0) {
            _ffunc_skyplane_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("particle_emitter")) == 0) {
            _fparticle_emitter_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("trigger_touch")) == 0) {
            _ftrigger_touch_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("mana_fountain")) == 0) {
            _fmana_fountain_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_animate")) == 0) {
            _ffunc_animate_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("message")) == 0) {
            _fmessage_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_item")) == 0) {
            _ffunc_item_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_button")) == 0) {
            _ffunc_button_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_eyes")) == 0) {
            _fmonster_eyes_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_changelevel")) == 0) {
            _ffunc_changelevel_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_waterplane")) == 0) {
            _ffunc_waterplane_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_sound")) == 0) {
            _ffunc_sound_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("trigger_hurt")) == 0) {
            _ftrigger_hurt_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_spitplant")) == 0) {
            _fmonster_spitplant_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_magictree")) == 0) {
            _fmonster_magictree_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_looserocks")) == 0) {
            _ffunc_looserocks_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_keyfit")) == 0) {
            _ffunc_keyfit_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_ghost")) == 0) {
            _fmonster_ghost_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_zombie")) == 0) {
            _fmonster_zombie_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("trigger_count")) == 0) {
            _ftrigger_count_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_coltype")) == 0) {
            _ffunc_coltype_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_vlad")) == 0) {
            _fmonster_vlad_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("path_point")) == 0) {
            _fpath_point_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_env")) == 0) {
            _ffunc_env_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_glass")) == 0) {
            _ffunc_glass_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_portal")) == 0) {
            _ffunc_portal_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("monster_batdemon")) == 0) {
            _fmonster_batdemon_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("func_endgame")) == 0) {
            _ffunc_endgame_parse(ent);
        } else if (__bbStrCompare(__bbStrLoad(&sel_class), __bbStrConst("trigger_spawnlevel")) == 0) {
            _ftrigger_spawnlevel_parse(ent);
        }
        (user_data)->parsed = 1;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(class_name);
    __bbStrRelease(parent_name);
    __bbStrRelease(sel_class);
    __bbObjRelease((BBObj *)user_data);
    __bbObjRelease((BBObj *)parent_ent);
    return _ret;
}

/* _fdeleteentity @ 0x020df0 (1376 B) */
int32_t _fdeleteentity(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _tgentusr * user_data = NULL;
    (void)user_data;
    int32_t class_id = 0;
    (void)class_id;
    __bbObjStore(&user_data, (BBObj *)((ent)->user_data));
    class_id = (user_data)->class_id;
    switch (class_id) {
    case 1:
        _fplayer_spawn_delete(ent);
        break;
    case 2:
        _ffunc_skyplane_delete(ent);
        break;
    case 3:
        _fparticle_emitter_delete(ent);
        break;
    case 4:
        _ftrigger_touch_delete(ent);
        break;
    case 5:
        _fmana_fountain_delete(ent);
        break;
    case 6:
        _ffunc_animate_delete(ent);
        break;
    case 7:
        _fmessage_delete(ent);
        break;
    case 8:
        _ffunc_item_delete(ent);
        break;
    case 9:
        _ffunc_button_delete(ent);
        break;
    case 10:
        _fmonster_eyes_delete(ent);
        break;
    case 11:
        _ffunc_changelevel_delete(ent);
        break;
    case 12:
        _ffunc_waterplane_delete(ent);
        break;
    case 13:
        _ffunc_sound_delete(ent);
        break;
    case 14:
        _ftrigger_hurt_delete(ent);
        break;
    case 15:
        _fmonster_spitplant_delete(ent);
        break;
    case 16:
        _fmonster_magictree_delete(ent);
        break;
    case 17:
        _ffunc_looserocks_delete(ent);
        break;
    case 18:
        _ffunc_keyfit_delete(ent);
        break;
    case 19:
        _fmonster_ghost_delete(ent);
        break;
    case 20:
        _fmonster_zombie_delete(ent);
        break;
    case 21:
        _ftrigger_count_delete(ent);
        break;
    case 22:
        _ffunc_coltype_delete(ent);
        break;
    case 23:
        _fmonster_vlad_delete(ent);
        break;
    case 24:
        _fpath_point_delete(ent);
        break;
    case 25:
        _ffunc_env_delete(ent);
        break;
    case 26:
        _ffunc_glass_delete(ent);
        break;
    case 27:
        _ffunc_portal_delete(ent);
        break;
    case 28:
        _fmonster_batdemon_delete(ent);
        break;
    case 29:
        _ffunc_endgame_delete(ent);
        break;
    case 30:
        _ftrigger_spawnlevel_delete(ent);
        break;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)user_data);
    return _ret;
}

/* _fworldloop @ 0x021350 (1568 B) */
int32_t _fworldloop(struct _tglworld * world) {
    (void)world;
    int32_t _ret = 0;
    struct _tgentity * ent = NULL;
    (void)ent;
    int32_t class_id = 0;
    (void)class_id;
    (void)_fglworldupdate(world, 1);
    __bbObjStore(&ent, (BBObj *)(_fglworldgetgentities(world)));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        if (((ent)->user_data)->killed == 0) {
            class_id = ((ent)->user_data)->class_id;
            switch (class_id) {
            case 1:
                _fplayer_spawn_loop(ent);
                break;
            case 2:
                _ffunc_skyplane_loop(ent);
                break;
            case 3:
                _fparticle_emitter_loop(ent);
                break;
            case 4:
                _ftrigger_touch_loop(ent);
                break;
            case 5:
                (void)_fmana_fountain_loop(ent);
                break;
            case 6:
                _ffunc_animate_loop(ent);
                break;
            case 7:
                _fmessage_loop(ent);
                break;
            case 8:
                _ffunc_item_loop(ent);
                break;
            case 9:
                _ffunc_button_loop(ent);
                break;
            case 10:
                _fmonster_eyes_loop(ent);
                break;
            case 11:
                _ffunc_changelevel_loop(ent);
                break;
            case 12:
                _ffunc_waterplane_loop(ent);
                break;
            case 13:
                _ffunc_sound_loop(ent);
                break;
            case 14:
                _ftrigger_hurt_loop(ent);
                break;
            case 15:
                _fmonster_spitplant_loop(ent);
                break;
            case 16:
                _fmonster_magictree_loop(ent);
                break;
            case 17:
                _ffunc_looserocks_loop(ent);
                break;
            case 18:
                _ffunc_keyfit_loop(ent);
                break;
            case 19:
                _fmonster_ghost_loop(ent);
                break;
            case 20:
                _fmonster_zombie_loop(ent);
                break;
            case 21:
                _ftrigger_count_loop(ent);
                break;
            case 22:
                _ffunc_coltype_loop(ent);
                break;
            case 23:
                _fmonster_vlad_loop(ent);
                break;
            case 24:
                _fpath_point_loop(ent);
                break;
            case 25:
                _ffunc_env_loop(ent);
                break;
            case 26:
                _ffunc_glass_loop(ent);
                break;
            case 27:
                (void)_ffunc_portal_loop(ent);
                break;
            case 28:
                _fmonster_batdemon_loop(ent);
                break;
            case 29:
                _ffunc_endgame_loop(ent);
                break;
            case 30:
                _ftrigger_spawnlevel_loop(ent);
                break;
            }
        }
        __bbObjStore(&ent, (BBObj *)(_fglworldnextgentity(ent)));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ent);
    return _ret;
}

/* _factivategentity @ 0x021970 (1408 B) */
int32_t _factivategentity(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _tgentusr * user_data = NULL;
    (void)user_data;
    int32_t class_id = 0;
    (void)class_id;
    if (((ent)->user_data)->killed == 0) {
        __bbObjStore(&user_data, (BBObj *)((ent)->user_data));
        class_id = (user_data)->class_id;
        switch (class_id) {
        case 1:
            _fplayer_spawn_activate(ent);
            break;
        case 2:
            _ffunc_skyplane_activate(ent);
            break;
        case 3:
            _fparticle_emitter_activate(ent);
            break;
        case 4:
            (void)_ftrigger_touch_activate(ent);
            break;
        case 5:
            _fmana_fountain_activate(ent);
            break;
        case 6:
            _ffunc_animate_activate(ent);
            break;
        case 7:
            _fmessage_activate(ent);
            break;
        case 8:
            _ffunc_item_activate(ent);
            break;
        case 9:
            _ffunc_button_activate(ent);
            break;
        case 10:
            _fmonster_eyes_activate(ent);
            break;
        case 11:
            _ffunc_changelevel_activate(ent);
            break;
        case 12:
            _ffunc_waterplane_activate(ent);
            break;
        case 13:
            _ffunc_sound_activate(ent);
            break;
        case 14:
            _ftrigger_hurt_activate(ent);
            break;
        case 15:
            _fmonster_spitplant_activate(ent);
            break;
        case 16:
            _fmonster_magictree_activate(ent);
            break;
        case 17:
            _ffunc_looserocks_activate(ent);
            break;
        case 18:
            _ffunc_keyfit_activate(ent);
            break;
        case 19:
            _fmonster_ghost_activate(ent);
            break;
        case 20:
            _fmonster_zombie_activate(ent);
            break;
        case 21:
            _ftrigger_count_activate(ent);
            break;
        case 22:
            _ffunc_coltype_activate(ent);
            break;
        case 23:
            _fmonster_vlad_activate(ent);
            break;
        case 24:
            _fpath_point_activate(ent);
            break;
        case 25:
            _ffunc_env_activate(ent);
            break;
        case 26:
            _ffunc_glass_activate(ent);
            break;
        case 27:
            _ffunc_portal_activate(ent);
            break;
        case 28:
            _fmonster_batdemon_activate(ent);
            break;
        case 29:
            _ffunc_endgame_activate(ent);
            break;
        case 30:
            _ftrigger_spawnlevel_activate(ent);
            break;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)user_data);
    return _ret;
}

/* _fentityshout @ 0x021ef0 (672 B) */
int32_t _fentityshout(struct _tgentity * ent, BBStr * target) {
    (void)ent;
    (void)target;
    int32_t _ret = 0;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    if (__bbStrCompare(__bbStrLoad(&target), __bbStrConst("")) == 0) {
        __bbStrStore(&target, __bbStrLoad(&((ent)->user_data)->target));
    }
    if (__bbStrCompare(__bbStrLoad(&target), __bbStrConst("")) != 0) {
        __bbObjStore(&cur_ent, (BBObj *)(((ent)->world)->entities));
        while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
            if (__bbStrCompare(__bbStrLoad(&((cur_ent)->user_data)->target_name), __bbStrLoad(&target)) == 0) {
                (void)_factivategentity(cur_ent);
                (void)_fentitykilltarget(cur_ent, __bbStrConst(""));
            }
            __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(target);
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}

/* _fentitykilltarget @ 0x022190 (624 B) */
int32_t _fentitykilltarget(struct _tgentity * ent, BBStr * kill_target) {
    (void)ent;
    (void)kill_target;
    int32_t _ret = 0;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    if (__bbStrCompare(__bbStrLoad(&kill_target), __bbStrConst("")) == 0) {
        __bbStrStore(&kill_target, __bbStrLoad(&((ent)->user_data)->kill_target));
    }
    if (__bbStrCompare(__bbStrLoad(&kill_target), __bbStrConst("")) != 0) {
        __bbObjStore(&cur_ent, (BBObj *)(((ent)->world)->entities));
        while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
            if (__bbStrCompare(__bbStrLoad(&((cur_ent)->user_data)->target_name), __bbStrLoad(&kill_target)) == 0) {
                ((cur_ent)->user_data)->killed = 1;
            }
            __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(kill_target);
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}

/* _fentityhurt @ 0x022400 (288 B) */
int32_t _fentityhurt(struct _tgentity * ent, float damage, int32_t dmg_type) {
    (void)ent;
    (void)damage;
    (void)dmg_type;
    if (((ent)->user_data)->health == 0.0f) {
        return 0;
    }
    if ((dmg_type & ((ent)->user_data)->dmg_types) != 0) {
        ((ent)->user_data)->health = ((ent)->user_data)->health - damage;
        if (((ent)->user_data)->health < 0.0f) {
            ((ent)->user_data)->health = -1.0f;
        }
    }
    return 0;
}

/* _fplayer_spawn_parse @ 0x022520 (848 B) */
void _fplayer_spawn_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttplayer_spawn * spawn = NULL;
    (void)spawn;
    BBStr * spawn_type = NULL;
    (void)spawn_type;
    BBStr * sel_type = NULL;
    (void)sel_type;
    ((ent)->user_data)->class_id = 1;
    __bbObjStore(&((ent)->user_data)->player_spawn, (BBObj *)((struct _ttplayer_spawn *)__bbObjNew(&_ttplayer_spawn_type)));
    __bbObjStore(&spawn, (BBObj *)(((ent)->user_data)->player_spawn));
    __bbStrStore(&spawn_type, _flower(_fgentitygetfieldvalue(ent, __bbStrConst("type"))));
    __bbStrStore(&sel_type, __bbStrLoad(&spawn_type));
    if (__bbStrCompare(__bbStrLoad(&sel_type), __bbStrConst("petru")) == 0) {
        (spawn)->avatar_type = 1;
    } else if (__bbStrCompare(__bbStrLoad(&sel_type), __bbStrConst("ecaterina")) == 0) {
        (spawn)->avatar_type = 2;
    } else if (__bbStrCompare(__bbStrLoad(&sel_type), __bbStrConst("teodor")) == 0) {
        (spawn)->avatar_type = 3;
    }
    (spawn)->spawn_level = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("level")));
    goto L_leave;
L_leave:;
    __bbStrRelease(spawn_type);
    __bbStrRelease(sel_type);
    __bbObjRelease((BBObj *)spawn);
}

/* _fplayer_spawn_delete @ 0x022870 (144 B) */
void _fplayer_spawn_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttplayer_spawn * spawn = NULL;
    (void)spawn;
    __bbObjStore(&spawn, (BBObj *)(((ent)->user_data)->player_spawn));
    __bbObjDelete((BBObj *)(spawn));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spawn);
}

/* _fplayer_spawn_loop @ 0x022900 (128 B) */
void _fplayer_spawn_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttplayer_spawn * spawn = NULL;
    (void)spawn;
    __bbObjStore(&spawn, (BBObj *)(((ent)->user_data)->player_spawn));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spawn);
}

/* _fplayer_spawn_activate @ 0x022980 (128 B) */
void _fplayer_spawn_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttplayer_spawn * spawn = NULL;
    (void)spawn;
    __bbObjStore(&spawn, (BBObj *)(((ent)->user_data)->player_spawn));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spawn);
}

/* _ffindplayerspawn @ 0x022a00 (352 B) */
struct _tgentity * _ffindplayerspawn(struct _tglworld * world, int32_t avatar_type, int32_t spawn_level) {
    (void)world;
    (void)avatar_type;
    (void)spawn_level;
    struct _tgentity * _ret = NULL;
    struct _tgentity * ent = NULL;
    (void)ent;
    __bbObjStore(&ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        if (((ent)->user_data)->class_id == 1) {
            if ((((((ent)->user_data)->player_spawn)->avatar_type == avatar_type) & ((((ent)->user_data)->player_spawn)->spawn_level == spawn_level)) != 0) {
                _ret = ent;
                goto L_leave;
            }
        }
        __bbObjStore(&ent, (BBObj *)((ent)->next_entity));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ent);
    return _ret;
}

/* _ffunc_skyplane_parse @ 0x022b60 (560 B) */
void _ffunc_skyplane_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_skyplane * skyplane = NULL;
    (void)skyplane;
    BBStr * t_2;
    ((ent)->user_data)->class_id = 2;
    __bbObjStore(&((ent)->user_data)->func_skyplane, (BBObj *)((struct _ttfunc_skyplane *)__bbObjNew(&_ttfunc_skyplane_type)));
    __bbObjStore(&skyplane, (BBObj *)(((ent)->user_data)->func_skyplane));
    t_2 = _fgentitygetfieldvalue(ent, __bbStrConst("speed"));
    (void)t_2;
    (void)_fparsestring(t_2, __bbStrConst(" "));
    if (_fgetparsedstringcount() > 0) {
        (skyplane)->speed_x = __bbStrToFloat(_fgetparsedstring(0));
    }
    if (_fgetparsedstringcount() > 1) {
        (skyplane)->speed_z = __bbStrToFloat(_fgetparsedstring(0));
    }
    _fentitytype((ent)->entity, 0, 0);
    _fentitypickmode((ent)->entity, 0, 1);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)skyplane);
}

/* _ffunc_skyplane_loop @ 0x022d90 (240 B) */
void _ffunc_skyplane_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_skyplane * skyplane = NULL;
    (void)skyplane;
    __bbObjStore(&skyplane, (BBObj *)(((ent)->user_data)->func_skyplane));
    _fmoveentity((ent)->entity, ((skyplane)->speed_x * _vg_fdeltatime), 0.0f, ((skyplane)->speed_z * _vg_fdeltatime));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)skyplane);
}

/* _ffunc_skyplane_activate @ 0x022e80 (128 B) */
void _ffunc_skyplane_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_skyplane * skyplane = NULL;
    (void)skyplane;
    __bbObjStore(&skyplane, (BBObj *)(((ent)->user_data)->func_skyplane));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)skyplane);
}

/* _ffunc_skyplane_delete @ 0x022f00 (144 B) */
void _ffunc_skyplane_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_skyplane * skyplane = NULL;
    (void)skyplane;
    __bbObjStore(&skyplane, (BBObj *)(((ent)->user_data)->func_skyplane));
    __bbObjDelete((BBObj *)(skyplane));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)skyplane);
}

/* _fparticle_emitter_parse @ 0x022f90 (4144 B) */
void _fparticle_emitter_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttparticle_emitter * particle_emitter = NULL;
    (void)particle_emitter;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    struct _tgentity * src_ent = NULL;
    (void)src_ent;
    int32_t particle_entity = 0;
    (void)particle_entity;
    BBStr * t_11;
    float t_14;
    float t_16;
    float t_18;
    float t_20;
    BBStr * t_22;
    float t_25;
    float t_27;
    float t_29;
    float t_31;
    float t_33;
    float t_35;
    BBStr * t_37;
    float t_40;
    float t_42;
    BBStr * t_44;
    float t_47;
    float t_49;
    float t_52;
    float t_55;
    float t_58;
    float t_61;
    int32_t t_64;
    float t_67;
    BBStr * t_69;
    float t_72;
    float t_74;
    float t_76;
    float t_78;
    float t_80;
    float t_82;
    BBStr * t_84;
    float t_87;
    float t_89;
    float t_91;
    float t_93;
    float t_95;
    float t_97;
    BBStr * t_99;
    float t_102;
    float t_104;
    float t_106;
    ((ent)->user_data)->class_id = 3;
    __bbObjStore(&((ent)->user_data)->particle_emitter, (BBObj *)((struct _ttparticle_emitter *)__bbObjNew(&_ttparticle_emitter_type)));
    __bbObjStore(&particle_emitter, (BBObj *)(((ent)->user_data)->particle_emitter));
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter((ent)->entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    __bbObjStore(&src_ent, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("entity")))));
    particle_entity = 0;
    if (__bbObjCompare((BBObj *)(src_ent), NULL) != 0) {
        particle_entity = (src_ent)->entity;
    }
    if (particle_entity == 0) {
        particle_entity = _fcreatesprite(0);
    }
    if (__bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("collision"))) != 0) {
        _fentitytype(particle_entity, 5, 0);
    } else {
        _fentitytype(particle_entity, 0, 0);
    }
    (void)_fparticledefentity(particle_def, particle_entity);
    t_11 = _fgentitygetfieldvalue(ent, __bbStrConst("sizes"));
    (void)t_11;
    (void)_fparsestring(t_11, __bbStrConst(" "));
    t_14 = __bbStrToFloat(_fgetparsedstring(2));
    (void)t_14;
    t_16 = __bbStrToFloat(_fgetparsedstring(3));
    (void)t_16;
    t_18 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_18;
    t_20 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_20;
    (void)_fparticledefsizes(particle_def, t_20, t_18, t_14, t_16);
    t_22 = _fgentitygetfieldvalue(ent, __bbStrConst("colors"));
    (void)t_22;
    (void)_fparsestring(t_22, __bbStrConst(" "));
    t_25 = __bbStrToFloat(_fgetparsedstring(4));
    (void)t_25;
    t_27 = __bbStrToFloat(_fgetparsedstring(5));
    (void)t_27;
    t_29 = __bbStrToFloat(_fgetparsedstring(3));
    (void)t_29;
    t_31 = __bbStrToFloat(_fgetparsedstring(2));
    (void)t_31;
    t_33 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_33;
    t_35 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_35;
    (void)_fparticledefcolors(particle_def, t_35, t_33, t_31, t_29, t_25, t_27);
    t_37 = _fgentitygetfieldvalue(ent, __bbStrConst("lifes"));
    (void)t_37;
    (void)_fparsestring(t_37, __bbStrConst(" "));
    t_40 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_40;
    t_42 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_42;
    (void)_fparticledeflifes(particle_def, t_40, t_42);
    t_44 = _fgentitygetfieldvalue(ent, __bbStrConst("alphas"));
    (void)t_44;
    (void)_fparsestring(t_44, __bbStrConst(" "));
    t_47 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_47;
    t_49 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_49;
    (void)_fparticledefalphas(particle_def, t_47, t_49);
    t_52 = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("damping")));
    (void)t_52;
    (void)_fparticledefdamping(particle_def, t_52);
    t_55 = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("chaos")));
    (void)t_55;
    (void)_fparticledefchaos(particle_def, t_55);
    t_58 = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("bounce")));
    (void)t_58;
    (void)_fparticledefbounce(particle_def, t_58);
    t_61 = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("strech")));
    (void)t_61;
    (void)_fparticledefstrech(particle_def, t_61);
    t_64 = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("rotate")));
    (void)t_64;
    (void)_fparticledefrotate(particle_def, t_64);
    t_67 = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("rate")));
    (void)t_67;
    (void)_femittersetrate(emitter, t_67);
    t_69 = _fgentitygetfieldvalue(ent, __bbStrConst("pos_offset"));
    (void)t_69;
    (void)_fparsestring(t_69, __bbStrConst(" "));
    t_72 = __bbStrToFloat(_fgetparsedstring(4));
    (void)t_72;
    t_74 = __bbStrToFloat(_fgetparsedstring(5));
    (void)t_74;
    t_76 = __bbStrToFloat(_fgetparsedstring(3));
    (void)t_76;
    t_78 = __bbStrToFloat(_fgetparsedstring(2));
    (void)t_78;
    t_80 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_80;
    t_82 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_82;
    (void)_femittersetposoffset(emitter, t_82, t_80, t_78, t_76, t_72, t_74);
    t_84 = _fgentitygetfieldvalue(ent, __bbStrConst("speed_offset"));
    (void)t_84;
    (void)_fparsestring(t_84, __bbStrConst(" "));
    t_87 = __bbStrToFloat(_fgetparsedstring(4));
    (void)t_87;
    t_89 = __bbStrToFloat(_fgetparsedstring(5));
    (void)t_89;
    t_91 = __bbStrToFloat(_fgetparsedstring(3));
    (void)t_91;
    t_93 = __bbStrToFloat(_fgetparsedstring(2));
    (void)t_93;
    t_95 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_95;
    t_97 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_97;
    (void)_femittersetspeedoffset(emitter, t_97, t_95, t_93, t_91, t_87, t_89);
    t_99 = _fgentitygetfieldvalue(ent, __bbStrConst("global_speed"));
    (void)t_99;
    (void)_fparsestring(t_99, __bbStrConst(" "));
    t_102 = __bbStrToFloat(_fgetparsedstring(1));
    (void)t_102;
    t_104 = __bbStrToFloat(_fgetparsedstring(2));
    (void)t_104;
    t_106 = __bbStrToFloat(_fgetparsedstring(0));
    (void)t_106;
    (void)_femittersetglobalspeed(emitter, t_106, t_102, t_104);
    __bbObjStore(&(particle_emitter)->emitter, (BBObj *)(emitter));
    (void)_femitterplay((particle_emitter)->emitter, 9999999.0f, 0);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle_emitter);
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    __bbObjRelease((BBObj *)src_ent);
}

/* _fparticle_emitter_delete @ 0x023fc0 (160 B) */
void _fparticle_emitter_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttparticle_emitter * particle_emitter = NULL;
    (void)particle_emitter;
    __bbObjStore(&particle_emitter, (BBObj *)(((ent)->user_data)->particle_emitter));
    (void)_ffreeemitter((particle_emitter)->emitter);
    __bbObjDelete((BBObj *)(particle_emitter));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle_emitter);
}

/* _fparticle_emitter_loop @ 0x024060 (128 B) */
void _fparticle_emitter_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttparticle_emitter * particle_emitter = NULL;
    (void)particle_emitter;
    __bbObjStore(&particle_emitter, (BBObj *)(((ent)->user_data)->particle_emitter));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle_emitter);
}

/* _fparticle_emitter_activate @ 0x0240e0 (176 B) */
void _fparticle_emitter_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttparticle_emitter * particle_emitter = NULL;
    (void)particle_emitter;
    __bbObjStore(&particle_emitter, (BBObj *)(((ent)->user_data)->particle_emitter));
    (void)_fentityshout(ent, __bbStrConst(""));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle_emitter);
}

/* _ftrigger_touch_parse @ 0x024190 (1008 B) */
void _ftrigger_touch_parse(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_touch * trigger = NULL;
    (void)trigger;
    ((ent)->user_data)->class_id = 4;
    __bbObjStore(&((ent)->user_data)->trigger_touch, (BBObj *)((struct _tttrigger_touch *)__bbObjNew(&_tttrigger_touch_type)));
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_touch));
    (trigger)->wait_time = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("wait")));
    (trigger)->wait_timer = 0.0f;
    (trigger)->retouch = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("retouch")));
    (trigger)->touched = 0;
    (trigger)->no_sneak = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("nosneak")));
    (trigger)->remaining_count = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("count")));
    if ((trigger)->remaining_count == 0) {
        (trigger)->remaining_count = 999999;
    }
    __bbStrStore(&(trigger)->msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("msg")));
    ((ent)->user_data)->health = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("health")));
    ((ent)->user_data)->dmg_types = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("dmgtypes")));
    if (((ent)->user_data)->dmg_types == 0) {
        ((ent)->user_data)->dmg_types = 1;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
}

/* _ftrigger_touch_delete @ 0x024580 (144 B) */
void _ftrigger_touch_delete(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_touch * trigger = NULL;
    (void)trigger;
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_touch));
    __bbObjDelete((BBObj *)(trigger));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
}

/* _ftrigger_touch_loop @ 0x024610 (1200 B) */
void _ftrigger_touch_loop(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_touch * trigger = NULL;
    (void)trigger;
    int32_t was_touched = 0;
    (void)was_touched;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_touch));
    was_touched = 0;
    __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
    while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
        if (__bbObjCompare((BBObj *)((av)->owner), NULL) != 0) {
            if ((((ent)->mesh_type == 6) | ((ent)->mesh_type == 7)) != 0) {
                if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                    if ((trigger)->no_sneak != 0) {
                        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
                            if (((((av)->cur_action)->action_type == 1) & (((av)->cur_action)->mode != 1)) != 0) {
                                (void)_ftrigger_touch_activate(ent);
                                was_touched = 1;
                            }
                        }
                    } else {
                        (void)_ftrigger_touch_activate(ent);
                        was_touched = 1;
                    }
                }
            } else if (((ent)->user_data)->health < 0.0f) {
                ((ent)->user_data)->health = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("health")));
                (void)_ftrigger_touch_activate(ent);
                was_touched = 1;
            }
        }
        __bbObjStore(&av, (BBObj *)((av)->next_avatar));
    }
    if (was_touched == 0) {
        (trigger)->touched = 0;
    }
    (trigger)->wait_timer = (trigger)->wait_timer - _vg_fdeltatime;
    if ((trigger)->wait_timer < 0.0f) {
        (trigger)->wait_timer = 0.0f;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
    __bbObjRelease((BBObj *)av);
}

/* _ftrigger_touch_activate @ 0x024ac0 (608 B) */
int32_t _ftrigger_touch_activate(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _tttrigger_touch * trigger = NULL;
    (void)trigger;
    BBStr * t_4;
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_touch));
    if ((((trigger)->wait_timer == 0.0f) & ((trigger)->remaining_count > 0)) != 0) {
        if (((trigger)->retouch & (trigger)->touched) == 0) {
            (void)_fentityshout(ent, __bbStrConst(""));
            (void)_fentitykilltarget(ent, __bbStrConst(""));
            if (__bbStrCompare(__bbStrLoad(&(trigger)->msg_key), __bbStrConst("")) != 0) {
                t_4 = _fmsg(__bbStrLoad(&(trigger)->msg_key));
                (void)t_4;
                (void)_faddscrmessage(t_4, 0.0f, 1);
            }
            (trigger)->wait_timer = (trigger)->wait_time;
            (trigger)->touched = 1;
            (trigger)->remaining_count = (trigger)->remaining_count - 1;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
    return _ret;
}

/* _fmana_fountain_parse @ 0x024d20 (1296 B) */
void _fmana_fountain_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    int32_t beam_tex = 0;
    (void)beam_tex;
    ((ent)->user_data)->class_id = 5;
    __bbObjStore(&((ent)->user_data)->mana_fountain, (BBObj *)((struct _ttmana_fountain *)__bbObjNew(&_ttmana_fountain_type)));
    __bbObjStore(&fountain, (BBObj *)(((ent)->user_data)->mana_fountain));
    (fountain)->amount = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("amount")));
    (fountain)->max_amount = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("maxamount")));
    (fountain)->recharge_rate = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("recharge")));
    (fountain)->fountain_type = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("type")));
    __bbObjStore(&(fountain)->emitter, (BBObj *)(_fcreatemanafountainemitter((ent)->entity, 10)));
    (fountain)->base_emit_rate = ((fountain)->emitter)->rate;
    (fountain)->base_chaos = (((fountain)->emitter)->particle_def)->chaos;
    if ((fountain)->fountain_type == 0) {
        (void)_femitterplay((fountain)->emitter, 9999999.0f, 0);
        (fountain)->active = 1;
    } else {
        (void)_femittersetrate((fountain)->emitter, 20.0f);
        (fountain)->base_emit_rate = ((fountain)->emitter)->rate;
        (fountain)->beam_entity = _fcreatecylinder(12, 0, (ent)->entity);
        beam_tex = _floadtexture(__bbStrConst("gfx\\whitegrad.png"), 41);
        _fentitytexture((fountain)->beam_entity, beam_tex, 0, 0);
        _fpositionmesh((fountain)->beam_entity, 0.0f, 0.94999999f, 0.0f);
        _fscalemesh((fountain)->beam_entity, 2.45f, 8.0f, 2.45f);
        _ffreetexture(beam_tex);
        _fentityblend((fountain)->beam_entity, 3);
        _fentityalpha((fountain)->beam_entity, 0.0f);
        _fentityfx((fountain)->beam_entity, 17);
        (fountain)->beam_fade_timer = 2.0f;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
}

/* _fmana_fountain_delete @ 0x025230 (160 B) */
void _fmana_fountain_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    __bbObjStore(&fountain, (BBObj *)(((ent)->user_data)->mana_fountain));
    (void)_ffreeemitter((fountain)->emitter);
    __bbObjDelete((BBObj *)(fountain));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
}

/* _fmana_fountain_loop @ 0x0252d0 (1584 B) */
int32_t _fmana_fountain_loop(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    float fade_progress = 0.0f;
    (void)fade_progress;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&fountain, (BBObj *)(((ent)->user_data)->mana_fountain));
    if ((fountain)->active == 0) {
        _ret = 0;
        goto L_leave;
    }
    if ((fountain)->fountain_type != 0) {
        if ((fountain)->beam_fade_timer != 0.0f) {
            fade_progress = 1.0f - ((fountain)->beam_fade_timer / 2.0f);
            _fentityalpha((fountain)->beam_entity, (fade_progress * 0.69999999f));
            _fscaleentity((fountain)->beam_entity, 1.0f, fade_progress, 1.0f, 0);
            (fountain)->beam_fade_timer = (fountain)->beam_fade_timer - _vg_fdeltatime;
            if ((fountain)->beam_fade_timer < 0.0f) {
                (fountain)->beam_fade_timer = 0.0f;
            }
        }
    }
    __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
    while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
        if ((((ent)->mesh_type == 6) | ((ent)->mesh_type == 7)) != 0) {
            if ((av)->avatar_class == 2) {
                if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                    (void)_favataractionmana(av, ent, (fountain)->fountain_type);
                }
            }
        }
        __bbObjStore(&av, (BBObj *)((av)->next_avatar));
    }
    if ((fountain)->amount < 0.0f) {
        (fountain)->amount = 0.0f;
        (fountain)->recharge_delay = 10.0f;
    }
    if ((fountain)->recharge_delay == 0.0f) {
        (fountain)->amount = ((fountain)->recharge_rate * _vg_fdeltatime) + (fountain)->amount;
        if ((fountain)->amount > (fountain)->max_amount) {
            (fountain)->amount = (fountain)->max_amount;
        }
    } else {
        (fountain)->recharge_delay = (fountain)->recharge_delay - _vg_fdeltatime;
        if ((fountain)->recharge_delay < 0.0f) {
            (fountain)->recharge_delay = 0.0f;
        }
    }
    if (__bbObjCompare((BBObj *)((fountain)->emitter), NULL) != 0) {
        (void)_femittersetrate((fountain)->emitter, (((fountain)->amount / (fountain)->max_amount) * (fountain)->base_emit_rate));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
    __bbObjRelease((BBObj *)av);
    return _ret;
}

/* _fmana_fountain_activate @ 0x025900 (224 B) */
void _fmana_fountain_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    __bbObjStore(&fountain, (BBObj *)(((ent)->user_data)->mana_fountain));
    if ((fountain)->active == 0) {
        (void)_femitterplay((fountain)->emitter, 9999999.0f, 0);
        (fountain)->active = 1;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
}

/* _fcreatemanafountainemitter @ 0x0259e0 (704 B) */
struct _ttemitter * _fcreatemanafountainemitter(int32_t parent_entity, int32_t rate) {
    (void)parent_entity;
    (void)rate;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 1.0f, 1.2f, 0.5f, 0.80000001f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 1.2f, 1.4f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.60000002f);
    (void)_femittersetrate(emitter, (float)(rate));
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 1.5f, 1.5f, 1.5f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.30000001f, 0.1f, 0.30000001f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 3.5f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _ffunc_animate_parse @ 0x025ca0 (1248 B) */
void _ffunc_animate_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_animate * anim = NULL;
    (void)anim;
    BBStr * sound_path = NULL;
    (void)sound_path;
    ((ent)->user_data)->class_id = 6;
    __bbObjStore(&((ent)->user_data)->func_animate, (BBObj *)((struct _ttfunc_animate *)__bbObjNew(&_ttfunc_animate_type)));
    __bbObjStore(&anim, (BBObj *)(((ent)->user_data)->func_animate));
    __bbObjStore(&(anim)->target_entity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("entity")))));
    if (__bbObjCompare((BBObj *)((anim)->target_entity), NULL) == 0) {
        __bbObjStore(&(anim)->target_entity, (BBObj *)(ent));
    }
    (anim)->anim_mode = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("mode")));
    (anim)->anim_time = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("time")));
    (anim)->anim_speed = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("speed")));
    if ((anim)->anim_speed == 0.0f) {
        (anim)->anim_speed = 1.0f;
    }
    (ent)->anim_speed = (anim)->anim_speed;
    if ((anim)->anim_mode == 4) {
        ((anim)->target_entity)->anim_forward = 0;
    }
    __bbStrStore(&sound_path, _fgentitygetfieldvalue(ent, __bbStrConst("sound")));
    if (__bbStrCompare(__bbStrLoad(&sound_path), __bbStrConst("")) != 0) {
        __bbObjStore(&(anim)->map_sound, (BBObj *)(_faddmapsound(__bbStrLoad(&sound_path), 1)));
    }
    (anim)->volume = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("volume")));
    if ((anim)->volume == 0) {
        (anim)->volume = 1;
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(sound_path);
    __bbObjRelease((BBObj *)anim);
}

/* _ffunc_animate_delete @ 0x026180 (144 B) */
void _ffunc_animate_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_animate * anim = NULL;
    (void)anim;
    __bbObjStore(&anim, (BBObj *)(((ent)->user_data)->func_animate));
    __bbObjDelete((BBObj *)(anim));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)anim);
}

/* _ffunc_animate_loop @ 0x026210 (336 B) */
void _ffunc_animate_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_animate * anim = NULL;
    (void)anim;
    __bbObjStore(&anim, (BBObj *)(((ent)->user_data)->func_animate));
    if (((anim)->target_entity)->anim_playing == 0) {
        (void)_fstopgchannel((anim)->sound_channel);
    } else if (_fgchannelplaying((anim)->sound_channel) == 0) {
        (anim)->sound_channel = _fplaymapsound((anim)->map_sound, ((anim)->target_entity)->entity, (float)((anim)->volume));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)anim);
}

/* _ffunc_animate_activate @ 0x026360 (480 B) */
void _ffunc_animate_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_animate * anim = NULL;
    (void)anim;
    __bbObjStore(&anim, (BBObj *)(((ent)->user_data)->func_animate));
    if ((anim)->anim_mode == 4) {
        ((anim)->target_entity)->anim_playing = 1;
        ((anim)->target_entity)->anim_mode = 3;
        ((anim)->target_entity)->anim_forward = ((anim)->target_entity)->anim_forward == 0;
    } else {
        (void)_fanimategentity((anim)->target_entity, (anim)->anim_mode, ((anim)->target_entity)->anim_time);
    }
    if (_fgchannelplaying((anim)->sound_channel) == 0) {
        (anim)->sound_channel = _fplaymapsound((anim)->map_sound, ((anim)->target_entity)->entity, (float)((anim)->volume));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)anim);
}

/* _fmessage_parse @ 0x026540 (480 B) */
void _fmessage_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmessage * msg_data = NULL;
    (void)msg_data;
    ((ent)->user_data)->class_id = 7;
    __bbObjStore(&((ent)->user_data)->message, (BBObj *)((struct _ttmessage *)__bbObjNew(&_ttmessage_type)));
    __bbObjStore(&msg_data, (BBObj *)(((ent)->user_data)->message));
    __bbStrStore(&(msg_data)->msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("msg")));
    (msg_data)->wait_time = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("wait")));
    (msg_data)->broadcast = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("broadcast")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)msg_data);
}

/* _fmessage_delete @ 0x026720 (144 B) */
void _fmessage_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmessage * msg_data = NULL;
    (void)msg_data;
    __bbObjStore(&msg_data, (BBObj *)(((ent)->user_data)->message));
    __bbObjDelete((BBObj *)(msg_data));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)msg_data);
}

/* _fmessage_loop @ 0x0267b0 (128 B) */
void _fmessage_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmessage * msg_data = NULL;
    (void)msg_data;
    __bbObjStore(&msg_data, (BBObj *)(((ent)->user_data)->message));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)msg_data);
}

/* _fmessage_activate @ 0x026830 (208 B) */
void _fmessage_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmessage * msg_data = NULL;
    (void)msg_data;
    BBStr * t_1;
    __bbObjStore(&msg_data, (BBObj *)(((ent)->user_data)->message));
    t_1 = _fmsg(__bbStrLoad(&(msg_data)->msg_key));
    (void)t_1;
    (void)_faddscrmessage(t_1, (msg_data)->wait_time, 1);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)msg_data);
}

/* _ffunc_item_parse @ 0x026900 (816 B) */
void _ffunc_item_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_item * item = NULL;
    (void)item;
    BBStr * sound_path = NULL;
    (void)sound_path;
    ((ent)->user_data)->class_id = 8;
    __bbObjStore(&((ent)->user_data)->func_item, (BBObj *)((struct _ttfunc_item *)__bbObjNew(&_ttfunc_item_type)));
    __bbObjStore(&item, (BBObj *)(((ent)->user_data)->func_item));
    (item)->item_id = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("item")));
    __bbStrStore(&(item)->msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("msg")));
    ((ent)->user_data)->usable = 1;
    __bbStrStore(&sound_path, _fgentitygetfieldvalue(ent, __bbStrConst("sound")));
    if (__bbStrCompare(__bbStrLoad(&sound_path), __bbStrConst("")) == 0) {
        __bbStrStore(&sound_path, __bbStrConst("shared\\getitem.wav"));
    }
    __bbObjStore(&(item)->pickup_sound, (BBObj *)(_faddmapsound(__bbStrLoad(&sound_path), 1)));
    _fentitytype((ent)->entity, 0, 0);
    goto L_leave;
L_leave:;
    __bbStrRelease(sound_path);
    __bbObjRelease((BBObj *)item);
}

/* _ffunc_item_delete @ 0x026c30 (144 B) */
void _ffunc_item_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_item * item = NULL;
    (void)item;
    __bbObjStore(&item, (BBObj *)(((ent)->user_data)->func_item));
    __bbObjDelete((BBObj *)(item));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)item);
}

/* _ffunc_item_loop @ 0x026cc0 (400 B) */
void _ffunc_item_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_item * item = NULL;
    (void)item;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&item, (BBObj *)(((ent)->user_data)->func_item));
    __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
    while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
        if (_fentitydistance((av)->entity, (ent)->entity) < 1.2f) {
            (void)_ffunc_item_pick(av, (item)->item_id);
        }
        __bbObjStore(&av, (BBObj *)((av)->next_avatar));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)item);
    __bbObjRelease((BBObj *)av);
}

/* _ffunc_item_activate @ 0x026e50 (128 B) */
void _ffunc_item_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_item * item = NULL;
    (void)item;
    __bbObjStore(&item, (BBObj *)(((ent)->user_data)->func_item));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)item);
}

/* _ffunc_item_pick @ 0x026ed0 (736 B) */
int32_t _ffunc_item_pick(struct _tavatar * av, int32_t item_id) {
    (void)av;
    (void)item_id;
    int32_t _ret = 0;
    struct _tgentity * ent = NULL;
    (void)ent;
    struct _ttfunc_item * item = NULL;
    (void)item;
    BBStr * t_4;
    __bbObjStore(&ent, (BBObj *)(((_vg_game)->world)->entities));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        if (((ent)->user_data)->class_id == 8) {
            __bbObjStore(&item, (BBObj *)(((ent)->user_data)->func_item));
            if ((((item)->item_id == item_id) & ((item)->picked_up == 0)) != 0) {
                if (_favatargetitem(av, (item)->item_id) != 0) {
                    _fhideentity((ent)->entity);
                    (item)->picked_up = 1;
                    (void)_fplaymapsound((item)->pickup_sound, (ent)->entity, 1.0f);
                    if (__bbStrCompare(__bbStrLoad(&(item)->msg_key), __bbStrConst("")) != 0) {
                        t_4 = _fmsg(__bbStrLoad(&(item)->msg_key));
                        (void)t_4;
                        (void)_faddscrmessage(t_4, 0.0f, 1);
                    }
                    _ret = 1;
                    goto L_leave;
                }
            }
        }
        __bbObjStore(&ent, (BBObj *)((ent)->next_entity));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ent);
    __bbObjRelease((BBObj *)item);
    return _ret;
}

/* _ffunc_button_parse @ 0x0271b0 (592 B) */
void _ffunc_button_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_button * button = NULL;
    (void)button;
    BBStr * sound_path = NULL;
    (void)sound_path;
    ((ent)->user_data)->class_id = 9;
    __bbObjStore(&((ent)->user_data)->func_button, (BBObj *)((struct _ttfunc_button *)__bbObjNew(&_ttfunc_button_type)));
    __bbObjStore(&button, (BBObj *)(((ent)->user_data)->func_button));
    ((ent)->user_data)->usable = 1;
    __bbStrStore(&sound_path, _fgentitygetfieldvalue(ent, __bbStrConst("sound")));
    if (__bbStrCompare(__bbStrLoad(&sound_path), __bbStrConst("")) == 0) {
        __bbStrStore(&sound_path, __bbStrConst("shared\\activated.wav"));
    }
    __bbObjStore(&(button)->activate_sound, (BBObj *)(_faddmapsound(__bbStrLoad(&sound_path), 1)));
    goto L_leave;
L_leave:;
    __bbStrRelease(sound_path);
    __bbObjRelease((BBObj *)button);
}

/* _ffunc_button_delete @ 0x027400 (144 B) */
void _ffunc_button_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_button * button = NULL;
    (void)button;
    __bbObjStore(&button, (BBObj *)(((ent)->user_data)->func_button));
    __bbObjDelete((BBObj *)(button));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)button);
}

/* _ffunc_button_loop @ 0x027490 (128 B) */
void _ffunc_button_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_button * button = NULL;
    (void)button;
    __bbObjStore(&button, (BBObj *)(((ent)->user_data)->func_button));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)button);
}

/* _ffunc_button_activate @ 0x027510 (304 B) */
void _ffunc_button_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_button * button = NULL;
    (void)button;
    __bbObjStore(&button, (BBObj *)(((ent)->user_data)->func_button));
    if ((ent)->anim_playing == 0) {
        (void)_fanimategentity(ent, 3, 0.0f);
        (void)_fentityshout(ent, __bbStrConst(""));
        (void)_fplaymapsound((button)->activate_sound, (ent)->entity, 1.0f);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)button);
}

/* _fmonster_eyes_parse @ 0x027640 (496 B) */
void _fmonster_eyes_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_eyes * eyes = NULL;
    (void)eyes;
    ((ent)->user_data)->class_id = 10;
    __bbObjStore(&((ent)->user_data)->monster_eyes, (BBObj *)((struct _ttmonster_eyes *)__bbObjNew(&_ttmonster_eyes_type)));
    __bbObjStore(&eyes, (BBObj *)(((ent)->user_data)->monster_eyes));
    __bbObjStore(&(eyes)->emitter, (BBObj *)(_fcreateeyesemitter((ent)->entity, 0.40000001f, __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("rate"))), ((ent)->base_frame)->scale_x, ((ent)->base_frame)->scale_y, ((ent)->base_frame)->scale_z)));
    (void)_femitterplay((eyes)->emitter, 9999999.0f, 0);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)eyes);
}

/* _fmonster_eyes_delete @ 0x027830 (160 B) */
void _fmonster_eyes_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_eyes * eyes = NULL;
    (void)eyes;
    __bbObjStore(&eyes, (BBObj *)(((ent)->user_data)->monster_eyes));
    (void)_ffreeemitter((eyes)->emitter);
    __bbObjDelete((BBObj *)(eyes));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)eyes);
}

/* _fcreateeyesemitter @ 0x0278d0 (800 B) */
struct _ttemitter * _fcreateeyesemitter(int32_t parent_entity, float size, float rate, float scale_x, float scale_y, float scale_z) {
    (void)parent_entity;
    (void)size;
    (void)rate;
    (void)scale_x;
    (void)scale_y;
    (void)scale_z;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->eyes_sprite);
    (void)_fparticledefsizes(particle_def, size, size, size, size);
    (void)_fparticledefcolors(particle_def, 255.0f, 180.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    (void)_fparticledeflifes(particle_def, 1.2f, 2.5f);
    (void)_fparticledefalphas(particle_def, 0.0f, 2.5f);
    (void)_fparticledefdamping(particle_def, 0.0f);
    (void)_fparticledefchaos(particle_def, 0.0f);
    if (rate == 0.0f) {
        rate = 0.5f;
    }
    (void)_femittersetrate(emitter, rate);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, (scale_x / 2.0f), (scale_y / 4.0f), (scale_z / 2.0f));
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 0.0f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fmonster_eyes_loop @ 0x027bf0 (688 B) */
void _fmonster_eyes_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_eyes * eyes = NULL;
    (void)eyes;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&eyes, (BBObj *)(((ent)->user_data)->monster_eyes));
    if ((eyes)->cooldown_timer == 0.0f) {
        for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
            __bbObjStore(&av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
            if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                (eyes)->cooldown_timer = 1.0f;
                break;
            }
        }
    } else {
        (eyes)->cooldown_timer = (eyes)->cooldown_timer - _vg_fdeltatime;
        if ((eyes)->cooldown_timer < 0.0f) {
            (eyes)->cooldown_timer = 0.0f;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)eyes);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_eyes_activate @ 0x027ea0 (128 B) */
void _fmonster_eyes_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_eyes * eyes = NULL;
    (void)eyes;
    __bbObjStore(&eyes, (BBObj *)(((ent)->user_data)->monster_eyes));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)eyes);
}

/* _ffunc_changelevel_parse @ 0x027f20 (416 B) */
void _ffunc_changelevel_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_changelevel * changelevel = NULL;
    (void)changelevel;
    ((ent)->user_data)->class_id = 11;
    __bbObjStore(&((ent)->user_data)->func_changelevel, (BBObj *)((struct _ttfunc_changelevel *)__bbObjNew(&_ttfunc_changelevel_type)));
    __bbObjStore(&changelevel, (BBObj *)(((ent)->user_data)->func_changelevel));
    (changelevel)->target_level = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("level")));
    (changelevel)->remain_msg_count = 1;
    __bbStrStore(&(changelevel)->remain_msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("remain_msg")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)changelevel);
}

/* _ffunc_changelevel_delete @ 0x0280c0 (144 B) */
void _ffunc_changelevel_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_changelevel * changelevel = NULL;
    (void)changelevel;
    __bbObjStore(&changelevel, (BBObj *)(((ent)->user_data)->func_changelevel));
    __bbObjDelete((BBObj *)(changelevel));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)changelevel);
}

/* _ffunc_changelevel_loop @ 0x028150 (1328 B) */
void _ffunc_changelevel_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_changelevel * changelevel = NULL;
    (void)changelevel;
    int32_t avatars_inside = 0;
    (void)avatars_inside;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    int32_t can_change = 0;
    (void)can_change;
    int32_t target_level = 0;
    (void)target_level;
    BBStr * t_11;
    __bbObjStore(&changelevel, (BBObj *)(((ent)->user_data)->func_changelevel));
    avatars_inside = 0;
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
            avatars_inside = avatars_inside + 1;
        }
    }
    can_change = 1;
    target_level = (changelevel)->target_level;
    switch (target_level) {
    case 2:
        __bbObjStore(&av, (BBObj *)(_fgetplayeravatarbyclass((_vg_game)->local_player, 3)));
        if (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if ((av)->has_shield == 0) {
                can_change = 0;
            }
        }
        __bbObjStore(&av, (BBObj *)(_fgetplayeravatarbyclass((_vg_game)->local_player, 1)));
        if (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if ((av)->has_crossbow == 0) {
                can_change = 0;
            }
        }
        break;
    case 10:
        __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if ((av)->avatar_class == 15) {
                can_change = 0;
            }
            __bbObjStore(&av, (BBObj *)((av)->next_avatar));
        }
        break;
    }
    if (can_change != 0) {
        if (((avatars_inside != 0) & ((changelevel)->remain_msg_count > 0)) != 0) {
            (changelevel)->remain_msg_count = (changelevel)->remain_msg_count - 1;
            if (__bbStrCompare(__bbStrLoad(&(changelevel)->remain_msg_key), __bbStrConst("")) != 0) {
                t_11 = _fmsg(__bbStrLoad(&(changelevel)->remain_msg_key));
                (void)t_11;
                (void)_faddscrmessage(t_11, 0.0f, 1);
            }
        }
        if (avatars_inside == 3) {
            (void)_fgamequeuelevelchange((changelevel)->target_level, 1);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)changelevel);
    __bbObjRelease((BBObj *)av);
}

/* _ffunc_changelevel_activate @ 0x028680 (128 B) */
void _ffunc_changelevel_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_changelevel * changelevel = NULL;
    (void)changelevel;
    __bbObjStore(&changelevel, (BBObj *)(((ent)->user_data)->func_changelevel));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)changelevel);
}

/* _ffunc_waterplane_parse @ 0x028700 (1984 B) */
void _ffunc_waterplane_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_waterplane * waterplane = NULL;
    (void)waterplane;
    BBStr * anim_tex_path = NULL;
    (void)anim_tex_path;
    int32_t frame_width = 0;
    (void)frame_width;
    int32_t frame_height = 0;
    (void)frame_height;
    int32_t first_frame = 0;
    (void)first_frame;
    int32_t frame_count = 0;
    (void)frame_count;
    float tex_scale_u = 0.0f;
    (void)tex_scale_u;
    float tex_scale_v = 0.0f;
    (void)tex_scale_v;
    float tex_rotation = 0.0f;
    (void)tex_rotation;
    BBStr * t_12;
    BBStr * t_18;
    BBStr * t_28;
    ((ent)->user_data)->class_id = 12;
    __bbObjStore(&((ent)->user_data)->func_waterplane, (BBObj *)((struct _ttfunc_waterplane *)__bbObjNew(&_ttfunc_waterplane_type)));
    __bbObjStore(&waterplane, (BBObj *)(((ent)->user_data)->func_waterplane));
    __bbStrStore(&anim_tex_path, _fgentitygetfieldvalue(ent, __bbStrConst("anmtex")));
    if (__bbStrCompare(__bbStrLoad(&anim_tex_path), __bbStrConst("")) != 0) {
        (waterplane)->anim_speed = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("speed")));
        (waterplane)->depth = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("depth")));
        (waterplane)->anim_mode = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("mode")));
        (waterplane)->forward_dir = 1;
        (waterplane)->last_frame = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("lastframe")));
        t_12 = _fgentitygetfieldvalue(ent, __bbStrConst("anmsize"));
        (void)t_12;
        (void)_fparsestring(t_12, __bbStrConst(" "));
        frame_width = __bbStrToInt(_fgetparsedstring(0));
        frame_height = __bbStrToInt(_fgetparsedstring(1));
        t_18 = _fgentitygetfieldvalue(ent, __bbStrConst("anmrange"));
        (void)t_18;
        (void)_fparsestring(t_18, __bbStrConst(" "));
        first_frame = __bbStrToInt(_fgetparsedstring(0));
        frame_count = __bbStrToInt(_fgetparsedstring(1));
        (waterplane)->anim_texture = _floadanimtexture(__bbStrConcat(__bbStrConst(""), __bbStrLoad(&anim_tex_path)), __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("anmtexflags"))), frame_width, frame_height, first_frame, frame_count);
        t_28 = _fgentitygetfieldvalue(ent, __bbStrConst("anmtexsize"));
        (void)t_28;
        (void)_fparsestring(t_28, __bbStrConst(" "));
        tex_scale_u = __bbStrToFloat(_fgetparsedstring(0));
        tex_scale_v = __bbStrToFloat(_fgetparsedstring(1));
        _fentitytexture((ent)->entity, (waterplane)->anim_texture, 0, 0);
        _fscaletexture((waterplane)->anim_texture, tex_scale_u, tex_scale_v);
        tex_rotation = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("rotation")));
        _frotatetexture((waterplane)->anim_texture, tex_rotation);
        (waterplane)->cur_frame = 0;
        (waterplane)->frame_accum = 0.0f;
        (waterplane)->has_anim_tex = 1;
    }
    _fentitytype((ent)->entity, 0, 0);
    _fentitypickmode((ent)->entity, 0, 1);
    goto L_leave;
L_leave:;
    __bbStrRelease(anim_tex_path);
    __bbObjRelease((BBObj *)waterplane);
}

/* _ffunc_waterplane_delete @ 0x028ec0 (160 B) */
void _ffunc_waterplane_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_waterplane * waterplane = NULL;
    (void)waterplane;
    __bbObjStore(&waterplane, (BBObj *)(((ent)->user_data)->func_waterplane));
    _ffreetexture((waterplane)->anim_texture);
    __bbObjDelete((BBObj *)(waterplane));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)waterplane);
}

/* _ffunc_waterplane_loop @ 0x028f60 (768 B) */
void _ffunc_waterplane_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_waterplane * waterplane = NULL;
    (void)waterplane;
    __bbObjStore(&waterplane, (BBObj *)(((ent)->user_data)->func_waterplane));
    if ((waterplane)->has_anim_tex != 0) {
        (waterplane)->frame_accum = (_vg_fdeltatime * (waterplane)->anim_speed) + (waterplane)->frame_accum;
        while ((waterplane)->frame_accum >= 1.0f) {
            _fentitytexture((ent)->entity, (waterplane)->anim_texture, (waterplane)->cur_frame, 0);
            if ((waterplane)->forward_dir != 0) {
                (waterplane)->cur_frame = (waterplane)->cur_frame + 1;
                if ((waterplane)->cur_frame > (waterplane)->last_frame) {
                    if ((waterplane)->anim_mode == 0) {
                        (waterplane)->cur_frame = 0;
                    } else {
                        (waterplane)->cur_frame = (waterplane)->last_frame - 1;
                        (waterplane)->forward_dir = (waterplane)->forward_dir == 0;
                    }
                }
            } else {
                (waterplane)->cur_frame = (waterplane)->cur_frame - 1;
                if ((waterplane)->cur_frame < 0) {
                    if ((waterplane)->anim_mode == 0) {
                        (waterplane)->cur_frame = (waterplane)->last_frame;
                    } else {
                        (waterplane)->cur_frame = 1;
                        (waterplane)->forward_dir = (waterplane)->forward_dir == 0;
                    }
                }
            }
            (waterplane)->frame_accum = (waterplane)->frame_accum - 1.0f;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)waterplane);
}

/* _ffunc_waterplane_activate @ 0x029260 (128 B) */
void _ffunc_waterplane_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_waterplane * waterplane = NULL;
    (void)waterplane;
    __bbObjStore(&waterplane, (BBObj *)(((ent)->user_data)->func_waterplane));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)waterplane);
}

/* _ffunc_sound_parse @ 0x0292e0 (1104 B) */
void _ffunc_sound_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_sound * sound_data = NULL;
    (void)sound_data;
    BBStr * sound_path = NULL;
    (void)sound_path;
    ((ent)->user_data)->class_id = 13;
    __bbObjStore(&((ent)->user_data)->func_sound, (BBObj *)((struct _ttfunc_sound *)__bbObjNew(&_ttfunc_sound_type)));
    __bbObjStore(&sound_data, (BBObj *)(((ent)->user_data)->func_sound));
    __bbObjStore(&(sound_data)->source_entity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("entity")))));
    if (__bbObjCompare((BBObj *)((sound_data)->source_entity), NULL) == 0) {
        __bbObjStore(&(sound_data)->source_entity, (BBObj *)(ent));
    }
    __bbStrStore(&sound_path, _fgentitygetfieldvalue(ent, __bbStrConst("sound_3d")));
    if (__bbStrCompare(__bbStrLoad(&sound_path), __bbStrConst("")) != 0) {
        __bbObjStore(&(sound_data)->map_sound, (BBObj *)(_faddmapsound(__bbStrLoad(&sound_path), 1)));
    } else {
        __bbStrStore(&sound_path, _fgentitygetfieldvalue(ent, __bbStrConst("sound")));
        if (__bbStrCompare(__bbStrLoad(&sound_path), __bbStrConst("")) != 0) {
            __bbObjStore(&(sound_data)->map_sound, (BBObj *)(_faddmapsound(__bbStrLoad(&sound_path), 0)));
        }
    }
    (sound_data)->volume = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("volume")));
    if ((sound_data)->volume == 0.0f) {
        (sound_data)->volume = 1.0f;
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(sound_path);
    __bbObjRelease((BBObj *)sound_data);
}

/* _ffunc_sound_delete @ 0x029730 (224 B) */
void _ffunc_sound_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_sound * sound_data = NULL;
    (void)sound_data;
    __bbObjStore(&sound_data, (BBObj *)(((ent)->user_data)->func_sound));
    if ((sound_data)->sound_channel != 0) {
        (void)_fstopgchannel((sound_data)->sound_channel);
        (sound_data)->sound_channel = 0;
    }
    __bbObjDelete((BBObj *)(sound_data));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)sound_data);
}

/* _ffunc_sound_loop @ 0x029810 (128 B) */
void _ffunc_sound_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_sound * sound_data = NULL;
    (void)sound_data;
    __bbObjStore(&sound_data, (BBObj *)(((ent)->user_data)->func_sound));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)sound_data);
}

/* _ffunc_sound_activate @ 0x029890 (208 B) */
void _ffunc_sound_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_sound * sound_data = NULL;
    (void)sound_data;
    __bbObjStore(&sound_data, (BBObj *)(((ent)->user_data)->func_sound));
    (sound_data)->sound_channel = _fplaymapsound((sound_data)->map_sound, ((sound_data)->source_entity)->entity, (sound_data)->volume);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)sound_data);
}

/* _ftrigger_hurt_parse @ 0x029960 (400 B) */
void _ftrigger_hurt_parse(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_hurt * trigger = NULL;
    (void)trigger;
    ((ent)->user_data)->class_id = 14;
    __bbObjStore(&((ent)->user_data)->trigger_hurt, (BBObj *)((struct _tttrigger_hurt *)__bbObjNew(&_tttrigger_hurt_type)));
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_hurt));
    (trigger)->damage = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("amount")));
    (trigger)->wait_time = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("wait")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
}

/* _ftrigger_hurt_delete @ 0x029af0 (144 B) */
void _ftrigger_hurt_delete(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_hurt * trigger = NULL;
    (void)trigger;
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_hurt));
    __bbObjDelete((BBObj *)(trigger));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
}

/* _ftrigger_hurt_loop @ 0x029b80 (752 B) */
void _ftrigger_hurt_loop(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_hurt * trigger = NULL;
    (void)trigger;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&trigger, (BBObj *)(((ent)->user_data)->trigger_hurt));
    if ((trigger)->wait_timer == 0.0f) {
        __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                (void)_favatarhurt(av, (trigger)->damage, 0);
                (trigger)->wait_timer = (trigger)->wait_time;
                break;
            }
            __bbObjStore(&av, (BBObj *)((av)->next_avatar));
        }
    } else {
        (trigger)->wait_timer = (trigger)->wait_timer - _vg_fdeltatime;
        if ((trigger)->wait_timer < 0.0f) {
            (trigger)->wait_timer = 0.0f;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger);
    __bbObjRelease((BBObj *)av);
}

/* _ftrigger_hurt_activate @ 0x029e70 (128 B) */
void _ftrigger_hurt_activate(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_hurt * trigger_hurt = NULL;
    (void)trigger_hurt;
    __bbObjStore(&trigger_hurt, (BBObj *)(((ent)->user_data)->trigger_hurt));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_hurt);
}

/* _fmonster_spitplant_parse @ 0x029ef0 (896 B) */
void _fmonster_spitplant_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_spitplant * spitplant = NULL;
    (void)spitplant;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 15;
    __bbObjStore(&((ent)->user_data)->monster_spitplant, (BBObj *)((struct _ttmonster_spitplant *)__bbObjNew(&_ttmonster_spitplant_type)));
    __bbObjStore(&spitplant, (BBObj *)(((ent)->user_data)->monster_spitplant));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 10, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spitplant);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_spitplant_delete @ 0x02a270 (144 B) */
void _fmonster_spitplant_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_spitplant * spitplant = NULL;
    (void)spitplant;
    __bbObjStore(&spitplant, (BBObj *)(((ent)->user_data)->monster_spitplant));
    __bbObjDelete((BBObj *)(spitplant));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spitplant);
}

/* _fmonster_spitplant_loop @ 0x02a300 (128 B) */
void _fmonster_spitplant_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_spitplant * spitplant = NULL;
    (void)spitplant;
    __bbObjStore(&spitplant, (BBObj *)(((ent)->user_data)->monster_spitplant));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spitplant);
}

/* _fmonster_spitplant_activate @ 0x02a380 (128 B) */
void _fmonster_spitplant_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_spitplant * spitplant = NULL;
    (void)spitplant;
    __bbObjStore(&spitplant, (BBObj *)(((ent)->user_data)->monster_spitplant));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spitplant);
}

/* _fmonster_magictree_parse @ 0x02a400 (896 B) */
void _fmonster_magictree_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_magictree * magictree = NULL;
    (void)magictree;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 16;
    __bbObjStore(&((ent)->user_data)->monster_magictree, (BBObj *)((struct _ttmonster_magictree *)__bbObjNew(&_ttmonster_magictree_type)));
    __bbObjStore(&magictree, (BBObj *)(((ent)->user_data)->monster_magictree));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 11, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)magictree);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_magictree_delete @ 0x02a780 (144 B) */
void _fmonster_magictree_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_magictree * magictree = NULL;
    (void)magictree;
    __bbObjStore(&magictree, (BBObj *)(((ent)->user_data)->monster_magictree));
    __bbObjDelete((BBObj *)(magictree));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)magictree);
}

/* _fmonster_magictree_loop @ 0x02a810 (128 B) */
void _fmonster_magictree_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_magictree * magictree = NULL;
    (void)magictree;
    __bbObjStore(&magictree, (BBObj *)(((ent)->user_data)->monster_magictree));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)magictree);
}

/* _fmonster_magictree_activate @ 0x02a890 (128 B) */
void _fmonster_magictree_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_magictree * magictree = NULL;
    (void)magictree;
    __bbObjStore(&magictree, (BBObj *)(((ent)->user_data)->monster_magictree));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)magictree);
}

/* _ffunc_looserocks_parse @ 0x02a910 (608 B) */
void _ffunc_looserocks_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_looserocks * looserocks = NULL;
    (void)looserocks;
    ((ent)->user_data)->class_id = 17;
    __bbObjStore(&((ent)->user_data)->func_looserocks, (BBObj *)((struct _ttfunc_looserocks *)__bbObjNew(&_ttfunc_looserocks_type)));
    __bbObjStore(&looserocks, (BBObj *)(((ent)->user_data)->func_looserocks));
    __bbObjStore(&(looserocks)->trigger_box, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    (looserocks)->spawn_rate = __bbStrToFloat(_fgentitygetfieldvalue(ent, __bbStrConst("rate")));
    (looserocks)->half_extent_x = ((ent)->base_frame)->scale_x / 2.0f;
    (looserocks)->half_extent_y = ((ent)->base_frame)->scale_y / 2.0f;
    (looserocks)->half_extent_z = ((ent)->base_frame)->scale_z / 2.0f;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)looserocks);
}

/* _ffunc_looserocks_delete @ 0x02ab70 (144 B) */
void _ffunc_looserocks_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_looserocks * looserocks = NULL;
    (void)looserocks;
    __bbObjStore(&looserocks, (BBObj *)(((ent)->user_data)->func_looserocks));
    __bbObjDelete((BBObj *)(looserocks));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)looserocks);
}

/* _ffunc_looserocks_loop @ 0x02ac00 (1312 B) */
void _ffunc_looserocks_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_looserocks * looserocks = NULL;
    (void)looserocks;
    int32_t triggered = 0;
    (void)triggered;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    struct _tavataraction * action = NULL;
    (void)action;
    float offset_x = 0.0f;
    (void)offset_x;
    float offset_y = 0.0f;
    (void)offset_y;
    float offset_z = 0.0f;
    (void)offset_z;
    __bbObjStore(&looserocks, (BBObj *)(((ent)->user_data)->func_looserocks));
    triggered = 0;
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        __bbObjStore(&action, (BBObj *)((av)->cur_action));
        if ((((av)->is_dead == 0) & (__bbObjCompare((BBObj *)(action), NULL) != 0)) != 0) {
            if ((((action)->action_type != 1) | (((action)->action_type == 1) & ((action)->mode != 1))) != 0) {
                if (_fgentityspheretest((looserocks)->trigger_box, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                    triggered = 1;
                    break;
                }
            }
        }
    }
    if (triggered != 0) {
        (looserocks)->spawn_accum = (_vg_fdeltatime * (looserocks)->spawn_rate) + (looserocks)->spawn_accum;
        while ((looserocks)->spawn_accum >= 1.0f) {
            offset_x = _frnd((-((looserocks)->half_extent_x)), (looserocks)->half_extent_x);
            offset_y = _frnd((-((looserocks)->half_extent_y)), (looserocks)->half_extent_y);
            offset_z = _frnd((-((looserocks)->half_extent_z)), (looserocks)->half_extent_z);
            _ftformpoint(offset_x, offset_y, offset_z, (ent)->entity, 0);
            (void)_fshotfallingrock(_ftformedx(), _ftformedy(), _ftformedz());
            (looserocks)->spawn_accum = (looserocks)->spawn_accum - 1.0f;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)looserocks);
    __bbObjRelease((BBObj *)av);
    __bbObjRelease((BBObj *)action);
}

/* _ffunc_looserocks_activate @ 0x02b120 (128 B) */
void _ffunc_looserocks_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_looserocks * looserocks = NULL;
    (void)looserocks;
    __bbObjStore(&looserocks, (BBObj *)(((ent)->user_data)->func_looserocks));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)looserocks);
}

/* _ffunc_keyfit_parse @ 0x02b1a0 (640 B) */
void _ffunc_keyfit_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_keyfit * keyfit = NULL;
    (void)keyfit;
    ((ent)->user_data)->class_id = 18;
    __bbObjStore(&((ent)->user_data)->func_keyfit, (BBObj *)((struct _ttfunc_keyfit *)__bbObjNew(&_ttfunc_keyfit_type)));
    __bbObjStore(&keyfit, (BBObj *)(((ent)->user_data)->func_keyfit));
    (keyfit)->item_id = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("item")));
    __bbStrStore(&(keyfit)->no_key_msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("nokeymsg")));
    __bbStrStore(&(keyfit)->clear_msg_key, _fgentitygetfieldvalue(ent, __bbStrConst("clearmsg")));
    (keyfit)->notify_on_fit = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("notify")));
    (keyfit)->locked = 1;
    (keyfit)->touched = 0;
    _fhideentity((ent)->entity);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)keyfit);
}

/* _ffunc_keyfit_delete @ 0x02b420 (144 B) */
void _ffunc_keyfit_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_keyfit * keyfit = NULL;
    (void)keyfit;
    __bbObjStore(&keyfit, (BBObj *)(((ent)->user_data)->func_keyfit));
    __bbObjDelete((BBObj *)(keyfit));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)keyfit);
}

/* _ffunc_keyfit_loop @ 0x02b4b0 (1008 B) */
void _ffunc_keyfit_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_keyfit * keyfit = NULL;
    (void)keyfit;
    int32_t touching = 0;
    (void)touching;
    struct _tavatar * av = NULL;
    (void)av;
    BBStr * t_4;
    BBStr * t_8;
    __bbObjStore(&keyfit, (BBObj *)(((ent)->user_data)->func_keyfit));
    if ((keyfit)->locked != 0) {
        touching = 0;
        __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if (_fentitydistance((av)->entity, (ent)->entity) < 1.2f) {
                if ((keyfit)->touched == 0) {
                    if (_favatardropitem(av, (keyfit)->item_id) != 0) {
                        (keyfit)->locked = 0;
                        _fshowentity((ent)->entity);
                        if (__bbStrCompare(__bbStrLoad(&(keyfit)->clear_msg_key), __bbStrConst("")) != 0) {
                            t_4 = _fmsg(__bbStrLoad(&(keyfit)->clear_msg_key));
                            (void)t_4;
                            (void)_faddscrmessage(t_4, 0.0f, 1);
                        }
                        if ((keyfit)->notify_on_fit != 0) {
                            (void)_fentityshout(ent, __bbStrConst(""));
                        }
                    } else if (__bbStrCompare(__bbStrLoad(&(keyfit)->no_key_msg_key), __bbStrConst("")) != 0) {
                        t_8 = _fmsg(__bbStrLoad(&(keyfit)->no_key_msg_key));
                        (void)t_8;
                        (void)_faddscrmessage(t_8, 0.0f, 1);
                    }
                    (keyfit)->touched = 1;
                }
                touching = 1;
            }
            __bbObjStore(&av, (BBObj *)((av)->next_avatar));
        }
        if (touching == 0) {
            (keyfit)->touched = 0;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)keyfit);
    __bbObjRelease((BBObj *)av);
}

/* _ffunc_keyfit_activate @ 0x02b8a0 (208 B) */
void _ffunc_keyfit_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_keyfit * keyfit = NULL;
    (void)keyfit;
    __bbObjStore(&keyfit, (BBObj *)(((ent)->user_data)->func_keyfit));
    if ((keyfit)->locked == 0) {
        (void)_fentityshout(ent, __bbStrConst(""));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)keyfit);
}

/* _fmonster_ghost_parse @ 0x02b970 (896 B) */
void _fmonster_ghost_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_ghost * ghost = NULL;
    (void)ghost;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 19;
    __bbObjStore(&((ent)->user_data)->monster_ghost, (BBObj *)((struct _ttmonster_ghost *)__bbObjNew(&_ttmonster_ghost_type)));
    __bbObjStore(&ghost, (BBObj *)(((ent)->user_data)->monster_ghost));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 12, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ghost);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_ghost_delete @ 0x02bcf0 (144 B) */
void _fmonster_ghost_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_ghost * ghost = NULL;
    (void)ghost;
    __bbObjStore(&ghost, (BBObj *)(((ent)->user_data)->monster_ghost));
    __bbObjDelete((BBObj *)(ghost));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ghost);
}

/* _fmonster_ghost_loop @ 0x02bd80 (128 B) */
void _fmonster_ghost_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_ghost * ghost = NULL;
    (void)ghost;
    __bbObjStore(&ghost, (BBObj *)(((ent)->user_data)->monster_ghost));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ghost);
}

/* _fmonster_ghost_activate @ 0x02be00 (128 B) */
void _fmonster_ghost_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_ghost * ghost = NULL;
    (void)ghost;
    __bbObjStore(&ghost, (BBObj *)(((ent)->user_data)->monster_ghost));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ghost);
}

/* _fmonster_zombie_parse @ 0x02be80 (896 B) */
void _fmonster_zombie_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_zombie * zombie = NULL;
    (void)zombie;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 20;
    __bbObjStore(&((ent)->user_data)->monster_zombie, (BBObj *)((struct _ttmonster_zombie *)__bbObjNew(&_ttmonster_zombie_type)));
    __bbObjStore(&zombie, (BBObj *)(((ent)->user_data)->monster_zombie));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 13, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)zombie);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_zombie_delete @ 0x02c200 (144 B) */
void _fmonster_zombie_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_zombie * zombie = NULL;
    (void)zombie;
    __bbObjStore(&zombie, (BBObj *)(((ent)->user_data)->monster_zombie));
    __bbObjDelete((BBObj *)(zombie));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)zombie);
}

/* _fmonster_zombie_loop @ 0x02c290 (128 B) */
void _fmonster_zombie_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_zombie * zombie = NULL;
    (void)zombie;
    __bbObjStore(&zombie, (BBObj *)(((ent)->user_data)->monster_zombie));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)zombie);
}

/* _fmonster_zombie_activate @ 0x02c310 (128 B) */
void _fmonster_zombie_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_zombie * zombie = NULL;
    (void)zombie;
    __bbObjStore(&zombie, (BBObj *)(((ent)->user_data)->monster_zombie));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)zombie);
}

/* _ftrigger_count_parse @ 0x02c390 (304 B) */
void _ftrigger_count_parse(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_count * trigger_count = NULL;
    (void)trigger_count;
    ((ent)->user_data)->class_id = 21;
    __bbObjStore(&((ent)->user_data)->trigger_count, (BBObj *)((struct _tttrigger_count *)__bbObjNew(&_tttrigger_count_type)));
    __bbObjStore(&trigger_count, (BBObj *)(((ent)->user_data)->trigger_count));
    (trigger_count)->remaining_count = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("count")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_count);
}

/* _ftrigger_count_delete @ 0x02c4c0 (144 B) */
void _ftrigger_count_delete(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_count * trigger_count = NULL;
    (void)trigger_count;
    __bbObjStore(&trigger_count, (BBObj *)(((ent)->user_data)->trigger_count));
    __bbObjDelete((BBObj *)(trigger_count));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_count);
}

/* _ftrigger_count_loop @ 0x02c550 (128 B) */
void _ftrigger_count_loop(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_count * trigger_count = NULL;
    (void)trigger_count;
    __bbObjStore(&trigger_count, (BBObj *)(((ent)->user_data)->trigger_count));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_count);
}

/* _ftrigger_count_activate @ 0x02c5d0 (288 B) */
void _ftrigger_count_activate(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_count * trigger_count = NULL;
    (void)trigger_count;
    __bbObjStore(&trigger_count, (BBObj *)(((ent)->user_data)->trigger_count));
    if ((trigger_count)->triggered == 0) {
        (trigger_count)->remaining_count = (trigger_count)->remaining_count - 1;
        if ((trigger_count)->remaining_count == 0) {
            (void)_fentityshout(ent, __bbStrConst(""));
            (trigger_count)->triggered = 1;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_count);
}

/* _ffunc_coltype_parse @ 0x02c6f0 (368 B) */
void _ffunc_coltype_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_coltype * coltype = NULL;
    (void)coltype;
    ((ent)->user_data)->class_id = 22;
    __bbObjStore(&((ent)->user_data)->func_coltype, (BBObj *)((struct _ttfunc_coltype *)__bbObjNew(&_ttfunc_coltype_type)));
    __bbObjStore(&coltype, (BBObj *)(((ent)->user_data)->func_coltype));
    (coltype)->col_type = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("type")));
    _fentitytype((ent)->entity, (coltype)->col_type, 0);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)coltype);
}

/* _ffunc_coltype_delete @ 0x02c860 (144 B) */
void _ffunc_coltype_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_coltype * coltype = NULL;
    (void)coltype;
    __bbObjStore(&coltype, (BBObj *)(((ent)->user_data)->func_coltype));
    __bbObjDelete((BBObj *)(coltype));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)coltype);
}

/* _ffunc_coltype_loop @ 0x02c8f0 (128 B) */
void _ffunc_coltype_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_coltype * coltype = NULL;
    (void)coltype;
    __bbObjStore(&coltype, (BBObj *)(((ent)->user_data)->func_coltype));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)coltype);
}

/* _ffunc_coltype_activate @ 0x02c970 (128 B) */
void _ffunc_coltype_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_coltype * coltype = NULL;
    (void)coltype;
    __bbObjStore(&coltype, (BBObj *)(((ent)->user_data)->func_coltype));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)coltype);
}

/* _fmonster_vlad_parse @ 0x02c9f0 (880 B) */
void _fmonster_vlad_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_vlad * vlad = NULL;
    (void)vlad;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 23;
    __bbObjStore(&((ent)->user_data)->monster_vlad, (BBObj *)((struct _ttmonster_vlad *)__bbObjNew(&_ttmonster_vlad_type)));
    __bbObjStore(&vlad, (BBObj *)(((ent)->user_data)->monster_vlad));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 15, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbStrStore(&(vlad)->path_name, _fgentitygetfieldvalue(ent, __bbStrConst("path")));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(ent));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)vlad);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_vlad_delete @ 0x02cd60 (144 B) */
void _fmonster_vlad_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_vlad * vlad = NULL;
    (void)vlad;
    __bbObjStore(&vlad, (BBObj *)(((ent)->user_data)->monster_vlad));
    __bbObjDelete((BBObj *)(vlad));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)vlad);
}

/* _fmonster_vlad_loop @ 0x02cdf0 (128 B) */
void _fmonster_vlad_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_vlad * vlad = NULL;
    (void)vlad;
    __bbObjStore(&vlad, (BBObj *)(((ent)->user_data)->monster_vlad));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)vlad);
}

/* _fmonster_vlad_activate @ 0x02ce70 (128 B) */
void _fmonster_vlad_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_vlad * vlad = NULL;
    (void)vlad;
    __bbObjStore(&vlad, (BBObj *)(((ent)->user_data)->monster_vlad));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)vlad);
}

/* _fpath_point_parse @ 0x02cef0 (304 B) */
void _fpath_point_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttpath_point * path_point = NULL;
    (void)path_point;
    ((ent)->user_data)->class_id = 24;
    __bbObjStore(&((ent)->user_data)->path_point, (BBObj *)((struct _ttpath_point *)__bbObjNew(&_ttpath_point_type)));
    __bbObjStore(&path_point, (BBObj *)(((ent)->user_data)->path_point));
    __bbStrStore(&(path_point)->path_type, _fgentitygetfieldvalue(ent, __bbStrConst("type")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)path_point);
}

/* _fpath_point_delete @ 0x02d020 (144 B) */
void _fpath_point_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttpath_point * path_point = NULL;
    (void)path_point;
    __bbObjStore(&path_point, (BBObj *)(((ent)->user_data)->path_point));
    __bbObjDelete((BBObj *)(path_point));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)path_point);
}

/* _fpath_point_loop @ 0x02d0b0 (128 B) */
void _fpath_point_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttpath_point * path_point = NULL;
    (void)path_point;
    __bbObjStore(&path_point, (BBObj *)(((ent)->user_data)->path_point));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)path_point);
}

/* _fpath_point_activate @ 0x02d130 (128 B) */
void _fpath_point_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttpath_point * path_point = NULL;
    (void)path_point;
    __bbObjStore(&path_point, (BBObj *)(((ent)->user_data)->path_point));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)path_point);
}

/* _fassemblypath @ 0x02d1b0 (912 B) */
struct _twaypoint * _fassemblypath(struct _tglworld * world, BBStr * path_type) {
    (void)world;
    (void)path_type;
    struct _twaypoint * _ret = NULL;
    struct _twaypoint * head = NULL;
    (void)head;
    struct _twaypoint * tail = NULL;
    (void)tail;
    struct _tgentity * ent = NULL;
    (void)ent;
    struct _twaypoint * wp = NULL;
    (void)wp;
    __bbObjStore(&head, NULL);
    __bbObjStore(&tail, NULL);
    __bbObjStore(&ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(ent), NULL) != 0) {
        if (((ent)->user_data)->class_id == 24) {
            if (__bbStrCompare(__bbStrLoad(&(((ent)->user_data)->path_point)->path_type), __bbStrLoad(&path_type)) == 0) {
                __bbObjStore(&wp, (BBObj *)((struct _twaypoint *)__bbObjNew(&_twaypoint_type)));
                (wp)->x = _fentityx((ent)->entity, 1);
                (wp)->y = _fentityy((ent)->entity, 1);
                (wp)->z = _fentityz((ent)->entity, 1);
                if (__bbObjCompare((BBObj *)(head), NULL) == 0) {
                    __bbObjStore(&head, (BBObj *)(wp));
                } else {
                    __bbObjStore(&(tail)->next_waypoint, (BBObj *)(wp));
                }
                __bbObjStore(&tail, (BBObj *)(wp));
            }
        }
        __bbObjStore(&ent, (BBObj *)((ent)->next_entity));
    }
    _ret = head;
    goto L_leave;
L_leave:;
    __bbStrRelease(path_type);
    __bbObjRelease((BBObj *)head);
    __bbObjRelease((BBObj *)tail);
    __bbObjRelease((BBObj *)ent);
    __bbObjRelease((BBObj *)wp);
    return _ret;
}

/* _fgetnearestwaypoint @ 0x02d540 (608 B) */
struct _twaypoint * _fgetnearestwaypoint(struct _twaypoint * waypoints, float x, float y, float z) {
    (void)waypoints;
    (void)x;
    (void)y;
    (void)z;
    struct _twaypoint * _ret = NULL;
    struct _twaypoint * cur = NULL;
    (void)cur;
    struct _twaypoint * nearest = NULL;
    (void)nearest;
    float min_dist = 0.0f;
    (void)min_dist;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    __bbObjStore(&cur, (BBObj *)(waypoints));
    __bbObjStore(&nearest, NULL);
    min_dist = 99999.0f;
    while (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        dx = (cur)->x - x;
        dy = (cur)->y - y;
        dz = (cur)->z - z;
        dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
        if (dist < min_dist) {
            min_dist = dist;
            __bbObjStore(&nearest, (BBObj *)(cur));
        }
        __bbObjStore(&cur, (BBObj *)((cur)->next_waypoint));
    }
    _ret = nearest;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    __bbObjRelease((BBObj *)nearest);
    return _ret;
}

/* _ffunc_env_parse @ 0x02d7a0 (704 B) */
void _ffunc_env_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_env * env = NULL;
    (void)env;
    BBStr * t_2;
    BBStr * t_10;
    ((ent)->user_data)->class_id = 25;
    __bbObjStore(&((ent)->user_data)->func_env, (BBObj *)((struct _ttfunc_env *)__bbObjNew(&_ttfunc_env_type)));
    __bbObjStore(&env, (BBObj *)(((ent)->user_data)->func_env));
    t_2 = _fgentitygetfieldvalue(ent, __bbStrConst("color"));
    (void)t_2;
    (void)_fparsestring(t_2, __bbStrConst(" "));
    (env)->fog_r = __bbStrToFloat(_fgetparsedstring(0));
    (env)->fog_g = __bbStrToFloat(_fgetparsedstring(1));
    (env)->fog_b = __bbStrToFloat(_fgetparsedstring(2));
    t_10 = _fgentitygetfieldvalue(ent, __bbStrConst("ranges"));
    (void)t_10;
    (void)_fparsestring(t_10, __bbStrConst(" "));
    (env)->fog_near = __bbStrToFloat(_fgetparsedstring(0));
    (env)->fog_far = __bbStrToFloat(_fgetparsedstring(1));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)env);
}

/* _ffunc_env_delete @ 0x02da60 (144 B) */
void _ffunc_env_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_env * env = NULL;
    (void)env;
    __bbObjStore(&env, (BBObj *)(((ent)->user_data)->func_env));
    __bbObjDelete((BBObj *)(env));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)env);
}

/* _ffunc_env_loop @ 0x02daf0 (1280 B) */
void _ffunc_env_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_env * env = NULL;
    (void)env;
    struct _tglworld * world = NULL;
    (void)world;
    __bbObjStore(&env, (BBObj *)(((ent)->user_data)->func_env));
    __bbObjStore(&world, (BBObj *)((ent)->world));
    if (_fgentityspheretest(ent, _fentityx((world)->camera, 1), _fentityy((world)->camera, 1), _fentityz((world)->camera, 1), 0.001f) != 0) {
        if ((env)->active == 0) {
            (env)->active = 1;
            _fcamerafogmode((world)->camera, 1);
            _fcamerafogcolor((world)->camera, (env)->fog_r, (env)->fog_g, (env)->fog_b);
            _fcamerafogrange((world)->camera, (env)->fog_near, (env)->fog_far);
            _fcameraclscolor((_vgcurglworld)->camera, (env)->fog_r, (env)->fog_g, (env)->fog_b);
            _fcamerarange((_vgcurglworld)->camera, ((_vgcurglworld)->env)->cam_near, ((env)->fog_far + 1.0f));
        }
    } else if ((env)->active != 0) {
        (env)->active = 0;
        _fcamerafogmode((world)->camera, ((world)->env)->fog_mode);
        _fcamerafogcolor((world)->camera, ((world)->env)->fog_r, ((world)->env)->fog_g, ((world)->env)->fog_b);
        _fcamerafogrange((world)->camera, ((world)->env)->fog_near, ((world)->env)->fog_far);
        _fcameraclscolor((_vgcurglworld)->camera, ((_vgcurglworld)->env)->cls_r, ((_vgcurglworld)->env)->cls_g, ((_vgcurglworld)->env)->cls_b);
        _fcamerarange((_vgcurglworld)->camera, ((_vgcurglworld)->env)->cam_near, ((_vgcurglworld)->env)->cam_far);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)env);
    __bbObjRelease((BBObj *)world);
}

/* _ffunc_env_activate @ 0x02dff0 (128 B) */
void _ffunc_env_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_env * env = NULL;
    (void)env;
    __bbObjStore(&env, (BBObj *)(((ent)->user_data)->func_env));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)env);
}

/* _ffunc_glass_parse @ 0x02e070 (320 B) */
void _ffunc_glass_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_glass * glass = NULL;
    (void)glass;
    ((ent)->user_data)->class_id = 26;
    __bbObjStore(&((ent)->user_data)->func_glass, (BBObj *)((struct _ttfunc_glass *)__bbObjNew(&_ttfunc_glass_type)));
    __bbObjStore(&glass, (BBObj *)(((ent)->user_data)->func_glass));
    _fentitypickmode((ent)->entity, 2, 1);
    ((ent)->user_data)->health = 5.0f;
    ((ent)->user_data)->dmg_types = 1;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)glass);
}

/* _ffunc_glass_delete @ 0x02e1b0 (144 B) */
void _ffunc_glass_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_glass * glass = NULL;
    (void)glass;
    __bbObjStore(&glass, (BBObj *)(((ent)->user_data)->func_glass));
    __bbObjDelete((BBObj *)(glass));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)glass);
}

/* _ffunc_glass_loop @ 0x02e240 (1312 B) */
void _ffunc_glass_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_glass * glass = NULL;
    (void)glass;
    struct _tglworld * world = NULL;
    (void)world;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&glass, (BBObj *)(((ent)->user_data)->func_glass));
    if (((ent)->user_data)->health < 0.0f) {
        ((ent)->user_data)->health = 0.0f;
        _fhideentity((ent)->entity);
        __bbObjStore(&world, (BBObj *)((ent)->world));
        ((world)->env)->ambient_r = ((world)->env)->ambient_r + 10.0f;
        if (((world)->env)->ambient_r > 255.0f) {
            ((world)->env)->ambient_r = 255.0f;
        }
        ((world)->env)->ambient_g = ((world)->env)->ambient_g + 10.0f;
        if (((world)->env)->ambient_g > 255.0f) {
            ((world)->env)->ambient_g = 255.0f;
        }
        ((world)->env)->ambient_b = ((world)->env)->ambient_b + 10.0f;
        if (((world)->env)->ambient_b > 255.0f) {
            ((world)->env)->ambient_b = 255.0f;
        }
        _fambientlight(((_vgcurglworld)->env)->ambient_r, ((_vgcurglworld)->env)->ambient_g, ((_vgcurglworld)->env)->ambient_b);
        __bbObjStore(&emitter, (BBObj *)(_fcreatebrokenglassemitter((ent)->entity)));
        (void)_femitterplay(emitter, 0.5f, 0);
        __bbObjStore(&av, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(av), NULL) != 0) {
            if ((av)->avatar_class == 15) {
                (void)_favatarhurt(av, 1000.0f, 3);
            }
            __bbObjStore(&av, (BBObj *)((av)->next_avatar));
        }
        (void)_fplaygsound((_vg_res)->glass_break_sound, (ent)->entity, 0.0f, 1.0f, 0.0f, 0);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)glass);
    __bbObjRelease((BBObj *)world);
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)av);
}

/* _ffunc_glass_activate @ 0x02e760 (128 B) */
void _ffunc_glass_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_glass * glass = NULL;
    (void)glass;
    __bbObjStore(&glass, (BBObj *)(((ent)->user_data)->func_glass));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)glass);
}

/* _fcreatebrokenglassemitter @ 0x02e7e0 (656 B) */
struct _ttemitter * _fcreatebrokenglassemitter(int32_t parent) {
    (void)parent;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetglasspiecesprite();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.1f, 0.30000001f, 0.1f, 0.2f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 0.5f, 1.0f);
    (void)_fparticledefalphas(particle_def, 1.0f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.0f);
    (void)_fparticledefchaos(particle_def, 0.0f);
    (void)_femittersetrate(emitter, 50.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.5f, 3.0f, 0.5f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, -1.0f, 0.1f, 0.1f, 0.2f);
    (void)_femittersetglobalspeed(emitter, 0.0f, -9.8000002f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _ffunc_portal_parse @ 0x02ea70 (880 B) */
void _ffunc_portal_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_portal * portal = NULL;
    (void)portal;
    int32_t sphere = 0;
    (void)sphere;
    int32_t preload_mesh = 0;
    (void)preload_mesh;
    ((ent)->user_data)->class_id = 27;
    __bbObjStore(&((ent)->user_data)->func_portal, (BBObj *)((struct _ttfunc_portal *)__bbObjNew(&_ttfunc_portal_type)));
    __bbObjStore(&portal, (BBObj *)(((ent)->user_data)->func_portal));
    sphere = _fcreatesphere(3, (ent)->entity);
    _fentityparent(sphere, 0, 1);
    _ffreeentity((ent)->entity);
    (ent)->entity = sphere;
    _fentityalpha((ent)->entity, 0.0f);
    _fentitypickmode((ent)->entity, 2, 1);
    _fentitytype((ent)->entity, 2, 1);
    ((ent)->user_data)->dmg_types = 1;
    (portal)->sprite_entity = _fcreatesprite((ent)->entity);
    _fentityfx((portal)->sprite_entity, 9);
    _fentityblend((portal)->sprite_entity, 3);
    _fscalesprite((portal)->sprite_entity, 3.0f, 3.0f);
    (portal)->anim_texture = _floadanimtexture(__bbStrConst("gfx\\portal.png"), 11, 64, 64, 0, 4);
    (portal)->spawn_timer = 6.0f;
    ((ent)->user_data)->health = 160.0f;
    (portal)->prev_health = 160.0f;
    preload_mesh = _fcopyentity(_fgetzombiemesh(), 0);
    _ffreeentity(preload_mesh);
    preload_mesh = _fgetghostmesh();
    _ffreeentity(preload_mesh);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)portal);
}

/* _ffunc_portal_delete @ 0x02ede0 (160 B) */
void _ffunc_portal_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_portal * portal = NULL;
    (void)portal;
    __bbObjStore(&portal, (BBObj *)(((ent)->user_data)->func_portal));
    _ffreetexture((portal)->anim_texture);
    __bbObjDelete((BBObj *)(portal));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)portal);
}

/* _ffunc_portal_loop @ 0x02ee80 (2928 B) */
int32_t _ffunc_portal_loop(struct _tgentity * ent) {
    (void)ent;
    int32_t _ret = 0;
    struct _ttfunc_portal * portal = NULL;
    (void)portal;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    float hurt_progress = 0.0f;
    (void)hurt_progress;
    float sprite_scale = 0.0f;
    (void)sprite_scale;
    int32_t avatar_class = 0;
    (void)avatar_class;
    float spawn_x = 0.0f;
    (void)spawn_x;
    float spawn_y = 0.0f;
    (void)spawn_y;
    float spawn_z = 0.0f;
    (void)spawn_z;
    __bbObjStore(&portal, (BBObj *)(((ent)->user_data)->func_portal));
    if ((portal)->destroyed != 0) {
        _ret = 0;
        goto L_leave;
    }
    (portal)->frame_accum = (_vg_fdeltatime * 20.0f) + (portal)->frame_accum;
    while ((portal)->frame_accum >= 1.0f) {
        (portal)->cur_frame = (portal)->cur_frame + 1;
        if ((portal)->cur_frame > 3) {
            (portal)->cur_frame = 0;
        }
        _fentitytexture((portal)->sprite_entity, (portal)->anim_texture, (portal)->cur_frame, 0);
        (portal)->frame_accum = (portal)->frame_accum - 1.0f;
    }
    if ((portal)->prev_health != ((ent)->user_data)->health) {
        (portal)->hurt_timer = 2.0f;
        (portal)->prev_health = ((ent)->user_data)->health;
        for (i = 0; i <= 3; i = i + 1) {
            if ((portal)->spawned_handles[i] != 0) {
                __bbObjStore(&av, (BBObj *)((struct _tavatar *)__bbObjFromHandle((portal)->spawned_handles[i], &_tavatar_type)));
                if (__bbObjCompare((BBObj *)(av), NULL) != 0) {
                    (void)_favatarhurt(av, 10.0f, 4);
                }
            }
        }
    }
    if (((ent)->user_data)->health < 0.0f) {
        (portal)->hurt_timer = 2.0f;
        (portal)->prev_health = 0.0f;
        ((ent)->user_data)->health = 0.0f;
    }
    if ((portal)->hurt_timer != 0.0f) {
        (portal)->hurt_timer = (portal)->hurt_timer - _vg_fdeltatime;
        if ((portal)->hurt_timer < 0.0f) {
            (portal)->hurt_timer = 0.0f;
        }
        hurt_progress = 1.0f - ((portal)->hurt_timer / 2.0f);
        _fentityalpha((portal)->sprite_entity, (1.0f - _fsin((hurt_progress * 180.0f))));
        if (hurt_progress <= 0.5f) {
            if (((ent)->user_data)->health == 0.0f) {
                (portal)->destroyed = 1;
                (void)_fentityshout(ent, __bbStrConst(""));
                _fhideentity((portal)->sprite_entity);
                _fhideentity((ent)->entity);
                _ret = 0;
                goto L_leave;
            }
            sprite_scale = ((((ent)->user_data)->health / 160.0f) * 3.0f) + 0.5f;
            _fscalesprite((portal)->sprite_entity, sprite_scale, sprite_scale);
        }
    }
    if ((portal)->spawned_count < 4) {
        if ((portal)->spawn_timer == 0.0f) {
            avatar_class = 13;
            if (_frand(0, 100) > 80) {
                avatar_class = 12;
            }
            __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, avatar_class, NULL)));
            if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
                __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
            }
            spawn_x = _fentityx((ent)->entity, 1) + (float)(_frand((-3), 3));
            spawn_y = _fentityy((ent)->entity, 1) - 0.5f;
            spawn_z = _fentityz((ent)->entity, 1) + (float)(_frand((-3), 3));
            (void)_fpositionavatar(av, spawn_x, spawn_y, spawn_z);
            (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
            (void)_fspawneffect(spawn_x, spawn_y, spawn_z);
            (portal)->spawned_count = (portal)->spawned_count + 1;
            (portal)->spawn_timer = 6.0f;
            for (i = 0; i <= 3; i = i + 1) {
                if ((portal)->spawned_handles[i] == 0) {
                    (portal)->spawned_handles[i] = __bbObjToHandle((BBObj *)(av));
                    break;
                }
            }
        } else {
            (portal)->spawn_timer = (portal)->spawn_timer - _vg_fdeltatime;
            if ((portal)->spawn_timer < 0.0f) {
                (portal)->spawn_timer = 0.0f;
            }
        }
    }
    for (i = 0; i <= 3; i = i + 1) {
        if ((portal)->spawned_handles[i] != 0) {
            __bbObjStore(&av, (BBObj *)((struct _tavatar *)__bbObjFromHandle((portal)->spawned_handles[i], &_tavatar_type)));
            if (__bbObjCompare((BBObj *)(av), NULL) == 0) {
                (portal)->spawned_handles[i] = 0;
                (portal)->spawned_count = (portal)->spawned_count - 1;
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)portal);
    __bbObjRelease((BBObj *)av);
    return _ret;
}

/* _ffunc_portal_activate @ 0x02f9f0 (128 B) */
void _ffunc_portal_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_portal * portal = NULL;
    (void)portal;
    __bbObjStore(&portal, (BBObj *)(((ent)->user_data)->func_portal));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)portal);
}

/* _fmonster_batdemon_parse @ 0x02fa70 (1008 B) */
void _fmonster_batdemon_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_batdemon * batdemon = NULL;
    (void)batdemon;
    struct _tavatar * av = NULL;
    (void)av;
    ((ent)->user_data)->class_id = 28;
    __bbObjStore(&((ent)->user_data)->monster_batdemon, (BBObj *)((struct _ttmonster_batdemon *)__bbObjNew(&_ttmonster_batdemon_type)));
    __bbObjStore(&batdemon, (BBObj *)(((ent)->user_data)->monster_batdemon));
    __bbObjStore(&av, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 14, NULL)));
    if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(av));
    }
    (void)_fpositionavatar(av, _fentityx((ent)->entity, 1), _fentityy((ent)->entity, 1), _fentityz((ent)->entity, 1));
    (void)_frotateavatar(av, _fentitypitch((ent)->entity, 0), _fentityyaw((ent)->entity, 0), _fentityroll((ent)->entity, 0));
    __bbStrStore(&(batdemon)->path_name, _fgentitygetfieldvalue(ent, __bbStrConst("path")));
    __bbObjStore(&(av)->ai_gentity, (BBObj *)(ent));
    __bbObjStore(&(av)->box_gentity, (BBObj *)(_ffindgentity((ent)->world, _fgentitygetfieldvalue(ent, __bbStrConst("box")))));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)batdemon);
    __bbObjRelease((BBObj *)av);
}

/* _fmonster_batdemon_delete @ 0x02fe60 (144 B) */
void _fmonster_batdemon_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_batdemon * batdemon = NULL;
    (void)batdemon;
    __bbObjStore(&batdemon, (BBObj *)(((ent)->user_data)->monster_batdemon));
    __bbObjDelete((BBObj *)(batdemon));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)batdemon);
}

/* _fmonster_batdemon_loop @ 0x02fef0 (128 B) */
void _fmonster_batdemon_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_batdemon * batdemon = NULL;
    (void)batdemon;
    __bbObjStore(&batdemon, (BBObj *)(((ent)->user_data)->monster_batdemon));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)batdemon);
}

/* _fmonster_batdemon_activate @ 0x02ff70 (128 B) */
void _fmonster_batdemon_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttmonster_batdemon * batdemon = NULL;
    (void)batdemon;
    __bbObjStore(&batdemon, (BBObj *)(((ent)->user_data)->monster_batdemon));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)batdemon);
}

/* _ffunc_endgame_parse @ 0x02fff0 (224 B) */
void _ffunc_endgame_parse(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_endgame * func_endgame = NULL;
    (void)func_endgame;
    ((ent)->user_data)->class_id = 29;
    __bbObjStore(&((ent)->user_data)->func_endgame, (BBObj *)((struct _ttfunc_endgame *)__bbObjNew(&_ttfunc_endgame_type)));
    __bbObjStore(&func_endgame, (BBObj *)(((ent)->user_data)->func_endgame));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)func_endgame);
}

/* _ffunc_endgame_delete @ 0x0300d0 (176 B) */
void _ffunc_endgame_delete(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_endgame * func_endgame = NULL;
    (void)func_endgame;
    __bbObjStore(&func_endgame, (BBObj *)(((ent)->user_data)->func_endgame));
    if (_vg_showcredits != 0) {
        (void)_fscrolltext_finalize();
        _vg_showcredits = 0;
    }
    __bbObjDelete((BBObj *)(func_endgame));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)func_endgame);
}

/* _ffunc_endgame_loop @ 0x030180 (880 B) */
void _ffunc_endgame_loop(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_endgame * func_endgame = NULL;
    (void)func_endgame;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&func_endgame, (BBObj *)(((ent)->user_data)->func_endgame));
    if ((func_endgame)->state == 0) {
        for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
            __bbObjStore(&av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
            if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                _fsoundsysoff();
                (void)_fsoundsyson();
                (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s11"));
                (void)_fresumegame();
                (func_endgame)->state = 1;
                (void)_ffullhudalpha(0.60000002f);
                _ffullhudcolor(0.0f, 0.0f, 0.0f);
                (void)_flockfullhud();
                (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\theend.ogg"), 1.0f);
            }
        }
    } else if ((func_endgame)->state == 1) {
        (void)_fscrolltext_initialize(0.02f, 0, (_fgraphicswidth() >> 1));
        _vg_showcredits = 1;
        (func_endgame)->state = 2;
    } else if ((func_endgame)->state == 2) {
        if (_vg_showcredits == 0) {
            (func_endgame)->state = 3;
        }
    } else {
        (void)_fscrolltext_finalize();
        (void)_fendgame();
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)func_endgame);
    __bbObjRelease((BBObj *)av);
}

/* _ffunc_endgame_activate @ 0x0304f0 (128 B) */
void _ffunc_endgame_activate(struct _tgentity * ent) {
    (void)ent;
    struct _ttfunc_endgame * func_endgame = NULL;
    (void)func_endgame;
    __bbObjStore(&func_endgame, (BBObj *)(((ent)->user_data)->func_endgame));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)func_endgame);
}

/* _ftrigger_spawnlevel_parse @ 0x030570 (304 B) */
void _ftrigger_spawnlevel_parse(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_spawnlevel * trigger_spawnlevel = NULL;
    (void)trigger_spawnlevel;
    ((ent)->user_data)->class_id = 30;
    __bbObjStore(&((ent)->user_data)->trigger_spawnlevel, (BBObj *)((struct _tttrigger_spawnlevel *)__bbObjNew(&_tttrigger_spawnlevel_type)));
    __bbObjStore(&trigger_spawnlevel, (BBObj *)(((ent)->user_data)->trigger_spawnlevel));
    (trigger_spawnlevel)->spawn_level = __bbStrToInt(_fgentitygetfieldvalue(ent, __bbStrConst("level")));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_spawnlevel);
}

/* _ftrigger_spawnlevel_delete @ 0x0306a0 (144 B) */
void _ftrigger_spawnlevel_delete(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_spawnlevel * trigger_spawnlevel = NULL;
    (void)trigger_spawnlevel;
    __bbObjStore(&trigger_spawnlevel, (BBObj *)(((ent)->user_data)->trigger_spawnlevel));
    __bbObjDelete((BBObj *)(trigger_spawnlevel));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_spawnlevel);
}

/* _ftrigger_spawnlevel_loop @ 0x030730 (592 B) */
void _ftrigger_spawnlevel_loop(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_spawnlevel * trigger_spawnlevel = NULL;
    (void)trigger_spawnlevel;
    int32_t i = 0;
    (void)i;
    struct _tavatar * av = NULL;
    (void)av;
    __bbObjStore(&trigger_spawnlevel, (BBObj *)(((ent)->user_data)->trigger_spawnlevel));
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((av)->spawn_level < (trigger_spawnlevel)->spawn_level) {
            if (_fgentityspheretest(ent, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) != 0) {
                (av)->spawn_level = (trigger_spawnlevel)->spawn_level;
                (_vg_game)->spawn_level = (trigger_spawnlevel)->spawn_level;
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_spawnlevel);
    __bbObjRelease((BBObj *)av);
}

/* _ftrigger_spawnlevel_activate @ 0x030980 (128 B) */
void _ftrigger_spawnlevel_activate(struct _tgentity * ent) {
    (void)ent;
    struct _tttrigger_spawnlevel * trigger_spawnlevel = NULL;
    (void)trigger_spawnlevel;
    __bbObjStore(&trigger_spawnlevel, (BBObj *)(((ent)->user_data)->trigger_spawnlevel));
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)trigger_spawnlevel);
}
