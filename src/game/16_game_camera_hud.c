/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 16_game_camera_hud (functions 528..558) */
#include "vog_funcs.h"

/* _fcreategame @ 0x049b00 (560 B) */
void _fcreategame(int32_t start_level, int32_t game_time_ms, int32_t rng_seed) {
    (void)start_level;
    (void)game_time_ms;
    (void)rng_seed;
    struct _tplayer * local_player = NULL;
    (void)local_player;
    __bbObjStore(&_vg_game, (BBObj *)((struct _tgame *)__bbObjNew(&_tgame_type)));
    __bbObjStore(&_vg_controls, (BBObj *)((struct _tcontrols *)__bbObjNew(&_tcontrols_type)));
    _vg_walkmode = 2;
    if (rng_seed == 0) {
        (_vg_game)->rng_seed = _fmillisecs();
    } else {
        (_vg_game)->rng_seed = rng_seed;
    }
    _fseedrnd((_vg_game)->rng_seed);
    _fmovemouse((_vg_iscrwidth >> 1), (_vg_iscrheight >> 1));
    _fstart_if((float)(_vg_iscrwidth), (float)(_vg_iscrheight));
    _fsetupcamera();
    (void)_floadresources();
    (void)_fsetupcollisions();
    __bbObjStore(&local_player, (BBObj *)(_fgamecreateplayer(__bbStrLoad(&_vg_playername))));
    __bbObjStore(&(_vg_game)->local_player, (BBObj *)(local_player));
    (_vg_game)->game_time_ms = game_time_ms;
    (void)_fgamechangelevel(start_level, 1);
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)local_player);
}

/* _ffreegame @ 0x049d30 (224 B) */
void _ffreegame(void) {
    if (__bbObjCompare((BBObj *)(_vg_game), NULL) != 0) {
        _fvcr_stop();
        (void)_fclearscrmessages();
        _fclearuntweened();
        (void)_fgamefreeworld();
        _ffreecamera();
        _ffreeresources();
        (void)_ffree_if();
        (void)_fdeleteplayer((_vg_game)->player_list, (_vg_game)->local_player);
        __bbObjDelete((BBObj *)(_vg_controls));
        __bbObjDelete((BBObj *)(_vg_game));
        __bbObjStore(&_vg_game, NULL);
    }
    return;
}

/* _fgamequeuelevelchange @ 0x049e10 (928 B) */
int32_t _fgamequeuelevelchange(int32_t target_level, int32_t completed) {
    (void)target_level;
    (void)completed;
    BBStr * t_3;
    BBStr * t_7;
    if ((_vg_game)->level_fade_out == 0.0f) {
        (_vg_game)->queued_level = target_level;
        (_vg_game)->level_fade_out = 1.0f;
        if (completed != 0) {
            t_3 = _fsformat(_fmsg(__bbStrConst("level_complete")), __bbStrFromInt((_vg_game)->current_level), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""));
            (void)t_3;
            (void)_faddscrmessage(t_3, 2.0f, 1);
        } else {
            t_7 = _fsformat(_fmsg(__bbStrConst("level_failed")), __bbStrFromInt((_vg_game)->current_level), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""));
            (void)t_7;
            (void)_faddscrmessage(t_7, 2.0f, 1);
        }
        _ffullhudcolor(0.0f, 0.0f, 0.0f);
        (void)_ffullhudalpha(0.0f);
        (void)_fplaygsound((_vg_res)->end_level_sound, 0, 0.0f, 1.0f, 0.0f, 0);
    }
    return 0;
}

/* _fgamechangelevel @ 0x04a1b0 (2256 B) */
int32_t _fgamechangelevel(int32_t level, int32_t save_progress) {
    (void)level;
    (void)save_progress;
    int32_t _ret = 0;
    int32_t sel_level = 0;
    (void)sel_level;
    BBStr * demo_path = NULL;
    (void)demo_path;
    BBStr * cur_time = NULL;
    (void)cur_time;
    if (save_progress != 0) {
        (void)_fsavegame_initialize(__bbStrConst(".\\savegame"), __bbStrConst("vog.sav"));
        (void)_fsavegame_putslot(_vg_savegamecurrentslot, level, (_vg_game)->game_time_ms);
        (void)_fsavegame_finalize();
    }
    if (_fiscd_inserted() == 0) {
        (void)_fendgame();
        _ret = 0;
        goto L_leave;
    }
    (void)_fgamefreeworld();
    sel_level = level;
    switch (sel_level) {
    case 1:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s01"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\city\\city.glw"), level);
        break;
    case 2:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s02"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\forest\\forest.glw"), level);
        break;
    case 3:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s03"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\forest\\river.glw"), level);
        break;
    case 4:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s04"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\mine\\mine.glw"), level);
        break;
    case 5:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s05"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\snow\\snow.glw"), level);
        break;
    case 6:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s06"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\cemetery\\cemetery.glw"), level);
        break;
    case 7:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s07"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\underground\\underground.glw"), level);
        break;
    case 8:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s08"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\bridges\\bridges.glw"), level);
        break;
    case 9:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s09"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\bighall\\bighall.glw"), level);
        break;
    case 10:
        (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s10"));
        _fgamechangemap(__bbStrConst("gfx\\levels\\endgame\\endgame.glw"), level);
        break;
    case 11:
        (void)_fendgame();
        _ret = 0;
        goto L_leave;
    }
    (_vg_game)->current_level = level;
    (_vg_game)->level_started = 0;
    __bbStrStore(&demo_path, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("demos\\level"), __bbStrFromInt(level)), __bbStrConst(" ")), _fcurrentdate()), __bbStrConst(" - ")));
    __bbStrStore(&cur_time, _fcurrenttime());
    __bbStrStore(&demo_path, __bbStrConcat(__bbStrConcat(__bbStrLoad(&demo_path), _fmid(__bbStrLoad(&cur_time), 1, 2)), __bbStrConst("h")));
    __bbStrStore(&demo_path, __bbStrConcat(__bbStrConcat(__bbStrLoad(&demo_path), _fmid(__bbStrLoad(&cur_time), 4, 2)), __bbStrConst("m")));
    __bbStrStore(&demo_path, __bbStrConcat(__bbStrConcat(__bbStrLoad(&demo_path), _fmid(__bbStrLoad(&cur_time), 7, 2)), __bbStrConst("s")));
    __bbStrStore(&demo_path, __bbStrConcat(_flower(__bbStrLoad(&demo_path)), __bbStrConst(".vcr")));
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(demo_path);
    __bbStrRelease(cur_time);
    return _ret;
}

/* _fcreatefullhud @ 0x04aa80 (352 B) */
int32_t _fcreatefullhud(void) {
    if ((_vg_game)->fullhud_sprite == 0) {
        (_vg_game)->fullhud_sprite = _fcreatesprite(((_vg_game)->world)->camera);
        _fscalesprite((_vg_game)->fullhud_sprite, 1.1f, 1.1f);
        _fpositionentity((_vg_game)->fullhud_sprite, 0.0f, 0.0f, 1.0f, 0);
        _fentitycolor((_vg_game)->fullhud_sprite, 0.0f, 0.0f, 0.0f);
        _fentityalpha((_vg_game)->fullhud_sprite, 1.0f);
        _fentityorder((_vg_game)->fullhud_sprite, (-20));
    }
    return 0;
}

/* _fdestroyfullhud @ 0x04abe0 (112 B) */
void _fdestroyfullhud(void) {
    if ((_vg_game)->fullhud_sprite != 0) {
        _ffreeentity((_vg_game)->fullhud_sprite);
        (_vg_game)->fullhud_sprite = 0;
    }
    return;
}

/* _ffullhudalpha @ 0x04ac50 (96 B) */
int32_t _ffullhudalpha(float alpha) {
    (void)alpha;
    if ((_vg_game)->fullhud_locked == 0) {
        _fentityalpha((_vg_game)->fullhud_sprite, alpha);
    }
    return 0;
}

/* _flockfullhud @ 0x04acb0 (48 B) */
int32_t _flockfullhud(void) {
    (_vg_game)->fullhud_locked = 1;
    return 0;
}

/* _funlockfullhud @ 0x04ace0 (48 B) */
void _funlockfullhud(void) {
    (_vg_game)->fullhud_locked = 0;
    return;
}

/* _ffullhudcolor @ 0x04ad10 (112 B) */
void _ffullhudcolor(float r, float g, float b) {
    (void)r;
    (void)g;
    (void)b;
    if ((_vg_game)->fullhud_locked == 0) {
        _fentitycolor((_vg_game)->fullhud_sprite, r, g, b);
    }
    return;
}

/* _ffullhudflash @ 0x04ad80 (192 B) */
int32_t _ffullhudflash(float r, float g, float b) {
    (void)r;
    (void)g;
    (void)b;
    if ((_vg_game)->fullhud_locked == 0) {
        _fentitycolor((_vg_game)->fullhud_sprite, r, g, b);
        _fentityalpha((_vg_game)->fullhud_sprite, 0.80000001f);
        (void)_fentityalphaut((_vg_game)->fullhud_sprite, 0.0f, 1);
    }
    return 0;
}

