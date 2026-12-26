/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 08_language (functions 138..140) */
#include "vog_funcs.h"

/* _floadlanguagefile @ 0x0139e0 (1600 B) */
int32_t _floadlanguagefile(BBStr * filename) {
    (void)filename;
    int32_t _ret = 0;
    BBStr * line_str = NULL;
    (void)line_str;
    float eq_pos = 0.0f;
    (void)eq_pos;
    float phrase_count = 0.0f;
    (void)phrase_count;
    struct _tphrase * cur_phrase = NULL;
    (void)cur_phrase;
    phrase_count = 0.0f;
    _vglangfile = 0;
    _vglangfile = _freadfile(__bbStrLoad(&filename));
    for (int32_t _each_1 = __bbObjEachFirst(&cur_phrase, &_tphrase_type); _each_1; _each_1 = __bbObjEachNext(&cur_phrase)) {
        __bbObjDelete((BBObj *)(cur_phrase));
    }
    __bbStrStore(&line_str, _freadline(_vglangfile));
    while (_feof(_vglangfile) == 0) {
        __bbStrStore(&line_str, __bbStrConst(""));
        eq_pos = 0.0f;
        __bbStrStore(&line_str, _freadline(_vglangfile));
        if (((__bbStrCompare(__bbStrLoad(&line_str), __bbStrConst("")) != 0) & (__bbStrCompare(_fleft(__bbStrLoad(&line_str), 1), __bbStrConst(";")) != 0)) != 0) {
            eq_pos = (float)(_finstr(__bbStrLoad(&line_str), __bbStrConst("="), 1));
            if (eq_pos != 0.0f) {
                __bbObjStore(&cur_phrase, (BBObj *)((struct _tphrase *)__bbObjNew(&_tphrase_type)));
                __bbStrStore(&(cur_phrase)->key, _flower(_fleft(__bbStrLoad(&line_str), bb_f2i((eq_pos - 1.0f)))));
                __bbStrStore(&(cur_phrase)->value, _fright(__bbStrLoad(&line_str), bb_f2i(((float)(_flen(__bbStrLoad(&line_str))) - eq_pos))));
                phrase_count = phrase_count + 1.0f;
                __bbStrStore(&_vglangindex, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrLoad(&_vglangindex), _flower(_fleft(__bbStrLoad(&line_str), bb_f2i((eq_pos - 1.0f))))), __bbStrConst("=")), __bbStrFromInt(bb_f2i(phrase_count))), __bbStrConst(";")));
            }
        }
    }
    _fclosefile(_vglangfile);
    __bbStrRelease(filename);
    __bbStrRelease(line_str);
    __bbObjRelease((BBObj *)cur_phrase);
    return _ret;
}

/* _floadlanguagedescription @ 0x014020 (288 B) */
BBStr * _floadlanguagedescription(BBStr * filename) {
    (void)filename;
    BBStr * _ret = NULL;
    BBStr * description = NULL;
    (void)description;
    _vglangfile = 0;
    _vglangfile = _freadfile(__bbStrLoad(&filename));
    __bbStrStore(&description, _freadline(_vglangfile));
    _fclosefile(_vglangfile);
    _ret = __bbStrLoad(&description);
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(description);
    return _ret;
}

/* _fmsg @ 0x014140 (1248 B) */
BBStr * _fmsg(BBStr * key) {
    (void)key;
    BBStr * _ret = NULL;
    float match_pos = 0.0f;
    (void)match_pos;
    float semi_pos = 0.0f;
    (void)semi_pos;
    BBStr * entry_str = NULL;
    (void)entry_str;
    float scan_idx = 0.0f;
    (void)scan_idx;
    float target_idx = 0.0f;
    (void)target_idx;
    int32_t found_flag = 0;
    (void)found_flag;
    int32_t unset_false = 0;
    (void)unset_false;
    struct _tphrase * cur_phrase = NULL;
    (void)cur_phrase;
    match_pos = 0.0f;
    do {
        found_flag = unset_false;
        match_pos = (float)(_finstr(__bbStrLoad(&_vglangindex), _flower(__bbStrLoad(&key)), bb_f2i((match_pos + 1.0f))));
        if (match_pos > 0.0f) {
            if (__bbStrCompare(_fmid(__bbStrLoad(&_vglangindex), bb_f2i((match_pos + (float)(_flen(__bbStrLoad(&key))))), 1), __bbStrConst("=")) == 0) {
                semi_pos = (float)(_finstr(__bbStrLoad(&_vglangindex), __bbStrConst(";"), bb_f2i(match_pos)));
                __bbStrStore(&entry_str, _fmid(__bbStrLoad(&_vglangindex), bb_f2i(match_pos), bb_f2i((semi_pos - match_pos))));
                scan_idx = (float)(_finstr(__bbStrLoad(&entry_str), __bbStrConst("="), 1));
                target_idx = __bbStrToFloat(_fright(__bbStrLoad(&entry_str), bb_f2i(((float)(_flen(__bbStrLoad(&entry_str))) - scan_idx))));
                scan_idx = 0.0f;
                for (int32_t _each_1 = __bbObjEachFirst(&cur_phrase, &_tphrase_type); _each_1; _each_1 = __bbObjEachNext(&cur_phrase)) {
                    scan_idx = scan_idx + 1.0f;
                    if (scan_idx == target_idx) {
                        _ret = __bbStrLoad(&(cur_phrase)->value);
                        goto L_leave;
                    }
                }
            }
        }
    } while (match_pos != 0.0f);
    _ret = __bbStrConst("Key Not Found");
    goto L_leave;
L_leave:;
    __bbStrRelease(key);
    __bbStrRelease(entry_str);
    __bbObjRelease((BBObj *)cur_phrase);
    return _ret;
}
