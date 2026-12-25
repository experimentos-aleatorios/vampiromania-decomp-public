/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 10_hqplayer_check (functions 167..174) */
#include "vog_funcs.h"

/* _fpleasewait @ 0x0164f0 (160 B) */
int32_t _fpleasewait(int32_t seconds) {
    (void)seconds;
    int32_t start_ms = 0;
    (void)start_ms;
    start_ms = _fmillisecs();
    while (_fmillisecs() < ((seconds * 1000) + start_ms)) {
        if (_fkeyhit(1) != 0) {
            return 1;
        }
        if (_fkeyhit(57) != 0) {
            return 0;
        }
    }
    return 0;
}

/* _fhqplayer_play @ 0x016590 (6912 B) */
int32_t _fhqplayer_play(BBStr * script_file) {
    (void)script_file;
    int32_t _ret = 0;
    int32_t file_handle = 0;
    (void)file_handle;
    int32_t font_handle = 0;
    (void)font_handle;
    BBStr * sound_dir = NULL;
    (void)sound_dir;
    BBStr * gfx_dir = NULL;
    (void)gfx_dir;
    BBStr * unused_dir = NULL;
    (void)unused_dir;
    int32_t text_case = 0;
    (void)text_case;
    BBStr * text_str = NULL;
    (void)text_str;
    BBStr * root_dir = NULL;
    (void)root_dir;
    BBStr * line_str = NULL;
    (void)line_str;
    BBStr * cmd = NULL;
    (void)cmd;
    BBStr * cmd_sel = NULL;
    (void)cmd_sel;
    int32_t origin_x = 0;
    (void)origin_x;
    int32_t origin_y = 0;
    (void)origin_y;
    int32_t bgm_channel = 0;
    (void)bgm_channel;
    int32_t case_sel = 0;
    (void)case_sel;
    BBStr * saved_dir = NULL;
    (void)saved_dir;
    struct _thqimage * cur_img = NULL;
    (void)cur_img;
    struct _thqsound * cur_snd = NULL;
    (void)cur_snd;
    struct _thqtext * cur_txt = NULL;
    (void)cur_txt;
    file_handle = _freadfile(__bbStrLoad(&script_file));
    if (file_handle == 0) {
        (void)_fglruntimeerror(__bbStrConcat(__bbStrConst("Script Not Found: "), __bbStrLoad(&script_file)));
        _ret = 0;
        goto L_leave;
    }
    font_handle = 0;
    __bbStrStore(&sound_dir, __bbStrConst(""));
    __bbStrStore(&gfx_dir, __bbStrConst(""));
    __bbStrStore(&unused_dir, __bbStrConst(""));
    text_case = 0;
    __bbStrStore(&text_str, __bbStrConst(""));
    _vg_hq_exitnow = 0;
    __bbStrStore(&root_dir, __bbStrConst(""));
    while ((((_feof(file_handle) == 0) & (_fkeyhit(1) == 0)) & (_vg_hq_exitnow == 0)) != 0) {
        __bbStrStore(&line_str, _freadline(file_handle));
        if (__bbStrCompare(_fleft(__bbStrLoad(&line_str), 1), __bbStrConst("!")) != 0) {
            if (_finstr(__bbStrLoad(&line_str), __bbStrConst("|"), 1) == 0) {
                _fclosefile(file_handle);
                (void)_fglruntimeerror(__bbStrConcat(__bbStrConst("Script Error: "), __bbStrLoad(&line_str)));
                _ret = 0;
                goto L_leave;
            }
            (void)_fparsestring(__bbStrLoad(&line_str), __bbStrConst("|"));
            __bbStrStore(&cmd, _fupper(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[0]))));
            __bbStrStore(&cmd_sel, __bbStrLoad(&cmd));
            if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("ROOT")) == 0) {
                __bbStrStore(&root_dir, __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1])));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("PGFX")) == 0) {
                __bbStrStore(&gfx_dir, __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1])));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("PSND")) == 0) {
                __bbStrStore(&sound_dir, __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1])));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("SIZE")) == 0) {
                _vg_hq_width = __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1])));
                _vg_hq_height = __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2])));
                if (_vg_hq_width != _fgraphicswidth()) {
                    origin_x = (_fgraphicswidth() - _vg_hq_width) >> 1;
                    origin_y = (_fgraphicsheight() - _vg_hq_height) >> 1;
                    _forigin(origin_x, origin_y);
                }
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("BGM")) == 0) {
                bgm_channel = _fplaymusic(__bbStrConcat(__bbStrConcat(__bbStrLoad(&root_dir), __bbStrLoad(&sound_dir)), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))));
                if (bgm_channel == 0) {
                    (void)_fglruntimeerror(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("BGM not found: "), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrConst(" (")), __bbStrFromInt(bgm_channel)), __bbStrConst(") ")));
                    _ret = 0;
                    goto L_leave;
                }
                _fchannelvolume(bgm_channel, __bbStrToFloat(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2]))));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("WAIT")) == 0) {
                _vg_hq_exitnow = _fpleasewait(__bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("PLAY")) == 0) {
                if (_vg_hq_sound != 0) {
                    if (_fhqplayer_sound(__bbStrLoad(&root_dir), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrLoad(&sound_dir), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2])), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[3]))), __bbStrToFloat(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[5])))) == 0) {
                        _vg_hq_exitnow = _fpleasewait(__bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[6]))));
                    }
                } else {
                    _vg_hq_exitnow = _fpleasewait(__bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[6]))));
                }
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("IMG")) == 0) {
                (void)_fhqplayer_image(__bbStrLoad(&root_dir), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[3]))), __bbStrLoad(&gfx_dir), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4])));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("CASE")) == 0) {
                text_case = __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1])));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("TEXT")) == 0) {
                if (_vg_hq_subtitle != 0) {
                    case_sel = text_case;
                    switch (case_sel) {
                    case 0:
                        __bbStrStore(&text_str, __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4])));
                        break;
                    case 1:
                        __bbStrStore(&text_str, _flower(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4]))));
                        break;
                    case 2:
                        __bbStrStore(&text_str, _fupper(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4]))));
                        break;
                    }
                    (void)_fhqplayer_text(__bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[3]))), __bbStrLoad(&text_str), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[5]))));
                }
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("RGB")) == 0) {
                _fcolor(__bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[3]))));
            } else if (__bbStrCompare(__bbStrLoad(&cmd_sel), __bbStrConst("FONT")) == 0) {
                __bbStrStore(&saved_dir, _fcurrentdir());
                _fchangedir(__bbStrConcat(__bbStrConcat(_fcurrentdir(), __bbStrLoad(&root_dir)), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))));
                font_handle = _floadfont(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2])), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[3]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[4]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[5]))), __bbStrToInt(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[6]))));
                _fchangedir(__bbStrLoad(&saved_dir));
                if (font_handle == 0) {
                    (void)_fglruntimeerror(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("Font not found: "), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))), __bbStrConst(" (")), __bbStrFromInt(font_handle)), __bbStrConst(") ")));
                    _ret = 0;
                    goto L_leave;
                }
                _fsetfont(font_handle);
            }
        }
        (void)_fhqupdate();
    }
    _fclosefile(file_handle);
    for (int32_t _each_1 = __bbObjEachFirst(&cur_img, &_thqimage_type); _each_1; _each_1 = __bbObjEachNext(&cur_img)) {
        _ffreeimage((cur_img)->image_handle);
        __bbObjDelete((BBObj *)(cur_img));
    }
    for (int32_t _each_2 = __bbObjEachFirst(&cur_snd, &_thqsound_type); _each_2; _each_2 = __bbObjEachNext(&cur_snd)) {
        _ffreesound((cur_snd)->sound_handle);
        __bbObjDelete((BBObj *)(cur_snd));
    }
    for (int32_t _each_3 = __bbObjEachFirst(&cur_txt, &_thqtext_type); _each_3; _each_3 = __bbObjEachNext(&cur_txt)) {
        __bbObjDelete((BBObj *)(cur_txt));
    }
    if (font_handle != 0) {
        _ffreefont(font_handle);
    }
    if (bgm_channel != 0) {
        _fstopchannel(bgm_channel);
        _ffreesound(bgm_channel);
    }
    _forigin(0, 0);
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(script_file);
    __bbStrRelease(sound_dir);
    __bbStrRelease(gfx_dir);
    __bbStrRelease(unused_dir);
    __bbStrRelease(text_str);
    __bbStrRelease(root_dir);
    __bbStrRelease(line_str);
    __bbStrRelease(cmd);
    __bbStrRelease(cmd_sel);
    __bbStrRelease(saved_dir);
    __bbObjRelease((BBObj *)cur_img);
    __bbObjRelease((BBObj *)cur_snd);
    __bbObjRelease((BBObj *)cur_txt);
    return _ret;
}

