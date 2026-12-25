/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 14_avatars (functions 388..493) */
#include "vog_funcs.h"

/* _favatarpetru_create @ 0x030a00 (112 B) */
void _favatarpetru_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity((_vg_res)->petru_mesh, 0);
    (av)->radius = 0.5f;
    return;
}

/* _favatarpetru_loop @ 0x030a70 (1488 B) */
void _favatarpetru_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t sound_idx = 0;
    (void)sound_idx;
    if (collision_pass != 0) {
        _favatardefaultcollisions(av);
    } else {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                _favatarfstepssounds(av, action, 0.5f, 1.2f, 1.8f);
                _favatarwalkdefaultloop(av, action, 1.0f, 2.3f, 4.8000002f, 0.0099999998f);
                break;
            case 2:
                if (_favatarshotdefaultloop(av, action, 9, 5.0f) != 0) {
                    dx = (action)->target_x - _fentityx((av)->entity, 0);
                    dy = (action)->target_y - _fentityy((av)->entity, 0);
                    dz = (action)->target_z - _fentityz((av)->entity, 0);
                    _ftformpoint(0.112f, 0.145f, 0.30000001f, (av)->entity, 0);
                    _fshotfirebolt(_ftformedx(), _ftformedy(), _ftformedz(), dx, dy, dz);
                    (void)_fplaygsound((_vg_res)->petru_fire_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
                break;
            case 4:
                if (_favatarjumpdefaultloop(av, action, 5, 2.0f) != 0) {
                    sound_idx = (action)->mode - 1;
                    if (sound_idx < 0) {
                        sound_idx = 0;
                    }
                    (void)_fstopgchannel((av)->sound_channel);
                    (av)->sound_channel = _fplaygsound((_vg_res)->petru_jump_up_sounds[sound_idx], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
                break;
            case 6:
                _favatarlanddefaultloop(av, action, 6);
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 8);
                break;
            case 8:
                _favatardeathdefaultloop(av, action);
                break;
            }
        } else if (_fanimseq((av)->entity) != 1) {
            _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
        }
        (void)_favatarbreathsounds(av, (_vg_res)->petru_breath_sound, 0.80000001f, 0.1f);
        (void)_favatarapplygravity(av, 7, 9.8000002f);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
}

/* _favatarpetru_startaction @ 0x031040 (1056 B) */
void _favatarpetru_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_favatarwalkdefaultstart(av, action, 3, 2, 4);
        break;
    case 2:
        if ((av)->has_crossbow != 0) {
            (void)_favatarshotdefaultstart(av, action, 9);
        } else {
            (void)_favatarfinishaction(av, action, 1);
        }
        break;
    case 3:
        _favatarusedefaultstart(av, action);
        break;
    case 4:
        (void)_favatarjumpdefaultstart(av, action, 5);
        break;
    case 5:
        _favatarfalldefaultstart(av, action, 7);
        break;
    case 6:
        (void)_favatarlanddefaultstart(av, action, 6);
        _favatarlandsounds(av, action, (_vg_res)->petru_jump_down_sounds[0], (_vg_res)->petru_jump_down_sounds[1], (_vg_res)->petru_jump_down_sounds[2]);
        break;
    case 7:
        if ((action)->started == 0) {
            (action)->started = 1;
            (void)_fstopgchannel((av)->sound_channel);
            (av)->sound_channel = _fplaygsound((_vg_res)->petru_pain_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
            (void)_favatarpaindefaultstart(av, action, 8);
        }
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->petru_dead_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        _favatardeathdefaultstart(av, action, 10);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    return;
}

/* _favatarpetru_endaction @ 0x031460 (304 B) */
void _favatarpetru_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_fgchannelvolume((av)->footstep_channel, 0.0f);
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->petru_respawn_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    }
    return;
}

/* _favatarpetrugetcrossbow @ 0x031590 (304 B) */
int32_t _favatarpetrugetcrossbow(struct _tavatar * av) {
    (void)av;
    int32_t hand_ent = 0;
    (void)hand_ent;
    int32_t crossbow_ent = 0;
    (void)crossbow_ent;
    if ((av)->has_crossbow == 0) {
        hand_ent = _ffindchild((av)->entity, __bbStrConst("hand_right"));
        if (hand_ent != 0) {
            crossbow_ent = _fcopyentity((_vg_res)->petru_crossbow_mesh, 0);
            _fentityparent(crossbow_ent, hand_ent, 0);
            _fshowentity(crossbow_ent);
        }
        (av)->has_crossbow = 1;
        (av)->items[0] = 2;
    }
    return 0;
}

/* _favatarecaterina_create @ 0x0316c0 (112 B) */
void _favatarecaterina_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity((_vg_res)->ecaterina_mesh, 0);
    (av)->radius = 0.80000001f;
    return;
}

/* _favatarecaterina_loop @ 0x031730 (2304 B) */
void _favatarecaterina_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    int32_t hand_ent = 0;
    (void)hand_ent;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t sound_idx = 0;
    (void)sound_idx;
    if (collision_pass != 0) {
        _favatardefaultcollisions(av);
    } else {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                _favatarfstepssounds(av, action, 0.60000002f, 1.2f, 1.6f);
                _favatarwalkdefaultloop(av, action, 1.0f, 2.3f, 4.3000002f, 0.0099999998f);
                break;
            case 2:
                if (((_fanimtime((av)->entity) > 16.0f) & ((action)->phase == 0)) != 0) {
                    if (__bbObjCompare((BBObj *)((action)->mana_bolt), NULL) == 0) {
                        hand_ent = _ffindchild((av)->entity, __bbStrConst("hand_right"));
                        __bbObjStore(&(action)->mana_bolt, (BBObj *)(_fcreatemanabolt((av)->state)));
                        _fentityparent(((action)->mana_bolt)->entity, hand_ent, 0);
                        _fpositionentity(((action)->mana_bolt)->entity, 0.0f, -0.25f, -0.050000001f, 0);
                        if (__bbObjCompare((BBObj *)((av)->mana_emitter), NULL) != 0) {
                            (void)_femittersetseek((av)->mana_emitter, ((action)->mana_bolt)->entity, 0.14f);
                            __bbObjStore(&((action)->mana_bolt)->seek_emitter, (BBObj *)((av)->mana_emitter));
                        }
                    }
                }
                if (_favatarshotdefaultloop(av, action, 9, 35.0f) != 0) {
                    dx = (action)->target_x - _fentityx((av)->entity, 0);
                    dy = (action)->target_y - _fentityy((av)->entity, 0);
                    dz = (action)->target_z - _fentityz((av)->entity, 0);
                    _fentityparent(((action)->mana_bolt)->entity, 0, 1);
                    _ftformpoint(-0.050000001f, 0.40000001f, 0.30000001f, (av)->entity, 0);
                    (void)_fshotmanabolt((action)->mana_bolt, _ftformedx(), _ftformedy(), _ftformedz(), dx, dy, dz);
                    __bbObjStore(&(action)->mana_bolt, NULL);
                    (av)->state = 0;
                    if (__bbObjCompare((BBObj *)((av)->mana_emitter), NULL) != 0) {
                        (void)_femitterplay((av)->mana_emitter, 1.0f, 0);
                        __bbObjStore(&(av)->mana_emitter, NULL);
                    }
                }
                break;
            case 4:
                if (_favatarjumpdefaultloop(av, action, 5, 2.0f) != 0) {
                    sound_idx = (action)->mode - 1;
                    if (sound_idx < 0) {
                        sound_idx = 0;
                    }
                    (void)_fstopgchannel((av)->sound_channel);
                    (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_jump_up_sounds[sound_idx], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
                break;
            case 6:
                _favatarlanddefaultloop(av, action, 6);
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 8);
                break;
            case 8:
                _favatardeathdefaultloop(av, action);
                break;
            case 9:
                (void)_factionmanaloop(av, action);
                break;
            }
        } else if (_fanimseq((av)->entity) != 1) {
            _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
        }
        (void)_favatarbreathsounds(av, (_vg_res)->ecaterina_breath_sound, 0.80000001f, 0.1f);
        (void)_favatarapplygravity(av, 7, 9.8000002f);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
}

/* _favatarecaterina_startaction @ 0x032030 (1728 B) */
void _favatarecaterina_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float mana_cost = 0.0f;
    (void)mana_cost;
    int32_t hand_ent = 0;
    (void)hand_ent;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_favatarwalkdefaultstart(av, action, 3, 2, 4);
        break;
    case 2:
        mana_cost = 20.0f;
        if ((av)->state != 0) {
            mana_cost = 100.0f;
        }
        if (((av)->mana - mana_cost) < 0.0f) {
            (void)_favatarfinishaction(av, action, 1);
        } else {
            (av)->mana = (av)->mana - mana_cost;
            (void)_favatarshotdefaultstart(av, action, 9);
            hand_ent = _ffindchild((av)->entity, __bbStrConst("hand_left"));
            if (hand_ent != 0) {
                __bbObjStore(&emitter, (BBObj *)(_fcreateecaterinahandsemitter(hand_ent)));
                (void)_femitterplay(emitter, 2.0f, 1);
            }
            hand_ent = _ffindchild((av)->entity, __bbStrConst("hand_right"));
            if (hand_ent != 0) {
                __bbObjStore(&emitter, (BBObj *)(_fcreateecaterinahandsemitter(hand_ent)));
                (void)_femitterplay(emitter, 2.0f, 1);
            }
            (void)_fstopgchannel((av)->sound_channel);
            (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_fire_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        }
        break;
    case 3:
        _favatarusedefaultstart(av, action);
        break;
    case 4:
        (void)_favatarjumpdefaultstart(av, action, 5);
        break;
    case 5:
        _favatarfalldefaultstart(av, action, 7);
        break;
    case 6:
        (void)_favatarlanddefaultstart(av, action, 6);
        _favatarlandsounds(av, action, (_vg_res)->ecaterina_jump_down_sounds[0], (_vg_res)->ecaterina_jump_down_sounds[1], (_vg_res)->ecaterina_jump_down_sounds[2]);
        break;
    case 7:
        if ((action)->started == 0) {
            (action)->started = 1;
            (void)_fstopgchannel((av)->sound_channel);
            (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_pain_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
            (void)_favatarpaindefaultstart(av, action, 8);
        }
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_dead_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        _favatardeathdefaultstart(av, action, 11);
        break;
    case 9:
        _factionmanastart(av, action);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
}

/* _favatarecaterina_endaction @ 0x0326f0 (672 B) */
void _favatarecaterina_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_fgchannelvolume((av)->footstep_channel, 0.0f);
        break;
    case 2:
        if (__bbObjCompare((BBObj *)((action)->mana_bolt), NULL) != 0) {
            (void)_fdestroymanabolt((action)->mana_bolt);
            __bbObjStore(&(action)->mana_bolt, NULL);
        }
        break;
    case 9:
        __bbObjStore(&fountain, (BBObj *)((((action)->target_gentity)->user_data)->mana_fountain));
        (void)_femittersetseek((fountain)->emitter, 0, 0.0f);
        (void)_fparticledefchaos(((fountain)->emitter)->particle_def, (fountain)->base_chaos);
        (void)_fstopgchannel((av)->sound_channel);
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_respawn_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
}

/* _favataractionmana @ 0x032990 (464 B) */
struct _tavataraction * _favataractionmana(struct _tavatar * av, struct _tgentity * fountain_gent, int32_t fountain_type) {
    (void)av;
    (void)fountain_gent;
    (void)fountain_type;
    struct _tavataraction * _ret = NULL;
    float amount = 0.0f;
    (void)amount;
    struct _tavataraction * action = NULL;
    (void)action;
    if ((av)->is_dead != 0) {
        _ret = NULL;
        goto L_leave;
    }
    if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
        _ret = NULL;
        goto L_leave;
    }
    amount = _fmanafountaingetamount(av, ((fountain_gent)->user_data)->mana_fountain);
    if (__bbFAbs(amount) < 0.001f) {
        _ret = NULL;
        goto L_leave;
    }
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 9;
    __bbObjStore(&(action)->target_gentity, (BBObj *)(fountain_gent));
    (action)->mode = fountain_type;
    (void)_favataraddaction(av, action, 1);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _factionmanastart @ 0x032b60 (448 B) */
void _factionmanastart(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    if (_fanimseq((av)->entity) != 10) {
        _fanimate((av)->entity, 3, 24.0f, 10, 0.2f);
    }
    __bbObjStore(&fountain, (BBObj *)((((action)->target_gentity)->user_data)->mana_fountain));
    (void)_femittersetseek((fountain)->emitter, (av)->entity, 0.14f);
    (void)_fparticledefchaos(((fountain)->emitter)->particle_def, 0.050000001f);
    (void)_fstopgchannel((av)->sound_channel);
    (av)->sound_channel = _fplaygsound((_vg_res)->ecaterina_mana_charge_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
}

/* _factionmanaloop @ 0x032d20 (1120 B) */
int32_t _factionmanaloop(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t _ret = 0;
    struct _ttmana_fountain * fountain = NULL;
    (void)fountain;
    float amount = 0.0f;
    (void)amount;
    __bbObjStore(&fountain, (BBObj *)((((action)->target_gentity)->user_data)->mana_fountain));
    if (_fgentityspheretest((action)->target_gentity, _fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), (av)->radius) == 0) {
        (void)_favatarfinishaction(av, action, 1);
        _ret = 0;
        goto L_leave;
    }
    amount = _fmanafountaingetamount(av, fountain);
    (fountain)->amount = (fountain)->amount - amount;
    (av)->mana = (av)->mana + amount;
    if (((action)->mode & ((av)->mana >= 100.0f)) != 0) {
        (av)->state = 1;
        if (__bbObjCompare((BBObj *)((av)->mana_emitter), NULL) != 0) {
            (void)_femitterstop((av)->mana_emitter);
            __bbObjStore(&(av)->mana_emitter, NULL);
        }
        __bbObjStore(&(av)->mana_emitter, (BBObj *)(_fcreatemanafountainemitter((av)->entity, 10)));
        (void)_femittersetposoffset((av)->mana_emitter, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f);
        (void)_femitterplay((av)->mana_emitter, 9999999.0f, 0);
    }
    if (__bbFAbs(amount) < 0.001f) {
        (void)_favatarfinishaction(av, action, 1);
        _ret = 0;
        goto L_leave;
    }
    if (__bbObjCompare((BBObj *)(((av)->cur_action)->next_action), NULL) != 0) {
        (void)_favatarfinishaction(av, action, 1);
        _ret = 0;
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)fountain);
    return _ret;
}

/* _fmanafountaingetamount @ 0x033180 (304 B) */
float _fmanafountaingetamount(struct _tavatar * av, struct _ttmana_fountain * fountain) {
    (void)av;
    (void)fountain;
    float amount = 0.0f;
    (void)amount;
    amount = 8.0f * _vg_fdeltatime;
    if (((fountain)->amount - amount) < 0.0f) {
        amount = ((fountain)->amount - amount) + amount;
    }
    if (((av)->mana + amount) > 100.0f) {
        amount = (100.0f - ((av)->mana + amount)) + amount;
    }
    return amount;
}

