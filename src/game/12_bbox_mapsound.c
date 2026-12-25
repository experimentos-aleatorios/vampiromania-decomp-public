/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 12_bbox_mapsound (functions 245..251) */
#include "vog_funcs.h"

/* _fsetupbbox @ 0x01e920 (240 B) */
void _fsetupbbox(int32_t parent, float x, float y, float z, float width, float height, float depth) {
    (void)parent;
    (void)x;
    (void)y;
    (void)z;
    (void)width;
    (void)height;
    (void)depth;
    _vg_bboxent = _fcreatecube(parent);
    _fentityalpha(_vg_bboxent, 0.5f);
    _vg_bboxx = x;
    _vg_bboxy = y;
    _vg_bboxz = z;
    _vg_bboxsx = width;
    _vg_bboxsy = height;
    _vg_bboxsz = depth;
    _ffitmesh(_vg_bboxent, _vg_bboxx, _vg_bboxy, _vg_bboxz, _vg_bboxsx, _vg_bboxsy, _vg_bboxsz, 0);
    return;
}

/* _fupdatebbox @ 0x01ea10 (1216 B) */
void _fupdatebbox(void) {
    if (_vg_bboxent != 0) {
        if (_fkeydown(54) != 0) {
            if (_fkeydown(38) != 0) {
                _vg_bboxsx = (0.1f * _vg_fdeltatime) + _vg_bboxsx;
            }
            if (_fkeydown(36) != 0) {
                _vg_bboxsx = _vg_bboxsx - (0.1f * _vg_fdeltatime);
            }
            if (_fkeydown(23) != 0) {
                _vg_bboxsy = (0.1f * _vg_fdeltatime) + _vg_bboxsy;
            }
            if (_fkeydown(37) != 0) {
                _vg_bboxsy = _vg_bboxsy - (0.1f * _vg_fdeltatime);
            }
            if (_fkeydown(24) != 0) {
                _vg_bboxsz = (0.1f * _vg_fdeltatime) + _vg_bboxsz;
            }
            if (_fkeydown(22) != 0) {
                _vg_bboxsz = _vg_bboxsz - (0.1f * _vg_fdeltatime);
            }
        } else {
            if (_fkeydown(38) != 0) {
                _vg_bboxx = (0.1f * _vg_fdeltatime) + _vg_bboxx;
            }
            if (_fkeydown(36) != 0) {
                _vg_bboxx = _vg_bboxx - (0.1f * _vg_fdeltatime);
            }
            if (_fkeydown(23) != 0) {
                _vg_bboxy = (0.1f * _vg_fdeltatime) + _vg_bboxy;
            }
            if (_fkeydown(37) != 0) {
                _vg_bboxy = _vg_bboxy - (0.1f * _vg_fdeltatime);
            }
            if (_fkeydown(24) != 0) {
                _vg_bboxz = (0.1f * _vg_fdeltatime) + _vg_bboxz;
            }
            if (_fkeydown(22) != 0) {
                _vg_bboxz = _vg_bboxz - (0.1f * _vg_fdeltatime);
            }
        }
        _ffitmesh(_vg_bboxent, _vg_bboxx, _vg_bboxy, _vg_bboxz, _vg_bboxsx, _vg_bboxsy, _vg_bboxsz, 0);
        _fentitybox(_fgetparent(_vg_bboxent), _vg_bboxx, _vg_bboxy, _vg_bboxz, _vg_bboxsx, _vg_bboxsy, _vg_bboxsz);
    }
    return;
}

