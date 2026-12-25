/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 09_soundsys (functions 141..166) */
#include "vog_funcs.h"

/* _fstartgchannel @ 0x014620 (544 B) */
void _fstartgchannel(struct _tsound * snd, struct _tsoundchannel * chn, int32_t entity, float priority, float volume, float pan, int32_t pitch) {
    (void)snd;
    (void)chn;
    (void)entity;
    (void)priority;
    (void)volume;
    (void)pan;
    (void)pitch;
    if (((entity != 0) & (snd)->is_3d) != 0) {
        (chn)->channel_handle = _femitsound((snd)->sound_handle, entity);
    } else {
        (chn)->channel_handle = _fplaysound((snd)->sound_handle);
    }
    if ((chn)->channel_handle != 0) {
        (chn)->priority = priority;
        (chn)->volume = volume;
        _fchannelvolume((chn)->channel_handle, (((_vg_sound)->master_volume * ((snd)->group)->volume) * volume));
        if (pan != 0.0f) {
            _fchannelpan((chn)->channel_handle, pan);
        }
        if (pitch != 0) {
            _fchannelpitch((chn)->channel_handle, pitch);
            (chn)->pitch = pitch;
        }
        __bbObjStore(&(chn)->sound, (BBObj *)(snd));
        (_vg_sound)->channel_count = (_vg_sound)->channel_count + 1;
    }
    return;
}

/* _fhaltgchannel @ 0x014840 (192 B) */
int32_t _fhaltgchannel(struct _tsoundchannel * chn) {
    (void)chn;
    if ((chn)->channel_handle != 0) {
        _fstopchannel((chn)->channel_handle);
        (chn)->channel_handle = 0;
        __bbObjStore(&(chn)->sound, NULL);
        __bbObjDelete((BBObj *)(chn));
        (_vg_sound)->channel_count = (_vg_sound)->channel_count - 1;
    }
    return 0;
}

/* _finitializesoundsys @ 0x014900 (528 B) */
int32_t _finitializesoundsys(BBStr * test_file) {
    (void)test_file;
    int32_t _ret = 0;
    int32_t group_idx = 0;
    (void)group_idx;
    if (_ftestsoundsys(__bbStrLoad(&test_file)) != 0) {
        (_vg_sound)->enabled = 1;
        (_vg_sound)->available = 1;
        (_vg_sound)->master_volume = 1.0f;
        (_vg_sound)->channel_count = 0;
        (_vg_sound)->music_enabled = 1;
        (_vg_sound)->music_volume = 1.0f;
        (_vg_sound)->init_time_ms = _fmillisecs();
        for (group_idx = 1; group_idx <= 2; group_idx = group_idx + 1) {
            __bbObjStore(&((_vg_sound)->groups[group_idx]), (BBObj *)((struct _tsoundgroup *)__bbObjNew(&_tsoundgroup_type)));
            ((_vg_sound)->groups[group_idx])->volume = 1.0f;
            ((_vg_sound)->groups[group_idx])->enabled = 1;
        }
        _ret = 1;
        goto L_leave;
    }
    (_vg_sound)->enabled = 0;
    (_vg_sound)->available = 0;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(test_file);
    return _ret;
}

