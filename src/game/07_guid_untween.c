/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 07_guid_untween (functions 120..137) */
#include "vog_funcs.h"

/* _fmakeguid8 @ 0x012780 (304 B) */
int32_t _fmakeguid8(void) {
    int32_t _ret = 0;
    int32_t wrapped = 0;
    (void)wrapped;
    int32_t candidate_id = 0;
    (void)candidate_id;
    struct _tguid8 * cur_guid = NULL;
    (void)cur_guid;
    while (1) {
        _vcurguid8 = _vcurguid8 + 1;
        if (_vcurguid8 > 255) {
            if (wrapped == 1) {
                _vcurguid8 = 0;
                _ret = 0;
                goto L_leave;
            }
            _vcurguid8 = 1;
            wrapped = 1;
        }
        candidate_id = _vcurguid8;
        for (int32_t _each_1 = __bbObjEachFirst(&cur_guid, &_tguid8_type); _each_1; _each_1 = __bbObjEachNext(&cur_guid)) {
            if ((cur_guid)->id == candidate_id) {
                candidate_id = 0;
                break;
            }
        }
        if (candidate_id != 0) {
            break;
        }
    }
    _ret = candidate_id;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_guid);
    return _ret;
}

/* _freleaseguid8 @ 0x0128b0 (192 B) */
void _freleaseguid8(int32_t guid_id) {
    (void)guid_id;
    struct _tguid8 * cur_guid = NULL;
    (void)cur_guid;
    for (int32_t _each_1 = __bbObjEachFirst(&cur_guid, &_tguid8_type); _each_1; _each_1 = __bbObjEachNext(&cur_guid)) {
        if ((cur_guid)->id == guid_id) {
            __bbObjDelete((BBObj *)(cur_guid));
            break;
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_guid);
}

/* _fpositionentityut @ 0x012970 (256 B) */
int32_t _fpositionentityut(int32_t entity, float x, float y, float z, int32_t is_global, int32_t delay_frames) {
    (void)entity;
    (void)x;
    (void)y;
    (void)z;
    (void)is_global;
    (void)delay_frames;
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 1;
    (ut_cmd)->entity = entity;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->param_1 = x;
    (ut_cmd)->param_2 = y;
    (ut_cmd)->param_3 = z;
    (ut_cmd)->is_global = is_global;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _ftranslateentityut @ 0x012a70 (256 B) */
void _ftranslateentityut(int32_t entity, float dx, float dy, float dz, int32_t is_global, int32_t delay_frames) {
    (void)entity;
    (void)dx;
    (void)dy;
    (void)dz;
    (void)is_global;
    (void)delay_frames;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 2;
    (ut_cmd)->entity = entity;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->param_1 = dx;
    (ut_cmd)->param_2 = dy;
    (ut_cmd)->param_3 = dz;
    (ut_cmd)->is_global = is_global;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
}

/* _frotateentityut @ 0x012b70 (256 B) */
int32_t _frotateentityut(int32_t entity, float pitch, float yaw, float roll, int32_t is_global, int32_t delay_frames) {
    (void)entity;
    (void)pitch;
    (void)yaw;
    (void)roll;
    (void)is_global;
    (void)delay_frames;
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    int32_t cmd_rotate = 0;
    (void)cmd_rotate;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = cmd_rotate;
    (ut_cmd)->entity = entity;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->param_1 = pitch;
    (ut_cmd)->param_2 = yaw;
    (ut_cmd)->param_3 = roll;
    (ut_cmd)->is_global = is_global;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _fscaleentityut @ 0x012c70 (256 B) */
void _fscaleentityut(int32_t entity, float sx, float sy, float sz, int32_t is_global, int32_t delay_frames) {
    (void)entity;
    (void)sx;
    (void)sy;
    (void)sz;
    (void)is_global;
    (void)delay_frames;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 4;
    (ut_cmd)->entity = entity;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->param_1 = sx;
    (ut_cmd)->param_2 = sy;
    (ut_cmd)->param_3 = sz;
    (ut_cmd)->is_global = is_global;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
}

/* _fentityalphaut @ 0x012d70 (208 B) */
int32_t _fentityalphaut(int32_t entity, float alpha, int32_t delay_frames) {
    (void)entity;
    (void)alpha;
    (void)delay_frames;
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 5;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->entity = entity;
    (ut_cmd)->param_1 = alpha;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _fshowentityut @ 0x012e40 (192 B) */
void _fshowentityut(int32_t entity, int32_t delay_frames) {
    (void)entity;
    (void)delay_frames;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 6;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->entity = entity;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
}

/* _fhideentityut @ 0x012f00 (192 B) */
int32_t _fhideentityut(int32_t entity, int32_t delay_frames) {
    (void)entity;
    (void)delay_frames;
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    __bbObjStore(&ut_cmd, (BBObj *)((struct _tuntweenparams *)__bbObjNew(&_tuntweenparams_type)));
    (ut_cmd)->command = 7;
    (ut_cmd)->delay_frames = delay_frames;
    (ut_cmd)->entity = entity;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _fprocessuntweened @ 0x012fc0 (896 B) */
int32_t _fprocessuntweened(void) {
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    int32_t cmd_sel = 0;
    (void)cmd_sel;
    int32_t cmd_rotate = 0;
    (void)cmd_rotate;
    for (int32_t _each_1 = __bbObjEachFirst(&ut_cmd, &_tuntweenparams_type); _each_1; _each_1 = __bbObjEachNext(&ut_cmd)) {
        (ut_cmd)->delay_frames = (ut_cmd)->delay_frames - 1;
        if ((ut_cmd)->delay_frames == 0) {
            cmd_sel = (ut_cmd)->command;
            if (cmd_sel == 1) {
                _fpositionentity((ut_cmd)->entity, (ut_cmd)->param_1, (ut_cmd)->param_2, (ut_cmd)->param_3, (ut_cmd)->is_global);
            } else if (cmd_sel == 2) {
                _ftranslateentity((ut_cmd)->entity, (ut_cmd)->param_1, (ut_cmd)->param_2, (ut_cmd)->param_3, (ut_cmd)->is_global);
            } else if (cmd_sel == cmd_rotate) {
                _frotateentity((ut_cmd)->entity, (ut_cmd)->param_1, (ut_cmd)->param_2, (ut_cmd)->param_3, (ut_cmd)->is_global);
            } else if (cmd_sel == 4) {
                _frotateentity((ut_cmd)->entity, (ut_cmd)->param_1, (ut_cmd)->param_2, (ut_cmd)->param_3, (ut_cmd)->is_global);
            } else if (cmd_sel == 5) {
                _fentityalpha((ut_cmd)->entity, (ut_cmd)->param_1);
            } else if (cmd_sel == 6) {
                _fshowentity((ut_cmd)->entity);
            } else if (cmd_sel == 7) {
                _fhideentity((ut_cmd)->entity);
            }
            __bbObjDelete((BBObj *)(ut_cmd));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _fisentuntween @ 0x013340 (192 B) */
int32_t _fisentuntween(int32_t entity) {
    (void)entity;
    int32_t _ret = 0;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    for (int32_t _each_1 = __bbObjEachFirst(&ut_cmd, &_tuntweenparams_type); _each_1; _each_1 = __bbObjEachNext(&ut_cmd)) {
        if ((ut_cmd)->entity == entity) {
            _ret = 1;
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
    return _ret;
}

/* _fremoveentuntween @ 0x013400 (192 B) */
void _fremoveentuntween(int32_t entity) {
    (void)entity;
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    for (int32_t _each_1 = __bbObjEachFirst(&ut_cmd, &_tuntweenparams_type); _each_1; _each_1 = __bbObjEachNext(&ut_cmd)) {
        if ((ut_cmd)->entity == entity) {
            __bbObjDelete((BBObj *)(ut_cmd));
        }
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
}

/* _fclearuntweened @ 0x0134c0 (160 B) */
void _fclearuntweened(void) {
    struct _tuntweenparams * ut_cmd = NULL;
    (void)ut_cmd;
    for (int32_t _each_1 = __bbObjEachFirst(&ut_cmd, &_tuntweenparams_type); _each_1; _each_1 = __bbObjEachNext(&ut_cmd)) {
        __bbObjDelete((BBObj *)(ut_cmd));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)ut_cmd);
}

/* _fchildname @ 0x013560 (432 B) */
int32_t _fchildname(int32_t entity, BBStr * prefix, int32_t node_idx) {
    (void)entity;
    (void)prefix;
    (void)node_idx;
    int32_t _ret = 0;
    int32_t child_count = 0;
    (void)child_count;
    int32_t child_idx = 0;
    (void)child_idx;
    __bbStrStore(&prefix, __bbStrConcat(__bbStrLoad(&prefix), __bbStrFromInt(node_idx)));
    _fnameentity(entity, __bbStrLoad(&prefix));
    child_count = _fcountchildren(entity);
    for (child_idx = 1; child_idx <= child_count; child_idx = child_idx + 1) {
        (void)_fchildname(_fgetchild(entity, child_idx), __bbStrConcat(__bbStrLoad(&prefix), __bbStrConst("\\")), child_idx);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(prefix);
    return _ret;
}

/* _fchildorder @ 0x013710 (176 B) */
int32_t _fchildorder(int32_t entity, int32_t order) {
    (void)entity;
    (void)order;
    int32_t child_count = 0;
    (void)child_count;
    int32_t child_idx = 0;
    (void)child_idx;
    _fentityorder(entity, order);
    child_count = _fcountchildren(entity);
    for (child_idx = 1; child_idx <= child_count; child_idx = child_idx + 1) {
        (void)_fchildorder(_fgetchild(entity, child_idx), order);
    }
    return 0;
}

/* _fchildpickmode @ 0x0137c0 (192 B) */
int32_t _fchildpickmode(int32_t entity, int32_t pick_mode) {
    (void)entity;
    (void)pick_mode;
    int32_t child_count = 0;
    (void)child_count;
    int32_t child_idx = 0;
    (void)child_idx;
    _fentitypickmode(entity, pick_mode, 1);
    child_count = _fcountchildren(entity);
    for (child_idx = 1; child_idx <= child_count; child_idx = child_idx + 1) {
        (void)_fchildpickmode(_fgetchild(entity, child_idx), pick_mode);
    }
    return 0;
}

/* _fchildfx @ 0x013880 (176 B) */
int32_t _fchildfx(int32_t entity, int32_t fx) {
    (void)entity;
    (void)fx;
    int32_t child_count = 0;
    (void)child_count;
    int32_t child_idx = 0;
    (void)child_idx;
    _fentityfx(entity, fx);
    child_count = _fcountchildren(entity);
    for (child_idx = 1; child_idx <= child_count; child_idx = child_idx + 1) {
        (void)_fchildfx(_fgetchild(entity, child_idx), fx);
    }
    return 0;
}

/* _fchildalpha @ 0x013930 (176 B) */
int32_t _fchildalpha(int32_t entity, float alpha) {
    (void)entity;
    (void)alpha;
    int32_t child_count = 0;
    (void)child_count;
    int32_t child_idx = 0;
    (void)child_idx;
    _fentityalpha(entity, alpha);
    child_count = _fcountchildren(entity);
    for (child_idx = 1; child_idx <= child_count; child_idx = child_idx + 1) {
        (void)_fchildalpha(_fgetchild(entity, child_idx), alpha);
    }
    return 0;
}