/* _fdisplaybbox @ 0x01eed0 (864 B) */
void _fdisplaybbox(void) {
    BBStr * bbox_str = NULL;
    (void)bbox_str;
    if (_vg_bboxent != 0) {
        __bbStrStore(&bbox_str, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("BBOX: "), __bbStrFromFloat(_vg_bboxx)), __bbStrConst(", ")), __bbStrFromFloat(_vg_bboxy)), __bbStrConst(", ")), __bbStrFromFloat(_vg_bboxz)), __bbStrConst(", ")), __bbStrFromFloat(_vg_bboxsx)), __bbStrConst(", ")), __bbStrFromFloat(_vg_bboxsy)), __bbStrConst(", ")), __bbStrFromFloat(_vg_bboxsz)));
        _ftext(0, 120, __bbStrLoad(&bbox_str), 0, 0);
        if (_fkeyhit(10) != 0) {
            _fdebuglog(__bbStrLoad(&bbox_str));
        }
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(bbox_str);
}

/* _faddmapsound @ 0x01f230 (752 B) */
struct _tmapsound * _faddmapsound(BBStr * filename, int32_t is_3d) {
    (void)filename;
    (void)is_3d;
    struct _tmapsound * _ret = NULL;
    struct _tmapsound * msnd = NULL;
    (void)msnd;
    int32_t ref_count = 0;
    (void)ref_count;
    __bbStrStore(&filename, _flower(__bbStrLoad(&filename)));
    __bbObjStore(&msnd, (BBObj *)(_fgetmapsoundbyfname(__bbStrLoad(&filename))));
    if (__bbObjCompare((BBObj *)(msnd), NULL) == 0) {
        __bbObjStore(&msnd, (BBObj *)((struct _tmapsound *)__bbObjNew(&_tmapsound_type)));
        __bbStrStore(&(msnd)->filename, __bbStrLoad(&filename));
        (msnd)->sound_handle = _floadgsound(__bbStrConcat(__bbStrConst("sfx\\"), __bbStrLoad(&filename)), is_3d, 1);
        (msnd)->is_3d = is_3d;
        if (_finstr(__bbStrLoad(&filename), __bbStrConst("loop"), 1) != 0) {
            (void)_floopgsound((msnd)->sound_handle);
        }
        (msnd)->ref_count = 1;
        _ret = msnd;
        goto L_leave;
    }
    (msnd)->ref_count = ref_count + 1;
    _ret = msnd;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbObjRelease((BBObj *)msnd);
    return _ret;
}

/* _fplaymapsound @ 0x01f520 (272 B) */
int32_t _fplaymapsound(struct _tmapsound * msnd, int32_t entity, float volume) {
    (void)msnd;
    (void)entity;
    (void)volume;
    if (__bbObjCompare((BBObj *)(msnd), NULL) != 0) {
        if (((entity != 0) & (msnd)->is_3d) != 0) {
            return _fplaygsound((msnd)->sound_handle, entity, 0.0f, volume, 0.0f, 0);
        }
        return _fplaygsound((msnd)->sound_handle, 0, 0.0f, volume, 0.0f, 0);
    }
    return 0;
}

/* _fgetmapsoundbyfname @ 0x01f630 (368 B) */
struct _tmapsound * _fgetmapsoundbyfname(BBStr * filename) {
    (void)filename;
    struct _tmapsound * _ret = NULL;
    struct _tmapsound * msnd = NULL;
    (void)msnd;
    __bbStrStore(&filename, _flower(__bbStrLoad(&filename)));
    for (int32_t _each_1 = __bbObjEachFirst(&msnd, &_tmapsound_type); _each_1; _each_1 = __bbObjEachNext(&msnd)) {
        if (__bbStrCompare(__bbStrLoad(&(msnd)->filename), __bbStrLoad(&filename)) == 0) {
            _ret = msnd;
            goto L_leave;
        }
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbObjRelease((BBObj *)msnd);
    return _ret;
}

/* _fclearmapssounds @ 0x01f7a0 (176 B) */
int32_t _fclearmapssounds(void) {
    int32_t _ret = 0;
    struct _tmapsound * msnd = NULL;
    (void)msnd;
    for (int32_t _each_1 = __bbObjEachFirst(&msnd, &_tmapsound_type); _each_1; _each_1 = __bbObjEachNext(&msnd)) {
        (void)_ffreegsound((msnd)->sound_handle);
        __bbObjDelete((BBObj *)(msnd));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)msnd);
    return _ret;
}