/* _fcreateecaterinahandsemitter @ 0x0332b0 (688 B) */
struct _ttemitter * _fcreateecaterinahandsemitter(int32_t parent_ent) {
    (void)parent_ent;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent_ent, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    (void)_fparticledefentity(particle_def, (_vg_res)->mana_sprite);
    (void)_fparticledefsizes(particle_def, 0.80000001f, 1.0f, 0.30000001f, 0.5f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 10.0f, 10.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 0.5f, 0.89999998f);
    (void)_fparticledefalphas(particle_def, 0.89999998f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 4.0f);
    (void)_femittersetposoffset(emitter, 0.0f, 0.0f, 0.0f, 0.1f, 0.1f, 0.1f);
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

/* _favatarteodor_create @ 0x033560 (112 B) */
void _favatarteodor_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity((_vg_res)->teodor_mesh, 0);
    (av)->radius = 0.80000001f;
    return;
}

/* _favatarteodor_loop @ 0x0335d0 (2480 B) */
void _favatarteodor_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    int32_t sound_idx = 0;
    (void)sound_idx;
    int32_t shield_energy_ent = 0;
    (void)shield_energy_ent;
    int32_t shield_col_ent = 0;
    (void)shield_col_ent;
    if (collision_pass != 0) {
        _favatardefaultcollisions(av);
    } else {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                _favatarfstepssounds(av, action, 0.60000002f, 1.2f, 1.6f);
                _favatarwalkdefaultloop(av, action, 1.0f, 2.3f, 4.0f, 0.0099999998f);
                break;
            case 4:
                if (_favatarjumpdefaultloop(av, action, 5, 2.0f) != 0) {
                    sound_idx = (action)->mode - 1;
                    if (sound_idx < 0) {
                        sound_idx = 0;
                    }
                    (void)_fstopgchannel((av)->sound_channel);
                    (av)->sound_channel = _fplaygsound((_vg_res)->teodor_jump_up_sounds[sound_idx], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
                break;
            case 6:
                _favatarlanddefaultloop(av, action, 6);
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 8);
                break;
            case 8:
                _favatardeathdefaultloop(av, action);
                break;
            }
            (av)->shield_scale = (av)->shield_scale - (_vg_fdeltatime * 3.0f);
            if ((av)->shield_scale < 0.1f) {
                (void)_fstopgchannel((av)->shield_channel);
                (av)->shield_scale = 0.1f;
            }
            shield_energy_ent = _ffindchild((av)->entity, __bbStrConst("shieldenergy"));
            if (shield_energy_ent != 0) {
                _fscaleentity(shield_energy_ent, (av)->shield_scale, (av)->shield_scale, (av)->shield_scale, 0);
                shield_col_ent = _ffindchild((av)->entity, __bbStrConst("shieldcol"));
                if (shield_col_ent != 0) {
                    _fhideentity(shield_col_ent);
                }
            }
        } else if ((av)->has_shield != 0) {
            if (_fanimseq((av)->entity) != 9) {
                _fanimate((av)->entity, 1, 24.0f, 9, 0.2f);
            }
            (av)->shield_scale = (_vg_fdeltatime * 3.0f) + (av)->shield_scale;
            if ((av)->shield_scale > 1.0f) {
                (av)->shield_scale = 1.0f;
            }
            shield_energy_ent = _ffindchild((av)->entity, __bbStrConst("shieldenergy"));
            if (shield_energy_ent != 0) {
                if ((av)->shield_scale < 0.30000001f) {
                    if (_fgchannelplaying((av)->shield_channel) == 0) {
                        (av)->shield_channel = _fplaygsound((_vg_res)->teodor_shield_up_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                _fscaleentity(shield_energy_ent, (av)->shield_scale, (av)->shield_scale, (av)->shield_scale, 0);
                shield_col_ent = _ffindchild((av)->entity, __bbStrConst("shieldcol"));
                if (shield_col_ent != 0) {
                    _fshowentity(shield_col_ent);
                }
            }
        } else if (_fanimseq((av)->entity) != 1) {
            _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
        }
        (void)_favatarbreathsounds(av, (_vg_res)->teodor_breath_sound, 0.80000001f, 0.1f);
        if (((av)->has_shield & ((av)->is_dead == 0)) != 0) {
            if ((av)->vel_y < -1.5f) {
                (void)_favatarapplygravity(av, 7, 0.0f);
                _ftranslateentity((av)->entity, 0.0f, (0.050000001f * _vg_fdeltatime), 0.0f, 0);
                (av)->vel_x = (av)->vel_x * 0.98000002f;
                (av)->vel_z = (av)->vel_z * 0.98000002f;
            } else {
                (void)_favatarapplygravity(av, 7, 9.8000002f);
            }
        } else {
            (void)_favatarapplygravity(av, 7, 9.8000002f);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
}

/* _favatarteodor_startaction @ 0x033f80 (992 B) */
void _favatarteodor_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_favatarwalkdefaultstart(av, action, 3, 2, 4);
        break;
    case 2:
        (void)_favatarfinishaction(av, action, 1);
        break;
    case 3:
        _favatarusedefaultstart(av, action);
        break;
    case 4:
        (void)_favatarjumpdefaultstart(av, action, 5);
        break;
    case 5:
        _favatarfalldefaultstart(av, action, 7);
        break;
    case 6:
        (void)_favatarlanddefaultstart(av, action, 6);
        _favatarlandsounds(av, action, (_vg_res)->teodor_jump_down_sounds[0], (_vg_res)->teodor_jump_down_sounds[1], (_vg_res)->teodor_jump_down_sounds[2]);
        break;
    case 7:
        if ((action)->started == 0) {
            (action)->started = 1;
            (void)_fstopgchannel((av)->sound_channel);
            (av)->sound_channel = _fplaygsound((_vg_res)->teodor_pain_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
            (void)_favatarpaindefaultstart(av, action, 8);
        }
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->teodor_dead_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        _favatardeathdefaultstart(av, action, 10);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    return;
}

/* _favatarteodor_endaction @ 0x034360 (304 B) */
void _favatarteodor_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_fgchannelvolume((av)->footstep_channel, 0.0f);
        break;
    case 8:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->teodor_respawn_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    }
    return;
}

/* _favatarteodorgetshield @ 0x034490 (304 B) */
int32_t _favatarteodorgetshield(struct _tavatar * av) {
    (void)av;
    int32_t arm_ent = 0;
    (void)arm_ent;
    int32_t shield_ent = 0;
    (void)shield_ent;
    if ((av)->has_shield == 0) {
        arm_ent = _ffindchild((av)->entity, __bbStrConst("uperarm_left"));
        if (arm_ent != 0) {
            shield_ent = _fcopyentity((_vg_res)->teodor_shield_mesh, 0);
            _fentityparent(shield_ent, arm_ent, 0);
            _fshowentity(shield_ent);
        }
        (av)->has_shield = 1;
        (av)->items[0] = 1;
    }
    return 0;
}

/* _favatarspitplant_create @ 0x0345c0 (128 B) */
void _favatarspitplant_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity(_fgetspitplantmesh(), 0);
    (av)->radius = 0.5f;
    (av)->health = 100.0f;
    (av)->invulnerable = 1;
    return;
}

/* _favatarspitplant_loop @ 0x034640 (2048 B) */
void _favatarspitplant_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    int32_t unused_dy = 0;
    (void)unused_dy;
    float spread_angle = 0.0f;
    (void)spread_angle;
    float spawn_x = 0.0f;
    (void)spawn_x;
    float spawn_y = 0.0f;
    (void)spawn_y;
    float spawn_z = 0.0f;
    (void)spawn_z;
    int32_t aim_pivot = 0;
    (void)aim_pivot;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    if (collision_pass == 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            if (action_type != 2) {
            } else if (_favatarshotdefaultloop(av, action, 2, 10.0f) != 0) {
                dx = (action)->target_x - _fentityx((av)->entity, 1);
                dy = ((action)->target_y - _fentityy((av)->entity, 1)) - 0.2f;
                dz = (action)->target_z - _fentityz((av)->entity, 1);
                dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(bb_i2f_bits(unused_dy), 2.0f)) + __bbFPow(dz, 2.0f)));
                if (dist > 15.0f) {
                    dist = 15.0f;
                }
                if (dist < 2.0f) {
                    dist = 2.0f;
                }
                spread_angle = (15.0f - dist) * 0.80000001f;
                _ftformpoint(0.0f, 0.5f, 1.0f, (av)->entity, 0);
                spawn_x = _ftformedx();
                spawn_y = _ftformedy();
                spawn_z = _ftformedz();
                aim_pivot = _fcreatepivot(0);
                _faligntovector(aim_pivot, dx, dy, dz, 3, 1.0f);
                _fturnentity(aim_pivot, 0.0f, (-(spread_angle)), 0.0f, 0);
                _ftformvector(0.0f, 0.0f, 1.0f, aim_pivot, 0);
                (void)_fshotspitslime(spawn_x, spawn_y, spawn_z, _ftformedx(), _ftformedy(), _ftformedz());
                _faligntovector(aim_pivot, dx, dy, dz, 3, 1.0f);
                _fturnentity(aim_pivot, 0.0f, spread_angle, 0.0f, 0);
                _ftformvector(0.0f, 0.0f, 1.0f, aim_pivot, 0);
                (void)_fshotspitslime(spawn_x, spawn_y, spawn_z, _ftformedx(), _ftformedy(), _ftformedz());
                _ffreeentity(aim_pivot);
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((player_av)->is_dead != 0) {
                    dist = _fentitydistance((player_av)->entity, (av)->entity);
                    if (dist < 10.0f) {
                        if (_fgchannelplaying((av)->sound_channel) == 0) {
                            (av)->sound_channel = _fplaygsound((_vg_res)->spitplant_laugh_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                        }
                    }
                }
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                (void)_favatarspitplant_ai(av);
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    __bbObjRelease((BBObj *)player_av);
}

/* _favatarspitplant_startaction @ 0x034e40 (320 B) */
void _favatarspitplant_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    if (action_type != 2) {
        (void)_favatarfinishaction(av, action, 1);
    } else {
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->spitplant_shot_sounds[_frand(0, 1)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        (void)_favatarshotdefaultstart(av, action, 2);
    }
    return;
}

/* _favatarspitplant_endaction @ 0x034f80 (64 B) */
void _favatarspitplant_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarspitplant_ai @ 0x034fc0 (864 B) */
int32_t _favatarspitplant_ai(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    int32_t min_dist = 0;
    (void)min_dist;
    struct _tavatar * target_av = NULL;
    (void)target_av;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    int32_t dist = 0;
    (void)dist;
    if (__bbObjCompare((BBObj *)((av)->ai_gentity), NULL) == 0) {
        _ret = 0;
        goto L_leave;
    }
    min_dist = 99999;
    __bbObjStore(&target_av, NULL);
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((player_av)->is_dead == 0) {
            if (_fgentityspheretest((av)->ai_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                dist = bb_f2i(_fentitydistance((player_av)->entity, (av)->entity));
                if (dist < min_dist) {
                    __bbObjStore(&target_av, (BBObj *)(player_av));
                    min_dist = dist;
                }
            }
        }
    }
    if (__bbObjCompare((BBObj *)(target_av), NULL) != 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) == 0) {
            (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, target_av, 0);
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)target_av);
    __bbObjRelease((BBObj *)player_av);
    return _ret;
}

/* _favatarmagictree_create @ 0x035320 (96 B) */
void _favatarmagictree_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity(_fgetmagictreemesh(), 0);
    (av)->radius = 0.5f;
    return;
}

/* _favatarmagictree_loop @ 0x035380 (1472 B) */
void _favatarmagictree_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    int32_t hit_any = 0;
    (void)hit_any;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    int32_t t_7;
    if (collision_pass == 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            if (action_type != 2) {
            } else if ((action)->timer == 0.0f) {
                hit_any = 0;
                for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                    __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                    if ((player_av)->is_dead == 0) {
                        if (_fgentityspheretest((av)->ai_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                            (void)_favatarhurt(player_av, 50.0f, 0);
                            t_7 = _frand((-1), 1);
                            (void)t_7;
                            _favatarapplyspeed(player_av, (float)((t_7 * 10)), 2.0f, (float)((_frand((-1), 1) * 10)), 1);
                            hit_any = 1;
                        }
                    }
                }
                (action)->timer = 1.0f;
                if (hit_any == 0) {
                    (void)_favatarfinishaction(av, action, 1);
                } else if (_fgchannelplaying((av)->sound_channel) == 0) {
                    (av)->sound_channel = _fplaygsound((_vg_res)->magic_tree_hit_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                }
            } else {
                (action)->timer = (action)->timer - _vg_fdeltatime;
                if ((action)->timer < 0.0f) {
                    (action)->timer = 0.0f;
                }
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            if (_fgchannelplaying((av)->sound_channel) != 0) {
                (void)_fstopgchannel((av)->sound_channel);
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                (void)_favatarmagictree_ai(av);
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    __bbObjRelease((BBObj *)player_av);
}

/* _favatarmagictree_startaction @ 0x035940 (304 B) */
void _favatarmagictree_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    if (action_type != 2) {
        (void)_favatarfinishaction(av, action, 1);
    } else {
        (av)->sound_channel = _fplaygsound((_vg_res)->magic_tree_hit_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        _fanimate((av)->entity, 1, 24.0f, 2, 0.2f);
        (action)->timer = 0.2f;
    }
    return;
}

/* _favatarmagictree_endaction @ 0x035a70 (64 B) */
void _favatarmagictree_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarmagictree_ai @ 0x035ab0 (880 B) */
int32_t _favatarmagictree_ai(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    int32_t triggered = 0;
    (void)triggered;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    struct _tavataraction * player_action = NULL;
    (void)player_action;
    if (__bbObjCompare((BBObj *)((av)->ai_gentity), NULL) == 0) {
        _ret = 0;
        goto L_leave;
    }
    triggered = 0;
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        __bbObjStore(&player_action, (BBObj *)((player_av)->cur_action));
        if ((((player_av)->is_dead == 0) & (__bbObjCompare((BBObj *)(player_action), NULL) != 0)) != 0) {
            if ((((player_action)->action_type != 1) | (((player_action)->action_type == 1) & ((player_action)->mode != 1))) != 0) {
                if (_fgentityspheretest((av)->ai_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                    triggered = 1;
                    break;
                }
            }
        }
    }
    if (triggered != 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) == 0) {
            (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, NULL, 0);
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)player_av);
    __bbObjRelease((BBObj *)player_action);
    return _ret;
}

/* _favatarghost_create @ 0x035e20 (192 B) */
void _favatarghost_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fgetghostmesh();
    (av)->radius = 0.62f;
    (av)->state = 0;
    (av)->fade_timer = 1.0f;
    (av)->ai_counter = 1;
    _fhideentity((av)->entity);
    _fentityalpha((av)->entity, 0.0f);
    return;
}

