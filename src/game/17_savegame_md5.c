/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 17_savegame_md5 (functions 559..581) */
#include "vog_funcs.h"

/* _fsavegame_initialize @ 0x0540f0 (448 B) */
int32_t _fsavegame_initialize(BBStr * save_path, BBStr * filename) {
    (void)save_path;
    (void)filename;
    int32_t _ret = 0;
    int32_t slot_index = 0;
    (void)slot_index;
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        __bbObjDelete((BBObj *)(_vg_savegame));
    }
    for (slot_index = 1; slot_index <= 10; slot_index = slot_index + 1) {
        __bbObjStore(&_vg_savegame, (BBObj *)((struct _ttsavegame *)__bbObjNew(&_ttsavegame_type)));
        (_vg_savegame)->level = 0;
        (_vg_savegame)->game_time_ms = 0;
    }
    __bbStrStore(&_vg_savegamepath, __bbStrLoad(&save_path));
    __bbStrStore(&_vg_savegamefilename, __bbStrLoad(&filename));
    (void)_fsavegame_read();
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(save_path);
    __bbStrRelease(filename);
    return _ret;
}

/* _fsavegame_finalize @ 0x0542b0 (272 B) */
int32_t _fsavegame_finalize(void) {
    int32_t _ret = 0;
    struct _ttsavegame * slot = NULL;
    (void)slot;
    for (int32_t _each_1 = __bbObjEachFirst(&slot, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&slot)) {
        __bbObjDelete((BBObj *)(slot));
    }
    __bbStrStore(&_vg_savegamepath, __bbStrConst(""));
    __bbStrStore(&_vg_savegamefilename, __bbStrConst(""));
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)slot);
    return _ret;
}

/* _fsavegame_create @ 0x0543c0 (448 B) */
int32_t _fsavegame_create(void) {
    int32_t start_time = 0;
    (void)start_time;
    int32_t path_type = 0;
    (void)path_type;
    int32_t select_path_type = 0;
    (void)select_path_type;
    start_time = _fmillisecs();
    path_type = -1;
    do {
        if (start_time > (_fmillisecs() + 2000)) {
            return 0;
        }
        path_type = _ffiletype(__bbStrLoad(&_vg_savegamepath));
        select_path_type = path_type;
        switch (select_path_type) {
        case 0:
            _fcreatedir(__bbStrLoad(&_vg_savegamepath));
            break;
        case 1:
            _fdeletefile(__bbStrLoad(&_vg_savegamepath));
            break;
        }
    } while (path_type != 2);
    if (_ffiletype(__bbStrConcat(__bbStrConcat(__bbStrLoad(&_vg_savegamepath), __bbStrConst("\\")), __bbStrLoad(&_vg_savegamefilename))) == 0) {
        _fsavegame_flush();
    }
    return 1;
}

/* _fsavegame_flush @ 0x054580 (608 B) */
void _fsavegame_flush(void) {
    int32_t file_handle = 0;
    (void)file_handle;
    BBStr * checksum = NULL;
    (void)checksum;
    file_handle = _fwritefile(__bbStrConcat(__bbStrConcat(__bbStrLoad(&_vg_savegamepath), __bbStrConst("\\")), __bbStrLoad(&_vg_savegamefilename)));
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        __bbStrStore(&checksum, _fmd5(__bbStrConcat(__bbStrFromInt((_vg_savegame)->game_time_ms), __bbStrFromInt((_vg_savegame)->level))));
        _fwriteint(file_handle, ((_vg_savegame)->game_time_ms ^ 691001));
        _fwriteint(file_handle, ((_vg_savegame)->level ^ 780103));
        _fwritestring(file_handle, _finv_str(__bbStrLoad(&checksum)));
    }
    _fclosefile(file_handle);
    goto L_leave;
L_leave:;
    __bbStrRelease(checksum);
}

/* _fsavegame_write @ 0x0547e0 (64 B) */
int32_t _fsavegame_write(void) {
    if (_fsavegame_create() == 0) {
        return 0;
    }
    _fsavegame_flush();
    return 0;
}