/* _fhqupdate @ 0x018090 (448 B) */
int32_t _fhqupdate(void) {
    int32_t _ret = 0;
    struct _thqimage * cur_img = NULL;
    (void)cur_img;
    struct _thqtext * cur_txt = NULL;
    (void)cur_txt;
    _fcls();
    for (int32_t _each_1 = __bbObjEachFirst(&cur_img, &_thqimage_type); _each_1; _each_1 = __bbObjEachNext(&cur_img)) {
        _fdrawblock((cur_img)->image_handle, (cur_img)->x, (cur_img)->y, 0);
    }
    for (int32_t _each_2 = __bbObjEachFirst(&cur_txt, &_thqtext_type); _each_2; _each_2 = __bbObjEachNext(&cur_txt)) {
        _ftext((cur_txt)->x, (cur_txt)->y, __bbStrLoad(&(cur_txt)->content), (cur_txt)->center_x, 0);
    }
    _fflip(1);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_img);
    __bbObjRelease((BBObj *)cur_txt);
    return _ret;
}

/* _fisspecialcommand @ 0x018250 (320 B) */
int32_t _fisspecialcommand(BBStr * cmd_str) {
    (void)cmd_str;
    int32_t _ret = 0;
    if (((__bbStrCompare(__bbStrLoad(&cmd_str), __bbStrConst("#")) == 0) | (__bbStrCompare(__bbStrLoad(&cmd_str), __bbStrConst("=")) == 0)) != 0) {
        _ret = 1;
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(cmd_str);
    return _ret;
}

/* _fhqplayer_sound @ 0x018390 (1696 B) */
int32_t _fhqplayer_sound(BBStr * root_dir, int32_t sound_id, BBStr * sound_dir, BBStr * filename, int32_t loop_flag, float volume, int32_t wait_done) {
    (void)root_dir;
    (void)sound_id;
    (void)sound_dir;
    (void)filename;
    (void)loop_flag;
    (void)volume;
    (void)wait_done;
    int32_t _ret = 0;
    int32_t handled = 0;
    (void)handled;
    BBStr * full_path = NULL;
    (void)full_path;
    int32_t snd_handle = 0;
    (void)snd_handle;
    struct _thqsound * cur_snd = NULL;
    (void)cur_snd;
    handled = _fisspecialcommand(__bbStrLoad(&filename));
    if (handled == 0) {
        if (_finstr(__bbStrLoad(&filename), __bbStrConst("\\"), 1) != 0) {
            __bbStrStore(&full_path, __bbStrConcat(__bbStrLoad(&root_dir), __bbStrLoad(&filename)));
        } else {
            __bbStrStore(&full_path, __bbStrConcat(__bbStrConcat(__bbStrLoad(&root_dir), __bbStrLoad(&sound_dir)), __bbStrLoad(&filename)));
        }
        snd_handle = _floadsound(__bbStrLoad(&full_path));
        if (snd_handle == 0) {
            _ret = 0;
            goto L_leave;
        }
    }
    for (int32_t _each_1 = __bbObjEachFirst(&cur_snd, &_thqsound_type); _each_1; _each_1 = __bbObjEachNext(&cur_snd)) {
        if ((cur_snd)->id == sound_id) {
            handled = 1;
            if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("#")) == 0) {
                _ffreesound((cur_snd)->sound_handle);
                __bbObjDelete((BBObj *)(cur_snd));
                _ret = 1;
                goto L_leave;
            }
            if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("=")) != 0) {
                _ffreesound((cur_snd)->sound_handle);
                (cur_snd)->sound_handle = snd_handle;
                if (loop_flag != 0) {
                    _floopsound((cur_snd)->sound_handle);
                }
            }
            (cur_snd)->channel_handle = _fplaysound((cur_snd)->sound_handle);
            _fchannelvolume((cur_snd)->channel_handle, (cur_snd)->volume);
            if (wait_done != 0) {
                while (_fchannelplaying((cur_snd)->channel_handle) != 0) {
                    if (_fkeyhit(1) != 0) {
                        _vg_hq_exitnow = 1;
                        _ret = 1;
                        goto L_leave;
                    }
                }
            }
            _ret = 1;
            goto L_leave;
        }
    }
    if (handled == 0) {
        __bbObjStore(&cur_snd, (BBObj *)((struct _thqsound *)__bbObjNew(&_thqsound_type)));
        (cur_snd)->id = sound_id;
        (cur_snd)->sound_handle = snd_handle;
        if (loop_flag != 0) {
            _floopsound((cur_snd)->sound_handle);
        }
        (cur_snd)->channel_handle = _fplaysound((cur_snd)->sound_handle);
        (cur_snd)->volume = volume;
        _fchannelvolume((cur_snd)->channel_handle, (cur_snd)->volume);
        if (wait_done != 0) {
            while (_fchannelplaying((cur_snd)->channel_handle) != 0) {
                if (_fkeyhit(1) != 0) {
                    _vg_hq_exitnow = 1;
                    _ret = 1;
                    goto L_leave;
                }
            }
        }
    }
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(root_dir);
    __bbStrRelease(sound_dir);
    __bbStrRelease(filename);
    __bbStrRelease(full_path);
    __bbObjRelease((BBObj *)cur_snd);
    return _ret;
}