/* _favatarghost_loop @ 0x035ee0 (3776 B) */
void _favatarghost_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    int32_t keep_active = 0;
    (void)keep_active;
    float dist_delta = 0.0f;
    (void)dist_delta;
    int32_t col_count = 0;
    (void)col_count;
    int32_t i = 0;
    (void)i;
    int32_t col_ent = 0;
    (void)col_ent;
    if (collision_pass == 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                dx = _fentityx(((action)->target_avatar)->entity, 1) - _fentityx((av)->entity, 1);
                dy = _fentityy(((action)->target_avatar)->entity, 1) - _fentityy((av)->entity, 1);
                dz = _fentityz(((action)->target_avatar)->entity, 1) - _fentityz((av)->entity, 1);
                dist = _fentitydistance(((action)->target_avatar)->entity, (av)->entity);
                keep_active = 1;
                if (dist > 1.0f) {
                    dist_delta = __bbFAbs((dist - (action)->last_dist));
                    if (dist_delta < 0.0099999998f) {
                        (action)->stuck_timer = (action)->stuck_timer + _vg_fdeltatime;
                    }
                    if ((action)->stuck_timer > 0.5f) {
                        keep_active = 0;
                    }
                    (action)->last_dist = dist;
                } else {
                    keep_active = 0;
                }
                if (keep_active == 0) {
                    (void)_favatarfinishaction(av, action, 1);
                } else {
                    (action)->speed = (1.5f * _vg_fdeltatime) + (action)->speed;
                    if ((action)->speed > 6.0f) {
                        (action)->speed = 6.0f;
                    }
                    _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
                    dx = (dx / dist) * (action)->speed;
                    dy = (dy / dist) * (action)->speed;
                    dz = (dz / dist) * (action)->speed;
                    _ftranslateentity((av)->entity, (dx * _vg_fdeltatime), (dy * _vg_fdeltatime), (dz * _vg_fdeltatime), 0);
                }
                break;
            case 2:
                dx = _fentityx(((action)->target_avatar)->entity, 1) - _fentityx((av)->entity, 1);
                dy = _fentityy(((action)->target_avatar)->entity, 1) - _fentityy((av)->entity, 1);
                dz = _fentityz(((action)->target_avatar)->entity, 1) - _fentityz((av)->entity, 1);
                dist = _fentitydistance(((action)->target_avatar)->entity, (av)->entity);
                keep_active = 1;
                if (((action)->target_avatar)->is_dead != 0) {
                    keep_active = 0;
                }
                if (dist > 1.5f) {
                    keep_active = 0;
                }
                if (keep_active != 0) {
                    _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
                    if (dist > 1.0f) {
                        dx = (dx / dist) * (action)->speed;
                        dy = (dy / dist) * (action)->speed;
                        dz = (dz / dist) * (action)->speed;
                        _ftranslateentity((av)->entity, (dx * _vg_fdeltatime), (dy * _vg_fdeltatime), (dz * _vg_fdeltatime), 0);
                    }
                    if ((action)->timer == 0.0f) {
                        (action)->timer = 1.5f;
                        (void)_favatarhurt((action)->target_avatar, 20.0f, 0);
                    } else {
                        (action)->timer = (action)->timer - _vg_fdeltatime;
                        if ((action)->timer < 0.0f) {
                            (action)->timer = 0.0f;
                        }
                    }
                    if (_fgchannelplaying((av)->sound_channel) == 0) {
                        (av)->sound_channel = _fplaygsound((_vg_res)->ghost_attack_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                } else {
                    (void)_favatarfinishaction(av, action, 1);
                }
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 3);
                break;
            case 8:
                if ((action)->timer == 0.0f) {
                    (void)_favatarcancelactions(av, 0, 0);
                    _favatarqueuedelete(av);
                } else {
                    (action)->timer = (action)->timer - _vg_fdeltatime;
                    if ((action)->timer < 0.0f) {
                        (action)->timer = 0.0f;
                    }
                    _fentityalpha((av)->entity, ((action)->timer / 1.0f));
                }
                break;
            case 11:
                (void)_favatarblockeddefaultloop(av, action);
                break;
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                (void)_favatarghost_ai(av);
            }
        }
    } else {
        col_count = _fcountcollisions((av)->entity);
        for (i = 1; i <= col_count; i = i + 1) {
            col_ent = _fcollisionentity((av)->entity, i);
            if (((__bbStrCompare(_fentityname(col_ent), __bbStrConst("shieldenergy")) == 0) | (__bbStrCompare(_fentityname(col_ent), __bbStrConst("shieldcol")) == 0)) != 0) {
                (void)_favataractionblocked(av, ((_vg_game)->local_player)->avatars[2]);
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
}

/* _favatarghost_startaction @ 0x036da0 (1840 B) */
void _favatarghost_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    struct _tavatar * attacker_av = NULL;
    (void)attacker_av;
    struct _tfirebolt * fire_bolt = NULL;
    (void)fire_bolt;
    struct _tmanabolt * mana_bolt = NULL;
    (void)mana_bolt;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        if (_fanimseq((av)->entity) != 2) {
            _fanimate((av)->entity, 1, 24.0f, 2, 0.2f);
        }
        (action)->speed = 1.0f;
        break;
    case 2:
        if (_fanimseq((av)->entity) != 6) {
            _fanimate((av)->entity, 1, 24.0f, 6, 0.2f);
        }
        (action)->speed = 1.0f;
        break;
    case 7:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->ghost_hurt_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        (void)_favatarpaindefaultstart(av, action, 3);
        __bbObjStore(&attacker_av, NULL);
        for (int32_t _each_1 = __bbObjEachFirst(&fire_bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&fire_bolt)) {
            if (_fentitydistance((fire_bolt)->entity, (av)->entity) < 1.5f) {
                __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[0]));
                break;
            }
        }
        for (int32_t _each_2 = __bbObjEachFirst(&mana_bolt, &_tmanabolt_type); _each_2; _each_2 = __bbObjEachNext(&mana_bolt)) {
            if (_fentitydistance((mana_bolt)->entity, (av)->entity) < 1.5f) {
                __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[1]));
                break;
            }
        }
        if ((action)->mode == 4) {
            __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[1]));
        }
        if (__bbObjCompare((BBObj *)(attacker_av), NULL) != 0) {
            action = _favataractionwalk(av, 0.0f, 0.0f, 0.0f, 0, NULL);
            __bbObjStore(&(action)->target_avatar, (BBObj *)(attacker_av));
            if ((av)->ai_counter != 0) {
                (void)_fstopgchannel((av)->sound_channel);
                (av)->sound_channel = _fplaygsound((_vg_res)->ghost_spawn_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                (av)->ai_counter = 0;
            }
        }
        break;
    case 8:
        if (_fanimseq((av)->entity) != 4) {
            _fanimate((av)->entity, 3, 24.0f, 4, 0.2f);
        }
        (action)->timer = 1.0f;
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->ghost_die_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    case 11:
        _favatarblockeddefaultstart(av, action, 5);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)attacker_av);
    __bbObjRelease((BBObj *)fire_bolt);
    __bbObjRelease((BBObj *)mana_bolt);
}

/* _favatarghost_endaction @ 0x0374d0 (64 B) */
void _favatarghost_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarghost_ai @ 0x037510 (2192 B) */
int32_t _favatarghost_ai(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    float dist = 0.0f;
    (void)dist;
    int32_t min_dist = 0;
    (void)min_dist;
    struct _tavatar * target_av = NULL;
    (void)target_av;
    struct _tavataraction * walk_action = NULL;
    (void)walk_action;
    if ((av)->state != 2) {
        if (__bbObjCompare((BBObj *)((av)->ai_gentity), NULL) != 0) {
            if ((av)->state == 1) {
                if ((av)->fade_timer == 0.0f) {
                    (av)->state = 2;
                } else {
                    (av)->fade_timer = (av)->fade_timer - (_vg_fdeltatime * 1.5f);
                    if ((av)->fade_timer < 0.0f) {
                        (av)->fade_timer = 0.0f;
                        _fentityalpha((av)->entity, 1.0f);
                    } else {
                        _fentityalpha((av)->entity, (1.0f - ((av)->fade_timer / 1.0f)));
                    }
                }
            } else {
                _fhideentity((av)->entity);
                for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                    __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                    if ((player_av)->is_dead == 0) {
                        if (_fgentityspheretest((av)->ai_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                            _fshowentityut((av)->entity, 1);
                            (av)->state = 1;
                            break;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((player_av)->is_dead == 0) {
                    dist = _fentitydistance((player_av)->entity, (av)->entity);
                    if (dist < 30.0f) {
                        _fshowentity((av)->entity);
                        _fentityalpha((av)->entity, 1.0f);
                        (av)->state = 2;
                        break;
                    }
                }
            }
        }
        _ret = 0;
        goto L_leave;
    }
    min_dist = 15;
    __bbObjStore(&target_av, NULL);
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((player_av)->is_dead == 0) {
            dist = _fentitydistance((player_av)->entity, (av)->entity);
            if (dist < (float)(min_dist)) {
                __bbObjStore(&target_av, (BBObj *)(player_av));
                min_dist = bb_f2i(dist);
            }
        }
    }
    if (__bbObjCompare((BBObj *)(target_av), NULL) != 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) == 0) {
            if ((av)->ai_counter != 0) {
                (void)_fstopgchannel((av)->sound_channel);
                (av)->sound_channel = _fplaygsound((_vg_res)->ghost_spawn_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                (av)->ai_counter = 0;
            }
            if ((float)(min_dist) <= 1.0f) {
                (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, target_av, 0);
            } else {
                __bbObjStore(&walk_action, (BBObj *)(_favataractionwalk(av, 0.0f, 0.0f, 0.0f, 0, NULL)));
                __bbObjStore(&(walk_action)->target_avatar, (BBObj *)(target_av));
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)player_av);
    __bbObjRelease((BBObj *)target_av);
    __bbObjRelease((BBObj *)walk_action);
    return _ret;
}

/* _favatarzombie_create @ 0x037da0 (224 B) */
void _favatarzombie_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity(_fgetzombiemesh(), 0);
    (av)->radius = 0.62f;
    (av)->ai_counter = _frand(1, 3);
    (av)->state = 0;
    _fanimate((av)->entity, 3, 720.0f, 4, 0.2f);
    return;
}

/* _favatarzombie_loop @ 0x037e80 (3472 B) */
int32_t _favatarzombie_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    int32_t _ret = 0;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    float dist = 0.0f;
    (void)dist;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t can_attack = 0;
    (void)can_attack;
    if ((av)->state == 0) {
        _ftranslateentity((av)->entity, 0.0f, -8.0f, 0.0f, 0);
        (av)->state = 1;
    } else if ((av)->state == 1) {
        _fhideentity((av)->entity);
        if (__bbObjCompare((BBObj *)((av)->ai_gentity), NULL) != 0) {
            for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((player_av)->is_dead == 0) {
                    if (_fgentityspheretest((av)->ai_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                        _fshowentity((av)->entity);
                        (av)->state = 2;
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
                __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((player_av)->is_dead == 0) {
                    dist = _fentitydistance((player_av)->entity, (av)->entity);
                    if (dist < 40.0f) {
                        _fshowentity((av)->entity);
                        (av)->state = 2;
                        break;
                    }
                }
            }
        }
        _ret = 0;
        goto L_leave;
    }
    if (collision_pass != 0) {
        _favatardefaultcollisions(av);
    } else {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                _favatarwalkdefaultloop(av, action, 0.0f, 2.5f, 0.0f, 1.2f);
                break;
            case 2:
                dx = _fentityx(((action)->target_avatar)->entity, 1) - _fentityx((av)->entity, 1);
                dy = _fentityy(((action)->target_avatar)->entity, 1) - _fentityy((av)->entity, 1);
                dz = _fentityz(((action)->target_avatar)->entity, 1) - _fentityz((av)->entity, 1);
                dist = _fentitydistance(((action)->target_avatar)->entity, (av)->entity);
                can_attack = 1;
                if (((action)->target_avatar)->is_dead != 0) {
                    can_attack = 0;
                }
                if (dist > 1.4f) {
                    can_attack = 0;
                }
                if (can_attack != 0) {
                    _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
                    if (dist > 1.2f) {
                        _fmoveentity((av)->entity, 0.0f, 0.0f, (2.5f * _vg_fdeltatime));
                    }
                    if ((action)->timer == 0.0f) {
                        (action)->timer = 1.2f;
                        (void)_favatarhurt((action)->target_avatar, 30.0f, 0);
                    } else {
                        (action)->timer = (action)->timer - _vg_fdeltatime;
                        if ((action)->timer < 0.0f) {
                            (action)->timer = 0.0f;
                        }
                    }
                    if (_fgchannelplaying((av)->sound_channel) == 0) {
                        (av)->sound_channel = _fplaygsound((_vg_res)->zombie_attack_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                } else {
                    (void)_favatarfinishaction(av, action, 1);
                }
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 3);
                break;
            case 8:
                if ((action)->phase == 0) {
                    (action)->timer = (action)->timer - _vg_fdeltatime;
                    if ((action)->timer < 0.0f) {
                        (av)->ai_counter = (av)->ai_counter - 1;
                        if ((av)->ai_counter == 0) {
                            (action)->phase = 1;
                            (action)->timer = 2.0f;
                            (av)->is_dead = 1;
                        } else {
                            (av)->health = 100.0f;
                            (av)->is_dead = 0;
                            (av)->state = 2;
                            (void)_favatarfinishaction(av, action, 1);
                        }
                    }
                } else if ((action)->timer == 0.0f) {
                    (void)_favatarcancelactions(av, 0, 0);
                    _favatarqueuedelete(av);
                } else if (_fanimating((av)->entity) == 0) {
                    (action)->timer = (action)->timer - _vg_fdeltatime;
                    if ((action)->timer < 0.0f) {
                        (action)->timer = 0.0f;
                    }
                    _fentityalpha((av)->entity, ((action)->timer / 2.0f));
                }
                break;
            case 11:
                (void)_favatarblockeddefaultloop(av, action);
                break;
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                _favatarzombie_ai(av);
            }
        }
        (void)_favatarapplygravity(av, 0, 9.8000002f);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)player_av);
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarzombie_startaction @ 0x038c10 (1792 B) */
void _favatarzombie_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    struct _tavatar * attacker_av = NULL;
    (void)attacker_av;
    struct _tfirebolt * fire_bolt = NULL;
    (void)fire_bolt;
    struct _tmanabolt * mana_bolt = NULL;
    (void)mana_bolt;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        (void)_favatarwalkdefaultstart(av, action, 0, 2, 0);
        break;
    case 2:
        if (_fanimseq((av)->entity) != 6) {
            _fanimate((av)->entity, 1, 24.0f, 6, 0.2f);
        }
        (action)->timer = 1.2f;
        break;
    case 7:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->zombie_hurt_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        (void)_favatarpaindefaultstart(av, action, 3);
        __bbObjStore(&attacker_av, NULL);
        for (int32_t _each_1 = __bbObjEachFirst(&fire_bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&fire_bolt)) {
            if (_fentitydistance((fire_bolt)->entity, (av)->entity) < 1.5f) {
                __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[0]));
                break;
            }
        }
        for (int32_t _each_2 = __bbObjEachFirst(&mana_bolt, &_tmanabolt_type); _each_2; _each_2 = __bbObjEachNext(&mana_bolt)) {
            if (_fentitydistance((mana_bolt)->entity, (av)->entity) < 1.5f) {
                __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[1]));
                break;
            }
        }
        if ((action)->mode == 4) {
            if (_frand(0, 1) != 0) {
                __bbObjStore(&attacker_av, (BBObj *)(((_vg_game)->local_player)->avatars[1]));
            }
        }
        if (__bbObjCompare((BBObj *)(attacker_av), NULL) != 0) {
            (void)_favatarcancelactions(av, 1, 0);
            (void)_favatarcancelactions(av, 2, 1);
            action = (struct _tavataraction *)__bbObjNew(&_tavataraction_type);
            (action)->action_type = 1;
            (action)->mode = 2;
            __bbObjStore(&(action)->target_avatar, (BBObj *)(attacker_av));
            (void)_favataraddaction(av, action, 1);
        }
        break;
    case 8:
        if (_fanimseq((av)->entity) != 4) {
            _fanimate((av)->entity, 3, 24.0f, 4, 0.2f);
        }
        (action)->timer = _frnd(5.0f, 10.0f);
        (action)->phase = 0;
        (av)->is_dead = 0;
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->zombie_die_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    case 11:
        _favatarblockeddefaultstart(av, action, 5);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)attacker_av);
    __bbObjRelease((BBObj *)fire_bolt);
    __bbObjRelease((BBObj *)mana_bolt);
}