/* _fsavegame_read @ 0x054820 (752 B) */
int32_t _fsavegame_read(void) {
    int32_t _ret = 0;
    int32_t file_handle = 0;
    (void)file_handle;
    int32_t game_time_ms = 0;
    (void)game_time_ms;
    int32_t level = 0;
    (void)level;
    BBStr * checksum = NULL;
    (void)checksum;
    if (_fsavegame_create() == 0) {
        _ret = 0;
        goto L_leave;
    }
    file_handle = _freadfile(__bbStrConcat(__bbStrConcat(__bbStrLoad(&_vg_savegamepath), __bbStrConst("\\")), __bbStrLoad(&_vg_savegamefilename)));
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        game_time_ms = _freadint(file_handle) ^ 691001;
        level = _freadint(file_handle) ^ 780103;
        __bbStrStore(&checksum, _finv_str(_freadstring(file_handle)));
        if (__bbStrCompare(_fmd5(__bbStrConcat(__bbStrFromInt(game_time_ms), __bbStrFromInt(level))), __bbStrLoad(&checksum)) != 0) {
            _fclosefile(file_handle);
            (void)_fsavegame_write();
            _ret = 0;
            goto L_leave;
        }
        (_vg_savegame)->level = level;
        (_vg_savegame)->game_time_ms = game_time_ms;
    }
    _fclosefile(file_handle);
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(checksum);
    return _ret;
}

/* _fsavegame_getslot @ 0x054b10 (160 B) */
int32_t _fsavegame_getslot(int32_t slot_num) {
    (void)slot_num;
    int32_t cur_slot = 0;
    (void)cur_slot;
    (void)_fsavegame_read();
    cur_slot = 1;
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        if (cur_slot == slot_num) {
            return slot_num;
        }
        cur_slot = cur_slot + 1;
    }
    return 0;
}

/* _fsavegame_putslot @ 0x054bb0 (192 B) */
int32_t _fsavegame_putslot(int32_t slot_num, int32_t level, int32_t game_time_ms) {
    (void)slot_num;
    (void)level;
    (void)game_time_ms;
    int32_t cur_slot = 0;
    (void)cur_slot;
    cur_slot = 1;
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        if (cur_slot == slot_num) {
            (_vg_savegame)->level = level;
            (_vg_savegame)->game_time_ms = game_time_ms;
            (void)_fsavegame_write();
            return 0;
        }
        cur_slot = cur_slot + 1;
    }
    return 0;
}

/* _fsavegame_getmemoryslot @ 0x054c70 (144 B) */
int32_t _fsavegame_getmemoryslot(int32_t slot_num) {
    (void)slot_num;
    int32_t cur_slot = 0;
    (void)cur_slot;
    cur_slot = 1;
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_savegame, &_ttsavegame_type); _each_1; _each_1 = __bbObjEachNext(&_vg_savegame)) {
        if (cur_slot == slot_num) {
            return slot_num;
        }
        cur_slot = cur_slot + 1;
    }
    return 0;
}

/* _fsavegame_getlevelname @ 0x054d00 (288 B) */
BBStr * _fsavegame_getlevelname(int32_t level) {
    (void)level;
    BBStr * _ret = NULL;
    BBStr * msg_key = NULL;
    (void)msg_key;
    __bbStrStore(&msg_key, __bbStrConcat(__bbStrConcat(__bbStrConst("level"), __bbStrFromInt(level)), __bbStrConst("name")));
    _ret = _fmsg(__bbStrLoad(&msg_key));
    goto L_leave;
L_leave:;
    __bbStrRelease(msg_key);
    return _ret;
}

/* _fsavegame_getgametime @ 0x054e20 (1408 B) */
BBStr * _fsavegame_getgametime(int32_t game_time_ms) {
    (void)game_time_ms;
    BBStr * _ret = NULL;
    BBStr * hours_str = NULL;
    (void)hours_str;
    BBStr * minutes_str = NULL;
    (void)minutes_str;
    BBStr * seconds_str = NULL;
    (void)seconds_str;
    BBStr * centisecs_str = NULL;
    (void)centisecs_str;
    __bbStrStore(&hours_str, __bbStrFromInt((game_time_ms / 3600000)));
    __bbStrStore(&minutes_str, __bbStrFromInt((__bbMod(game_time_ms, 3600000) / 60000)));
    __bbStrStore(&seconds_str, __bbStrFromInt((__bbMod(game_time_ms, 60000) / 1000)));
    __bbStrStore(&centisecs_str, __bbStrFromInt((__bbMod(game_time_ms, 1000) / 10)));
    _ret = __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(_fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&hours_str)))), __bbStrLoad(&hours_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&minutes_str))))), __bbStrLoad(&minutes_str)), __bbStrConst(":")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&seconds_str))))), __bbStrLoad(&seconds_str)), __bbStrConst(".")), _fstring(__bbStrConst("0"), (2 - _flen(__bbStrLoad(&centisecs_str))))), __bbStrLoad(&centisecs_str));
    goto L_leave;