/* _fgamefreeworld @ 0x04ae40 (352 B) */
int32_t _fgamefreeworld(void) {
    if (__bbObjCompare((BBObj *)((_vg_game)->world), NULL) != 0) {
        ((_vg_game)->local_player)->avatar_count = 0;
        (void)_fclearavatars((_vg_game)->avatar_list);
        __bbObjStore(&(_vg_game)->avatar_list, NULL);
        _fdestroyfullhud();
        _ffreemapresources();
        (void)_fclearmapssounds();
        (void)_fworlddelete((_vg_game)->world);
        _ffreeglworld((_vg_game)->world);
        _fclearhomingbats();
        _fclearfireballs();
        _fclearfallingrocks();
        _fclearfirebolts();
        _fclearmanabolts();
        _fclearspitslimes();
        _ffreeparticles();
        _fsoundsysoff();
        (void)_fsoundsyson();
        __bbObjStore(&(_vg_game)->world, NULL);
    }
    return 0;
}

/* _fgamechangemap @ 0x04afa0 (832 B) */
void _fgamechangemap(BBStr * map_path, int32_t level) {
    (void)map_path;
    (void)level;
    if (__bbObjCompare((BBObj *)((_vg_game)->world), NULL) != 0) {
        (void)_fgamefreeworld();
    }
    (void)_fclearscrmessages();
    _fclscolor(0, 0, 0);
    _fcls();
    _fdrawscrmsg(_fsformat(_fmsg(__bbStrConst("loading")), __bbStrFromInt(level), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst(""), __bbStrConst("")));
    _fflip(1);
    __bbObjStore(&(_vg_game)->world, (BBObj *)(_floadglworld(__bbStrLoad(&map_path))));
    if (__bbObjCompare((BBObj *)((_vg_game)->world), NULL) != 0) {
        (void)_fcreatelistener(((_vg_game)->world)->camera, 0.30000001f, 1.0f, 1.0f);
        (void)_fcreatefullhud();
        (_vg_game)->level_fade_in = 1.0f;
        _fworldparse((_vg_game)->world);
        (_vg_game)->spawn_level = 0;
        _fgameassignavatars((_vg_game)->local_player, level);
        (void)_fapplysubprefs();
    }
    (void)_fresumegame();
    goto L_leave;
L_leave:;
    __bbStrRelease(map_path);
}

/* _fgameassignavatars @ 0x04b2e0 (3264 B) */
void _fgameassignavatars(struct _tplayer * plr, int32_t level) {
    (void)plr;
    (void)level;
    struct _tgentity * spawn_entity = NULL;
    (void)spawn_entity;
    struct _tavatar * new_avatar = NULL;
    (void)new_avatar;
    __bbObjStore(&spawn_entity, (BBObj *)(_ffindplayerspawn((_vg_game)->world, 1, (_vg_game)->spawn_level)));
    if (__bbObjCompare((BBObj *)(spawn_entity), NULL) != 0) {
        __bbObjStore(&new_avatar, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 1, plr)));
        if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
            __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(new_avatar));
        }
        (void)_fpositionavatar(new_avatar, _fentityx((spawn_entity)->entity, 1), _fentityy((spawn_entity)->entity, 1), _fentityz((spawn_entity)->entity, 1));
        (void)_frotateavatar(new_avatar, _fentitypitch((spawn_entity)->entity, 0), _fentityyaw((spawn_entity)->entity, 0), _fentityroll((spawn_entity)->entity, 0));
        _fhideentity(_vg_camtarget);
        _fpositionentity(_vg_camtarget, _fentityx((spawn_entity)->entity, 1), _fentityy((spawn_entity)->entity, 1), _fentityz((spawn_entity)->entity, 1), 0);
        _frotateentity(_vg_camtarget, 0.0f, _fentityyaw((spawn_entity)->entity, 1), 0.0f, 0);
        _fshowentity(_vg_camtarget);
        _fmoveentity(_vg_camtarget, 0.0f, _vg_fcamheight, (-(_vg_fcamdist)));
        (_vg_controls)->cam_yaw = 0.0f;
        (_vg_controls)->cam_pitch = 0.0f;
        _fhideentity(((_vg_game)->world)->camera);
        _fpositionentity(((_vg_game)->world)->camera, _fentityx(_vg_camtarget, 1), _fentityy(_vg_camtarget, 1), _fentityz(_vg_camtarget, 1), 0);
        _frotateentity(((_vg_game)->world)->camera, _fentitypitch(_vg_camtarget, 1), _fentityyaw(_vg_camtarget, 1), _fentityroll(_vg_camtarget, 1), 0);
        _fshowentity(((_vg_game)->world)->camera);
        (new_avatar)->selected = 1;
        __bbObjStore(&((plr)->avatars[(plr)->avatar_count]), (BBObj *)(new_avatar));
        (plr)->avatar_count = (plr)->avatar_count + 1;
        if (level > 1) {
            (void)_favatarpetrugetcrossbow(new_avatar);
        }
    }
    __bbObjStore(&spawn_entity, (BBObj *)(_ffindplayerspawn((_vg_game)->world, 2, (_vg_game)->spawn_level)));
    if (__bbObjCompare((BBObj *)(spawn_entity), NULL) != 0) {
        __bbObjStore(&new_avatar, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 2, plr)));
        if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
            __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(new_avatar));
        }
        (void)_fpositionavatar(new_avatar, _fentityx((spawn_entity)->entity, 1), _fentityy((spawn_entity)->entity, 1), _fentityz((spawn_entity)->entity, 1));
        (void)_frotateavatar(new_avatar, _fentitypitch((spawn_entity)->entity, 0), _fentityyaw((spawn_entity)->entity, 0), _fentityroll((spawn_entity)->entity, 0));
        __bbObjStore(&((plr)->avatars[(plr)->avatar_count]), (BBObj *)(new_avatar));
        (plr)->avatar_count = (plr)->avatar_count + 1;
    }
    __bbObjStore(&spawn_entity, (BBObj *)(_ffindplayerspawn((_vg_game)->world, 3, (_vg_game)->spawn_level)));
    if (__bbObjCompare((BBObj *)(spawn_entity), NULL) != 0) {
        __bbObjStore(&new_avatar, (BBObj *)(_fcreateavatar((_vg_game)->avatar_list, 3, plr)));
        if (__bbObjCompare((BBObj *)((_vg_game)->avatar_list), NULL) == 0) {
            __bbObjStore(&(_vg_game)->avatar_list, (BBObj *)(new_avatar));
        }
        (void)_fpositionavatar(new_avatar, _fentityx((spawn_entity)->entity, 1), _fentityy((spawn_entity)->entity, 1), _fentityz((spawn_entity)->entity, 1));
        (void)_frotateavatar(new_avatar, _fentitypitch((spawn_entity)->entity, 0), _fentityyaw((spawn_entity)->entity, 0), _fentityroll((spawn_entity)->entity, 0));
        __bbObjStore(&((plr)->avatars[(plr)->avatar_count]), (BBObj *)(new_avatar));
        (plr)->avatar_count = (plr)->avatar_count + 1;
        if (level > 1) {
            (void)_favatarteodorgetshield(new_avatar);
        }
    }
    _vg_numselavatars = 1;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)spawn_entity);
    __bbObjRelease((BBObj *)new_avatar);
}

/* _fupdategame @ 0x04bfa0 (1856 B) */
int32_t _fupdategame(void) {
    int32_t _ret = 0;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    struct _tavatar * next_avatar = NULL;
    (void)next_avatar;
    int32_t i = 0;
    (void)i;
    BBStr * unused_str = NULL;
    (void)unused_str;
    if (__bbObjCompare((BBObj *)((_vg_game)->world), NULL) != 0) {
        if ((_vg_game)->queued_level != 0) {
            (void)_ffullhudalpha((1.0f - (_vg_game)->level_fade_out));
            (_vg_game)->level_fade_out = (_vg_game)->level_fade_out - (_vg_fdeltatime * 0.13f);
            if ((_vg_game)->level_fade_out < 0.0f) {
                (_vg_game)->level_fade_out = 0.0f;
            }
            if ((_vg_game)->level_fade_out == 0.0f) {
                (void)_fgamechangelevel((_vg_game)->queued_level, 1);
                (_vg_game)->queued_level = 0;
                _ret = 0;
                goto L_leave;
            }
        }
        if ((_vg_game)->level_started == 0) {
            if ((_vg_game)->level_fade_in > 0.0f) {
                (_vg_game)->level_fade_in = (_vg_game)->level_fade_in - (_vg_fdeltatime * 0.5f);
                (void)_ffullhudalpha((_vg_game)->level_fade_in);
            } else {
                (void)_ffullhudalpha(0.0f);
                (_vg_game)->level_started = 1;
            }
        } else {
            (_vg_game)->game_time_ms = (_vg_game)->game_time_ms + _vg_ideltatime;
        }
        __bbObjStore(&cur_avatar, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(cur_avatar), NULL) != 0) {
            __bbObjStore(&next_avatar, (BBObj *)((cur_avatar)->next_avatar));
            (void)_favatarloop(cur_avatar, 0);
            __bbObjStore(&cur_avatar, (BBObj *)(next_avatar));
        }
        _fupdatemanabolts(0);
        _fupdatefirebolts(0);
        _fupdatespitslimes(0);
        _fupdatefallingrocks(0);
        _fupdatefireballs(0);
        _fupdatehomingbats(0);
        _fupdateworld(0.0f);
        __bbObjStore(&cur_avatar, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(cur_avatar), NULL) != 0) {
            __bbObjStore(&next_avatar, (BBObj *)((cur_avatar)->next_avatar));
            (void)_favatarloop(cur_avatar, 1);
            __bbObjStore(&cur_avatar, (BBObj *)(next_avatar));
        }
        (void)_fworldloop((_vg_game)->world);
        __bbObjStore(&cur_avatar, (BBObj *)((_vg_game)->avatar_list));
        while (__bbObjCompare((BBObj *)(cur_avatar), NULL) != 0) {
            __bbObjStore(&next_avatar, (BBObj *)((cur_avatar)->next_avatar));
            (void)_favatarrestore(cur_avatar);
            __bbObjStore(&cur_avatar, (BBObj *)(next_avatar));
        }
        _fupdatemanabolts(1);
        _fupdatefirebolts(1);
        _fupdatespitslimes(1);
        _fupdatefallingrocks(1);
        _fupdatefireballs(1);
        _fupdatehomingbats(1);
        (void)_fvcr_startframe();
        _fupdatescrmessages();
        (void)_fupdatesoundssys();
        __bbObjStore(&_vg_curavatar, NULL);
        for (i = 0; i <= 2; i = i + 1) {
            if ((((_vg_game)->local_player)->avatars[i])->selected != 0) {
                if (__bbObjCompare((BBObj *)(_vg_curavatar), NULL) == 0) {
                    __bbObjStore(&_vg_curavatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                } else {
                    __bbObjStore(&_vg_curavatar, NULL);
                }
            }
        }
        (void)_fplayercontrol();
        _fgameselavatars();
        _fgetselcenter();
        (void)_fupdatecamera();
        (void)_fvcr_endframe();
        _fupdateparticlestween(_vg_fdeltatime);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(unused_str);
    __bbObjRelease((BBObj *)cur_avatar);
    __bbObjRelease((BBObj *)next_avatar);
    return _ret;
}