/* _favatarzombie_endaction @ 0x039310 (64 B) */
void _favatarzombie_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarzombie_ai @ 0x039350 (1136 B) */
void _favatarzombie_ai(struct _tavatar * av) {
    (void)av;
    int32_t min_dist = 0;
    (void)min_dist;
    struct _tavatar * target_av = NULL;
    (void)target_av;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    int32_t dist = 0;
    (void)dist;
    struct _tavataraction * walk_action = NULL;
    (void)walk_action;
    min_dist = 30;
    __bbObjStore(&target_av, NULL);
    if (__bbObjCompare((BBObj *)(target_av), NULL) == 0) {
        for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
            __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
            if ((player_av)->is_dead == 0) {
                dist = bb_f2i(_fentitydistance((player_av)->entity, (av)->entity));
                if (dist < min_dist) {
                    if (_fentityvisible((player_av)->entity, (av)->entity) != 0) {
                        __bbObjStore(&target_av, (BBObj *)(player_av));
                        min_dist = dist;
                    }
                }
            }
        }
    }
    if (__bbObjCompare((BBObj *)(target_av), NULL) != 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) == 0) {
            if ((av)->state == 2) {
                (void)_fstopgchannel((av)->sound_channel);
                (av)->sound_channel = _fplaygsound((_vg_res)->zombie_spawn_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                (av)->state = 3;
            }
            if ((float)(min_dist) <= 1.2f) {
                (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, target_av, 0);
            } else {
                (void)_favatarcancelactions(av, 1, 0);
                (void)_favatarcancelactions(av, 2, 1);
                __bbObjStore(&walk_action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
                (walk_action)->action_type = 1;
                (walk_action)->mode = 2;
                __bbObjStore(&(walk_action)->target_avatar, (BBObj *)(target_av));
                (void)_favataraddaction(av, walk_action, 1);
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)target_av);
    __bbObjRelease((BBObj *)player_av);
    __bbObjRelease((BBObj *)walk_action);
}

/* _favatarbatdemon_create @ 0x0397c0 (144 B) */
void _favatarbatdemon_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity(_fgetbatdemonmesh(), 0);
    (av)->radius = 1.2f;
    (av)->state = 0;
    (av)->ai_counter = 1;
    (av)->health = 500.0f;
    return;
}

/* _favatarbatdemon_loop @ 0x039850 (3824 B) */
int32_t _favatarbatdemon_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    int32_t _ret = 0;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    int32_t keep_moving = 0;
    (void)keep_moving;
    float dist_delta = 0.0f;
    (void)dist_delta;
    int32_t bat_chance = 0;
    (void)bat_chance;
    float bat_pitch = 0.0f;
    (void)bat_pitch;
    float bat_yaw = 0.0f;
    (void)bat_yaw;
    float bat_roll = 0.0f;
    (void)bat_roll;
    if ((av)->state == 0) {
        __bbObjStore(&(av)->waypoints, (BBObj *)(_fassemblypath((_vg_game)->world, __bbStrLoad(&((((av)->ai_gentity)->user_data)->monster_batdemon)->path_name))));
        (av)->state = 1;
        _fhideentity((av)->entity);
    }
    if ((av)->state == 1) {
        for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
            __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
            if ((player_av)->is_dead == 0) {
                if (_fgentityspheretest((av)->box_gentity, _fentityx((player_av)->entity, 1), _fentityy((player_av)->entity, 1), _fentityz((player_av)->entity, 1), (player_av)->radius) != 0) {
                    _fshowentity((av)->entity);
                    (av)->state = 2;
                    break;
                }
            }
        }
        _ret = 0;
        goto L_leave;
    }
    if (collision_pass == 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                dx = (action)->target_x - _fentityx((av)->entity, 1);
                dy = (action)->target_y - _fentityy((av)->entity, 1);
                dz = (action)->target_z - _fentityz((av)->entity, 1);
                dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
                keep_moving = 1;
                if (dist < 0.1f) {
                    keep_moving = 0;
                }
                dist_delta = __bbFAbs((dist - (action)->last_dist));
                if (dist_delta < 0.0099999998f) {
                    (action)->stuck_timer = (action)->stuck_timer + _vg_fdeltatime;
                }
                if ((action)->stuck_timer > 0.2f) {
                    keep_moving = 0;
                }
                (action)->last_dist = dist;
                if (keep_moving == 0) {
                    (void)_favatarfinishaction(av, action, 1);
                } else {
                    if (dist < 1.0f) {
                        (action)->speed = _fdampvalue((action)->speed, 3.0f, _vg_fdeltatime);
                    }
                    _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
                    dx = (dx / dist) * (action)->speed;
                    dy = (dy / dist) * (action)->speed;
                    dz = (dz / dist) * (action)->speed;
                    _ftranslateentity((av)->entity, (dx * _vg_fdeltatime), (dy * _vg_fdeltatime), (dz * _vg_fdeltatime), 0);
                }
                break;
            case 2:
                if (_favatarshotdefaultloop(av, action, 4, 10.0f) != 0) {
                    dx = ((action)->target_x - _fentityx((av)->entity, 0)) * 2.0f;
                    dy = ((action)->target_y - _fentityy((av)->entity, 0)) * 2.0f;
                    dz = ((action)->target_z - _fentityz((av)->entity, 0)) * 2.0f;
                    if (_frand(0, 100) > bat_chance) {
                        _ftformpoint(0.1f, 0.145f, 1.5f, (av)->entity, 0);
                        (void)_fshotfireball(_ftformedx(), _ftformedy(), _ftformedz(), dx, dy, dz);
                        (void)_fstopgchannel((av)->sound_channel);
                        (av)->sound_channel = _fplaygsound((_vg_res)->vlad_fire_sounds[1], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                    } else {
                        for (i = 0; i <= _frand(3, 6); i = i + 1) {
                            bat_pitch = _frnd(-180.0f, 0.0f);
                            bat_yaw = _frnd(-180.0f, 180.0f);
                            bat_roll = _frnd(-180.0f, 180.0f);
                            _fshothomingbat(_fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), bat_pitch, bat_yaw, bat_roll, ((action)->target_avatar)->entity);
                        }
                        (av)->sound_channel = _fplaygsound((_vg_res)->vlad_fire_sounds[0], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                    }
                }
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 3);
                break;
            case 8:
                if ((action)->timer == 0.0f) {
                    (void)_favatarcancelactions(av, 0, 0);
                    _favatarqueuedelete(av);
                } else {
                    (action)->timer = (action)->timer - _vg_fdeltatime;
                    if ((action)->timer < 0.0f) {
                        (action)->timer = 0.0f;
                    }
                    _fentityalpha((av)->entity, ((action)->timer / 5.0f));
                }
                break;
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                (void)_favatarbatdemon_ai(av);
            }
        }
        (void)_fbatdemondodge(av);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)player_av);
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarbatdemon_startaction @ 0x03a740 (1120 B) */
void _favatarbatdemon_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    int32_t action_mode = 0;
    (void)action_mode;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        if (_fanimseq((av)->entity) != 2) {
            _fanimate((av)->entity, 1, 24.0f, 2, 0.2f);
        }
        action_mode = (action)->mode;
        switch (action_mode) {
        case 2:
            (action)->speed = 8.0f;
            break;
        case 3:
            (action)->speed = 8.0f;
            break;
        }
        break;
    case 2:
        _fanimate((av)->entity, 3, 16.799999f, 4, 0.2f);
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->batdemon_attack_sounds[_frand(0, 1)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    case 7:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->batdemon_hurt_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        (void)_favatarpaindefaultstart(av, action, 3);
        if ((action)->mode == 2) {
            _fbatdemonseektarget(av, ((_vg_game)->local_player)->avatars[0]);
        }
        break;
    case 8:
        if (_fanimseq((av)->entity) != 5) {
            _fanimate((av)->entity, 3, 24.0f, 5, 0.2f);
        }
        (action)->timer = 5.0f;
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->batdemon_die_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    return;
}

/* _favatarbatdemon_endaction @ 0x03aba0 (64 B) */
void _favatarbatdemon_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarbatdemon_ai @ 0x03abe0 (480 B) */
int32_t _favatarbatdemon_ai(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    int32_t min_dist = 0;
    (void)min_dist;
    struct _tavatar * target_av = NULL;
    (void)target_av;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    int32_t dist = 0;
    (void)dist;
    min_dist = 10000;
    __bbObjStore(&target_av, NULL);
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((player_av)->is_dead == 0) {
            dist = bb_f2i(_fentitydistance((player_av)->entity, (av)->entity));
            if (dist < min_dist) {
                __bbObjStore(&target_av, (BBObj *)(player_av));
                min_dist = dist;
            }
        }
    }
    if (__bbObjCompare((BBObj *)(target_av), NULL) != 0) {
        _fbatdemonseektarget(av, target_av);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)target_av);
    __bbObjRelease((BBObj *)player_av);
    return _ret;
}