L_leave:;
    __bbStrRelease(hours_str);
    __bbStrRelease(minutes_str);
    __bbStrRelease(seconds_str);
    __bbStrRelease(centisecs_str);
    return _ret;
}

/* _finv_str @ 0x0553a0 (464 B) */
BBStr * _finv_str(BBStr * src_str) {
    (void)src_str;
    BBStr * _ret = NULL;
    BBStr * reversed_str = NULL;
    (void)reversed_str;
    int32_t i = 0;
    (void)i;
    __bbStrStore(&reversed_str, __bbStrConst(""));
    for (i = 1; i <= _flen(__bbStrLoad(&src_str)); i = i + 1) {
        __bbStrStore(&reversed_str, __bbStrConcat(__bbStrLoad(&reversed_str), _fmid(__bbStrLoad(&src_str), ((_flen(__bbStrLoad(&src_str)) + 1) - i), 1)));
    }
    _ret = __bbStrLoad(&reversed_str);
    goto L_leave;
L_leave:;
    __bbStrRelease(src_str);
    __bbStrRelease(reversed_str);
    return _ret;
}

/* _fmd5 @ 0x055570 (6560 B) */
BBStr * _fmd5(BBStr * message) {
    (void)message;
    BBStr * _ret = NULL;
    int32_t block_count = 0;
    (void)block_count;
    int32_t i = 0;
    (void)i;
    int32_t a = 0;
    (void)a;
    int32_t b = 0;
    (void)b;
    int32_t c = 0;
    (void)c;
    int32_t d = 0;
    (void)d;
    int32_t block_offset = 0;
    (void)block_offset;
    int32_t aa = 0;
    (void)aa;
    int32_t bb = 0;
    (void)bb;
    int32_t cc = 0;
    (void)cc;
    int32_t dd = 0;
    (void)dd;
    BBStr * t_72;
    BBStr * t_74;
    BBStr * t_76;
    block_count = (int32_t)((uint32_t)((_flen(__bbStrLoad(&message)) + 8)) >> 6) + 1;
    __bbUndimArray(&_amd5_x);
    _amd5_x.scales[0] = (int32_t)((uint32_t)(block_count) << 4) - 1;
    __bbDimArray(&_amd5_x);
    for (i = 0; i <= ((int32_t)((uint32_t)(block_count) << 4) - 1); i = i + 1) {
        ((int32_t *)_amd5_x.data)[i] = 0;
    }
    for (i = 0; i <= (_flen(__bbStrLoad(&message)) - 1); i = i + 1) {
        ((int32_t *)_amd5_x.data)[(int32_t)((uint32_t)(i) >> 2)] = ((int32_t *)_amd5_x.data)[(int32_t)((uint32_t)(i) >> 2)] | (int32_t)((uint32_t)(_fasc(_fmid(__bbStrLoad(&message), (i + 1), 1))) << (((int32_t)((uint32_t)(__bbMod(i, 4)) << 3)) & 31));
    }
    ((int32_t *)_amd5_x.data)[(int32_t)((uint32_t)(i) >> 2)] = ((int32_t *)_amd5_x.data)[(int32_t)((uint32_t)(i) >> 2)] | (int32_t)((uint32_t)(128) << (((int32_t)((uint32_t)(__bbMod(i, 4)) << 3)) & 31));
    ((int32_t *)_amd5_x.data)[((int32_t)((uint32_t)(block_count) << 4) - 2)] = (int32_t)((uint32_t)(_flen(__bbStrLoad(&message))) << 3);
    a = 1732584193;
    b = -271733879;
    c = -1732584194;
    d = 271733878;
    for (block_offset = 0; block_offset <= ((int32_t)((uint32_t)(block_count) << 4) - 1); block_offset = block_offset + 16) {
        aa = a;
        bb = b;
        cc = c;
        dd = d;
        a = _fmd5_ff(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 0)], 7, (-680876936));
        d = _fmd5_ff(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 1)], 12, (-389564586));
        c = _fmd5_ff(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 2)], 17, 606105819);
        b = _fmd5_ff(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 3)], 22, (-1044525330));
        a = _fmd5_ff(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 4)], 7, (-176418897));
        d = _fmd5_ff(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 5)], 12, 1200080426);
        c = _fmd5_ff(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 6)], 17, (-1473231341));
        b = _fmd5_ff(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 7)], 22, (-45705983));
        a = _fmd5_ff(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 8)], 7, 1770035416);
        d = _fmd5_ff(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 9)], 12, (-1958414417));
        c = _fmd5_ff(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 10)], 17, (-42063));
        b = _fmd5_ff(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 11)], 22, (-1990404162));
        a = _fmd5_ff(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 12)], 7, 1804603682);
        d = _fmd5_ff(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 13)], 12, (-40341101));
        c = _fmd5_ff(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 14)], 17, (-1502002290));
        b = _fmd5_ff(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 15)], 22, 1236535329);
        a = _fmd5_gg(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 1)], 5, (-165796510));
        d = _fmd5_gg(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 6)], 9, (-1069501632));
        c = _fmd5_gg(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 11)], 14, 643717713);
        b = _fmd5_gg(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 0)], 20, (-373897302));
        a = _fmd5_gg(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 5)], 5, (-701558691));
        d = _fmd5_gg(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 10)], 9, 38016083);
        c = _fmd5_gg(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 15)], 14, (-660478335));
        b = _fmd5_gg(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 4)], 20, (-405537848));
        a = _fmd5_gg(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 9)], 5, 568446438);
        d = _fmd5_gg(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 14)], 9, (-1019803690));
        c = _fmd5_gg(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 3)], 14, (-187363961));
        b = _fmd5_gg(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 8)], 20, 1163531501);
        a = _fmd5_gg(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 13)], 5, (-1444681467));
        d = _fmd5_gg(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 2)], 9, (-51403784));
        c = _fmd5_gg(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 7)], 14, 1735328473);
        b = _fmd5_gg(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 12)], 20, (-1926607734));
        a = _fmd5_hh(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 5)], 4, (-378558));
        d = _fmd5_hh(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 8)], 11, (-2022574463));
        c = _fmd5_hh(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 11)], 16, 1839030562);
        b = _fmd5_hh(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 14)], 23, (-35309556));
        a = _fmd5_hh(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 1)], 4, (-1530992060));
        d = _fmd5_hh(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 4)], 11, 1272893353);
        c = _fmd5_hh(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 7)], 16, (-155497632));
        b = _fmd5_hh(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 10)], 23, (-1094730640));
        a = _fmd5_hh(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 13)], 4, 681279174);
        d = _fmd5_hh(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 0)], 11, (-358537222));
        c = _fmd5_hh(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 3)], 16, (-722521979));
        b = _fmd5_hh(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 6)], 23, 76029189);
        a = _fmd5_hh(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 9)], 4, (-640364487));
        d = _fmd5_hh(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 12)], 11, (-421815835));
        c = _fmd5_hh(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 15)], 16, 530742520);
        b = _fmd5_hh(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 2)], 23, (-995338651));
        a = _fmd5_ii(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 0)], 6, (-198630844));
        d = _fmd5_ii(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 7)], 10, 1126891415);
        c = _fmd5_ii(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 14)], 15, (-1416354905));
        b = _fmd5_ii(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 5)], 21, (-57434055));
        a = _fmd5_ii(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 12)], 6, 1700485571);
        d = _fmd5_ii(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 3)], 10, (-1894986606));
        c = _fmd5_ii(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 10)], 15, (-1051523));
        b = _fmd5_ii(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 1)], 21, (-2054922799));
        a = _fmd5_ii(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 8)], 6, 1873313359);
        d = _fmd5_ii(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 15)], 10, (-30611744));
        c = _fmd5_ii(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 6)], 15, (-1560198380));
        b = _fmd5_ii(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 13)], 21, 1309151649);
        a = _fmd5_ii(a, b, c, d, ((int32_t *)_amd5_x.data)[(block_offset + 4)], 6, (-145523070));
        d = _fmd5_ii(d, a, b, c, ((int32_t *)_amd5_x.data)[(block_offset + 11)], 10, (-1120210379));
        c = _fmd5_ii(c, d, a, b, ((int32_t *)_amd5_x.data)[(block_offset + 2)], 15, 718787259);
        b = _fmd5_ii(b, c, d, a, ((int32_t *)_amd5_x.data)[(block_offset + 9)], 21, (-343485551));
        a = a + aa;
        b = b + bb;
        c = c + cc;
        d = d + dd;
    }
    t_72 = _fwordtohex(a);
    (void)t_72;
    t_74 = __bbStrConcat(t_72, _fwordtohex(b));
    (void)t_74;
    t_76 = __bbStrConcat(t_74, _fwordtohex(c));
    (void)t_76;
    _ret = _flower(__bbStrConcat(t_76, _fwordtohex(d)));
    goto L_leave;