/* _fgameupdatescreen @ 0x04c6e0 (4480 B) */
void _fgameupdatescreen(void) {
    float ecaterina_health = 0.0f;
    (void)ecaterina_health;
    float ecaterina_mana = 0.0f;
    (void)ecaterina_mana;
    float teodor_health = 0.0f;
    (void)teodor_health;
    float petru_health = 0.0f;
    (void)petru_health;
    int32_t unused_int = 0;
    (void)unused_int;
    int32_t info_y = 0;
    (void)info_y;
    int32_t time_ms = 0;
    (void)time_ms;
    BBStr * hours_str = NULL;
    (void)hours_str;
    BBStr * mins_str = NULL;
    (void)mins_str;
    BBStr * secs_str = NULL;
    (void)secs_str;
    BBStr * centisecs_str = NULL;
    (void)centisecs_str;
    BBStr * time_str = NULL;
    (void)time_str;
    int32_t i = 0;
    (void)i;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    int32_t cursor_x = 0;
    (void)cursor_x;
    int32_t cursor_y = 0;
    (void)cursor_y;
    if (_vg_bscrinfo != 0) {
        info_y = _vg_iscrheight - 72;
        _ftext(0, info_y, __bbStrConcat(__bbStrConst("FPS Avg: "), __bbStrFromFloat(_fgetavgfps())), 0, 0);
        info_y = info_y + 12;
        _ftext(0, info_y, __bbStrConcat(__bbStrConst("FPS Cur: "), __bbStrFromInt(_fgetcurfps())), 0, 0);
        info_y = info_y + 12;
        _ftext(0, info_y, __bbStrConcat(__bbStrConst("Tris:"), __bbStrFromInt(_ftrisrendered())), 0, 0);
        info_y = info_y + 12;
        _ftext(0, info_y, __bbStrConcat(__bbStrConst("Vid used: "), __bbStrFromInt((_ftotalvidmem() - _favailvidmem()))), 0, 0);
        info_y = info_y + 12;
        _ftext(0, info_y, __bbStrConcat(__bbStrConst("Vid avail: "), __bbStrFromInt(_favailvidmem())), 0, 0);
        info_y = info_y + 12;
    }
    if (_fgetavgfps() < 20.0f) {
        (void)_fgamesetfps(15);
    } else if (_fgetavgfps() > 45.0f) {
        (void)_fgamesetfps(30);
    }
    _fsetfont((_vg_res)->font_bold);
    _fcolor(252, 168, 76);
    time_ms = (_vg_game)->game_time_ms;
    __bbStrStore(&hours_str, __bbStrFromInt((time_ms / 3600000)));
    __bbStrStore(&mins_str, __bbStrFromInt((__bbMod(time_ms, 3600000) / 60000)));
    __bbStrStore(&secs_str, __bbStrFromInt((__bbMod(time_ms, 60000) / 1000)));
    __bbStrStore(&centisecs_str, __bbStrFromInt((__bbMod(time_ms, 1000) / 10)));
    __bbStrStore(&time_str, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst(""), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&hours_str))))), __bbStrLoad(&hours_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&mins_str))))), __bbStrLoad(&mins_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&secs_str))))), __bbStrLoad(&secs_str)), __bbStrConst(".")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&centisecs_str))))), __bbStrLoad(&centisecs_str)));
    if (_fvcrplaying() != 0) {
        _ftext(0, 164, __bbStrConcat(__bbStrConst("Game Speed:"), __bbStrFromFloat((_vg_gameskeleton)->game_speed)), 0, 0);
        if (_vg_ijumptotime != 0) {
            time_ms = _vg_ijumptotime;
            __bbStrStore(&hours_str, __bbStrFromInt((time_ms / 3600000)));
            __bbStrStore(&mins_str, __bbStrFromInt((__bbMod(time_ms, 3600000) / 60000)));
            __bbStrStore(&secs_str, __bbStrFromInt((__bbMod(time_ms, 60000) / 1000)));
            __bbStrStore(&centisecs_str, __bbStrFromInt((__bbMod(time_ms, 1000) / 10)));
            _ftext(0, 178, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("Jumping to :"), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&hours_str))))), __bbStrLoad(&hours_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&mins_str))))), __bbStrLoad(&mins_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&secs_str))))), __bbStrLoad(&secs_str)), __bbStrConst(".")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&centisecs_str))))), __bbStrLoad(&centisecs_str)), 0, 0);
        }
    }
    _fsetfont((_vg_res)->font_regular);
    _fdrawscrmessages();
    for (i = 0; i <= 2; i = i + 1) {
        __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if (__bbObjCompare((BBObj *)(cur_avatar), NULL) != 0) {
            if ((cur_avatar)->avatar_class == 1) {
                petru_health = (cur_avatar)->health;
                __bbObjStore(&cur_avatar, (BBObj *)((cur_avatar)->next_avatar));
            } else if ((cur_avatar)->avatar_class == 2) {
                ecaterina_health = (cur_avatar)->health;
                ecaterina_mana = (cur_avatar)->mana;
                __bbObjStore(&cur_avatar, (BBObj *)((cur_avatar)->next_avatar));
            } else if ((cur_avatar)->avatar_class == 3) {
                teodor_health = (cur_avatar)->health;
                __bbObjStore(&cur_avatar, (BBObj *)((cur_avatar)->next_avatar));
            }
        }
    }
    (void)_fpaint_if((float)(_vg_iscrwidth), (float)(_vg_iscrheight), bb_f2i(ecaterina_health), bb_f2i(ecaterina_mana), bb_f2i(teodor_health), bb_f2i(petru_health));
    cursor_x = bb_f2i((((float)(((_vg_controls)->mouse_x - _vg_mousex)) * (_vg_gameskeleton)->tween) + (float)(_vg_mousex)));
    cursor_y = bb_f2i((((float)(((_vg_controls)->mouse_y - _vg_mousey)) * (_vg_gameskeleton)->tween) + (float)(_vg_mousey)));
    _fcolor(255, 255, 255);
    _fline((cursor_x - 3), cursor_y, (cursor_x + 3), cursor_y);
    _fline(cursor_x, (cursor_y - 3), cursor_x, (cursor_y + 3));
    goto L_leave;
L_leave:;
    __bbStrRelease(hours_str);
    __bbStrRelease(mins_str);
    __bbStrRelease(secs_str);
    __bbStrRelease(centisecs_str);
    __bbStrRelease(time_str);
    __bbObjRelease((BBObj *)cur_avatar);
}

/* _fgamecreateplayer @ 0x04d860 (288 B) */
struct _tplayer * _fgamecreateplayer(BBStr * name) {
    (void)name;
    struct _tplayer * _ret = NULL;
    struct _tplayer * new_player = NULL;
    (void)new_player;
    __bbObjStore(&new_player, (BBObj *)(_fcreateplayer((_vg_game)->player_list, __bbStrLoad(&name), 0)));
    if (__bbObjCompare((BBObj *)((_vg_game)->player_list), NULL) == 0) {
        __bbObjStore(&(_vg_game)->player_list, (BBObj *)(new_player));
    }
    _ret = new_player;
    goto L_leave;
L_leave:;
    __bbStrRelease(name);
    __bbObjRelease((BBObj *)new_player);
    return _ret;
}