/* _fbatdemonseektarget @ 0x03adc0 (1664 B) */
void _fbatdemonseektarget(struct _tavatar * av, struct _tavatar * target_av) {
    (void)av;
    (void)target_av;
    struct _twaypoint * cur_wp = NULL;
    (void)cur_wp;
    struct _twaypoint * start_wp = NULL;
    (void)start_wp;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    __bbObjStore(&cur_wp, (BBObj *)(_fgetnearestwaypoint((av)->waypoints, _fentityx((target_av)->entity, 1), _fentityy((target_av)->entity, 1), _fentityz((target_av)->entity, 1))));
    __bbObjStore(&start_wp, (BBObj *)(cur_wp));
    _fentitypickmode((av)->entity, 0, 1);
    while (1) {
        dx = (cur_wp)->x - _fentityx((av)->entity, 1);
        dy = (cur_wp)->y - _fentityy((av)->entity, 1);
        dz = (cur_wp)->z - _fentityz((av)->entity, 1);
        if (_flinepick(_fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), dx, dy, dz, (av)->radius) == 0) {
            break;
        }
        __bbObjStore(&cur_wp, (BBObj *)((cur_wp)->next_waypoint));
        if (__bbObjCompare((BBObj *)(cur_wp), NULL) == 0) {
            __bbObjStore(&cur_wp, (BBObj *)((av)->waypoints));
        }
        if (__bbObjCompare((BBObj *)(cur_wp), (BBObj *)(start_wp)) == 0) {
            _ftformpoint(0.0f, 0.0f, -5.0f, (av)->entity, 0);
            (void)_favataractionwalk(av, _ftformedx(), _ftformedy(), _ftformedz(), 2, NULL);
            __bbObjStore(&cur_wp, NULL);
            break;
        }
    }
    _fentitypickmode((av)->entity, 1, 1);
    if (__bbObjCompare((BBObj *)(cur_wp), NULL) != 0) {
        if (_frand(0, 1) != 0) {
            if (_fgchannelplaying((av)->sound_channel) == 0) {
                (av)->sound_channel = _fplaygsound((_vg_res)->batdemon_idle_sounds[_frand(0, 1)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
            }
        }
        (void)_favataractionwalk(av, (cur_wp)->x, (cur_wp)->y, (cur_wp)->z, 2, NULL);
        if (_frand(0, 1) != 0) {
            (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, target_av, 1);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_wp);
    __bbObjRelease((BBObj *)start_wp);
}

/* _fbatdemondodge @ 0x03b440 (1312 B) */
int32_t _fbatdemondodge(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    struct _tavataraction * action = NULL;
    (void)action;
    BBObj * unused_obj = NULL;
    (void)unused_obj;
    struct _tfirebolt * fire_bolt = NULL;
    (void)fire_bolt;
    __bbObjStore(&action, (BBObj *)((av)->cur_action));
    if (__bbObjCompare((BBObj *)(action), NULL) != 0) {
        if ((((action)->action_type == 1) & ((action)->mode == 3)) != 0) {
            _ret = 0;
            goto L_leave;
        }
    }
    __bbObjStore(&unused_obj, NULL);
    for (int32_t _each_1 = __bbObjEachFirst(&fire_bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&fire_bolt)) {
        if (_fentitydistance((fire_bolt)->entity, (av)->entity) < 10.0f) {
            _ftformvector(0.0f, 0.0f, 10.0f, (fire_bolt)->entity, 0);
            if (_flinepick(_fentityx((fire_bolt)->entity, 0), _fentityy((fire_bolt)->entity, 0), _fentityz((fire_bolt)->entity, 0), _ftformedx(), _ftformedy(), _ftformedz(), 0.0f) != 0) {
                if (_fpickedentity() == (av)->entity) {
                    if (_frand(0, 100) < 50) {
                        (void)_favatarcancelactions(av, 0, 0);
                        if (_frand(0, 1) != 0) {
                            _ftformpoint(-5.5f, _frnd(-0.5f, 1.5f), 0.0f, (av)->entity, 0);
                        } else {
                            _ftformpoint(5.5f, _frnd(-0.5f, 1.5f), 0.0f, (av)->entity, 0);
                        }
                        (void)_favataractionwalk(av, _ftformedx(), _ftformedy(), _ftformedz(), 3, NULL);
                        (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, ((_vg_game)->local_player)->avatars[0], 1);
                    }
                    break;
                }
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    __bbObjRelease((BBObj *)unused_obj);
    __bbObjRelease((BBObj *)fire_bolt);
    return _ret;
}

/* _favatarvlad_create @ 0x03b960 (144 B) */
void _favatarvlad_create(struct _tavatar * av) {
    (void)av;
    (av)->entity = _fcopyentity(_fgetvladmesh(), 0);
    (av)->radius = 1.2f;
    (av)->state = 0;
    (av)->ai_counter = 1;
    (av)->health = 11999.0f;
    return;
}

/* _favatarvlad_loop @ 0x03b9f0 (3408 B) */
void _favatarvlad_loop(struct _tavatar * av, int32_t collision_pass) {
    (void)av;
    (void)collision_pass;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    int32_t keep_moving = 0;
    (void)keep_moving;
    float dist_delta = 0.0f;
    (void)dist_delta;
    int32_t bat_chance = 0;
    (void)bat_chance;
    int32_t i = 0;
    (void)i;
    float bat_pitch = 0.0f;
    (void)bat_pitch;
    float bat_yaw = 0.0f;
    (void)bat_yaw;
    float bat_roll = 0.0f;
    (void)bat_roll;
    if ((av)->state == 0) {
        __bbObjStore(&(av)->waypoints, (BBObj *)(_fassemblypath((_vg_game)->world, __bbStrLoad(&((((av)->ai_gentity)->user_data)->monster_vlad)->path_name))));
        (av)->state = 1;
    }
    if (collision_pass == 0) {
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
            __bbObjStore(&action, (BBObj *)((av)->cur_action));
            action_type = (action)->action_type;
            switch (action_type) {
            case 1:
                dx = (action)->target_x - _fentityx((av)->entity, 1);
                dy = (action)->target_y - _fentityy((av)->entity, 1);
                dz = (action)->target_z - _fentityz((av)->entity, 1);
                dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
                keep_moving = 1;
                if (dist < 0.1f) {
                    keep_moving = 0;
                }
                dist_delta = __bbFAbs((dist - (action)->last_dist));
                if (dist_delta < 0.0099999998f) {
                    (action)->stuck_timer = (action)->stuck_timer + _vg_fdeltatime;
                }
                if ((action)->stuck_timer > 0.2f) {
                    keep_moving = 0;
                }
                (action)->last_dist = dist;
                if (keep_moving == 0) {
                    (void)_favatarfinishaction(av, action, 1);
                } else {
                    if (dist < 1.0f) {
                        (action)->speed = _fdampvalue((action)->speed, 3.0f, _vg_fdeltatime);
                    }
                    _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
                    dx = (dx / dist) * (action)->speed;
                    dy = (dy / dist) * (action)->speed;
                    dz = (dz / dist) * (action)->speed;
                    _ftranslateentity((av)->entity, (dx * _vg_fdeltatime), (dy * _vg_fdeltatime), (dz * _vg_fdeltatime), 0);
                }
                break;
            case 2:
                if (_favatarshotdefaultloop(av, action, 5, 26.0f) != 0) {
                    dx = ((action)->target_x - _fentityx((av)->entity, 0)) * 2.0f;
                    dy = ((action)->target_y - _fentityy((av)->entity, 0)) * 2.0f;
                    dz = ((action)->target_z - _fentityz((av)->entity, 0)) * 2.0f;
                    bat_chance = 15;
                    if (((action)->target_avatar)->avatar_class == 3) {
                        bat_chance = 20;
                    }
                    if (_frand(0, 100) > bat_chance) {
                        _ftformpoint(0.1f, 0.145f, 1.5f, (av)->entity, 0);
                        (void)_fshotfireball(_ftformedx(), _ftformedy(), _ftformedz(), dx, dy, dz);
                        if (_fgchannelplaying((av)->sound_channel) == 0) {
                            (av)->sound_channel = _fplaygsound((_vg_res)->vlad_fire_sounds[1], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                        }
                    } else {
                        for (i = 0; i <= _frand(4, 10); i = i + 1) {
                            bat_pitch = _frnd(-180.0f, 0.0f);
                            bat_yaw = _frnd(-180.0f, 180.0f);
                            bat_roll = _frnd(-180.0f, 180.0f);
                            _fshothomingbat(_fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), bat_pitch, bat_yaw, bat_roll, ((action)->target_avatar)->entity);
                        }
                        if (_fgchannelplaying((av)->sound_channel) == 0) {
                            (av)->sound_channel = _fplaygsound((_vg_res)->vlad_fire_sounds[0], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
                        }
                    }
                }
                break;
            case 7:
                _favatarpaindefaultloop(av, action, 4);
                break;
            case 8:
                if ((action)->timer == 0.0f) {
                    (void)_favatarcancelactions(av, 0, 0);
                    _favatarqueuedelete(av);
                } else {
                    (action)->timer = (action)->timer - _vg_fdeltatime;
                    if ((action)->timer < 0.0f) {
                        (action)->timer = 0.0f;
                    }
                    _fentityalpha((av)->entity, ((action)->timer / 8.0f));
                }
                break;
            }
        } else {
            if (_fanimseq((av)->entity) != 1) {
                _fanimate((av)->entity, 1, 24.0f, 1, 0.2f);
            }
            if (__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) {
                (void)_favatarvlad_ai(av);
            }
        }
        (void)_fvladdodge(av);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
}

/* _favatarvlad_startaction @ 0x03c740 (1456 B) */
void _favatarvlad_startaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    int32_t action_mode = 0;
    (void)action_mode;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    action_type = (action)->action_type;
    switch (action_type) {
    case 1:
        if (_fanimseq((av)->entity) != 2) {
            _fanimate((av)->entity, 1, 24.0f, 2, 0.2f);
        }
        action_mode = (action)->mode;
        switch (action_mode) {
        case 2:
            (action)->speed = 4.5f;
            break;
        case 3:
            (action)->speed = 9.0f;
            break;
        }
        break;
    case 2:
        (void)_favatarshotdefaultstart(av, action, 5);
        break;
    case 7:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->vlad_hurt_sounds[_frand(0, 2)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        (void)_favatarpaindefaultstart(av, action, 4);
        if ((action)->mode == 3) {
            (void)_fvladseektarget(av, ((_vg_game)->local_player)->avatars[1]);
            __bbObjStore(&emitter, (BBObj *)(_fcreatevladburnsmoke((av)->entity)));
            (void)_femitterplay(emitter, 1.0f, 0);
            __bbObjStore(&emitter, (BBObj *)(_fcreatevladburnfire((av)->entity)));
            (void)_femitterplay(emitter, 1.0f, 0);
        } else if ((action)->mode == 2) {
            (void)_fvladseektarget(av, ((_vg_game)->local_player)->avatars[0]);
        }
        break;
    case 8:
        if (_fanimseq((av)->entity) != 3) {
            _fanimate((av)->entity, 1, 24.0f, 3, 0.2f);
        }
        (action)->timer = 8.0f;
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound((_vg_res)->vlad_die_sound, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        __bbObjStore(&emitter, (BBObj *)(_fcreatevladburnsmoke((av)->entity)));
        (void)_femitterplay(emitter, 8.0f, 0);
        __bbObjStore(&emitter, (BBObj *)(_fcreatevladburnfire((av)->entity)));
        (void)_femitterplay(emitter, 8.0f, 0);
        break;
    default:
        (void)_favatarfinishaction(av, action, 1);
        break;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
}

/* _favatarvlad_endaction @ 0x03ccf0 (64 B) */
void _favatarvlad_endaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t action_type = 0;
    (void)action_type;
    action_type = (action)->action_type;
    return;
}

/* _favatarvlad_ai @ 0x03cd30 (480 B) */
int32_t _favatarvlad_ai(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    int32_t min_dist = 0;
    (void)min_dist;
    struct _tavatar * target_av = NULL;
    (void)target_av;
    int32_t i = 0;
    (void)i;
    struct _tavatar * player_av = NULL;
    (void)player_av;
    int32_t dist = 0;
    (void)dist;
    min_dist = 10000;
    __bbObjStore(&target_av, NULL);
    for (i = 0; i <= (((_vg_game)->local_player)->avatar_count - 1); i = i + 1) {
        __bbObjStore(&player_av, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((player_av)->is_dead == 0) {
            dist = bb_f2i(_fentitydistance((player_av)->entity, (av)->entity));
            if (dist < min_dist) {
                __bbObjStore(&target_av, (BBObj *)(player_av));
                min_dist = dist;
            }
        }
    }
    if (__bbObjCompare((BBObj *)(target_av), NULL) != 0) {
        (void)_fvladseektarget(av, target_av);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)target_av);
    __bbObjRelease((BBObj *)player_av);
    return _ret;
}

/* _fvladseektarget @ 0x03cf10 (1664 B) */
int32_t _fvladseektarget(struct _tavatar * av, struct _tavatar * target_av) {
    (void)av;
    (void)target_av;
    int32_t _ret = 0;
    struct _twaypoint * cur_wp = NULL;
    (void)cur_wp;
    struct _twaypoint * start_wp = NULL;
    (void)start_wp;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    __bbObjStore(&cur_wp, (BBObj *)(_fgetnearestwaypoint((av)->waypoints, _fentityx((target_av)->entity, 1), _fentityy((target_av)->entity, 1), _fentityz((target_av)->entity, 1))));
    __bbObjStore(&start_wp, (BBObj *)(cur_wp));
    _fentitypickmode((av)->entity, 0, 1);
    while (1) {
        dx = (cur_wp)->x - _fentityx((av)->entity, 1);
        dy = (cur_wp)->y - _fentityy((av)->entity, 1);
        dz = (cur_wp)->z - _fentityz((av)->entity, 1);
        if (_flinepick(_fentityx((av)->entity, 1), _fentityy((av)->entity, 1), _fentityz((av)->entity, 1), dx, dy, dz, (av)->radius) == 0) {
            break;
        }
        __bbObjStore(&cur_wp, (BBObj *)((cur_wp)->next_waypoint));
        if (__bbObjCompare((BBObj *)(cur_wp), NULL) == 0) {
            __bbObjStore(&cur_wp, (BBObj *)((av)->waypoints));
        }
        if (__bbObjCompare((BBObj *)(cur_wp), (BBObj *)(start_wp)) == 0) {
            _ftformpoint(0.0f, 0.0f, -5.0f, (av)->entity, 0);
            (void)_favataractionwalk(av, _ftformedx(), _ftformedy(), _ftformedz(), 2, NULL);
            __bbObjStore(&cur_wp, NULL);
            break;
        }
    }
    _fentitypickmode((av)->entity, 1, 1);
    if (__bbObjCompare((BBObj *)(cur_wp), NULL) != 0) {
        if (_frand(0, 1) != 0) {
            if (_fgchannelplaying((av)->sound_channel) == 0) {
                (av)->sound_channel = _fplaygsound((_vg_res)->vlad_idle_sounds[_frand(0, 1)], (av)->entity, 0.0f, 1.0f, 0.0f, 0);
            }
        }
        (void)_favataractionwalk(av, (cur_wp)->x, (cur_wp)->y, (cur_wp)->z, 2, NULL);
        if (_frand(0, 1) != 0) {
            (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, target_av, 1);
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_wp);
    __bbObjRelease((BBObj *)start_wp);
    return _ret;
}

/* _fvladdodge @ 0x03d590 (1264 B) */
int32_t _fvladdodge(struct _tavatar * av) {
    (void)av;
    int32_t _ret = 0;
    struct _tavataraction * action = NULL;
    (void)action;
    BBObj * unused_obj = NULL;
    (void)unused_obj;
    struct _tfirebolt * fire_bolt = NULL;
    (void)fire_bolt;
    __bbObjStore(&action, (BBObj *)((av)->cur_action));
    if (__bbObjCompare((BBObj *)(action), NULL) != 0) {
        if ((((action)->action_type == 1) & ((action)->mode == 3)) != 0) {
            _ret = 0;
            goto L_leave;
        }
    }
    __bbObjStore(&unused_obj, NULL);
    for (int32_t _each_1 = __bbObjEachFirst(&fire_bolt, &_tfirebolt_type); _each_1; _each_1 = __bbObjEachNext(&fire_bolt)) {
        if (_fentitydistance((fire_bolt)->entity, (av)->entity) < 10.0f) {
            _ftformvector(0.0f, 0.0f, 10.0f, (fire_bolt)->entity, 0);
            if (_flinepick(_fentityx((fire_bolt)->entity, 0), _fentityy((fire_bolt)->entity, 0), _fentityz((fire_bolt)->entity, 0), _ftformedx(), _ftformedy(), _ftformedz(), 0.0f) != 0) {
                if (_fpickedentity() == (av)->entity) {
                    (void)_favatarcancelactions(av, 0, 0);
                    if (_frand(0, 1) != 0) {
                        _ftformpoint(-3.5f, _frnd(-0.5f, 1.5f), 0.0f, (av)->entity, 0);
                    } else {
                        _ftformpoint(3.5f, _frnd(-0.5f, 1.5f), 0.0f, (av)->entity, 0);
                    }
                    (void)_favataractionwalk(av, _ftformedx(), _ftformedy(), _ftformedz(), 3, NULL);
                    (void)_favataractionshot(av, 0.0f, 0.0f, 0.0f, 0, ((_vg_game)->local_player)->avatars[0], 1);
                    break;
                }
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    __bbObjRelease((BBObj *)unused_obj);
    __bbObjRelease((BBObj *)fire_bolt);
    return _ret;
}

/* _fcreatevladburnsmoke @ 0x03da80 (688 B) */
struct _ttemitter * _fcreatevladburnsmoke(int32_t parent) {
    (void)parent;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetsmokesprite();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.40000001f, 0.40000001f, 2.0f, 2.2f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f);
    (void)_fparticledeflifes(particle_def, 1.0f, 1.5f);
    (void)_fparticledefalphas(particle_def, 0.15000001f, 0.0f);
    (void)_fparticledefdamping(particle_def, 0.89999998f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 3.0f);
    (void)_femittersetposoffset(emitter, 0.0f, -0.5f, 0.0f, 0.2f, 0.5f, 0.2f);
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

/* _fcreatevladburnfire @ 0x03dd30 (688 B) */
struct _ttemitter * _fcreatevladburnfire(int32_t parent) {
    (void)parent;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    struct _ttparticle_def * particle_def = NULL;
    (void)particle_def;
    int32_t t_3;
    __bbObjStore(&emitter, (BBObj *)(_fcreateemitter(parent, 0)));
    __bbObjStore(&particle_def, (BBObj *)(_femittergetparticledef(emitter)));
    t_3 = _fgetfiresprite1();
    (void)t_3;
    (void)_fparticledefentity(particle_def, t_3);
    (void)_fparticledefsizes(particle_def, 0.80000001f, 1.0f, 0.5f, 0.60000002f);
    (void)_fparticledefcolors(particle_def, 255.0f, 255.0f, 255.0f, 0.0f, 0.0f, 0.0f);
    (void)_fparticledeflifes(particle_def, 0.60000002f, 0.69999999f);
    (void)_fparticledefalphas(particle_def, 0.40000001f, 0.1f);
    (void)_fparticledefdamping(particle_def, 0.1f);
    (void)_fparticledefchaos(particle_def, 0.1f);
    (void)_femittersetrate(emitter, 10.0f);
    (void)_femittersetposoffset(emitter, 0.0f, -0.5f, 0.0f, 0.5f, 0.0099999998f, 0.5f);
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

/* _fcreateavatar @ 0x03dfe0 (880 B) */
struct _tavatar * _fcreateavatar(struct _tavatar * avatar_list, int32_t avatar_class, struct _tplayer * owner) {
    (void)avatar_list;
    (void)avatar_class;
    (void)owner;
    struct _tavatar * _ret = NULL;
    struct _tavatar * av = NULL;
    (void)av;
    int32_t sel_class = 0;
    (void)sel_class;
    struct _tavatar * cur = NULL;
    (void)cur;
    __bbObjStore(&av, (BBObj *)((struct _tavatar *)__bbObjNew(&_tavatar_type)));
    (av)->avatar_class = avatar_class;
    __bbObjStore(&(av)->owner, (BBObj *)(owner));
    (av)->health = 100.0f;
    (av)->pos_reset = 1;
    sel_class = (av)->avatar_class;
    switch (sel_class) {
    case 1:
        _favatarpetru_create(av);
        break;
    case 2:
        _favatarecaterina_create(av);
        break;
    case 3:
        _favatarteodor_create(av);
        break;
    case 10:
        _favatarspitplant_create(av);
        break;
    case 11:
        _favatarmagictree_create(av);
        break;
    case 12:
        _favatarghost_create(av);
        break;
    case 13:
        _favatarzombie_create(av);
        break;
    case 14:
        _favatarbatdemon_create(av);
        break;
    case 15:
        _favatarvlad_create(av);
        break;
    }
    _fshowentity((av)->entity);
    __bbObjStore(&cur, (BBObj *)(avatar_list));
    if (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        while (__bbObjCompare((BBObj *)((cur)->next_avatar), NULL) != 0) {
            __bbObjStore(&cur, (BBObj *)((cur)->next_avatar));
        }
        __bbObjStore(&(cur)->next_avatar, (BBObj *)(av));
    }
    _ret = av;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)av);
    __bbObjRelease((BBObj *)cur);
    return _ret;
}

/* _fpositionavatar @ 0x03e350 (192 B) */
int32_t _fpositionavatar(struct _tavatar * av, float x, float y, float z) {
    (void)av;
    (void)x;
    (void)y;
    (void)z;
    (void)_fhideentityut((av)->entity, 1);
    (void)_fpositionentityut((av)->entity, x, y, z, 0, 1);
    _fshowentityut((av)->entity, 1);
    (av)->pos_reset = 1;
    return 0;
}

/* _frotateavatar @ 0x03e410 (112 B) */
int32_t _frotateavatar(struct _tavatar * av, float pitch, float yaw, float roll) {
    (void)av;
    (void)pitch;
    (void)yaw;
    (void)roll;
    (void)_frotateentityut((av)->entity, pitch, yaw, roll, 0, 1);
    (av)->cam_yaw = yaw;
    return 0;
}

/* _favatarapplyspeed @ 0x03e480 (288 B) */
void _favatarapplyspeed(struct _tavatar * av, float vx, float vy, float vz, int32_t lift_off) {
    (void)av;
    (void)vx;
    (void)vy;
    (void)vz;
    (void)lift_off;
    (av)->vel_x = (av)->vel_x + vx;
    (av)->vel_y = (av)->vel_y + vy;
    (av)->vel_z = (av)->vel_z + vz;
    if (lift_off != 0) {
        if ((av)->on_ground != 0) {
            _ftranslateentity((av)->entity, 0.0f, 0.1f, 0.0f, 0);
        }
        (av)->on_ground = 0;
    }
    return;
}

/* _fdeleteavatar @ 0x03e5a0 (496 B) */
struct _tavatar * _fdeleteavatar(struct _tavatar * avatar_list, struct _tavatar * av) {
    (void)avatar_list;
    (void)av;
    struct _tavatar * _ret = NULL;
    struct _tavatar * cur = NULL;
    (void)cur;
    __bbObjStore(&cur, (BBObj *)(avatar_list));
    if (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        (void)_favatarcancelactions(av, 0, 0);
        _ffreeentity((av)->entity);
        if (__bbObjCompare((BBObj *)(av), (BBObj *)(cur)) == 0) {
            avatar_list = (av)->next_avatar;
            __bbObjDelete((BBObj *)(av));
        } else {
            while (__bbObjCompare((BBObj *)((cur)->next_avatar), NULL) != 0) {
                if (__bbObjCompare((BBObj *)((cur)->next_avatar), (BBObj *)(av)) == 0) {
                    __bbObjStore(&(cur)->next_avatar, (BBObj *)((av)->next_avatar));
                    __bbObjDelete((BBObj *)(av));
                    break;
                }
                __bbObjStore(&cur, (BBObj *)((cur)->next_avatar));
            }
        }
    }
    _ret = avatar_list;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    return _ret;
}

/* _favatarqueuedelete @ 0x03e790 (48 B) */
void _favatarqueuedelete(struct _tavatar * av) {
    (void)av;
    (av)->delete_queued = 1;
    return;
}

/* _fclearavatars @ 0x03e7c0 (320 B) */
int32_t _fclearavatars(struct _tavatar * avatar_list) {
    (void)avatar_list;
    int32_t _ret = 0;
    struct _tavatar * cur = NULL;
    (void)cur;
    struct _tavatar * next_av = NULL;
    (void)next_av;
    __bbObjStore(&cur, (BBObj *)(avatar_list));
    while (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        __bbObjStore(&next_av, (BBObj *)((cur)->next_avatar));
        (void)_favatarcancelactions(cur, 0, 0);
        _ffreeentity((cur)->entity);
        __bbObjStore(&cur, (BBObj *)(next_av));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    __bbObjRelease((BBObj *)next_av);
    return _ret;
}

/* _fgetavatarbyentity @ 0x03e900 (240 B) */
struct _tavatar * _fgetavatarbyentity(struct _tavatar * avatar_list, int32_t entity) {
    (void)avatar_list;
    (void)entity;
    struct _tavatar * _ret = NULL;
    struct _tavatar * cur = NULL;
    (void)cur;
    __bbObjStore(&cur, (BBObj *)(avatar_list));
    while (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        if ((cur)->entity == entity) {
            _ret = cur;
            goto L_leave;
        }
        __bbObjStore(&cur, (BBObj *)((cur)->next_avatar));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    return _ret;
}

/* _favataraddaction @ 0x03e9f0 (480 B) */
int32_t _favataraddaction(struct _tavatar * av, struct _tavataraction * action, int32_t append) {
    (void)av;
    (void)action;
    (void)append;
    int32_t _ret = 0;
    struct _tavataraction * cur = NULL;
    (void)cur;
    if ((av)->is_dead != 0) {
        _ret = 0;
        goto L_leave;
    }
    if (append != 0) {
        __bbObjStore(&cur, (BBObj *)((av)->cur_action));
        if (__bbObjCompare((BBObj *)(cur), NULL) == 0) {
            __bbObjStore(&(av)->cur_action, (BBObj *)(action));
            _favatarstartaction(av, action);
        } else {
            while (__bbObjCompare((BBObj *)((cur)->next_action), NULL) != 0) {
                __bbObjStore(&cur, (BBObj *)((cur)->next_action));
            }
            __bbObjStore(&(cur)->next_action, (BBObj *)(action));
        }
    } else {
        __bbObjStore(&(action)->next_action, (BBObj *)((av)->cur_action));
        __bbObjStore(&(av)->cur_action, (BBObj *)(action));
        _favatarstartaction(av, action);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    return _ret;
}

/* _favatarremoveaction @ 0x03ebd0 (512 B) */
int32_t _favatarremoveaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t _ret = 0;
    struct _tavataraction * cur = NULL;
    (void)cur;
    __bbObjStore(&cur, (BBObj *)((av)->cur_action));
    if (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        if (__bbObjCompare((BBObj *)(action), (BBObj *)(cur)) == 0) {
            __bbObjStore(&(av)->cur_action, (BBObj *)((action)->next_action));
            (void)_favatarendaction(av, action);
            __bbObjDelete((BBObj *)(action));
        } else {
            while (__bbObjCompare((BBObj *)((cur)->next_action), NULL) != 0) {
                if (__bbObjCompare((BBObj *)((cur)->next_action), (BBObj *)(action)) == 0) {
                    __bbObjStore(&(cur)->next_action, (BBObj *)((action)->next_action));
                    (void)_favatarendaction(av, action);
                    __bbObjDelete((BBObj *)(action));
                    break;
                }
                __bbObjStore(&cur, (BBObj *)((cur)->next_action));
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    return _ret;
}

/* _favatarcancelactions @ 0x03edd0 (512 B) */
int32_t _favatarcancelactions(struct _tavatar * av, int32_t action_type, int32_t skip_current) {
    (void)av;
    (void)action_type;
    (void)skip_current;
    int32_t _ret = 0;
    struct _tavataraction * cur = NULL;
    (void)cur;
    struct _tavataraction * next_action = NULL;
    (void)next_action;
    if ((av)->is_dead != 0) {
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&cur, (BBObj *)((av)->cur_action));
    if (((__bbObjCompare((BBObj *)(cur), NULL) != 0) & skip_current) != 0) {
        __bbObjStore(&cur, (BBObj *)((cur)->next_action));
    }
    while (__bbObjCompare((BBObj *)(cur), NULL) != 0) {
        __bbObjStore(&next_action, (BBObj *)((cur)->next_action));
        if (action_type != 0) {
            if ((cur)->action_type == action_type) {
                (void)_favatarendaction(av, cur);
                __bbObjDelete((BBObj *)(cur));
            }
        } else {
            (void)_favatarendaction(av, cur);
            __bbObjDelete((BBObj *)(cur));
        }
        __bbObjStore(&cur, (BBObj *)(next_action));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur);
    __bbObjRelease((BBObj *)next_action);
    return _ret;
}

/* _favatarfinishaction @ 0x03efd0 (160 B) */
int32_t _favatarfinishaction(struct _tavatar * av, struct _tavataraction * action, int32_t start_next) {
    (void)av;
    (void)action;
    (void)start_next;
    (void)_favatarremoveaction(av, action);
    action = (av)->cur_action;
    if (((__bbObjCompare((BBObj *)(action), NULL) != 0) & start_next) != 0) {
        _favatarstartaction(av, action);
    }
    return 0;
}

/* _favatarstartaction @ 0x03f070 (560 B) */
void _favatarstartaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t avatar_class = 0;
    (void)avatar_class;
    if ((av)->is_dead != 0) {
        (void)_favatarfinishaction(av, action, 1);
    }
    avatar_class = (av)->avatar_class;
    switch (avatar_class) {
    case 1:
        _favatarpetru_startaction(av, action);
        break;
    case 2:
        _favatarecaterina_startaction(av, action);
        break;
    case 3:
        _favatarteodor_startaction(av, action);
        break;
    case 10:
        _favatarspitplant_startaction(av, action);
        break;
    case 11:
        _favatarmagictree_startaction(av, action);
        break;
    case 12:
        _favatarghost_startaction(av, action);
        break;
    case 13:
        _favatarzombie_startaction(av, action);
        break;
    case 14:
        _favatarbatdemon_startaction(av, action);
        break;
    case 15:
        _favatarvlad_startaction(av, action);
        break;
    }
    return;
}

/* _favatarendaction @ 0x03f2a0 (496 B) */
int32_t _favatarendaction(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    int32_t avatar_class = 0;
    (void)avatar_class;
    avatar_class = (av)->avatar_class;
    switch (avatar_class) {
    case 1:
        _favatarpetru_endaction(av, action);
        break;
    case 2:
        _favatarecaterina_endaction(av, action);
        break;
    case 3:
        _favatarteodor_endaction(av, action);
        break;
    case 10:
        _favatarspitplant_endaction(av, action);
        break;
    case 11:
        _favatarmagictree_endaction(av, action);
        break;
    case 12:
        _favatarghost_endaction(av, action);
        break;
    case 13:
        _favatarzombie_endaction(av, action);
        break;
    case 14:
        _favatarbatdemon_endaction(av, action);
        break;
    case 15:
        _favatarvlad_endaction(av, action);
        break;
    }
    return 0;
}

/* _favatarloop @ 0x03f490 (1824 B) */
int32_t _favatarloop(struct _tavatar * av, int32_t post_update) {
    (void)av;
    (void)post_update;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t avatar_class = 0;
    (void)avatar_class;
    if (post_update == 0) {
        _fentityparent((av)->entity, 0, 1);
        if ((av)->pos_reset == 0) {
            dx = _fentityx((av)->entity, 1) - (av)->prev_x;
            dy = _fentityy((av)->entity, 1) - (av)->prev_y;
            dz = _fentityz((av)->entity, 1) - (av)->prev_z;
            (av)->frame_vel_x = dx / _vg_fdeltatime;
            (av)->frame_vel_y = dy / _vg_fdeltatime;
            (av)->frame_vel_z = dz / _vg_fdeltatime;
        }
        _fresetentity((av)->entity);
        if ((av)->on_ground == 0) {
            (void)_fgchannelvolume((av)->footstep_channel, 0.0f);
        }
        if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) == 0) {
            (av)->fatigue = (av)->fatigue - (_vg_fdeltatime * 10.0f);
            if ((av)->fatigue < 0.0f) {
                (av)->fatigue = 0.0f;
            }
        } else {
            (av)->fatigue = (((av)->cur_action)->fatigue_rate * _vg_fdeltatime) + (av)->fatigue;
            if ((av)->fatigue > 100.0f) {
                (av)->fatigue = 100.0f;
            }
        }
    }
    _fscaleentity((av)->entity, 1.0f, 1.0f, 1.0f, 0);
    _frotateentity((av)->entity, 0.0f, _fentityyaw((av)->entity, 0), 0.0f, 0);
    avatar_class = (av)->avatar_class;
    switch (avatar_class) {
    case 1:
        _favatarpetru_loop(av, post_update);
        break;
    case 2:
        _favatarecaterina_loop(av, post_update);
        break;
    case 3:
        _favatarteodor_loop(av, post_update);
        break;
    case 10:
        _favatarspitplant_loop(av, post_update);
        break;
    case 11:
        _favatarmagictree_loop(av, post_update);
        break;
    case 12:
        _favatarghost_loop(av, post_update);
        break;
    case 13:
        (void)_favatarzombie_loop(av, post_update);
        break;
    case 14:
        (void)_favatarbatdemon_loop(av, post_update);
        break;
    case 15:
        _favatarvlad_loop(av, post_update);
        break;
    }
    if (_fisentuntween((av)->entity) == 0) {
        (av)->prev_x = _fentityx((av)->entity, 1);
        (av)->prev_y = _fentityy((av)->entity, 1);
        (av)->prev_z = _fentityz((av)->entity, 1);
        (av)->pos_reset = 0;
    }
    if ((av)->delete_queued != 0) {
        __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(_fdeleteavatar((_vg_game)->avatar_list, av)));
    }
    return 0;
}

/* _favatarrestore @ 0x03fbb0 (224 B) */
int32_t _favatarrestore(struct _tavatar * av) {
    (void)av;
    _fentityparent((av)->entity, 0, 1);
    _fscaleentity((av)->entity, 1.0f, 1.0f, 1.0f, 0);
    _frotateentity((av)->entity, 0.0f, _fentityyaw((av)->entity, 0), 0.0f, 0);
    return 0;
}

/* _favatardefaultcollisions @ 0x03fc90 (2224 B) */
void _favatardefaultcollisions(struct _tavatar * av) {
    (void)av;
    int32_t was_parented = 0;
    (void)was_parented;
    int32_t col_count = 0;
    (void)col_count;
    float avg_nx = 0.0f;
    (void)avg_nx;
    float avg_ny = 0.0f;
    (void)avg_ny;
    float avg_nz = 0.0f;
    (void)avg_nz;
    float normal_count = 0.0f;
    (void)normal_count;
    int32_t i = 0;
    (void)i;
    float nx = 0.0f;
    (void)nx;
    float ny = 0.0f;
    (void)ny;
    float nz = 0.0f;
    (void)nz;
    int32_t col_ent = 0;
    (void)col_ent;
    struct _tgentity * gent = NULL;
    (void)gent;
    float impact_speed = 0.0f;
    (void)impact_speed;
    float vel_dot = 0.0f;
    (void)vel_dot;
    float proj_x = 0.0f;
    (void)proj_x;
    float proj_y = 0.0f;
    (void)proj_y;
    float proj_z = 0.0f;
    (void)proj_z;
    float bounce = 0.0f;
    (void)bounce;
    was_parented = (av)->is_parented;
    (av)->is_parented = 0;
    (av)->on_ground = 0;
    col_count = _fcountcollisions((av)->entity);
    avg_nx = 0.0f;
    avg_ny = 0.0f;
    avg_nz = 0.0f;
    normal_count = 0.0f;
    for (i = 1; i <= col_count; i = i + 1) {
        avg_nx = _fcollisionnx((av)->entity, i) + avg_nx;
        avg_ny = _fcollisionny((av)->entity, i) + avg_ny;
        avg_nz = _fcollisionnz((av)->entity, i) + avg_nz;
        normal_count = normal_count + 1.0f;
    }
    if (col_count > 0) {
        avg_nx = avg_nx / normal_count;
        avg_ny = avg_ny / normal_count;
        avg_nz = avg_nz / normal_count;
    }
    for (i = 1; i <= col_count; i = i + 1) {
        nx = _fcollisionnx((av)->entity, i);
        ny = _fcollisionny((av)->entity, i);
        nz = _fcollisionnz((av)->entity, i);
        col_ent = _fcollisionentity((av)->entity, i);
        if (((__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) & ((__bbStrCompare(_fentityname(col_ent), __bbStrConst("shieldenergy")) == 0) | (__bbStrCompare(_fentityname(col_ent), __bbStrConst("shieldcol")) == 0))) != 0) {
            (void)_favataractionblocked(av, ((_vg_game)->local_player)->avatars[2]);
        }
        __bbObjStore(&gent, (BBObj *)(_ffindgentitybyent((_vg_game)->world, col_ent)));
        if (__bbObjCompare((BBObj *)(gent), NULL) != 0) {
            if (ny > 0.1f) {
                _fentityparent((av)->entity, col_ent, 1);
                (av)->is_parented = 1;
            }
            if (ny > 0.69999999f) {
                impact_speed = __bbFAbs((av)->vel_y);
                (void)_favataractionland(av, impact_speed);
                if (impact_speed > 8.0f) {
                    impact_speed = impact_speed - 8.0f;
                    (void)_favatarhurt(av, (impact_speed * 15.0f), 0);
                }
                (av)->on_ground = 1;
                (av)->vel_y = 0.0f;
                (av)->vel_x = 0.0f;
                (av)->vel_z = 0.0f;
            } else {
                vel_dot = ((nx * (av)->vel_x) + (ny * (av)->vel_y)) + (nz * (av)->vel_z);
                proj_x = nx * vel_dot;
                proj_y = ny * vel_dot;
                proj_z = nz * vel_dot;
                bounce = 1.1f;
                (av)->vel_x = (av)->vel_x - (proj_x * bounce);
                (av)->vel_y = (av)->vel_y - (proj_y * bounce);
                (av)->vel_z = (av)->vel_z - (proj_z * bounce);
            }
        }
    }
    if ((((av)->is_parented == 0) & (was_parented != (av)->is_parented)) != 0) {
        (av)->vel_x = (av)->vel_x + (av)->frame_vel_x;
        (av)->vel_y = (av)->vel_y + (av)->frame_vel_y;
        (av)->vel_z = (av)->vel_z + (av)->frame_vel_z;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)gent);
}

/* _favatarapplygravity @ 0x040540 (640 B) */
int32_t _favatarapplygravity(struct _tavatar * av, int32_t fall_anim, float gravity) {
    (void)av;
    (void)fall_anim;
    (void)gravity;
    int32_t _ret = 0;
    float down_vel = 0.0f;
    (void)down_vel;
    struct _tavataraction * action = NULL;
    (void)action;
    down_vel = -1.5f;
    __bbObjStore(&action, (BBObj *)((av)->cur_action));
    if (__bbObjCompare((BBObj *)(action), NULL) != 0) {
        if ((((action)->action_type == 1) & ((action)->mode == 3)) != 0) {
            down_vel = -3.0f;
        }
    }
    _ftranslateentity((av)->entity, 0.0f, ((down_vel * _vg_fdeltatime) + ((av)->vel_y * _vg_fdeltatime)), 0.0f, 0);
    (av)->vel_y = (av)->vel_y - (gravity * _vg_fdeltatime);
    if ((av)->on_ground == 0) {
        _ftranslateentity((av)->entity, ((av)->vel_x * _vg_fdeltatime), 0.0f, ((av)->vel_z * _vg_fdeltatime), 0);
    }
    if ((av)->vel_y < -1.5f) {
        (void)_favataractionfall(av, 1);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarhurt @ 0x0407c0 (352 B) */
int32_t _favatarhurt(struct _tavatar * av, float damage, int32_t damage_type) {
    (void)av;
    (void)damage;
    (void)damage_type;
    if ((av)->is_dead == 0) {
        if ((av)->invulnerable != 0) {
            return 0;
        }
        if (__bbObjCompare((BBObj *)((av)->owner), NULL) != 0) {
            (void)_ffullhudflash(255.0f, 0.0f, 0.0f);
        }
        (av)->health = (av)->health - damage;
        if ((av)->health <= 0.0f) {
            (av)->health = 0.0f;
            (void)_favataractiondeath(av);
            return 0;
        }
        (void)_favataractionpain(av, damage, damage_type);
    }
    return 0;
}

/* _favatarheal @ 0x040920 (144 B) */
int32_t _favatarheal(struct _tavatar * av, float amount) {
    (void)av;
    (void)amount;
    (av)->health = (av)->health + amount;
    if ((av)->health > 100.0f) {
        (av)->health = 100.0f;
    }
    return 0;
}

/* _favatargetitem @ 0x0409b0 (448 B) */
int32_t _favatargetitem(struct _tavatar * av, int32_t item_id) {
    (void)av;
    (void)item_id;
    int32_t sel_item = 0;
    (void)sel_item;
    int32_t slot = 0;
    (void)slot;
    if (((__bbObjCompare((BBObj *)((av)->owner), NULL) == 0) | (item_id == 0)) != 0) {
        return 0;
    }
    sel_item = item_id;
    switch (sel_item) {
    case 1:
        if ((av)->avatar_class == 3) {
            (void)_favatarteodorgetshield(av);
            return 1;
        }
        break;
    case 2:
        if ((av)->avatar_class == 1) {
            (void)_favatarpetrugetcrossbow(av);
            return 1;
        }
        break;
    default:
        for (slot = 0; slot <= 2; slot = slot + 1) {
            if ((av)->items[slot] == 0) {
                (av)->items[slot] = item_id;
                (av)->item_count = (av)->item_count + 1;
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* _favatardropitem @ 0x040b70 (192 B) */
int32_t _favatardropitem(struct _tavatar * av, int32_t item_id) {
    (void)av;
    (void)item_id;
    int32_t slot = 0;
    (void)slot;
    while (slot <= 2) {
        if ((av)->items[slot] == item_id) {
            (av)->items[slot] = 0;
            (av)->item_count = (av)->item_count - 1;
            return 1;
        }
        slot = slot + 1;
    }
    return 0;
}

/* _favataractionwalk @ 0x040c30 (512 B) */
struct _tavataraction * _favataractionwalk(struct _tavatar * av, float x, float y, float z, int32_t walk_mode, struct _tgentity * target_gent) {
    (void)av;
    (void)x;
    (void)y;
    (void)z;
    (void)walk_mode;
    (void)target_gent;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t ref_ent = 0;
    (void)ref_ent;
    (void)_favatarcancelactions(av, 1, 0);
    (void)_favatarcancelactions(av, 2, 1);
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 1;
    (action)->mode = walk_mode;
    __bbObjStore(&(action)->target_gentity, (BBObj *)(target_gent));
    ref_ent = 0;
    if (__bbObjCompare((BBObj *)(target_gent), NULL) != 0) {
        ref_ent = (target_gent)->entity;
    }
    _ftformpoint(x, y, z, 0, ref_ent);
    (action)->target_x = _ftformedx();
    (action)->target_y = _ftformedy();
    (action)->target_z = _ftformedz();
    (void)_favataraddaction(av, action, 1);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarwalkdefaultloop @ 0x040e30 (1792 B) */
void _favatarwalkdefaultloop(struct _tavatar * av, struct _tavataraction * action, float sneak_speed, float walk_speed, float run_speed, float stop_dist) {
    (void)av;
    (void)action;
    (void)sneak_speed;
    (void)walk_speed;
    (void)run_speed;
    (void)stop_dist;
    int32_t ref_ent = 0;
    (void)ref_ent;
    float target_x = 0.0f;
    (void)target_x;
    float target_y = 0.0f;
    (void)target_y;
    float target_z = 0.0f;
    (void)target_z;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t moving = 0;
    (void)moving;
    float dist = 0.0f;
    (void)dist;
    float fwd_dot = 0.0f;
    (void)fwd_dot;
    float dist_delta = 0.0f;
    (void)dist_delta;
    int32_t walk_mode = 0;
    (void)walk_mode;
    if (__bbObjCompare((BBObj *)((action)->target_avatar), NULL) != 0) {
        (action)->target_x = _fentityx(((action)->target_avatar)->entity, 1);
        (action)->target_y = _fentityy(((action)->target_avatar)->entity, 1);
        (action)->target_z = _fentityz(((action)->target_avatar)->entity, 1);
    }
    ref_ent = 0;
    if (__bbObjCompare((BBObj *)((action)->target_gentity), NULL) != 0) {
        ref_ent = ((action)->target_gentity)->entity;
    }
    _ftformpoint((action)->target_x, (action)->target_y, (action)->target_z, ref_ent, 0);
    target_x = _ftformedx();
    target_y = _ftformedy();
    target_z = _ftformedz();
    (action)->timer = (action)->timer + _vg_fdeltatime;
    dx = target_x - _fentityx((av)->entity, 1);
    dy = 0.0f;
    dz = target_z - _fentityz((av)->entity, 1);
    moving = 1;
    dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
    if (dist > stop_dist) {
        dx = dx / dist;
        dy = dy / dist;
        dz = dz / dist;
        _ftformvector(0.0f, 0.0f, 1.0f, (av)->entity, 0);
        fwd_dot = ((_ftformedx() * dx) + (_ftformedy() * dy)) + (_ftformedz() * dz);
        if (((fwd_dot < 0.0f) & (dist < 0.40000001f)) != 0) {
            moving = 0;
        }
        dist_delta = __bbFAbs((dist - (action)->last_dist));
        if (dist_delta < 0.0099999998f) {
            (action)->stuck_timer = (action)->stuck_timer + _vg_fdeltatime;
        }
        if ((action)->stuck_timer > 0.5f) {
            moving = 0;
        }
        (action)->last_dist = dist;
    } else {
        moving = 0;
    }
    if (moving == 0) {
        (void)_favatarfinishaction(av, action, 1);
    } else {
        _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
        walk_mode = (action)->mode;
        switch (walk_mode) {
        case 1:
            (action)->speed = sneak_speed;
            break;
        case 2:
            (action)->speed = walk_speed;
            break;
        case 3:
            (action)->speed = run_speed;
            break;
        }
        _fmoveentity((av)->entity, 0.0f, 0.0f, ((action)->speed * _vg_fdeltatime));
    }
    return;
}

/* _favatarwalkdefaultstart @ 0x041530 (656 B) */
int32_t _favatarwalkdefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t sneak_anim, int32_t walk_anim, int32_t run_anim) {
    (void)av;
    (void)action;
    (void)sneak_anim;
    (void)walk_anim;
    (void)run_anim;
    int32_t walk_mode = 0;
    (void)walk_mode;
    if ((av)->on_ground == 0) {
        (void)_favatarfinishaction(av, action, 1);
        return 0;
    }
    walk_mode = (action)->mode;
    switch (walk_mode) {
    case 1:
        if (_fanimseq((av)->entity) != sneak_anim) {
            _fanimate((av)->entity, 1, 24.0f, sneak_anim, 0.2f);
        }
        (action)->fatigue_rate = -4.0f;
        break;
    case 2:
        if (_fanimseq((av)->entity) != walk_anim) {
            _fanimate((av)->entity, 1, 24.0f, walk_anim, 0.2f);
        }
        (action)->fatigue_rate = -2.0f;
        break;
    case 3:
        if (_fanimseq((av)->entity) != run_anim) {
            if ((av)->avatar_class == 3) {
                _fanimate((av)->entity, 1, 19.200001f, run_anim, 0.2f);
            } else {
                _fanimate((av)->entity, 1, 24.0f, run_anim, 0.2f);
            }
        }
        (action)->fatigue_rate = 4.0f;
        break;
    }
    return 0;
}

/* _favataractionshot @ 0x0417c0 (416 B) */
struct _tavataraction * _favataractionshot(struct _tavatar * av, float x, float y, float z, int32_t mode, struct _tavatar * target_av, int32_t keep_actions) {
    (void)av;
    (void)x;
    (void)y;
    (void)z;
    (void)mode;
    (void)target_av;
    (void)keep_actions;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    int32_t fatigue_rate = 0;
    (void)fatigue_rate;
    if (keep_actions == 0) {
        (void)_favatarcancelactions(av, 1, 0);
        (void)_favatarcancelactions(av, 2, 1);
    }
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 2;
    (action)->mode = mode;
    (action)->target_x = x;
    (action)->target_y = y;
    (action)->target_z = z;
    __bbObjStore(&(action)->target_avatar, (BBObj *)(target_av));
    (action)->fatigue_rate = (float)(fatigue_rate);
    (void)_favataraddaction(av, action, 1);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarshotdefaultstart @ 0x041960 (96 B) */
int32_t _favatarshotdefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    _fanimate((av)->entity, 3, 24.0f, anim_seq, 0.2f);
    return 0;
}

/* _favatarshotdefaultloop @ 0x0419c0 (832 B) */
int32_t _favatarshotdefaultloop(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq, float fire_time) {
    (void)av;
    (void)action;
    (void)anim_seq;
    (void)fire_time;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    if (((_fanimtime((av)->entity) > fire_time) & ((action)->phase == 0)) != 0) {
        (action)->phase = 1;
        return 1;
    }
    if (((_fanimseq((av)->entity) != anim_seq) | (_fanimating((av)->entity) == 0)) != 0) {
        (void)_favatarfinishaction(av, action, 1);
    } else {
        if (__bbObjCompare((BBObj *)((action)->target_avatar), NULL) != 0) {
            (action)->target_x = _fentityx(((action)->target_avatar)->entity, 1);
            (action)->target_y = _fentityy(((action)->target_avatar)->entity, 1);
            (action)->target_z = _fentityz(((action)->target_avatar)->entity, 1);
        }
        dx = (action)->target_x - _fentityx((av)->entity, 0);
        dy = 0.0f;
        dz = (action)->target_z - _fentityz((av)->entity, 0);
        _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
    }
    return 0;
}

/* _favataractionuse @ 0x041d00 (240 B) */
struct _tavataraction * _favataractionuse(struct _tavatar * av, struct _tgentity * target_gent) {
    (void)av;
    (void)target_gent;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 3;
    __bbObjStore(&(action)->target_gentity, (BBObj *)(target_gent));
    (void)_favataraddaction(av, action, 1);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarusedefaultstart @ 0x041df0 (192 B) */
void _favatarusedefaultstart(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    if (_fentitydistance((av)->entity, ((action)->target_gentity)->entity) < 1.5f) {
        (void)_factivategentity((action)->target_gentity);
    }
    (void)_favatarfinishaction(av, action, 1);
    return;
}

/* _favataractionjump @ 0x041eb0 (480 B) */
struct _tavataraction * _favataractionjump(struct _tavatar * av, float x, float y, float z) {
    (void)av;
    (void)x;
    (void)y;
    (void)z;
    struct _tavataraction * _ret = NULL;
    int32_t walk_mode = 0;
    (void)walk_mode;
    struct _tavataraction * action = NULL;
    (void)action;
    if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
        if (((av)->cur_action)->action_type == 1) {
            walk_mode = ((av)->cur_action)->mode;
        }
    }
    (void)_favatarcancelactions(av, 1, 0);
    (void)_favatarcancelactions(av, 4, 1);
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 4;
    (action)->target_x = x;
    (action)->target_y = y;
    (action)->target_z = z;
    (action)->mode = walk_mode;
    (void)_favataraddaction(av, action, 1);
    (void)_favataractionfall(av, 0);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarjumpdefaultstart @ 0x042090 (224 B) */
int32_t _favatarjumpdefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if ((av)->on_ground == 0) {
        (void)_favatarfinishaction(av, action, 1);
        return 0;
    }
    if (_fanimseq((av)->entity) != anim_seq) {
        _fanimate((av)->entity, 3, 24.0f, anim_seq, 0.1f);
    }
    return 1;
}

/* _favatarjumpdefaultloop @ 0x042170 (1216 B) */
int32_t _favatarjumpdefaultloop(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq, float jump_time) {
    (void)av;
    (void)action;
    (void)anim_seq;
    (void)jump_time;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float dist = 0.0f;
    (void)dist;
    int32_t walk_mode = 0;
    (void)walk_mode;
    dx = (action)->target_x - _fentityx((av)->entity, 1);
    dy = 0.0f;
    dz = (action)->target_z - _fentityz((av)->entity, 1);
    dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
    walk_mode = (action)->mode;
    switch (walk_mode) {
    case 1:
        if (dist > 1.2f) {
            dist = 1.2f;
        }
        break;
    case 2:
        if (dist > 2.2f) {
            dist = 2.2f;
        }
        break;
    case 3:
        if (dist > 4.3000002f) {
            dist = 4.3000002f;
        }
        break;
    default:
        if (dist > 0.0f) {
            dist = 0.0f;
        }
        break;
    }
    if (((_fanimtime((av)->entity) > jump_time) & ((action)->phase == 0)) != 0) {
        _ftformvector(0.0f, 0.0f, dist, (av)->entity, 0);
        (av)->vel_x = (av)->vel_x + _ftformedx();
        (av)->vel_z = (av)->vel_z + _ftformedz();
        (av)->vel_y = (av)->vel_y + 6.0f;
        (action)->phase = 1;
        return 1;
    }
    if (dist > 0.0f) {
        _faligntovector((av)->entity, dx, dy, dz, 3, (6.0f * _vg_fdeltatime));
    }
    if (((_fanimseq((av)->entity) != anim_seq) | (_fanimating((av)->entity) == 0)) != 0) {
        (void)_favatarfinishaction(av, action, 1);
    }
    return 0;
}

/* _favataractionfall @ 0x042630 (528 B) */
struct _tavataraction * _favataractionfall(struct _tavatar * av, int32_t immediate) {
    (void)av;
    (void)immediate;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
        __bbObjStore(&action, (BBObj *)((av)->cur_action));
        if ((action)->action_type == 5) {
            _ret = NULL;
            goto L_leave;
        }
        if ((action)->action_type == 1) {
            _ftformvector(0.0f, 0.0f, (action)->speed, (av)->entity, 0);
            (av)->vel_x = (av)->vel_x + _ftformedx();
            (av)->vel_z = (av)->vel_z + _ftformedz();
        }
    }
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 5;
    (void)_favataraddaction(av, action, (immediate == 0));
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarfalldefaultstart @ 0x042840 (128 B) */
void _favatarfalldefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if (_fanimseq((av)->entity) != anim_seq) {
        _fanimate((av)->entity, 1, 24.0f, anim_seq, 0.2f);
    }
    return;
}

/* _favatarfalldefaultloop @ 0x0428c0 (32 B) */
void _favatarfalldefaultloop(void) {
    return;
}

/* _favataractionland @ 0x0428e0 (352 B) */
struct _tavataraction * _favataractionland(struct _tavatar * av, float impact_speed) {
    (void)av;
    (void)impact_speed;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
        if (((av)->cur_action)->action_type == 5) {
            (void)_favatarfinishaction(av, (av)->cur_action, 0);
            __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
            (action)->action_type = 6;
            (action)->target_y = impact_speed;
            (void)_favataraddaction(av, action, 0);
            _ret = action;
            goto L_leave;
        }
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarlanddefaultstart @ 0x042a40 (128 B) */
int32_t _favatarlanddefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if (_fanimseq((av)->entity) != anim_seq) {
        _fanimate((av)->entity, 3, 24.0f, anim_seq, 0.16000001f);
    }
    return 0;
}

/* _favatarlanddefaultloop @ 0x042ac0 (192 B) */
void _favatarlanddefaultloop(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if (((_fanimseq((av)->entity) != anim_seq) | (_fanimating((av)->entity) == 0)) != 0) {
        (void)_favatarfinishaction(av, action, 1);
    }
    return;
}

/* _favataractionpain @ 0x042b80 (352 B) */
struct _tavataraction * _favataractionpain(struct _tavatar * av, float damage, int32_t damage_type) {
    (void)av;
    (void)damage;
    (void)damage_type;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    if (__bbObjCompare((BBObj *)((av)->cur_action), NULL) != 0) {
        if (((av)->cur_action)->action_type == 7) {
            _ret = NULL;
            goto L_leave;
        }
    }
    (void)_favatarcancelactions(av, 0, 0);
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->mode = damage_type;
    (action)->action_type = 7;
    (void)_favataraddaction(av, action, 0);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarpaindefaultstart @ 0x042ce0 (160 B) */
int32_t _favatarpaindefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if ((action)->mode != 1) {
        if (_fanimseq((av)->entity) != anim_seq) {
            _fanimate((av)->entity, 3, 21.599998f, anim_seq, 0.16000001f);
        }
    }
    return 0;
}

/* _favatarpaindefaultloop @ 0x042d80 (256 B) */
void _favatarpaindefaultloop(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if ((action)->mode != 1) {
        if (((_fanimseq((av)->entity) != anim_seq) | (_fanimating((av)->entity) == 0)) != 0) {
            (void)_favatarfinishaction(av, action, 1);
        }
    } else {
        (void)_favatarfinishaction(av, action, 1);
    }
    return;
}

/* _favataractiondeath @ 0x042e80 (256 B) */
struct _tavataraction * _favataractiondeath(struct _tavatar * av) {
    (void)av;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    (void)_favatarcancelactions(av, 0, 0);
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 8;
    (void)_favataraddaction(av, action, 1);
    (av)->is_dead = 1;
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatardeathdefaultstart @ 0x042f80 (160 B) */
void _favatardeathdefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if (_fanimseq((av)->entity) != anim_seq) {
        _fanimate((av)->entity, 3, 24.0f, anim_seq, 0.2f);
    }
    (action)->timer = 1.0f;
    return;
}

/* _favatardeathdefaultloop @ 0x043020 (1264 B) */
void _favatardeathdefaultloop(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    struct _tgentity * spawn = NULL;
    (void)spawn;
    if (_fanimating((av)->entity) == 0) {
        if ((action)->timer != 0.0f) {
            (action)->timer = (action)->timer - (_vg_fdeltatime * 0.5f);
            if ((action)->timer < 0.0f) {
                (action)->timer = 0.0f;
                __bbObjStore(&spawn, (BBObj *)(_ffindplayerspawn((_vg_game)->world, (av)->avatar_class, (av)->spawn_level)));
                if (__bbObjCompare((BBObj *)(spawn), NULL) != 0) {
                    _fentityparent((av)->entity, 0, 1);
                    (void)_fpositionavatar(av, _fentityx((spawn)->entity, 1), _fentityy((spawn)->entity, 1), _fentityz((spawn)->entity, 1));
                    (void)_frotateavatar(av, _fentitypitch((spawn)->entity, 0), _fentityyaw((spawn)->entity, 0), _fentityroll((spawn)->entity, 0));
                    (void)_fspawneffect(_fentityx((spawn)->entity, 1), _fentityy((spawn)->entity, 1), _fentityz((spawn)->entity, 1));
                    (void)_fentityalphaut((av)->entity, 1.0f, 1);
                    (av)->is_dead = 0;
                    (av)->health = 100.0f;
                    (av)->mana = 0.0f;
                    (av)->fatigue = 0.0f;
                    (av)->vel_x = 0.0f;
                    (av)->vel_y = 0.0f;
                    (av)->vel_z = 0.0f;
                    if (((av)->selected & (_vg_numselavatars > 1)) != 0) {
                        (av)->selected = 0;
                        _vg_numselavatars = _vg_numselavatars - 1;
                    }
                    (void)_favatarfinishaction(av, action, 1);
                }
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spawn);
}

/* _favataractionblocked @ 0x043510 (336 B) */
struct _tavataraction * _favataractionblocked(struct _tavatar * av, struct _tavatar * blocker) {
    (void)av;
    (void)blocker;
    struct _tavataraction * _ret = NULL;
    struct _tavataraction * action = NULL;
    (void)action;
    (void)_favatarcancelactions(av, 0, 0);
    __bbObjStore(&action, (BBObj *)((struct _tavataraction *)__bbObjNew(&_tavataraction_type)));
    (action)->action_type = 11;
    (action)->last_dist = _fentitydistance((av)->entity, (blocker)->entity);
    __bbObjStore(&(action)->target_avatar, (BBObj *)(blocker));
    (void)_favataraddaction(av, action, 0);
    _ret = action;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)action);
    return _ret;
}

/* _favatarblockeddefaultstart @ 0x043660 (128 B) */
void _favatarblockeddefaultstart(struct _tavatar * av, struct _tavataraction * action, int32_t anim_seq) {
    (void)av;
    (void)action;
    (void)anim_seq;
    if (_fanimseq((av)->entity) != anim_seq) {
        _fanimate((av)->entity, 1, 24.0f, anim_seq, 0.2f);
    }
    return;
}

/* _favatarblockeddefaultloop @ 0x0436e0 (288 B) */
int32_t _favatarblockeddefaultloop(struct _tavatar * av, struct _tavataraction * action) {
    (void)av;
    (void)action;
    if (__bbFAbs(((action)->last_dist - _fentitydistance((av)->entity, ((action)->target_avatar)->entity))) > 0.1f) {
        (void)_favatarfinishaction(av, action, 1);
        return 0;
    }
    if (((action)->target_avatar)->is_dead != 0) {
        (void)_favatarfinishaction(av, action, 1);
    }
    return 0;
}

/* _favatarfstepssounds @ 0x043800 (464 B) */
void _favatarfstepssounds(struct _tavatar * av, struct _tavataraction * action, float sneak_pitch, float walk_pitch, float run_pitch) {
    (void)av;
    (void)action;
    (void)sneak_pitch;
    (void)walk_pitch;
    (void)run_pitch;
    int32_t walk_mode = 0;
    (void)walk_mode;
    if (_fgchannelplaying((av)->footstep_channel) == 0) {
        (av)->footstep_channel = _fplaygsound((_vg_res)->walk_run_sound, (av)->entity, 0.0f, 0.0f, 0.0f, 11025);
    }
    walk_mode = (action)->mode;
    switch (walk_mode) {
    case 1:
        (void)_fgchannelrelpitch((av)->footstep_channel, sneak_pitch);
        (void)_fgchannelvolume((av)->footstep_channel, 0.60000002f);
        break;
    case 2:
        (void)_fgchannelrelpitch((av)->footstep_channel, walk_pitch);
        (void)_fgchannelvolume((av)->footstep_channel, 0.80000001f);
        break;
    case 3:
        (void)_fgchannelrelpitch((av)->footstep_channel, run_pitch);
        (void)_fgchannelvolume((av)->footstep_channel, 1.0f);
        break;
    }
    return;
}

/* _favatarbreathsounds @ 0x0439d0 (400 B) */
int32_t _favatarbreathsounds(struct _tavatar * av, int32_t breath_snd, float base_pitch, float pitch_range) {
    (void)av;
    (void)breath_snd;
    (void)base_pitch;
    (void)pitch_range;
    float intensity = 0.0f;
    (void)intensity;
    if ((((av)->is_dead == 0) & ((av)->fatigue > 40.0f)) != 0) {
        if (_fgchannelplaying((av)->sound_channel) == 0) {
            (av)->sound_channel = _fplaygsound(breath_snd, (av)->entity, 0.0f, 1.0f, 0.0f, 22050);
            intensity = ((av)->fatigue - 40.0f) / 40.0f;
            (void)_fgchannelrelpitch((av)->sound_channel, ((intensity * pitch_range) + base_pitch));
            (void)_fgchannelvolume((av)->sound_channel, intensity);
        }
    }
    return 0;
}

/* _favatarlandsounds @ 0x043b60 (608 B) */
void _favatarlandsounds(struct _tavatar * av, struct _tavataraction * action, int32_t light_snd, int32_t medium_snd, int32_t heavy_snd) {
    (void)av;
    (void)action;
    (void)light_snd;
    (void)medium_snd;
    (void)heavy_snd;
    int32_t sound_idx = 0;
    (void)sound_idx;
    int32_t sel_idx = 0;
    (void)sel_idx;
    sound_idx = -1;
    if ((action)->target_y > 3.0f) {
        sound_idx = 0;
    }
    if ((action)->target_y > 4.0f) {
        sound_idx = 1;
    }
    if ((action)->target_y > 7.0f) {
        sound_idx = 2;
    }
    sel_idx = sound_idx;
    switch (sel_idx) {
    case 0:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound(light_snd, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    case 1:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound(medium_snd, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    case 2:
        (void)_fstopgchannel((av)->sound_channel);
        (av)->sound_channel = _fplaygsound(heavy_snd, (av)->entity, 0.0f, 1.0f, 0.0f, 0);
        break;
    }
    return;
}