/* _ftestsoundsys @ 0x014b10 (176 B) */
int32_t _ftestsoundsys(BBStr * test_file) {
    (void)test_file;
    int32_t _ret = 0;
    int32_t snd_handle = 0;
    (void)snd_handle;
    snd_handle = _floadsound(__bbStrLoad(&test_file));
    if (snd_handle != 0) {
        _ffreesound(snd_handle);
        _ret = 1;
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(test_file);
    return _ret;
}

/* _fupdatesoundssys @ 0x014bc0 (304 B) */
BBObj * _fupdatesoundssys(void) {
    BBObj * _ret = NULL;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
        if ((chn)->channel_handle != 0) {
            if (_fchannelplaying((chn)->channel_handle) == 0) {
                (void)_fhaltgchannel(chn);
            }
        }
    }
    if (_fchannelplaying((_vg_sound)->music_channel) == 0) {
        (_vg_sound)->music_channel = 0;
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _fsoundsysvolume @ 0x014cf0 (464 B) */
void _fsoundsysvolume(float volume) {
    (void)volume;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    (_vg_sound)->master_volume = volume;
    for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
        if ((chn)->channel_handle != 0) {
            if (_fchannelplaying((chn)->channel_handle) != 0) {
                _fchannelvolume((chn)->channel_handle, (((_vg_sound)->master_volume * (((chn)->sound)->group)->volume) * (chn)->volume));
            }
        }
    }
    if ((_vg_sound)->music_channel != 0) {
        _fchannelvolume((_vg_sound)->music_channel, ((_vg_sound)->master_volume * (_vg_sound)->music_volume));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fsoundsysoff @ 0x014ec0 (224 B) */
void _fsoundsysoff(void) {
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    (_vg_sound)->enabled = 0;
    for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
        if ((chn)->channel_handle != 0) {
            (void)_fhaltgchannel(chn);
        }
    }
    (void)_fstopgmusic();
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fsoundsyson @ 0x014fa0 (80 B) */
int32_t _fsoundsyson(void) {
    if ((_vg_sound)->available != 0) {
        (_vg_sound)->enabled = 1;
    }
    return 0;
}

/* _fgsoundgroupvolume @ 0x014ff0 (544 B) */
void _fgsoundgroupvolume(int32_t group_id, float volume) {
    (void)group_id;
    (void)volume;
    struct _tsoundgroup * grp = NULL;
    (void)grp;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&grp, (BBObj *)((_vg_sound)->groups[group_id]));
    if (__bbObjCompare((BBObj *)(grp), NULL) != 0) {
        (grp)->volume = volume;
        for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
            if ((chn)->channel_handle != 0) {
                if (((__bbObjCompare((BBObj *)(((chn)->sound)->group), (BBObj *)(grp)) == 0) & _fchannelplaying((chn)->channel_handle)) != 0) {
                    _fchannelvolume((chn)->channel_handle, (((_vg_sound)->master_volume * (((chn)->sound)->group)->volume) * (chn)->volume));
                }
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)grp);
    __bbObjRelease((BBObj *)chn);
}

/* _fgsoundgroupoff @ 0x015210 (384 B) */
void _fgsoundgroupoff(int32_t group_id) {
    (void)group_id;
    struct _tsoundgroup * grp = NULL;
    (void)grp;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&grp, (BBObj *)((_vg_sound)->groups[group_id]));
    if (__bbObjCompare((BBObj *)(grp), NULL) != 0) {
        (grp)->enabled = 0;
        for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
            if ((chn)->channel_handle != 0) {
                if (__bbObjCompare((BBObj *)(((chn)->sound)->group), (BBObj *)(grp)) == 0) {
                    (void)_fhaltgchannel(chn);
                }
            }
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)grp);
    __bbObjRelease((BBObj *)chn);
}

/* _fgsoundgroupon @ 0x015390 (208 B) */
int32_t _fgsoundgroupon(int32_t group_id) {
    (void)group_id;
    int32_t _ret = 0;
    struct _tsoundgroup * grp = NULL;
    (void)grp;
    if ((_vg_sound)->enabled != 0) {
        __bbObjStore(&grp, (BBObj *)((_vg_sound)->groups[group_id]));
        if (__bbObjCompare((BBObj *)(grp), NULL) != 0) {
            (grp)->enabled = 1;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)grp);
    return _ret;
}