/* _fgameselavatars @ 0x04d980 (2288 B) */
void _fgameselavatars(void) {
    float sound_pan = 0.0f;
    (void)sound_pan;
    float cam_pitch = 0.0f;
    (void)cam_pitch;
    float cam_yaw = 0.0f;
    (void)cam_yaw;
    int32_t last_selected = 0;
    (void)last_selected;
    int32_t i = 0;
    (void)i;
    float sel_count = 0.0f;
    (void)sel_count;
    if (((((_vg_controls)->select_avatar_1 | (_vg_controls)->select_avatar_2) | (_vg_controls)->select_avatar_3) | (_vg_controls)->select_next_avatar) != 0) {
        sound_pan = 0.0f;
        cam_pitch = _fentitypitch(_vg_camtarget, 1);
        cam_yaw = _fentityyaw(_vg_camtarget, 1);
        last_selected = 0;
        for (i = 0; i <= 2; i = i + 1) {
            if ((((_vg_game)->local_player)->avatars[i])->selected != 0) {
                (((_vg_game)->local_player)->avatars[i])->cam_pitch = cam_pitch;
                (((_vg_game)->local_player)->avatars[i])->cam_yaw = cam_yaw;
                last_selected = i;
            }
            if ((((_vg_controls)->multi_select == 0) | (_vg_controls)->select_next_avatar) != 0) {
                (((_vg_game)->local_player)->avatars[i])->selected = 0;
            }
        }
        if ((_vg_controls)->select_next_avatar != 0) {
            last_selected = last_selected + 1;
            if (last_selected > 2) {
                last_selected = 0;
            }
            (((_vg_game)->local_player)->avatars[last_selected])->selected = 1;
            sound_pan = (float)(last_selected) - 1.0f;
        } else {
            if ((_vg_controls)->select_avatar_1 != 0) {
                (((_vg_game)->local_player)->avatars[0])->selected = (((_vg_game)->local_player)->avatars[0])->selected == 0;
                sound_pan = sound_pan - 1.0f;
            }
            if ((_vg_controls)->select_avatar_2 != 0) {
                (((_vg_game)->local_player)->avatars[1])->selected = (((_vg_game)->local_player)->avatars[1])->selected == 0;
            }
            if ((_vg_controls)->select_avatar_3 != 0) {
                (((_vg_game)->local_player)->avatars[2])->selected = (((_vg_game)->local_player)->avatars[2])->selected == 0;
                sound_pan = sound_pan + 1.0f;
            }
        }
        if ((((((_vg_game)->local_player)->avatars[0])->selected | (((_vg_game)->local_player)->avatars[1])->selected) | (((_vg_game)->local_player)->avatars[2])->selected) == 0) {
            if ((_vg_controls)->select_avatar_1 != 0) {
                (((_vg_game)->local_player)->avatars[0])->selected = (((_vg_game)->local_player)->avatars[0])->selected == 0;
            }
            if ((_vg_controls)->select_avatar_2 != 0) {
                (((_vg_game)->local_player)->avatars[1])->selected = (((_vg_game)->local_player)->avatars[1])->selected == 0;
            }
            if ((_vg_controls)->select_avatar_3 != 0) {
                (((_vg_game)->local_player)->avatars[2])->selected = (((_vg_game)->local_player)->avatars[2])->selected == 0;
            }
        }
        _vg_bcancenter = 0;
        if (_fentityvisible((((_vg_game)->local_player)->avatars[0])->entity, (((_vg_game)->local_player)->avatars[1])->entity) != 0) {
            if (_fentityvisible((((_vg_game)->local_player)->avatars[1])->entity, (((_vg_game)->local_player)->avatars[2])->entity) != 0) {
                _vg_bcancenter = 1;
            }
        }
        _vg_numselavatars = 0;
        sel_count = 0.0f;
        cam_pitch = 0.0f;
        cam_yaw = 0.0f;
        for (i = 0; i <= 2; i = i + 1) {
            if ((((_vg_game)->local_player)->avatars[i])->selected != 0) {
                cam_pitch = (((_vg_game)->local_player)->avatars[i])->cam_pitch + cam_pitch;
                cam_yaw = (((_vg_game)->local_player)->avatars[i])->cam_yaw + cam_yaw;
                sel_count = sel_count + 1.0f;
                _vg_numselavatars = _vg_numselavatars + 1;
            }
        }
        cam_pitch = cam_pitch / sel_count;
        cam_yaw = cam_yaw / sel_count;
        _vg_bdirtyangle = 1;
        _vg_fcampitch = cam_pitch;
        _vg_fcamyaw = cam_yaw;
        (void)_fplaygsound((_vg_res)->select_avatar_sound, 0, 0.0f, 1.0f, sound_pan, 0);
    }
    return;
}

/* _fplayercontrol @ 0x04e270 (4352 B) */
int32_t _fplayercontrol(void) {
    int32_t _ret = 0;
    int32_t mouse_x = 0;
    (void)mouse_x;
    int32_t mouse_y = 0;
    (void)mouse_y;
    int32_t camera = 0;
    (void)camera;
    int32_t left_click = 0;
    (void)left_click;
    int32_t right_click = 0;
    (void)right_click;
    float pick_x = 0.0f;
    (void)pick_x;
    float pick_y = 0.0f;
    (void)pick_y;
    float pick_z = 0.0f;
    (void)pick_z;
    float pick_nx = 0.0f;
    (void)pick_nx;
    float pick_ny = 0.0f;
    (void)pick_ny;
    float pick_nz = 0.0f;
    (void)pick_nz;
    int32_t can_walk = 0;
    (void)can_walk;
    int32_t action_issued = 0;
    (void)action_issued;
    struct _tgentity * cur_entity = NULL;
    (void)cur_entity;
    struct _tgentity * picked_entity = NULL;
    (void)picked_entity;
    int32_t pick_pivot = 0;
    (void)pick_pivot;
    int32_t walk_mode = 0;
    (void)walk_mode;
    int32_t i = 0;
    (void)i;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    float off_x = 0.0f;
    (void)off_x;
    float off_y = 0.0f;
    (void)off_y;
    float off_z = 0.0f;
    (void)off_z;
    float off_len = 0.0f;
    (void)off_len;
    float dest_x = 0.0f;
    (void)dest_x;
    float dest_y = 0.0f;
    (void)dest_y;
    float dest_z = 0.0f;
    (void)dest_z;
    mouse_x = (_vg_controls)->mouse_x;
    mouse_y = (_vg_controls)->mouse_y;
    camera = ((_vg_game)->world)->camera;
    left_click = (_vg_controls)->mouse_left_hit;
    right_click = (_vg_controls)->mouse_right_hit;
    if (left_click != 0) {
        if (_finteract_if((float)(mouse_x), (float)(mouse_y), (float)(_vg_iscrwidth), (float)(_vg_iscrheight)) == 1) {
            _ret = 1;
            goto L_leave;
        }
    }
    if (_fcamerapick(camera, (float)(mouse_x), (float)(mouse_y)) != 0) {
        pick_x = _fpickedx();
        pick_y = _fpickedy();
        pick_z = _fpickedz();
        pick_nx = _fpickednx();
        pick_ny = _fpickedny();
        pick_nz = _fpickednz();
        can_walk = 0;
        if (pick_ny > 0.5f) {
            can_walk = 1;
        }
        action_issued = 0;
        __bbObjStore(&cur_entity, (BBObj *)(((_vg_game)->world)->entities));
        __bbObjStore(&picked_entity, NULL);
        if (__bbObjCompare((BBObj *)(_vg_curavatar), NULL) != 0) {
            while (__bbObjCompare((BBObj *)(cur_entity), NULL) != 0) {
                if ((cur_entity)->mesh_type == 0) {
                    if ((((cur_entity)->user_data)->usable & (_fpickedentity() == (cur_entity)->entity)) != 0) {
                        if (_fentitydistance((_vg_curavatar)->entity, (cur_entity)->entity) < 1.5f) {
                            _fentitycolor((cur_entity)->entity, 255.0f, 30.0f, 30.0f);
                        }
                        _fentityfx((cur_entity)->entity, 1);
                        can_walk = 0;
                        __bbObjStore(&picked_entity, (BBObj *)(cur_entity));
                    } else {
                        _fentitycolor((cur_entity)->entity, (cur_entity)->color_r, (cur_entity)->color_g, (cur_entity)->color_b);
                        _fentityfx((cur_entity)->entity, 0);
                    }
                }
                __bbObjStore(&cur_entity, (BBObj *)((cur_entity)->next_entity));
            }
            if (((__bbObjCompare((BBObj *)(picked_entity), NULL) != 0) & left_click) != 0) {
                (void)_favataractionuse(_vg_curavatar, picked_entity);
                action_issued = 1;
            }
        }
        pick_pivot = _fcreatepivot(0);
        _fpositionentity(pick_pivot, pick_x, pick_y, pick_z, 0);
        _faligntovector(pick_pivot, (-(pick_nx)), (-(pick_ny)), (-(pick_nz)), 3, 1.0f);
        _fmoveentity(pick_pivot, 0.0f, 0.0f, -0.0099999998f);
        if (can_walk != 0) {
            __bbObjStore(&picked_entity, NULL);
            __bbObjStore(&cur_entity, (BBObj *)(((_vg_game)->world)->entities));
            while (__bbObjCompare((BBObj *)(cur_entity), NULL) != 0) {
                if (_fpickedentity() == (cur_entity)->entity) {
                    __bbObjStore(&picked_entity, (BBObj *)(cur_entity));
                    break;
                }
                __bbObjStore(&cur_entity, (BBObj *)((cur_entity)->next_entity));
            }
            if (__bbObjCompare((BBObj *)(picked_entity), NULL) != 0) {
                (void)_fentityalphaut((_vg_res)->move_target_sprite, 1.0f, 1);
                _fpositionentity((_vg_res)->move_target_sprite, _fentityx(pick_pivot, 1), _fentityy(pick_pivot, 1), _fentityz(pick_pivot, 1), 0);
                _frotateentity((_vg_res)->move_target_sprite, _fentitypitch(pick_pivot, 0), _fentityyaw(pick_pivot, 0), _fentityroll(pick_pivot, 0), 0);
                if ((left_click & ((_vg_controls)->jump == 0)) != 0) {
                    walk_mode = (_vg_controls)->walk_mode;
                    for (i = 0; i <= 2; i = i + 1) {
                        __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                        if ((cur_avatar)->selected != 0) {
                            off_x = _fentityx((cur_avatar)->entity, 1) - _vg_selcenterx;
                            off_y = _fentityy((cur_avatar)->entity, 1) - _vg_selcentery;
                            off_z = _fentityz((cur_avatar)->entity, 1) - _vg_selcenterz;
                            off_len = _fsqr(((__bbFPow(off_x, 2.0f) + __bbFPow(off_y, 2.0f)) + __bbFPow(off_z, 2.0f)));
                            if (off_len > 1.5f) {
                                off_x = (off_x / off_len) * 1.5f;
                                off_y = (off_y / off_len) * 1.5f;
                                off_z = (off_z / off_len) * 1.5f;
                            }
                            dest_x = pick_x + off_x;
                            dest_y = pick_y + off_y;
                            dest_z = pick_z + off_z;
                            (void)_favataractionwalk(cur_avatar, dest_x, dest_y, dest_z, walk_mode, picked_entity);
                            action_issued = 1;
                        }
                    }
                }
            }
        } else {
            (void)_fentityalphaut((_vg_res)->move_target_sprite, 0.0f, 1);
        }
        if ((_vg_controls)->jump != 0) {
            for (i = 0; i <= 2; i = i + 1) {
                __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((cur_avatar)->selected != 0) {
                    dest_x = (_fentityx((cur_avatar)->entity, 1) - _vg_selcenterx) + pick_x;
                    dest_y = (_fentityy((cur_avatar)->entity, 1) - _vg_selcentery) + pick_y;
                    dest_z = (_fentityz((cur_avatar)->entity, 1) - _vg_selcenterz) + pick_z;
                    (void)_favataractionjump(cur_avatar, dest_x, dest_y, dest_z);
                    action_issued = 1;
                }
            }
        }
        if (right_click != 0) {
            for (i = 0; i <= 2; i = i + 1) {
                __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((cur_avatar)->selected != 0) {
                    (void)_favataractionshot(cur_avatar, pick_x, pick_y, pick_z, 0, NULL, 0);
                    action_issued = 1;
                }
            }
        }
        if (action_issued != 0) {
            (_vg_res)->anchor_alpha = 1.0f;
            (void)_fpositionentityut((_vg_res)->anchor_sprite, pick_x, pick_y, pick_z, 0, 1);
        }
        _ffreeentity(pick_pivot);
    } else {
        (void)_fentityalphaut((_vg_res)->move_target_sprite, 0.0f, 1);
        if ((_vg_controls)->jump != 0) {
            for (i = 0; i <= 2; i = i + 1) {
                __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
                if ((cur_avatar)->selected != 0) {
                    _ftformpoint(0.0f, 0.0f, 6.0f, (cur_avatar)->entity, 0);
                    (void)_favataractionjump(cur_avatar, _ftformedx(), _ftformedy(), _ftformedz());
                    action_issued = 1;
                }
            }
        }
    }
    (void)_fentityalphaut((_vg_res)->anchor_sprite, (_vg_res)->anchor_alpha, 1);
    (_vg_res)->anchor_alpha = (_vg_res)->anchor_alpha - _vg_fdeltatime;
    if ((_vg_res)->anchor_alpha < 0.0f) {
        (_vg_res)->anchor_alpha = 0.0f;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_entity);
    __bbObjRelease((BBObj *)picked_entity);
    __bbObjRelease((BBObj *)cur_avatar);
    return _ret;
}