L_leave:;
    __bbStrRelease(message);
    return _ret;
}

/* _fmd5_f @ 0x056f10 (64 B) */
int32_t _fmd5_f(int32_t x, int32_t y, int32_t z) {
    (void)x;
    (void)y;
    (void)z;
    return (x & y) | ((x ^ (-1)) & z);
}

/* _fmd5_g @ 0x056f50 (64 B) */
int32_t _fmd5_g(int32_t x, int32_t y, int32_t z) {
    (void)x;
    (void)y;
    (void)z;
    return (x & z) | (y & (z ^ (-1)));
}

/* _fmd5_h @ 0x056f90 (48 B) */
int32_t _fmd5_h(int32_t x, int32_t y, int32_t z) {
    (void)x;
    (void)y;
    (void)z;
    return (x ^ y) ^ z;
}

/* _fmd5_i @ 0x056fc0 (48 B) */
int32_t _fmd5_i(int32_t x, int32_t y, int32_t z) {
    (void)x;
    (void)y;
    (void)z;
    return y ^ (x | (z ^ (-1)));
}

/* _fmd5_ff @ 0x056ff0 (128 B) */
int32_t _fmd5_ff(int32_t a, int32_t b, int32_t c, int32_t d, int32_t x, int32_t s, int32_t ac) {
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)x;
    (void)s;
    (void)ac;
    a = a + ((_fmd5_f(b, c, d) + x) + ac);
    a = _frotateleft(a, s);
    return a + b;
}