/* _fhqplayer_image @ 0x018a30 (1200 B) */
int32_t _fhqplayer_image(BBStr * root_dir, int32_t image_id, int32_t x, int32_t y, BBStr * gfx_dir, BBStr * filename) {
    (void)root_dir;
    (void)image_id;
    (void)x;
    (void)y;
    (void)gfx_dir;
    (void)filename;
    int32_t _ret = 0;
    int32_t handled = 0;
    (void)handled;
    int32_t img_handle = 0;
    (void)img_handle;
    struct _thqimage * cur_img = NULL;
    (void)cur_img;
    handled = _fisspecialcommand(__bbStrLoad(&filename));
    if (handled == 0) {
        img_handle = _floadimage(__bbStrConcat(__bbStrConcat(__bbStrLoad(&root_dir), __bbStrLoad(&gfx_dir)), __bbStrLoad(&filename)));
        if (img_handle == 0) {
            (void)_fglruntimeerror(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConst("Image not found: "), __bbStrLoad(&filename)), __bbStrConst(" (")), __bbStrFromInt(img_handle)), __bbStrConst(") ")));
            _ret = 0;
            goto L_leave;
        }
    }
    for (int32_t _each_1 = __bbObjEachFirst(&cur_img, &_thqimage_type); _each_1; _each_1 = __bbObjEachNext(&cur_img)) {
        if ((cur_img)->id == image_id) {
            handled = 1;
            if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("#")) == 0) {
                _ffreeimage((cur_img)->image_handle);
                __bbObjDelete((BBObj *)(cur_img));
                _ret = 0;
                goto L_leave;
            }
            if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("=")) != 0) {
                _ffreeimage((cur_img)->image_handle);
                (cur_img)->image_handle = img_handle;
            }
            (cur_img)->x = x;
            (cur_img)->y = y;
            _ret = 0;
            goto L_leave;
        }
    }
    if (handled == 0) {
        __bbObjStore(&cur_img, (BBObj *)((struct _thqimage *)__bbObjNew(&_thqimage_type)));
        (cur_img)->id = image_id;
        (cur_img)->image_handle = img_handle;
        (cur_img)->x = x;
        (cur_img)->y = y;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(root_dir);
    __bbStrRelease(gfx_dir);
    __bbStrRelease(filename);
    __bbObjRelease((BBObj *)cur_img);
    return _ret;
}