/* _fupdatecamera @ 0x04f370 (3184 B) */
int32_t _fupdatecamera(void) {
    int32_t camera = 0;
    (void)camera;
    float pitch = 0.0f;
    (void)pitch;
    float target_x = 0.0f;
    (void)target_x;
    float target_y = 0.0f;
    (void)target_y;
    float target_z = 0.0f;
    (void)target_z;
    int32_t last_cam_pivot = 0;
    (void)last_cam_pivot;
    int32_t use_last_cam = 0;
    (void)use_last_cam;
    float cam_dist = 0.0f;
    (void)cam_dist;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    camera = ((_vg_game)->world)->camera;
    _fturnentity(_vg_camtarget, ((_vg_controls)->cam_pitch * _vg_fdeltatime), 0.0f, 0.0f, 0);
    _fturnentity(_vg_camtarget, 0.0f, ((_vg_controls)->cam_yaw * _vg_fdeltatime), 0.0f, 1);
    if ((_vg_controls)->cam_height_up != 0) {
        _vg_fcamheight = (3.0f * _vg_fdeltatime) + _vg_fcamheight;
        if (_vg_fcamheight > 2.0f) {
            _vg_fcamheight = 2.0f;
        }
    }
    if ((_vg_controls)->cam_height_down != 0) {
        _vg_fcamheight = _vg_fcamheight - (3.0f * _vg_fdeltatime);
        if (_vg_fcamheight < 0.0f) {
            _vg_fcamheight = 0.0f;
        }
    }
    if ((_vg_controls)->cam_zoom_in != 0) {
        _vg_fcamdist = _vg_fcamdist - (3.0f * _vg_fdeltatime);
        if (_vg_fcamdist < 1.0f) {
            _vg_fcamdist = 1.0f;
        }
    }
    if ((_vg_controls)->cam_zoom_out != 0) {
        _vg_fcamdist = (3.0f * _vg_fdeltatime) + _vg_fcamdist;
        if (_vg_fcamdist > 4.0f) {
            _vg_fcamdist = 4.0f;
        }
    }
    pitch = _fentitypitch(_vg_camtarget, 0);
    if (pitch > 40.0f) {
        _fturnentity(_vg_camtarget, (40.0f - pitch), 0.0f, 0.0f, 0);
    }
    if (pitch < -40.0f) {
        _fturnentity(_vg_camtarget, (-40.0f - pitch), 0.0f, 0.0f, 0);
    }
    target_x = _fentityx(_vg_camtarget, 1);
    target_y = _fentityy(_vg_camtarget, 1);
    target_z = _fentityz(_vg_camtarget, 1);
    if ((_fentityvisible(camera, _vg_camtarget) & (_fentitydistance(camera, _vg_camtarget) < 15.0f)) != 0) {
        _vg_flastcamx = target_x;
        _vg_flastcamy = target_y;
        _vg_flastcamz = target_z;
    } else {
        last_cam_pivot = _fcreatepivot(0);
        _fpositionentity(last_cam_pivot, _vg_flastcamx, _vg_flastcamy, _vg_flastcamz, 0);
        use_last_cam = 0;
        if (_fentityvisible(last_cam_pivot, _vg_camtarget) != 0) {
            use_last_cam = 1;
        }
        cam_dist = _fentitydistance(camera, _vg_camtarget);
        if ((((_fentitydistance(last_cam_pivot, _vg_camtarget) > cam_dist) | (cam_dist >= 15.0f)) | (_fentitydistance(camera, last_cam_pivot) < 0.1f)) != 0) {
            use_last_cam = 0;
        }
        _ffreeentity(last_cam_pivot);
        if (use_last_cam != 0) {
            target_x = _vg_flastcamx;
            target_y = _vg_flastcamy;
            target_z = _vg_flastcamz;
        } else {
            (void)_fhideentityut(camera, 1);
            (void)_fpositionentityut(camera, _fentityx(_vg_camtarget, 1), _fentityy(_vg_camtarget, 1), _fentityz(_vg_camtarget, 1), 0, 1);
            (void)_frotateentityut(camera, _fentitypitch(_vg_camtarget, 1), _fentityyaw(_vg_camtarget, 1), _fentityroll(_vg_camtarget, 1), 0, 1);
            _fshowentityut(camera, 1);
            return 0;
        }
    }
    dx = target_x - _fentityx(camera, 1);
    dy = target_y - _fentityy(camera, 1);
    dz = target_z - _fentityz(camera, 1);
    _ftranslateentity(camera, ((dx * _vg_fdeltatime) * 2.0f), ((dy * _vg_fdeltatime) * 2.0f), ((dz * _vg_fdeltatime) * 2.0f), 0);
    dx = _fanglediff(_fentitypitch(camera, 0), _fentitypitch(_vg_camtarget, 0));
    dy = _fanglediff(_fentityyaw(camera, 0), _fentityyaw(_vg_camtarget, 0));
    dz = _fanglediff(_fentityroll(camera, 0), _fentityroll(_vg_camtarget, 0));
    _fturnentity(camera, ((dx * _vg_fdeltatime) * 3.0f), ((dy * _vg_fdeltatime) * 3.0f), ((dz * _vg_fdeltatime) * 3.0f), 0);
    if (_vg_bdirtyangle == 1) {
        _vg_bdirtyangle = 0;
        _frotateentity(_vg_camtarget, _vg_fcampitch, _vg_fcamyaw, 0.0f, 0);
    }
    _fhideentity(_vg_camtarget);
    _fpositionentity(_vg_camtarget, _vg_selcenterx, _vg_selcentery, _vg_selcenterz, 0);
    _fshowentity(_vg_camtarget);
    _fmoveentity(_vg_camtarget, 0.0f, _vg_fcamheight, (-(_vg_fcamdist)));
    return 0;
}

