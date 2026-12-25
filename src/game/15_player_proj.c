/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 15_player_proj (functions 494..527) */
#include "vog_funcs.h"

/* _fcreateplayer @ 0x043dc0 (496 B) */
struct _tplayer * _fcreateplayer(struct _tplayer * player_list, BBStr * name, int32_t id) {
    (void)player_list;
    (void)name;
    (void)id;
    struct _tplayer * _ret = NULL;
    struct _tplayer * new_player = NULL;
    (void)new_player;
    struct _tplayer * cur_player = NULL;
    (void)cur_player;
    __bbObjStore(&new_player, (BBObj *)((struct _tplayer *)__bbObjNew(&_tplayer_type)));
    __bbStrStore(&(new_player)->name, __bbStrLoad(&name));
    if (id == 0) {
        id = _fmakeguid8();
    }
    (new_player)->id = id;
    __bbObjStore(&cur_player, (BBObj *)(player_list));
    if (__bbObjCompare((BBObj *)(cur_player), NULL) != 0) {
        while (__bbObjCompare((BBObj *)((cur_player)->next_player), NULL) != 0) {
            __bbObjStore(&cur_player, (BBObj *)((cur_player)->next_player));
        }
        __bbObjStore(&(cur_player)->next_player, (BBObj *)(new_player));
    }
    _ret = new_player;
    goto L_leave;
L_leave:;
    __bbStrRelease(name);
    __bbObjRelease((BBObj *)new_player);
    __bbObjRelease((BBObj *)cur_player);
    return _ret;
}

/* _fdeleteplayer @ 0x043fb0 (448 B) */
struct _tplayer * _fdeleteplayer(struct _tplayer * player_list, struct _tplayer * target_player) {
    (void)player_list;
    (void)target_player;
    struct _tplayer * _ret = NULL;
    struct _tplayer * cur_player = NULL;
    (void)cur_player;
    __bbObjStore(&cur_player, (BBObj *)(player_list));
    if (__bbObjCompare((BBObj *)(cur_player), NULL) != 0) {
        if (__bbObjCompare((BBObj *)(target_player), (BBObj *)(cur_player)) == 0) {
            player_list = (target_player)->next_player;
            __bbObjDelete((BBObj *)(target_player));
        } else {
            while (__bbObjCompare((BBObj *)((cur_player)->next_player), NULL) != 0) {
                if (__bbObjCompare((BBObj *)((cur_player)->next_player), (BBObj *)(target_player)) == 0) {
                    __bbObjStore(&(cur_player)->next_player, (BBObj *)((target_player)->next_player));
                    __bbObjDelete((BBObj *)(target_player));
                    break;
                }
                __bbObjStore(&cur_player, (BBObj *)((cur_player)->next_player));
            }
        }
    }
    _ret = player_list;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_player);
    return _ret;
}

/* _fgetuniqueplayername @ 0x044170 (1152 B) */
BBStr * _fgetuniqueplayername(struct _tplayer * player_list, BBStr * name) {
    (void)player_list;
    (void)name;
    BBStr * _ret = NULL;
    struct _tplayer * existing_player = NULL;
    (void)existing_player;
    BBStr * suffix = NULL;
    (void)suffix;
    int32_t zero_pos = 0;
    (void)zero_pos;
    int32_t suffix_num = 0;
    (void)suffix_num;
    BBStr * suffix_str = NULL;
    (void)suffix_str;
    __bbObjStore(&existing_player, (BBObj *)(_fgetplayerbyname(player_list, _flower(__bbStrLoad(&name)))));
    while (__bbObjCompare((BBObj *)(existing_player), NULL) != 0) {
        __bbStrStore(&suffix, __bbStrConst("001"));
        zero_pos = _finstr(__bbStrLoad(&name), __bbStrConst("0"), 1);
        if (zero_pos != 0) {
            suffix_num = __bbStrToInt(_fmid(__bbStrLoad(&name), zero_pos, (-1)));
            suffix_num = suffix_num + 1;
            __bbStrStore(&suffix_str, __bbStrFromInt(suffix_num));
            __bbStrStore(&name, _fmid(__bbStrLoad(&name), 1, (zero_pos - 1)));
            __bbStrStore(&suffix, __bbStrConcat(_fstring(__bbStrConst("0"), (3 - _flen(__bbStrLoad(&suffix_str)))), __bbStrLoad(&suffix_str)));
        }
        __bbStrStore(&name, __bbStrConcat(__bbStrLoad(&name), __bbStrLoad(&suffix)));
        __bbObjStore(&existing_player, (BBObj *)(_fgetplayerbyname(player_list, _flower(__bbStrLoad(&name)))));
    }
    _ret = __bbStrLoad(&name);
    goto L_leave;
L_leave:;
    __bbStrRelease(name);
    __bbStrRelease(suffix);
    __bbStrRelease(suffix_str);
    __bbObjRelease((BBObj *)existing_player);
    return _ret;
}

/* _fgetplayeravatarbyclass @ 0x0445f0 (176 B) */
struct _tavatar * _fgetplayeravatarbyclass(struct _tplayer * plr, int32_t avatar_class) {
    (void)plr;
    (void)avatar_class;
    int32_t i = 0;
    (void)i;
    while (i <= ((plr)->avatar_count - 1)) {
        if (((plr)->avatars[i])->avatar_class == avatar_class) {
            return (plr)->avatars[i];
        }
        i = i + 1;
    }
    return NULL;
}