/* _fmd5_gg @ 0x057070 (128 B) */
int32_t _fmd5_gg(int32_t a, int32_t b, int32_t c, int32_t d, int32_t x, int32_t s, int32_t ac) {
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)x;
    (void)s;
    (void)ac;
    a = a + ((_fmd5_g(b, c, d) + x) + ac);
    a = _frotateleft(a, s);
    return a + b;
}

/* _fmd5_hh @ 0x0570f0 (128 B) */
int32_t _fmd5_hh(int32_t a, int32_t b, int32_t c, int32_t d, int32_t x, int32_t s, int32_t ac) {
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)x;
    (void)s;
    (void)ac;
    a = a + ((_fmd5_h(b, c, d) + x) + ac);
    a = _frotateleft(a, s);
    return a + b;
}

/* _fmd5_ii @ 0x057170 (128 B) */
int32_t _fmd5_ii(int32_t a, int32_t b, int32_t c, int32_t d, int32_t x, int32_t s, int32_t ac) {
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)x;
    (void)s;
    (void)ac;
    a = a + ((_fmd5_i(b, c, d) + x) + ac);
    a = _frotateleft(a, s);
    return a + b;
}

/* _frotateleft @ 0x0571f0 (64 B) */
int32_t _frotateleft(int32_t value, int32_t shift_bits) {
    (void)value;
    (void)shift_bits;
    return (int32_t)((uint32_t)(value) << ((shift_bits) & 31)) | (int32_t)((uint32_t)(value) >> (((32 - shift_bits)) & 31));
}

/* _fwordtohex @ 0x057230 (352 B) */
BBStr * _fwordtohex(int32_t word_val) {
    (void)word_val;
    BBStr * _ret = NULL;
    int32_t byte_idx = 0;
    (void)byte_idx;
    int32_t byte_val = 0;
    (void)byte_val;
    BBStr * hex_str = NULL;
    (void)hex_str;
    while (byte_idx <= 3) {
        byte_val = (int32_t)((uint32_t)(word_val) >> (((int32_t)((uint32_t)(byte_idx) << 3)) & 31)) & 255;
        __bbStrStore(&hex_str, __bbStrConcat(__bbStrLoad(&hex_str), _fright(__bbStrConcat(__bbStrConst("0"), _fhex(byte_val)), 2)));
        byte_idx = byte_idx + 1;
    }
    _ret = __bbStrLoad(&hex_str);
    goto L_leave;
L_leave:;
    __bbStrRelease(hex_str);
    return _ret;
}