/* _fgetselcenter @ 0x04ffe0 (560 B) */
void _fgetselcenter(void) {
    float center_x = 0.0f;
    (void)center_x;
    float center_y = 0.0f;
    (void)center_y;
    float center_z = 0.0f;
    (void)center_z;
    float sel_count = 0.0f;
    (void)sel_count;
    int32_t i = 0;
    (void)i;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    while (i <= 2) {
        __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((cur_avatar)->selected != 0) {
            center_x = _fentityx((cur_avatar)->entity, 1) + center_x;
            center_y = _fentityy((cur_avatar)->entity, 1) + center_y;
            center_z = _fentityz((cur_avatar)->entity, 1) + center_z;
            sel_count = sel_count + 1.0f;
            if (_vg_bcancenter == 0) {
                break;
            }
        }
        i = i + 1;
    }
    center_x = center_x / sel_count;
    center_y = center_y / sel_count;
    center_z = center_z / sel_count;
    _vg_selcenterx = center_x;
    _vg_selcentery = center_y;
    _vg_selcenterz = center_z;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_avatar);
}

/* _faddscrmessage @ 0x050210 (512 B) */
int32_t _faddscrmessage(BBStr * message, float duration, int32_t clear_existing) {
    (void)message;
    (void)duration;
    (void)clear_existing;
    int32_t _ret = 0;
    struct _tscrmessage * new_msg = NULL;
    (void)new_msg;
    if (clear_existing != 0) {
        (void)_fclearscrmessages();
    }
    __bbObjStore(&new_msg, (BBObj *)((struct _tscrmessage *)__bbObjNew(&_tscrmessage_type)));
    __bbStrStore(&(new_msg)->message, __bbStrLoad(&message));
    if (duration == 0.0f) {
        duration = (float)(_flen(__bbStrLoad(&message))) * 0.079999998f;
    }
    (new_msg)->time_left = duration;
    if (__bbObjCompare((BBObj *)(new_msg), (BBObj *)((struct _tscrmessage *)__bbObjFirst(&_tscrmessage_type))) == 0) {
        (void)_fplaygsound((_vg_res)->screen_message_sound, 0, 0.0f, 1.0f, 0.0f, 0);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(message);
    __bbObjRelease((BBObj *)new_msg);
    return _ret;
}

/* _fclearscrmessages @ 0x050410 (160 B) */
int32_t _fclearscrmessages(void) {
    int32_t _ret = 0;
    struct _tscrmessage * cur_msg = NULL;
    (void)cur_msg;
    for (int32_t _each_1 = __bbObjEachFirst(&cur_msg, &_tscrmessage_type); _each_1; _each_1 = __bbObjEachNext(&cur_msg)) {
        __bbObjDelete((BBObj *)(cur_msg));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_msg);
    return _ret;
}

/* _fupdatescrmessages @ 0x0504b0 (416 B) */
void _fupdatescrmessages(void) {
    struct _tscrmessage * cur_msg = NULL;
    (void)cur_msg;
    __bbObjStore(&cur_msg, (BBObj *)((struct _tscrmessage *)__bbObjFirst(&_tscrmessage_type)));
    if (__bbObjCompare((BBObj *)(cur_msg), NULL) != 0) {
        (cur_msg)->time_left = (cur_msg)->time_left - _vg_fdeltatime;
        if ((cur_msg)->time_left < 0.0f) {
            __bbObjDelete((BBObj *)(cur_msg));
            if (__bbObjCompare((BBObj *)((struct _tscrmessage *)__bbObjFirst(&_tscrmessage_type)), NULL) != 0) {
                (void)_fplaygsound((_vg_res)->screen_message_sound, 0, 0.0f, 1.0f, 0.0f, 0);
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_msg);
}

/* _fdrawscrmessages @ 0x050650 (208 B) */
void _fdrawscrmessages(void) {
    struct _tscrmessage * cur_msg = NULL;
    (void)cur_msg;
    __bbObjStore(&cur_msg, (BBObj *)((struct _tscrmessage *)__bbObjFirst(&_tscrmessage_type)));
    if (__bbObjCompare((BBObj *)(cur_msg), NULL) != 0) {
        _fdrawscrmsg(__bbStrLoad(&(cur_msg)->message));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_msg);
}

/* _fdrawscrmsg @ 0x050720 (1104 B) */
void _fdrawscrmsg(BBStr * message) {
    (void)message;
    int32_t line_height = 0;
    (void)line_height;
    int32_t line_count = 0;
    (void)line_count;
    int32_t sep_pos = 0;
    (void)sep_pos;
    int32_t center_x = 0;
    (void)center_x;
    int32_t draw_y = 0;
    (void)draw_y;
    BBStr * remaining = NULL;
    (void)remaining;
    int32_t split_pos = 0;
    (void)split_pos;
    BBStr * cur_line = NULL;
    (void)cur_line;
    _fsetfont((_vg_res)->font_bold);
    _fcolor(252, 168, 76);
    line_height = _ffontheight() + 2;
    line_count = 1;
    sep_pos = 0;
    while (1) {
        sep_pos = _finstr(__bbStrLoad(&message), __bbStrConst("|"), (sep_pos + 1));
        if (sep_pos == 0) {
            break;
        }
        line_count = line_count + 1;
    }
    center_x = _fgraphicswidth() >> 1;
    draw_y = (_fgraphicsheight() >> 1) - ((line_count * line_height) >> 1);
    __bbStrStore(&remaining, __bbStrLoad(&message));
    while (_flen(__bbStrLoad(&remaining)) != 0) {
        split_pos = _finstr(__bbStrLoad(&remaining), __bbStrConst("|"), 1);
        if (split_pos == 0) {
            split_pos = _flen(__bbStrLoad(&remaining)) + 1;
        }
        __bbStrStore(&cur_line, _fmid(__bbStrLoad(&remaining), 1, (split_pos - 1)));
        _fcolor(0, 0, 0);
        _ftext((center_x + 2), (draw_y + 2), __bbStrLoad(&cur_line), 1, 0);
        _fcolor(252, 168, 76);
        _ftext(center_x, draw_y, __bbStrLoad(&cur_line), 1, 0);
        draw_y = draw_y + line_height;
        __bbStrStore(&remaining, _fmid(__bbStrLoad(&remaining), (split_pos + 1), (-1)));
    }
    _fsetfont((_vg_res)->font_regular);
    goto L_leave;
L_leave:;
    __bbStrRelease(message);
    __bbStrRelease(remaining);
    __bbStrRelease(cur_line);
}

/* _fstart_if @ 0x050b70 (2928 B) */
void _fstart_if(float screen_width, float screen_height) {
    (void)screen_width;
    (void)screen_height;
    (_vg_interface)->scale_x = 1.0f;
    (_vg_interface)->scale_y = 1.0f;
    (_vg_interface)->button_spacing = 20.0f;
    (_vg_interface)->petru_portrait = _floadimage(__bbStrConst("gfx\\game_interface\\petru.jpg"));
    (_vg_interface)->petru_life_icon = _floadimage(__bbStrConst("gfx\\game_interface\\symbol_life.png"));
    (_vg_interface)->petru_life_bar = _floadimage(__bbStrConst("gfx\\game_interface\\progressive_bar.png"));
    (_vg_interface)->ecaterina_portrait = _floadimage(__bbStrConst("gfx\\game_interface\\ecaterina.jpg"));
    (_vg_interface)->ecaterina_life_icon = _floadimage(__bbStrConst("gfx\\game_interface\\symbol_life.png"));
    (_vg_interface)->ecaterina_life_bar = _floadimage(__bbStrConst("gfx\\game_interface\\progressive_bar.png"));
    (_vg_interface)->ecaterina_mana_icon = _floadimage(__bbStrConst("gfx\\game_interface\\symbol_mana.png"));
    (_vg_interface)->ecaterina_mana_bar = _floadimage(__bbStrConst("gfx\\game_interface\\progressive_bar.png"));
    (_vg_interface)->teodor_portrait = _floadimage(__bbStrConst("gfx\\game_interface\\teodor.jpg"));
    (_vg_interface)->teodor_life_icon = _floadimage(__bbStrConst("gfx\\game_interface\\symbol_life.png"));
    (_vg_interface)->teodor_life_bar = _floadimage(__bbStrConst("gfx\\game_interface\\progressive_bar.png"));
    (_vg_interface)->btn_sneak_off = _floadimage(__bbStrConst("gfx\\game_interface\\button_sneak_01.png"));
    (_vg_interface)->btn_walk_off = _floadimage(__bbStrConst("gfx\\game_interface\\button_walk_01.png"));
    (_vg_interface)->btn_run_off = _floadimage(__bbStrConst("gfx\\game_interface\\button_run_01.png"));
    (_vg_interface)->btn_sneak_on = _floadimage(__bbStrConst("gfx\\game_interface\\button_sneak_02.png"));
    (_vg_interface)->btn_walk_on = _floadimage(__bbStrConst("gfx\\game_interface\\button_walk_02.png"));
    (_vg_interface)->btn_run_on = _floadimage(__bbStrConst("gfx\\game_interface\\button_run_02.png"));
    if (screen_width < 800.0f) {
        (_vg_interface)->scale_x = screen_width / 800.0f;
        (_vg_interface)->scale_y = screen_height / 600.0f;
        _fscaleimage((_vg_interface)->ecaterina_portrait, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->ecaterina_life_icon, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->ecaterina_mana_icon, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->ecaterina_life_bar, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->ecaterina_mana_bar, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->teodor_portrait, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->teodor_life_icon, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->teodor_life_bar, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->petru_portrait, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->petru_life_icon, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->petru_life_bar, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_sneak_off, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_walk_off, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_run_off, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_sneak_on, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_walk_on, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
        _fscaleimage((_vg_interface)->btn_run_on, (_vg_interface)->scale_x, (_vg_interface)->scale_y);
    }
    (_vg_interface)->item_icons[1] = _floadimage(__bbStrConst("gfx\\game_interface\\shield.png"));
    _fscaleimage((_vg_interface)->item_icons[1], 0.5f, 0.5f);
    (_vg_interface)->item_icons[2] = _floadimage(__bbStrConst("gfx\\game_interface\\besta.png"));
    _fscaleimage((_vg_interface)->item_icons[2], 0.5f, 0.5f);
    (_vg_interface)->item_icons[3] = _floadimage(__bbStrConst("gfx\\game_interface\\gear.png"));
    _fscaleimage((_vg_interface)->item_icons[3], 0.5f, 0.5f);
    (_vg_interface)->item_icons[4] = _floadimage(__bbStrConst("gfx\\game_interface\\red_crystal.png"));
    _fscaleimage((_vg_interface)->item_icons[4], 0.5f, 0.5f);
    (_vg_interface)->item_icons[5] = _floadimage(__bbStrConst("gfx\\game_interface\\green_crystal.png"));
    _fscaleimage((_vg_interface)->item_icons[5], 0.5f, 0.5f);
    (_vg_interface)->item_icons[6] = _floadimage(__bbStrConst("gfx\\game_interface\\blue_crystal.png"));
    _fscaleimage((_vg_interface)->item_icons[6], 0.5f, 0.5f);
    return;
}

/* _ffree_if @ 0x0516e0 (608 B) */
int32_t _ffree_if(void) {
    _ffreeimage((_vg_interface)->petru_portrait);
    _ffreeimage((_vg_interface)->petru_life_icon);
    _ffreeimage((_vg_interface)->petru_life_bar);
    _ffreeimage((_vg_interface)->ecaterina_portrait);
    _ffreeimage((_vg_interface)->ecaterina_life_icon);
    _ffreeimage((_vg_interface)->ecaterina_life_bar);
    _ffreeimage((_vg_interface)->ecaterina_mana_icon);
    _ffreeimage((_vg_interface)->ecaterina_mana_bar);
    _ffreeimage((_vg_interface)->teodor_portrait);
    _ffreeimage((_vg_interface)->teodor_life_icon);
    _ffreeimage((_vg_interface)->teodor_life_bar);
    _ffreeimage((_vg_interface)->btn_sneak_off);
    _ffreeimage((_vg_interface)->btn_walk_off);
    _ffreeimage((_vg_interface)->btn_run_off);
    _ffreeimage((_vg_interface)->btn_sneak_on);
    _ffreeimage((_vg_interface)->btn_walk_on);
    _ffreeimage((_vg_interface)->btn_run_on);
    _ffreeimage((_vg_interface)->item_icons[1]);
    _ffreeimage((_vg_interface)->item_icons[2]);
    _ffreeimage((_vg_interface)->item_icons[3]);
    _ffreeimage((_vg_interface)->item_icons[4]);
    _ffreeimage((_vg_interface)->item_icons[5]);
    _ffreeimage((_vg_interface)->item_icons[6]);
    return 0;
}

/* _finteract_if @ 0x051940 (2400 B) */
int32_t _finteract_if(float mouse_x, float mouse_y, float screen_width, float screen_height) {
    (void)mouse_x;
    (void)mouse_y;
    (void)screen_width;
    (void)screen_height;
    float ecaterina_x = 0.0f;
    (void)ecaterina_x;
    float teodor_x = 0.0f;
    (void)teodor_x;
    if (_vg_iscrwidth < 800) {
        ecaterina_x = (float)((((_vg_iscrwidth >> 1) - (_fimagewidth((_vg_interface)->ecaterina_life_bar) >> 1)) + 24));
    } else {
        ecaterina_x = (float)(((_vg_iscrwidth >> 1) - ((((_fimagewidth((_vg_interface)->ecaterina_portrait) + 8) + _fimagewidth((_vg_interface)->ecaterina_life_icon)) + _fimagewidth((_vg_interface)->ecaterina_life_bar)) >> 1)));
    }
    if (_vg_iscrwidth < 800) {
        teodor_x = (float)(((_vg_iscrwidth - _fimagewidth((_vg_interface)->teodor_life_bar)) + 14));
    } else {
        teodor_x = (((((float)(_vg_iscrwidth) - (30.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_portrait)) * (_vg_interface)->scale_x)) - (10.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_icon)) * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_bar)) * (_vg_interface)->scale_x);
    }
    if (((((38.0f * (_vg_interface)->scale_x) < mouse_x) & ((81.0f * (_vg_interface)->scale_x) > mouse_x)) & (((38.0f * (_vg_interface)->scale_y) < mouse_y) & ((88.0f * (_vg_interface)->scale_y) > mouse_y))) != 0) {
        (_vg_controls)->select_avatar_1 = 1;
        return 1;
    }
    if (((((ecaterina_x * (_vg_interface)->scale_x) < mouse_x) & (((ecaterina_x + 43.0f) * (_vg_interface)->scale_x) > mouse_x)) & (((38.0f * (_vg_interface)->scale_y) < mouse_y) & ((88.0f * (_vg_interface)->scale_y) > mouse_y))) != 0) {
        (_vg_controls)->select_avatar_2 = 1;
        return 1;
    }
    if (((((teodor_x * (_vg_interface)->scale_x) < mouse_x) & (((teodor_x + 43.0f) * (_vg_interface)->scale_x) > mouse_x)) & (((38.0f * (_vg_interface)->scale_y) < mouse_y) & ((88.0f * (_vg_interface)->scale_y) > mouse_y))) != 0) {
        (_vg_controls)->select_avatar_3 = 1;
        return 1;
    }
    if ((((((55.0f + (_vg_interface)->button_spacing) * (_vg_interface)->scale_x) < mouse_x) & ((((55.0f + (_vg_interface)->button_spacing) * (_vg_interface)->scale_x) + (float)(_fimagewidth((_vg_interface)->btn_walk_off))) > mouse_x)) & (((((screen_height - 35.0f) - (float)(_fimageheight((_vg_interface)->btn_walk_off))) - 32.0f) < mouse_y) & ((screen_height - 35.0f) > mouse_y))) != 0) {
        (_vg_controls)->always_run = 0;
        return 1;
    }
    if ((((((((_vg_interface)->button_spacing * 2.0f) + 89.0f) * (_vg_interface)->scale_x) < mouse_x) & ((((((_vg_interface)->button_spacing * 2.0f) + 89.0f) * (_vg_interface)->scale_x) + (float)(_fimagewidth((_vg_interface)->btn_run_off))) > mouse_x)) & ((((screen_height - 67.0f) - (float)(_fimageheight((_vg_interface)->btn_run_off))) < mouse_y) & ((screen_height - 35.0f) > mouse_y))) != 0) {
        (_vg_controls)->always_run = 1;
        return 1;
    }
    return 0;
}

/* _fpaint_if @ 0x0522a0 (7552 B) */
int32_t _fpaint_if(float screen_width, float screen_height, int32_t ecaterina_health, int32_t ecaterina_mana, int32_t teodor_health, int32_t petru_health) {
    (void)screen_width;
    (void)screen_height;
    (void)ecaterina_health;
    (void)ecaterina_mana;
    (void)teodor_health;
    (void)petru_health;
    int32_t _ret = 0;
    float ecaterina_health_w = 0.0f;
    (void)ecaterina_health_w;
    float ecaterina_mana_w = 0.0f;
    (void)ecaterina_mana_w;
    float teodor_health_w = 0.0f;
    (void)teodor_health_w;
    float petru_health_w = 0.0f;
    (void)petru_health_w;
    float box_x1 = 0.0f;
    (void)box_x1;
    float box_x2 = 0.0f;
    (void)box_x2;
    float box_y1 = 0.0f;
    (void)box_y1;
    float box_y2 = 0.0f;
    (void)box_y2;
    float panel_x = 0.0f;
    (void)panel_x;
    int32_t i = 0;
    (void)i;
    struct _tavatar * cur_avatar = NULL;
    (void)cur_avatar;
    _fdrawimage((_vg_interface)->petru_portrait, bb_f2i((38.0f * (_vg_interface)->scale_x)), bb_f2i((38.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->petru_life_icon, bb_f2i((88.0f * (_vg_interface)->scale_x)), bb_f2i((49.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->petru_life_bar, bb_f2i((111.0f * (_vg_interface)->scale_x)), bb_f2i((54.0f * (_vg_interface)->scale_y)), 0);
    _fdrawavataritems(((_vg_game)->local_player)->avatars[0], bb_f2i(((38.0f * (_vg_interface)->scale_x) + 70.0f)), 75);
    _fcolor(255, 0, 0);
    petru_health_w = (float)(((petru_health * 139) / 100)) * (_vg_interface)->scale_x;
    _frect(bb_f2i((118.0f * (_vg_interface)->scale_x)), bb_f2i((57.0f * (_vg_interface)->scale_y)), bb_f2i(petru_health_w), bb_f2i((8.0f * (_vg_interface)->scale_y)), 1);
    if (screen_width < 800.0f) {
        panel_x = ((screen_width / 2.0f) - (float)((_fimagewidth((_vg_interface)->ecaterina_life_bar) >> 1))) + 24.0f;
    } else {
        panel_x = (screen_width / 2.0f) - (float)(((((_fimagewidth((_vg_interface)->ecaterina_portrait) + 8) + _fimagewidth((_vg_interface)->ecaterina_life_icon)) + _fimagewidth((_vg_interface)->ecaterina_life_bar)) >> 1));
    }
    _fdrawimage((_vg_interface)->ecaterina_portrait, bb_f2i((panel_x * (_vg_interface)->scale_x)), bb_f2i((38.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->ecaterina_life_icon, bb_f2i(((panel_x + 51.0f) * (_vg_interface)->scale_x)), bb_f2i((39.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->ecaterina_life_bar, bb_f2i(((panel_x + 73.0f) * (_vg_interface)->scale_x)), bb_f2i((44.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->ecaterina_mana_icon, bb_f2i(((panel_x + 51.0f) * (_vg_interface)->scale_x)), bb_f2i((59.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->ecaterina_mana_bar, bb_f2i(((panel_x + 73.0f) * (_vg_interface)->scale_x)), bb_f2i((64.0f * (_vg_interface)->scale_y)), 0);
    _fdrawavataritems(((_vg_game)->local_player)->avatars[1], bb_f2i(((panel_x * (_vg_interface)->scale_x) + 70.0f)), 84);
    ecaterina_health_w = (float)(((ecaterina_health * 139) / 100)) * (_vg_interface)->scale_x;
    _frect(bb_f2i((((panel_x + 81.0f) * (_vg_interface)->scale_x) - 1.0f)), bb_f2i((47.0f * (_vg_interface)->scale_y)), bb_f2i(ecaterina_health_w), bb_f2i((8.0f * (_vg_interface)->scale_y)), 1);
    _fcolor(0, 0, 255);
    ecaterina_mana_w = (float)(((ecaterina_mana * 139) / 100)) * (_vg_interface)->scale_x;
    _frect(bb_f2i(((panel_x + 81.0f) * (_vg_interface)->scale_x)), bb_f2i((67.0f * (_vg_interface)->scale_y)), bb_f2i(ecaterina_mana_w), bb_f2i((8.0f * (_vg_interface)->scale_y)), 1);
    if (screen_width < 800.0f) {
        panel_x = (screen_width - (float)(_fimagewidth((_vg_interface)->teodor_life_bar))) + 14.0f;
    } else {
        panel_x = ((((screen_width - (30.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_portrait)) * (_vg_interface)->scale_x)) - (10.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_icon)) * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_bar)) * (_vg_interface)->scale_x);
    }
    _fdrawimage((_vg_interface)->teodor_portrait, bb_f2i((panel_x * (_vg_interface)->scale_x)), bb_f2i((38.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->teodor_life_icon, bb_f2i(((panel_x + 51.0f) * (_vg_interface)->scale_x)), bb_f2i((49.0f * (_vg_interface)->scale_y)), 0);
    _fdrawimage((_vg_interface)->teodor_life_bar, bb_f2i(((panel_x + 73.0f) * (_vg_interface)->scale_x)), bb_f2i((54.0f * (_vg_interface)->scale_y)), 0);
    _fdrawavataritems(((_vg_game)->local_player)->avatars[2], bb_f2i(((panel_x * (_vg_interface)->scale_x) + 70.0f)), 75);
    _fcolor(255, 0, 0);
    teodor_health_w = (float)(((teodor_health * 139) / 100)) * (_vg_interface)->scale_x;
    _frect(bb_f2i((((panel_x + 79.0f) * (_vg_interface)->scale_x) + 1.0f)), bb_f2i((57.0f * (_vg_interface)->scale_y)), bb_f2i(teodor_health_w), bb_f2i((8.0f * (_vg_interface)->scale_y)), 1);
    if ((_vg_controls)->walk_mode == 1) {
        _fdrawimage((_vg_interface)->btn_sneak_on, bb_f2i((35.0f * (_vg_interface)->scale_x)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_walk_off, bb_f2i((((35.0f + (_vg_interface)->button_spacing) + 20.0f) * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_run_off, bb_f2i((((((_vg_interface)->button_spacing * 2.0f) + 35.0f) + 54.0f) * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
    } else if ((_vg_controls)->walk_mode == 2) {
        _fdrawimage((_vg_interface)->btn_sneak_off, bb_f2i((35.0f * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_walk_on, bb_f2i((((35.0f + (_vg_interface)->button_spacing) + 20.0f) * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_run_off, bb_f2i((((((_vg_interface)->button_spacing * 2.0f) + 35.0f) + 54.0f) * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
    } else if ((_vg_controls)->walk_mode == 3) {
        _fdrawimage((_vg_interface)->btn_sneak_off, bb_f2i((35.0f * (_vg_interface)->scale_y)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_walk_off, bb_f2i((((35.0f + (_vg_interface)->button_spacing) + 20.0f) * (_vg_interface)->scale_x)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
        _fdrawimage((_vg_interface)->btn_run_on, bb_f2i((((((_vg_interface)->button_spacing * 2.0f) + 35.0f) + 54.0f) * (_vg_interface)->scale_x)), bb_f2i(((screen_height - 35.0f) - 32.0f)), 0);
    }
    for (i = 0; i <= 2; i = i + 1) {
        __bbObjStore(&cur_avatar, (BBObj *)(((_vg_game)->local_player)->avatars[i]));
        if ((cur_avatar)->selected != 0) {
            if (i == 0) {
                box_x1 = 38.0f;
                box_x2 = 80.0f;
                box_y1 = 37.0f;
                box_y2 = 87.0f;
            } else if (i == 1) {
                if (screen_width < 800.0f) {
                    panel_x = ((screen_width / 2.0f) - (float)((_fimagewidth((_vg_interface)->ecaterina_life_bar) >> 1))) + 24.0f;
                } else {
                    panel_x = (screen_width / 2.0f) - (float)(((((_fimagewidth((_vg_interface)->ecaterina_portrait) + 8) + _fimagewidth((_vg_interface)->ecaterina_life_icon)) + _fimagewidth((_vg_interface)->ecaterina_life_bar)) >> 1));
                }
                box_x1 = panel_x;
                box_x2 = (panel_x + 43.0f) - 1.0f;
                box_y1 = 37.0f;
                box_y2 = 87.0f;
            } else if (i == 2) {
                if (screen_width < 800.0f) {
                    panel_x = (screen_width - (float)(_fimagewidth((_vg_interface)->teodor_life_bar))) + 14.0f;
                } else {
                    panel_x = ((((screen_width - (30.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_portrait)) * (_vg_interface)->scale_x)) - (10.0f * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_icon)) * (_vg_interface)->scale_x)) - ((float)(_fimagewidth((_vg_interface)->teodor_life_bar)) * (_vg_interface)->scale_x);
                }
                box_x1 = panel_x;
                box_x2 = (panel_x + 43.0f) - 1.0f;
                box_y1 = 37.0f;
                box_y2 = 87.0f;
            }
            _fline(bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_x)), bb_f2i(((box_y1 - 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_x)), bb_f2i(((box_y1 - 1.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x2 + 2.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 2.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_x)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_x)), bb_f2i(((box_y2 + 2.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_x2 + 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 2.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)), bb_f2i(((box_x1 - 1.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)));
            _fline(bb_f2i(((box_x1 - 2.0f) * (_vg_interface)->scale_x)), bb_f2i((box_y1 * (_vg_interface)->scale_y)), bb_f2i(((box_x1 - 2.0f) * (_vg_interface)->scale_y)), bb_f2i(((box_y2 + 1.0f) * (_vg_interface)->scale_y)));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_avatar);
    return _ret;
}

/* _fdrawavataritems @ 0x054020 (208 B) */
void _fdrawavataritems(struct _tavatar * cur_avatar, int32_t x, int32_t y) {
    (void)cur_avatar;
    (void)x;
    (void)y;
    int32_t i = 0;
    (void)i;
    while (i <= 2) {
        if ((cur_avatar)->items[i] != 0) {
            _fdrawimage((_vg_interface)->item_icons[(cur_avatar)->items[i]], x, y, 0);
            x = x + 16;
        }
        i = i + 1;
    }
    return;
}