/* _fgetplayerbyname @ 0x0446a0 (336 B) */
struct _tplayer * _fgetplayerbyname(struct _tplayer * player_list, BBStr * name) {
    (void)player_list;
    (void)name;
    struct _tplayer * _ret = NULL;
    struct _tplayer * cur_player = NULL;
    (void)cur_player;
    __bbObjStore(&cur_player, (BBObj *)(player_list));
    while (__bbObjCompare((BBObj *)(cur_player), NULL) != 0) {
        if (__bbStrCompare(__bbStrLoad(&(cur_player)->name), __bbStrLoad(&name)) == 0) {
            _ret = cur_player;
            goto L_leave;
        }
        __bbObjStore(&cur_player, (BBObj *)((cur_player)->next_player));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbStrRelease(name);
    __bbObjRelease((BBObj *)cur_player);
    return _ret;
}

/* _fgetplayerbyid @ 0x0447f0 (240 B) */
struct _tplayer * _fgetplayerbyid(struct _tplayer * player_list, int32_t id) {
    (void)player_list;
    (void)id;
    struct _tplayer * _ret = NULL;
    struct _tplayer * cur_player = NULL;
    (void)cur_player;
    __bbObjStore(&cur_player, (BBObj *)(player_list));
    while (__bbObjCompare((BBObj *)(cur_player), NULL) != 0) {
        if ((cur_player)->id == id) {
            _ret = cur_player;
            goto L_leave;
        }
        __bbObjStore(&cur_player, (BBObj *)((cur_player)->next_player));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_player);
    return _ret;
}

/* _fcreatemanabolt @ 0x0448e0 (416 B) */
struct _tmanabolt * _fcreatemanabolt(int32_t supercharged) {
    (void)supercharged;
    struct _tmanabolt * _ret = NULL;
    struct _tmanabolt * bolt = NULL;
    (void)bolt;
    __bbObjStore(&bolt, (BBObj *)((struct _tmanabolt *)__bbObjNew(&_tmanabolt_type)));
    (bolt)->entity = _fcopyentity((_vg_res)->manabolt_mesh, 0);
    __bbObjStore(&(bolt)->trail_emitter, (BBObj *)(_fcreatemanaboltemitter((bolt)->entity)));
    (void)_femitterplay((bolt)->trail_emitter, 9999999.0f, 0);
    (bolt)->supercharged = supercharged;
    if ((bolt)->supercharged != 0) {
        _fscaleentity((bolt)->entity, 2.5f, 2.5f, 2.5f, 0);
    }
    _ret = bolt;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
    return _ret;
}

/* _fshotmanabolt @ 0x044a80 (240 B) */
int32_t _fshotmanabolt(struct _tmanabolt * bolt, float x, float y, float z, float dir_x, float dir_y, float dir_z) {
    (void)bolt;
    (void)x;
    (void)y;
    (void)z;
    (void)dir_x;
    (void)dir_y;
    (void)dir_z;
    _fhideentity((bolt)->entity);
    _fpositionentity((bolt)->entity, x, y, z, 0);
    _faligntovector((bolt)->entity, dir_x, dir_y, dir_z, 3, 1.0f);
    _fshowentity((bolt)->entity);
    (bolt)->launched = 1;
    (bolt)->life = 2.0f;
    return 0;
}

/* _fdestroymanabolt @ 0x044b70 (192 B) */
int32_t _fdestroymanabolt(struct _tmanabolt * bolt) {
    (void)bolt;
    if (__bbObjCompare((BBObj *)((bolt)->seek_emitter), NULL) != 0) {
        (void)_femittersetseek((bolt)->seek_emitter, 0, 0.0f);
    }
    (void)_femitterstop((bolt)->trail_emitter);
    _ffreeentity((bolt)->entity);
    __bbObjDelete((BBObj *)(bolt));
    return 0;
}

/* _fupdatemanabolts @ 0x044c30 (1744 B) */
void _fupdatemanabolts(int32_t check_collisions) {
    (void)check_collisions;
    struct _tmanabolt * bolt = NULL;
    (void)bolt;
    struct _ttemitter * hit_emitter = NULL;
    (void)hit_emitter;
    struct _tgentity * hit_entity = NULL;
    (void)hit_entity;
    struct _tavatar * hit_avatar = NULL;
    (void)hit_avatar;
    for (int32_t _each_1 = __bbObjEachFirst(&bolt, &_tmanabolt_type); _each_1; _each_1 = __bbObjEachNext(&bolt)) {
        if ((bolt)->launched != 0) {
            if (check_collisions != 0) {
                if (_fcountcollisions((bolt)->entity) > 0) {
                    __bbObjStore(&hit_emitter, NULL);
                    __bbObjStore(&hit_entity, (BBObj *)(_ffindgentitybyent((_vg_game)->world, _fcollisionentity((bolt)->entity, 1))));
                    if (__bbObjCompare((BBObj *)(hit_entity), NULL) != 0) {
                        if ((bolt)->supercharged != 0) {
                            (void)_fentityhurt(hit_entity, 100.0f, 2);
                        } else {
                            (void)_fentityhurt(hit_entity, 20.0f, 1);
                        }
                    } else {
                        __bbObjStore(&hit_avatar, (BBObj *)(_fgetavatarbyentity((_vg_game)->avatar_list, _fcollisionentity((bolt)->entity, 1))));
                        if (__bbObjCompare((BBObj *)(hit_avatar), NULL) != 0) {
                            if (__bbObjCompare((BBObj *)((hit_avatar)->owner), NULL) != 0) {
                                (void)_fplaygsound((_vg_res)->ecaterina_charge_life_sound, (bolt)->entity, 0.0f, 1.0f, 0.0f, 0);
                                (void)_favatarheal(hit_avatar, 40.0f);
                                __bbObjStore(&hit_emitter, (BBObj *)(_fcreatemanabolthealemitter()));
                            } else {
                                (void)_favatarhurt(hit_avatar, 20.0f, 0);
                            }
                        }
                    }
                    if (__bbObjCompare((BBObj *)(hit_emitter), NULL) == 0) {
                        __bbObjStore(&hit_emitter, (BBObj *)(_fcreatemanabolthitemitter()));
                        (void)_fplaygsound((_vg_res)->ecaterina_hit_sound, (bolt)->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                    (void)_femitterplay(hit_emitter, 0.30000001f, 0);
                    _fpositionentity((hit_emitter)->parent, _fentityx((bolt)->entity, 0), _fentityy((bolt)->entity, 0), _fentityz((bolt)->entity, 0), 0);
                    (bolt)->life = 0.0f;
                }
            } else {
                (bolt)->life = (bolt)->life - _vg_fdeltatime;
                if ((bolt)->life < 0.0f) {
                    (bolt)->life = 0.0f;
                }
                if ((bolt)->life > 0.0f) {
                    _fmoveentity((bolt)->entity, 0.0f, 0.0f, (15.0f * _vg_fdeltatime));
                    if ((bolt)->life < 1.0f) {
                        _fentityalpha((bolt)->entity, (bolt)->life);
                    }
                } else {
                    (void)_fdestroymanabolt(bolt);
                }
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
    __bbObjRelease((BBObj *)hit_emitter);
    __bbObjRelease((BBObj *)hit_entity);
    __bbObjRelease((BBObj *)hit_avatar);
}

/* _fclearmanabolts @ 0x045300 (304 B) */
void _fclearmanabolts(void) {
    struct _tmanabolt * bolt = NULL;
    (void)bolt;
    for (int32_t _each_1 = __bbObjEachFirst(&bolt, &_tmanabolt_type); _each_1; _each_1 = __bbObjEachNext(&bolt)) {
        if (__bbObjCompare((BBObj *)((bolt)->seek_emitter), NULL) != 0) {
            (void)_femittersetseek((bolt)->seek_emitter, 0, 0.0f);
        }
        (void)_ffreeemitter((bolt)->trail_emitter);
        _ffreeentity((bolt)->entity);
        __bbObjDelete((BBObj *)(bolt));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
}

/* _fcreatemanaboltemitter @ 0x045430 (688 B) */
struct _ttemitter * _fcreatemanaboltemitter(int32_t parent_entity) {
    (void)parent_entity;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 1.3f, 1.8f, 0.30000001f, 0.5f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 0.5f, 0.89999998f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 10.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.30000001f, 0.1f, 0.30000001f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 1.5f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fcreatemanabolthitemitter @ 0x0456e0 (688 B) */
struct _ttemitter * _fcreatemanabolthitemitter(void) {
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(0, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 1.3f, 1.8f, 0.30000001f, 0.5f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 0.5f, 0.89999998f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 60.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 5.3000002f, 5.0999999f, 5.3000002f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 1.5f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fcreatemanabolthealemitter @ 0x045990 (688 B) */
struct _ttemitter * _fcreatemanabolthealemitter(void) {
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(0, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 1.0f, 1.2f, 0.5f, 0.80000001f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 1.2f, 1.4f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.60000002f);
    (void)_femittersetrate(emitter, 30.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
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

/* _fshotfirebolt @ 0x045c40 (384 B) */
void _fshotfirebolt(float x, float y, float z, float dir_x, float dir_y, float dir_z) {
    (void)x;
    (void)y;
    (void)z;
    (void)dir_x;
    (void)dir_y;
    (void)dir_z;
    struct _tfirebolt * bolt = NULL;
    (void)bolt;
    __bbObjStore(&bolt, (BBObj *)((struct _tfirebolt *)__bbObjNew(&_tfirebolt_type)));
    (bolt)->entity = _fcopyentity((_vg_res)->firebolt_mesh, 0);
    _fhideentity((bolt)->entity);
    _fpositionentity((bolt)->entity, x, y, z, 0);
    _faligntovector((bolt)->entity, dir_x, dir_y, dir_z, 3, 1.0f);
    _fshowentity((bolt)->entity);
    (bolt)->life = 4.0f;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
}

/* _fupdatefirebolts @ 0x045dc0 (976 B) */
void _fupdatefirebolts(int32_t check_collisions) {
    (void)check_collisions;
    struct _tfirebolt * bolt = NULL;
    (void)bolt;
    struct _tgentity * hit_entity = NULL;
    (void)hit_entity;
    struct _tavatar * hit_avatar = NULL;
    (void)hit_avatar;
    for (int32_t _each_1 = __bbObjEachFirst(&bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&bolt)) {
        if (check_collisions != 0) {
            if (_fcountcollisions((bolt)->entity) > 0) {
                (bolt)->life = 0.0f;
                __bbObjStore(&hit_entity, (BBObj *)(_ffindgentitybyent((_vg_game)->world, _fcollisionentity((bolt)->entity, 1))));
                if (__bbObjCompare((BBObj *)(hit_entity), NULL) != 0) {
                } else {
                    __bbObjStore(&hit_avatar, (BBObj *)(_fgetavatarbyentity((_vg_game)->avatar_list, _fcollisionentity((bolt)->entity, 1))));
                    if (__bbObjCompare((BBObj *)(hit_avatar), NULL) != 0) {
                        (void)_favatarhurt(hit_avatar, 20.0f, 2);
                    }
                }
            }
        } else {
            (bolt)->life = (bolt)->life - _vg_fdeltatime;
            if ((bolt)->life < 0.0f) {
                (bolt)->life = 0.0f;
            }
            if ((bolt)->life > 0.0f) {
                _fmoveentity((bolt)->entity, 0.0f, 0.0f, (25.0f * _vg_fdeltatime));
                if ((bolt)->life < 1.0f) {
                    _fentityalpha((bolt)->entity, (bolt)->life);
                }
            } else {
                _ffreeentity((bolt)->entity);
                __bbObjDelete((BBObj *)(bolt));
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
    __bbObjRelease((BBObj *)hit_entity);
    __bbObjRelease((BBObj *)hit_avatar);
}

/* _fclearfirebolts @ 0x046190 (176 B) */
void _fclearfirebolts(void) {
    struct _tfirebolt * bolt = NULL;
    (void)bolt;
    for (int32_t _each_1 = __bbObjEachFirst(&bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&bolt)) {
        _ffreeentity((bolt)->entity);
        __bbObjDelete((BBObj *)(bolt));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bolt);
}

/* _fshotspitslime @ 0x046240 (384 B) */
int32_t _fshotspitslime(float x, float y, float z, float dir_x, float dir_y, float dir_z) {
    (void)x;
    (void)y;
    (void)z;
    (void)dir_x;
    (void)dir_y;
    (void)dir_z;
    int32_t _ret = 0;
    struct _tspitslime * slime = NULL;
    (void)slime;
    __bbObjStore(&slime, (BBObj *)((struct _tspitslime *)__bbObjNew(&_tspitslime_type)));
    (slime)->entity = _fcopyentity((_vg_res)->spitslime_mesh, 0);
    _fhideentity((slime)->entity);
    _fpositionentity((slime)->entity, x, y, z, 0);
    _faligntovector((slime)->entity, dir_x, dir_y, dir_z, 3, 1.0f);
    _fshowentity((slime)->entity);
    (slime)->life = 4.0f;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)slime);
    return _ret;
}

/* _fupdatespitslimes @ 0x0463c0 (1680 B) */
void _fupdatespitslimes(int32_t check_collisions) {
    (void)check_collisions;
    struct _tspitslime * slime = NULL;
    (void)slime;
    struct _tgentity * hit_entity = NULL;
    (void)hit_entity;
    struct _tavatar * hit_avatar = NULL;
    (void)hit_avatar;
    struct _ttemitter * hit_emitter = NULL;
    (void)hit_emitter;
    int32_t t_18;
    for (int32_t _each_1 = __bbObjEachFirst(&slime, &_tspitslime_type); _each_1; _each_1 = __bbObjEachNext(&slime)) {
        if (check_collisions != 0) {
            if (_fcountcollisions((slime)->entity) > 0) {
                (slime)->life = 0.0f;
                __bbObjStore(&hit_entity, (BBObj *)(_ffindgentitybyent((_vg_game)->world, _fcollisionentity((slime)->entity, 1))));
                if (__bbObjCompare((BBObj *)(hit_entity), NULL) != 0) {
                } else {
                    __bbObjStore(&hit_avatar, (BBObj *)(_fgetavatarbyentity((_vg_game)->avatar_list, _fcollisionentity((slime)->entity, 1))));
                    if (__bbObjCompare((BBObj *)(hit_avatar), NULL) != 0) {
                        (void)_favatarhurt(hit_avatar, 40.0f, 0);
                    }
                }
                __bbObjStore(&hit_emitter, (BBObj *)(_fcreatespitslimehitemitter()));
                _fpositionentity((hit_emitter)->parent, _fentityx((slime)->entity, 0), _fentityy((slime)->entity, 0), _fentityz((slime)->entity, 0), 0);
                _faligntovector((hit_emitter)->parent, _fcollisionnx((slime)->entity, 1), _fcollisionny((slime)->entity, 1), _fcollisionnz((slime)->entity, 1), 2, 1.0f);
                (void)_femitterplay(hit_emitter, 0.15000001f, 0);
                t_18 = _frand(0, 1);
                (void)t_18;
                (void)_fplaygsound((_vg_res)->spitplant_fire_sounds[t_18], (slime)->entity, 0.0f, 1.0f, 0.0f, 0);
            }
        } else {
            _fturnentity((slime)->entity, 0.0f, 0.0f, (360.0f * _vg_fdeltatime), 0);
            (slime)->life = (slime)->life - _vg_fdeltatime;
            if ((slime)->life < 0.0f) {
                (slime)->life = 0.0f;
            }
            if ((slime)->life > 0.0f) {
                _fmoveentity((slime)->entity, 0.0f, 0.0f, (25.0f * _vg_fdeltatime));
                if ((slime)->life < 1.0f) {
                    _fentityalpha((slime)->entity, (slime)->life);
                }
            } else {
                _ffreeentity((slime)->entity);
                __bbObjDelete((BBObj *)(slime));
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)slime);
    __bbObjRelease((BBObj *)hit_entity);
    __bbObjRelease((BBObj *)hit_avatar);
    __bbObjRelease((BBObj *)hit_emitter);
}

/* _fclearspitslimes @ 0x046a50 (176 B) */
void _fclearspitslimes(void) {
    struct _tspitslime * slime = NULL;
    (void)slime;
    for (int32_t _each_1 = __bbObjEachFirst(&slime, &_tspitslime_type); _each_1; _each_1 = __bbObjEachNext(&slime)) {
        _ffreeentity((slime)->entity);
        __bbObjDelete((BBObj *)(slime));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)slime);
}

/* _fcreatespitslimehitemitter @ 0x046b00 (688 B) */
struct _ttemitter * _fcreatespitslimehitemitter(void) {
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(0, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->spitslime_sprite);
    (void)_fparticledefsizes(particle_def, 0.2f, 0.2f, 0.0f, 0.0f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 0.80000001f, 1.2f);
    (void)_fparticledefalphas(particle_def, 1.0f, 1.0f);
    (void)_fparticledefdamping(particle_def, 0.0f);
    (void)_fparticledefchaos(particle_def, 0.0f);
    (void)_femittersetrate(emitter, 60.0f);
    (void)_femittersetposoffset(emitter, 0.0f, -0.30000001f, 0.0f, 0.1f, 0.0f, 0.1f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 2.0f, 0.0f, 3.0f, 0.0f, 3.0f);
    (void)_femittersetglobalspeed(emitter, 0.0f, -9.8000002f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fshotfallingrock @ 0x046db0 (320 B) */
int32_t _fshotfallingrock(float x, float y, float z) {
    (void)x;
    (void)y;
    (void)z;
    int32_t _ret = 0;
    struct _tfallingrock * rock = NULL;
    (void)rock;
    __bbObjStore(&rock, (BBObj *)((struct _tfallingrock *)__bbObjNew(&_tfallingrock_type)));
    (rock)->entity = _fcopyentity(_fgetfallingrockmesh(), 0);
    _fhideentity((rock)->entity);
    _fpositionentity((rock)->entity, x, y, z, 0);
    _fshowentity((rock)->entity);
    (rock)->vel_y = 0.0f;
    (rock)->life = 5.0f;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)rock);
    return _ret;
}

/* _fupdatefallingrocks @ 0x046ef0 (1776 B) */
void _fupdatefallingrocks(int32_t check_collisions) {
    (void)check_collisions;
    struct _tfallingrock * rock = NULL;
    (void)rock;
    struct _tgentity * hit_entity = NULL;
    (void)hit_entity;
    struct _tavatar * hit_avatar = NULL;
    (void)hit_avatar;
    struct _ttemitter * hit_emitter = NULL;
    (void)hit_emitter;
    for (int32_t _each_1 = __bbObjEachFirst(&rock, &_tfallingrock_type); _each_1; _each_1 = __bbObjEachNext(&rock)) {
        if (check_collisions != 0) {
            if (_fcountcollisions((rock)->entity) > 0) {
                (rock)->life = 0.0f;
                __bbObjStore(&hit_entity, (BBObj *)(_ffindgentitybyent((_vg_game)->world, _fcollisionentity((rock)->entity, 1))));
                if (__bbObjCompare((BBObj *)(hit_entity), NULL) != 0) {
                } else {
                    __bbObjStore(&hit_avatar, (BBObj *)(_fgetavatarbyentity((_vg_game)->avatar_list, _fcollisionentity((rock)->entity, 1))));
                    if (__bbObjCompare((BBObj *)(hit_avatar), NULL) != 0) {
                        (void)_favatarhurt(hit_avatar, 100.0f, 0);
                    }
                }
                __bbObjStore(&hit_emitter, (BBObj *)(_fcreatefallingrockhitemitter()));
                _fpositionentity((hit_emitter)->parent, _fentityx((rock)->entity, 0), _fentityy((rock)->entity, 0), _fentityz((rock)->entity, 0), 0);
                _faligntovector((hit_emitter)->parent, _fcollisionnx((rock)->entity, 1), _fcollisionny((rock)->entity, 1), _fcollisionnz((rock)->entity, 1), 2, 1.0f);
                (void)_femitterplay(hit_emitter, 0.15000001f, 0);
                (void)_fplaygsound((_vg_res)->falling_rock_hit_sound, (rock)->entity, 0.0f, 1.0f, 0.0f, 0);
            }
        } else {
            _fturnentity((rock)->entity, (180.0f * _vg_fdeltatime), (-180.0f * _vg_fdeltatime), (180.0f * _vg_fdeltatime), 0);
            (rock)->life = (rock)->life - _vg_fdeltatime;
            if ((rock)->life < 0.0f) {
                (rock)->life = 0.0f;
            }
            if ((rock)->life > 0.0f) {
                (rock)->vel_y = (rock)->vel_y - (9.8000002f * _vg_fdeltatime);
                _ftranslateentity((rock)->entity, 0.0f, ((rock)->vel_y * _vg_fdeltatime), 0.0f, 0);
                if ((rock)->life < 1.0f) {
                    _fentityalpha((rock)->entity, (rock)->life);
                }
            } else {
                _ffreeentity((rock)->entity);
                __bbObjDelete((BBObj *)(rock));
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)rock);
    __bbObjRelease((BBObj *)hit_entity);
    __bbObjRelease((BBObj *)hit_avatar);
    __bbObjRelease((BBObj *)hit_emitter);
}

/* _fclearfallingrocks @ 0x0475e0 (176 B) */
void _fclearfallingrocks(void) {
    struct _tfallingrock * rock = NULL;
    (void)rock;
    for (int32_t _each_1 = __bbObjEachFirst(&rock, &_tfallingrock_type); _each_1; _each_1 = __bbObjEachNext(&rock)) {
        _ffreeentity((rock)->entity);
        __bbObjDelete((BBObj *)(rock));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)rock);
}

/* _fcreatefallingrockhitemitter @ 0x047690 (688 B) */
struct _ttemitter * _fcreatefallingrockhitemitter(void) {
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(0, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->rock_fragment_sprite);
    (void)_fparticledefsizes(particle_def, 0.30000001f, 0.30000001f, 0.2f, 0.2f);
    (void)_fparticledefcolors(particle_def, 200.0f, 200.0f, 200.0f, 200.0f, 200.0f, 200.0f);
    (void)_fparticledeflifes(particle_def, 0.80000001f, 1.2f);
    (void)_fparticledefalphas(particle_def, 1.0f, 1.0f);
    (void)_fparticledefdamping(particle_def, 0.0f);
    (void)_fparticledefchaos(particle_def, 0.0f);
    (void)_femittersetrate(emitter, 60.0f);
    (void)_femittersetposoffset(emitter, 0.0f, -0.30000001f, 0.0f, 0.1f, 0.0f, 0.1f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 4.0f, 0.0f, 2.5f, 0.0f, 2.5f);
    (void)_femittersetglobalspeed(emitter, 0.0f, -9.8000002f, 0.0f);
    (void)_femittersetvelocity(emitter, 0.0f, 0.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fshotfireball @ 0x047940 (672 B) */
int32_t _fshotfireball(float x, float y, float z, float vel_x, float vel_y, float vel_z) {
    (void)x;
    (void)y;
    (void)z;
    (void)vel_x;
    (void)vel_y;
    (void)vel_z;
    int32_t _ret = 0;
    struct _tfireball * ball = NULL;
    (void)ball;
    __bbObjStore(&ball, (BBObj *)((struct _tfireball *)__bbObjNew(&_tfireball_type)));
    (ball)->entity = _fcopyentity(_fgetfireballmesh(), 0);
    _fhideentity((ball)->entity);
    _fpositionentity((ball)->entity, x, y, z, 0);
    _fshowentity((ball)->entity);
    __bbObjStore(&(ball)->fire_emitter, (BBObj *)(_fcreatefireballfire((ball)->entity)));
    (void)_femitterplay((ball)->fire_emitter, 9999999.0f, 0);
    __bbObjStore(&(ball)->smoke_emitter, (BBObj *)(_fcreatefireballsmoke((ball)->entity)));
    (void)_femitterplay((ball)->smoke_emitter, 9999999.0f, 0);
    (ball)->vel_x = vel_x;
    (ball)->vel_y = vel_y;
    (ball)->vel_z = vel_z;
    (ball)->life = 4.0f;
    (ball)->bounce_count = 0;
    (void)_fplaygsound((_vg_res)->fireball_shot_sound, (ball)->entity, 0.0f, 1.0f, 0.0f, 0);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ball);
    return _ret;
}

/* _fupdatefireballs @ 0x047be0 (3072 B) */
void _fupdatefireballs(int32_t check_collisions) {
    (void)check_collisions;
    struct _tfireball * ball = NULL;
    (void)ball;
    int32_t col_count = 0;
    (void)col_count;
    int32_t ent = 0;
    (void)ent;
    float vel_dot = 0.0f;
    (void)vel_dot;
    float norm_vel_x = 0.0f;
    (void)norm_vel_x;
    float norm_vel_y = 0.0f;
    (void)norm_vel_y;
    float norm_vel_z = 0.0f;
    (void)norm_vel_z;
    float bounce_factor = 0.0f;
    (void)bounce_factor;
    float damping = 0.0f;
    (void)damping;
    float speed_sq = 0.0f;
    (void)speed_sq;
    int32_t i = 0;
    (void)i;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    int32_t dist = 0;
    (void)dist;
    struct _ttemitter * explosion_emitter = NULL;
    (void)explosion_emitter;
    for (int32_t _each_1 = __bbObjEachFirst(&ball, &_tfireball_type); _each_1; _each_1 = __bbObjEachNext(&ball)) {
        if (check_collisions != 0) {
            col_count = _fcountcollisions((ball)->entity);
            if (col_count > 0) {
                ent = _fcollisionentity((ball)->entity, 1);
                vel_dot = ((_fcollisionnx((ball)->entity, 1) * (ball)->vel_x) + (_fcollisionny((ball)->entity, 1) * (ball)->vel_y)) + (_fcollisionnz((ball)->entity, 1) * (ball)->vel_z);
                norm_vel_x = _fcollisionnx((ball)->entity, 1) * vel_dot;
                norm_vel_y = _fcollisionny((ball)->entity, 1) * vel_dot;
                norm_vel_z = _fcollisionnz((ball)->entity, 1) * vel_dot;
                bounce_factor = 1.2f;
                (ball)->vel_x = (ball)->vel_x - (norm_vel_x * bounce_factor);
                (ball)->vel_y = (ball)->vel_y - ((bounce_factor + 0.2f) * norm_vel_y);
                (ball)->vel_z = (ball)->vel_z - (norm_vel_z * bounce_factor);
                damping = 28.0f * _vg_fdeltatime;
                if (damping > 1.0f) {
                    damping = 1.0f;
                }
                (ball)->vel_x = (ball)->vel_x * damping;
                (ball)->vel_y = (ball)->vel_y * damping;
                (ball)->vel_z = (ball)->vel_z * damping;
                speed_sq = (__bbFPow((ball)->vel_x, 2.0f) + __bbFPow((ball)->vel_y, 2.0f)) + __bbFPow((ball)->vel_z, 2.0f);
                if ((((__bbStrCompare(_fentityname(ent), __bbStrConst("shieldenergy")) != 0) & (__bbStrCompare(_fentityname(ent), __bbStrConst("shieldcol")) != 0)) & ((ball)->bounce_count == 0)) != 0) {
                    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                        __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                        if ((cur_avatar)->is_dead == 0) {
                            dist = bb_f2i(_fentitydistance((cur_avatar)->entity, (ball)->entity));
                            if ((float)(dist) < 2.0f) {
                                (void)_favatarhurt(cur_avatar, ((1.0f - ((float)(dist) / 2.0f)) * 40.0f), 0);
                            }
                        }
                    }
                    (ball)->life = (ball)->life / 2.0f;
                }
                if (((speed_sq > 5.0f) & ((ball)->bounce_count == 0)) != 0) {
                    __bbObjStore(&explosion_emitter, (BBObj *)(_fcreatefireballexplosion(0)));
                    ent = _femittergetparent(explosion_emitter);
                    _fpositionentity(ent, _fentityx((ball)->entity, 0), _fentityy((ball)->entity, 0), _fentityz((ball)->entity, 0), 0);
                    (void)_femitterplay(explosion_emitter, 0.1f, 1);
                    (void)_fplaygsound((_vg_res)->fireball_hit_sound, (ball)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
                (ball)->bounce_count = (ball)->bounce_count + 1;
                _fresetentity((ball)->entity);
            }
        } else {
            (ball)->life = (ball)->life - _vg_fdeltatime;
            if ((ball)->life > 0.0f) {
                _fturnentity((ball)->entity, (90.0f * _vg_fdeltatime), 0.0f, (90.0f * _vg_fdeltatime), 0);
                (ball)->vel_y = (ball)->vel_y - (9.8000002f * _vg_fdeltatime);
                _ftranslateentity((ball)->entity, ((ball)->vel_x * _vg_fdeltatime), ((ball)->vel_y * _vg_fdeltatime), ((ball)->vel_z * _vg_fdeltatime), 0);
                if ((ball)->life < 0.30000001f) {
                    _fentityalpha((ball)->entity, (ball)->life);
                }
            } else {
                (void)_femitterstop((ball)->fire_emitter);
                (void)_femitterstop((ball)->smoke_emitter);
                _ffreeentity((ball)->entity);
                __bbObjDelete((BBObj *)(ball));
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ball);
    __bbObjRelease((BBObj *)cur_avatar);
    __bbObjRelease((BBObj *)explosion_emitter);
}

/* _fclearfireballs @ 0x0487e0 (224 B) */
void _fclearfireballs(void) {
    struct _tfireball * ball = NULL;
    (void)ball;
    for (int32_t _each_1 = __bbObjEachFirst(&ball, &_tfireball_type); _each_1; _each_1 = __bbObjEachNext(&ball)) {
        (void)_ffreeemitter((ball)->fire_emitter);
        (void)_ffreeemitter((ball)->smoke_emitter);
        _ffreeentity((ball)->entity);
        __bbObjDelete((BBObj *)(ball));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ball);
}

/* _fcreatefireballsmoke @ 0x0488c0 (688 B) */
struct _ttemitter * _fcreatefireballsmoke(int32_t parent_entity) {
    (void)parent_entity;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetsmokesprite();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.30000001f, 0.5f, 2.0f, 2.2f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 1.0f, 1.5f);
    (void)_fparticledefalphas(particle_def, 0.15000001f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.89999998f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 3.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.40000001f, 0.1f, 0.40000001f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 4.0f, 0.0f);
    _femittersetautovelocity(emitter, 0);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fcreatefireballfire @ 0x048b70 (688 B) */
struct _ttemitter * _fcreatefireballfire(int32_t parent_entity) {
    (void)parent_entity;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetfiresprite1();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.5f, 0.60000002f, 0.2f, 0.30000001f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 0.0f, 0.0f, 0.0f);
    (void)_fparticledeflifes(particle_def, 0.60000002f, 0.69999999f);
    (void)_fparticledefalphas(particle_def, 0.40000001f, 0.1f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 12.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.029999999f, 0.0f, 0.0099999998f, 0.0099999998f, 0.0099999998f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 0.0f, 0.0f, 0.5f, 0.1f, 0.5f);
    (void)_femittersetglobalspeed(emitter, 0.0f, 4.5f, 0.0f);
    _femittersetautovelocity(emitter, 0);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fcreatefireballexplosion @ 0x048e20 (656 B) */
struct _ttemitter * _fcreatefireballexplosion(int32_t parent_entity) {
    (void)parent_entity;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_entity, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetfiresprite1();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.80000001f, 1.0f, 0.2f, 0.30000001f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 0.0f, 0.0f, 0.0f);
    (void)_fparticledeflifes(particle_def, 0.89999998f, 1.0f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.0099999998f);
    (void)_fparticledefchaos(particle_def, 0.0f);
    (void)_femittersetrate(emitter, 50.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
    (void)_femittersetspeedoffset(emitter, 0.0f, 5.0f, 0.0f, 1.6f, 0.1f, 1.6f);
    (void)_femittersetglobalspeed(emitter, 0.0f, -12.0f, 0.0f);
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    __bbObjRelease((BBObj *)particle_def);
    return _ret;
}

/* _fshothomingbat @ 0x0490b0 (592 B) */
void _fshothomingbat(float x, float y, float z, float pitch, float yaw, float roll, int32_t target_entity) {
    (void)x;
    (void)y;
    (void)z;
    (void)pitch;
    (void)yaw;
    (void)roll;
    (void)target_entity;
    struct _thomingbat * bat = NULL;
    (void)bat;
    __bbObjStore(&bat, (BBObj *)((struct _thomingbat *)__bbObjNew(&_thomingbat_type)));
    (bat)->entity = _fcreatesprite(0);
    _fscalesprite((bat)->entity, 0.30000001f, 0.30000001f);
    _fhideentity((bat)->entity);
    _fpositionentity((bat)->entity, x, y, z, 0);
    _frotateentity((bat)->entity, pitch, yaw, roll, 0);
    _fentityradius((bat)->entity, 0.1f);
    _fshowentity((bat)->entity);
    (bat)->life = 4.5f;
    (bat)->homing_timer = 0.80000001f;
    (bat)->target_entity = target_entity;
    (bat)->speed = 8.0f;
    (bat)->anim_timer = 0.0f;
    (bat)->anim_frame = 0;
    _fentitytexture((bat)->entity, _fgethomingbattexture(), (bat)->anim_frame, 0);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bat);
}

/* _fupdatehomingbats @ 0x049300 (1872 B) */
void _fupdatehomingbats(int32_t check_collisions) {
    (void)check_collisions;
    struct _thomingbat * bat = NULL;
    (void)bat;
    struct _tavatar * hit_avatar = NULL;
    (void)hit_avatar;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    for (int32_t _each_1 = __bbObjEachFirst(&bat, &_thomingbat_type); _each_1; _each_1 = __bbObjEachNext(&bat)) {
        if (check_collisions != 0) {
            if ((bat)->homing_timer < 0.0f) {
                if (_fcountcollisions((bat)->entity) > 0) {
                    (bat)->life = 0.0f;
                    __bbObjStore(&hit_avatar, (BBObj *)(_fgetavatarbyentity((_vg_game)->avatar_list, _fcollisionentity((bat)->entity, 1))));
                    if (__bbObjCompare((BBObj *)(hit_avatar), NULL) != 0) {
                        (void)_favatarhurt(hit_avatar, 8.0f, 0);
                    }
                }
            }
        } else {
            (bat)->life = (bat)->life - _vg_fdeltatime;
            if ((bat)->life < 0.0f) {
                (bat)->life = 0.0f;
            }
            if ((bat)->life > 0.0f) {
                (bat)->anim_timer = (_vg_fdeltatime * 8.0f) + (bat)->anim_timer;
                while ((bat)->anim_timer >= 1.0f) {
                    (bat)->anim_frame = (bat)->anim_frame + 1;
                    if ((bat)->anim_frame > 3) {
                        (bat)->anim_frame = 0;
                    }
                    _fentitytexture((bat)->entity, (_vg_res)->homing_bat_texture, (bat)->anim_frame, 0);
                    (bat)->anim_timer = (bat)->anim_timer - 1.0f;
                }
                (bat)->homing_timer = (bat)->homing_timer - _vg_fdeltatime;
                if ((bat)->homing_timer < 0.0f) {
                    dx = _fentityx((bat)->target_entity, 0) - _fentityx((bat)->entity, 0);
                    dy = _fentityy((bat)->target_entity, 0) - _fentityy((bat)->entity, 0);
                    dz = _fentityz((bat)->target_entity, 0) - _fentityz((bat)->entity, 0);
                    _faligntovector((bat)->entity, dx, dy, dz, 3, (3.0f * _vg_fdeltatime));
                    _fentitytype((bat)->entity, 11, 0);
                    (bat)->speed = (3.0f * _vg_fdeltatime) + (bat)->speed;
                    if ((bat)->speed > 8.0f) {
                        (bat)->speed = 8.0f;
                    }
                } else {
                    (bat)->speed = (bat)->speed - (1.0f * _vg_fdeltatime);
                    if ((bat)->speed < 0.0f) {
                        (bat)->speed = 0.0f;
                    }
                }
                _fmoveentity((bat)->entity, 0.0f, 0.0f, ((bat)->speed * _vg_fdeltatime));
            } else {
                _ffreeentity((bat)->entity);
                __bbObjDelete((BBObj *)(bat));
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bat);
    __bbObjRelease((BBObj *)hit_avatar);
}

/* _fclearhomingbats @ 0x049a50 (176 B) */
void _fclearhomingbats(void) {
    struct _thomingbat * bat = NULL;
    (void)bat;
    for (int32_t _each_1 = __bbObjEachFirst(&bat, &_thomingbat_type); _each_1; _each_1 = __bbObjEachNext(&bat)) {
        _ffreeentity((bat)->entity);
        __bbObjDelete((BBObj *)(bat));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)bat);
}