/* _floadgsound @ 0x015460 (464 B) */
int32_t _floadgsound(BBStr * filename, int32_t is_3d, int32_t group_id) {
    (void)filename;
    (void)is_3d;
    (void)group_id;
    int32_t _ret = 0;
    int32_t snd_handle = 0;
    (void)snd_handle;
    struct _tsound * snd = NULL;
    (void)snd;
    if (is_3d != 0) {
        snd_handle = _fload3dsound(__bbStrLoad(&filename));
    } else {
        snd_handle = _floadsound(__bbStrLoad(&filename));
    }
    if (snd_handle != 0) {
        __bbObjStore(&snd, (BBObj *)((struct _tsound *)__bbObjNew(&_tsound_type)));
        (snd)->sound_handle = snd_handle;
        (snd)->is_3d = is_3d;
        __bbObjStore(&(snd)->group, (BBObj *)((_vg_sound)->groups[group_id]));
        __bbStrStore(&(snd)->filename, __bbStrLoad(&filename));
        _ret = __bbObjToHandle((BBObj *)(snd));
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbObjRelease((BBObj *)snd);
    return _ret;
}

/* _fplaygsound @ 0x015630 (720 B) */
int32_t _fplaygsound(int32_t sound_handle, int32_t entity, float priority, float volume, float pan, int32_t pitch) {
    (void)sound_handle;
    (void)entity;
    (void)priority;
    (void)volume;
    (void)pan;
    (void)pitch;
    int32_t _ret = 0;
    struct _tsound * snd = NULL;
    (void)snd;
    int32_t started = 0;
    (void)started;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    if ((_vg_sound)->enabled == 0) {
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&snd, (BBObj *)((struct _tsound *)__bbObjFromHandle(sound_handle, &_tsound_type)));
    if (__bbObjCompare((BBObj *)(snd), NULL) != 0) {
        if (((snd)->group)->enabled == 0) {
            _ret = 0;
            goto L_leave;
        }
        started = 0;
        if ((_vg_sound)->channel_count < 16) {
            __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjNew(&_tsoundchannel_type)));
            _fstartgchannel(snd, chn, entity, priority, volume, pan, pitch);
            started = 1;
        } else if (started == 0) {
            for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
                if ((chn)->priority < priority) {
                    (void)_fhaltgchannel(chn);
                    _fstartgchannel(snd, chn, entity, priority, volume, pan, pitch);
                    started = 1;
                    break;
                }
            }
        }
        if (started != 0) {
            _ret = __bbObjToHandle((BBObj *)(chn));
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)snd);
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _floopgsound @ 0x015900 (208 B) */
int32_t _floopgsound(int32_t sound_handle) {
    (void)sound_handle;
    int32_t _ret = 0;
    struct _tsound * snd = NULL;
    (void)snd;
    __bbObjStore(&snd, (BBObj *)((struct _tsound *)__bbObjFromHandle(sound_handle, &_tsound_type)));
    if (__bbObjCompare((BBObj *)(snd), NULL) != 0) {
        if ((snd)->sound_handle != 0) {
            _floopsound((snd)->sound_handle);
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)snd);
    return _ret;
}