/* _fhqplayer_text @ 0x018ee0 (912 B) */
int32_t _fhqplayer_text(int32_t text_id, int32_t x, int32_t y, BBStr * content, int32_t center_x) {
    (void)text_id;
    (void)x;
    (void)y;
    (void)content;
    (void)center_x;
    int32_t _ret = 0;
    int32_t handled = 0;
    (void)handled;
    struct _thqtext * cur_txt = NULL;
    (void)cur_txt;
    handled = _fisspecialcommand(__bbStrLoad(&content));
    for (int32_t _each_1 = __bbObjEachFirst(&cur_txt, &_thqtext_type); _each_1; _each_1 = __bbObjEachNext(&cur_txt)) {
        if ((cur_txt)->id == text_id) {
            handled = 1;
            if (__bbStrCompare(__bbStrLoad(&content), __bbStrConst("#")) == 0) {
                __bbObjDelete((BBObj *)(cur_txt));
                _ret = 0;
                goto L_leave;
            }
            if (__bbStrCompare(__bbStrLoad(&content), __bbStrConst("=")) != 0) {
                __bbStrStore(&(cur_txt)->content, __bbStrLoad(&content));
            }
            (cur_txt)->center_x = center_x;
            if (center_x != 0) {
                (cur_txt)->x = (_fgraphicswidth() >> 1) - ((_fgraphicswidth() - _vg_hq_width) >> 1);
            } else {
                (cur_txt)->x = x;
            }
            (cur_txt)->y = y;
            _ret = 0;
            goto L_leave;
        }
    }
    if (handled == 0) {
        __bbObjStore(&cur_txt, (BBObj *)((struct _thqtext *)__bbObjNew(&_thqtext_type)));
        (cur_txt)->id = text_id;
        __bbStrStore(&(cur_txt)->content, __bbStrLoad(&content));
        (cur_txt)->center_x = center_x;
        if (center_x != 0) {
            (cur_txt)->x = (_fgraphicswidth() >> 1) - ((_fgraphicswidth() - _vg_hq_width) >> 1);
        } else {
            (cur_txt)->x = x;
        }
        (cur_txt)->y = y;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(content);
    __bbObjRelease((BBObj *)cur_txt);
    return _ret;
}

/* _ffilesize_checklist @ 0x019270 (848 B) */
int32_t _ffilesize_checklist(BBStr * base_dir) {
    (void)base_dir;
    int32_t _ret = 0;
    BBStr * rel_path = NULL;
    (void)rel_path;
    BBStr * expected_hex = NULL;
    (void)expected_hex;
    if (__bbStrCompare(__bbStrLoad(&base_dir), __bbStrConst("")) != 0) {
        if (__bbStrCompare(_fright(__bbStrLoad(&base_dir), 1), __bbStrConst("\\")) != 0) {
            __bbStrStore(&base_dir, __bbStrConcat(__bbStrLoad(&base_dir), __bbStrConst("\\")));
        }
    }
    __bbRestore(BB_DATA_FILESIZE_CHECKLIST);
    while (1) {
        __bbStrStore(&rel_path, __bbReadStr());
        if (__bbStrCompare(_flower(__bbStrLoad(&rel_path)), __bbStrConst("#end#")) == 0) {
            _ret = 1;
            goto L_leave;
        }
        __bbStrStore(&expected_hex, __bbReadStr());
        if (__bbStrCompare(__bbStrLoad(&expected_hex), _fhex(_ffilesize(__bbStrConcat(__bbStrLoad(&base_dir), __bbStrLoad(&rel_path))))) != 0) {
            _ret = 0;
            goto L_leave;
        }
    }
L_leave:;
    __bbStrRelease(base_dir);
    __bbStrRelease(rel_path);
    __bbStrRelease(expected_hex);
    return _ret;
}