/* _ffreegsound @ 0x0159d0 (400 B) */
int32_t _ffreegsound(int32_t sound_handle) {
    (void)sound_handle;
    int32_t _ret = 0;
    struct _tsound * snd = NULL;
    (void)snd;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&snd, (BBObj *)((struct _tsound *)__bbObjFromHandle(sound_handle, &_tsound_type)));
    if (__bbObjCompare((BBObj *)(snd), NULL) != 0) {
        if ((snd)->sound_handle != 0) {
            for (int32_t _each_1 = __bbObjEachFirst(&chn, &_tsoundchannel_type); _each_1; _each_1 = __bbObjEachNext(&chn)) {
                if (__bbObjCompare((BBObj *)((chn)->sound), (BBObj *)(snd)) == 0) {
                    (void)_fhaltgchannel(chn);
                }
            }
            _ffreesound((snd)->sound_handle);
            __bbObjDelete((BBObj *)(snd));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)snd);
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _fplaygmusic @ 0x015b60 (304 B) */
int32_t _fplaygmusic(BBStr * filename, float volume) {
    (void)filename;
    (void)volume;
    int32_t _ret = 0;
    (void)_fstopgmusic();
    if (((_vg_sound)->enabled & (_vg_sound)->music_enabled) != 0) {
        (_vg_sound)->music_channel = _fplaymusic(__bbStrLoad(&filename));
        if ((_vg_sound)->music_channel != 0) {
            (_vg_sound)->music_volume = volume;
            _fchannelvolume((_vg_sound)->music_channel, ((_vg_sound)->master_volume * (_vg_sound)->music_volume));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    return _ret;
}

/* _fstopgmusic @ 0x015c90 (112 B) */
int32_t _fstopgmusic(void) {
    if ((_vg_sound)->music_channel != 0) {
        _fstopchannel((_vg_sound)->music_channel);
        (_vg_sound)->music_channel = 0;
    }
    return 0;
}

/* _fgmusicvolume @ 0x015d00 (160 B) */
void _fgmusicvolume(float volume) {
    (void)volume;
    if ((_vg_sound)->music_channel != 0) {
        (_vg_sound)->music_volume = volume;
        _fchannelvolume((_vg_sound)->music_channel, ((_vg_sound)->master_volume * (_vg_sound)->music_volume));
    }
    return;
}

/* _fstopgchannel @ 0x015da0 (192 B) */
int32_t _fstopgchannel(int32_t channel_handle) {
    (void)channel_handle;
    int32_t _ret = 0;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        (void)_fhaltgchannel(chn);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _fpausegchannel @ 0x015e60 (208 B) */
void _fpausegchannel(int32_t channel_handle) {
    (void)channel_handle;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        if ((chn)->channel_handle != 0) {
            _fpausechannel((chn)->channel_handle);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fgchannelvolume @ 0x015f30 (384 B) */
int32_t _fgchannelvolume(int32_t channel_handle, float volume) {
    (void)channel_handle;
    (void)volume;
    int32_t _ret = 0;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        if ((((chn)->channel_handle != 0) & ((chn)->volume != volume)) != 0) {
            (chn)->volume = volume;
            _fchannelvolume((chn)->channel_handle, (((_vg_sound)->master_volume * (((chn)->sound)->group)->volume) * (chn)->volume));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _fgchannelpitch @ 0x0160b0 (240 B) */
void _fgchannelpitch(int32_t channel_handle, int32_t pitch) {
    (void)channel_handle;
    (void)pitch;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        if ((chn)->channel_handle != 0) {
            (chn)->pitch = pitch;
            _fchannelpitch((chn)->channel_handle, pitch);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fgchannelrelpitch @ 0x0161a0 (272 B) */
int32_t _fgchannelrelpitch(int32_t channel_handle, float pitch_scale) {
    (void)channel_handle;
    (void)pitch_scale;
    int32_t _ret = 0;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        if ((chn)->channel_handle != 0) {
            if ((chn)->pitch != 0) {
                _fchannelpitch((chn)->channel_handle, bb_f2i(((float)((chn)->pitch) * pitch_scale)));
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
    return _ret;
}

/* _fgchannelpan @ 0x0162b0 (224 B) */
void _fgchannelpan(int32_t channel_handle, float pan) {
    (void)channel_handle;
    (void)pan;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        if ((chn)->channel_handle != 0) {
            _fchannelpan((chn)->channel_handle, pan);
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fgchannelpriority @ 0x016390 (176 B) */
void _fgchannelpriority(int32_t channel_handle, float priority) {
    (void)channel_handle;
    (void)priority;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        (chn)->priority = priority;
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
}

/* _fgchannelplaying @ 0x016440 (176 B) */
int32_t _fgchannelplaying(int32_t channel_handle) {
    (void)channel_handle;
    int32_t _ret = 0;
    struct _tsoundchannel * chn = NULL;
    (void)chn;
    __bbObjStore(&chn, (BBObj *)((struct _tsoundchannel *)__bbObjFromHandle(channel_handle, &_tsoundchannel_type)));
    if (__bbObjCompare((BBObj *)(chn), NULL) != 0) {
        _ret = 1;
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)chn);
    return _ret;
}
