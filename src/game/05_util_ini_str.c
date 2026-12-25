/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 05_util_ini_str (functions 55..79) */
#include "vog_funcs.h"

/* _fglruntimeerror @ 0x0061c0 (144 B) */
int32_t _fglruntimeerror(BBStr * message) {
    (void)message;
    int32_t _ret = 0;
    _fgraphics(640, 480, 16, 2);
    _fruntimeerror(__bbStrLoad(&message));
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(message);
    return _ret;
}

/* _fcopyxform @ 0x006250 (432 B) */
void _fcopyxform(int32_t src_entity, int32_t dst_entity, int32_t tween) {
    (void)src_entity;
    (void)dst_entity;
    (void)tween;
    if (tween == 0) {
        _fhideentity(dst_entity);
    }
    _frotateentity(dst_entity, _fentitypitch(src_entity, 0), _fentityyaw(src_entity, 0), _fentityroll(src_entity, 0), 0);
    _fpositionentity(dst_entity, _fentityx(src_entity, 0), _fentityy(src_entity, 0), _fentityz(src_entity, 0), 0);
    if (tween == 0) {
        _fshowentity(dst_entity);
    }
    return;
}

/* _fcurvevalue @ 0x006400 (96 B) */
float _fcurvevalue(float cur_val, float dest_val, int32_t smooth) {
    (void)cur_val;
    (void)dest_val;
    (void)smooth;
    cur_val = ((dest_val - cur_val) / (float)(smooth)) + cur_val;
    return cur_val;
}

/* _fwrapvalue @ 0x006460 (144 B) */
float _fwrapvalue(float value, int32_t min_val, int32_t max_val) {
    (void)value;
    (void)min_val;
    (void)max_val;
    float wraps = 0.0f;
    (void)wraps;
    wraps = _ffloor((value / (float)((max_val - min_val))));
    return (value - (wraps * (float)((max_val - min_val)))) + (float)(min_val);
}

/* _fdampvalue @ 0x0064f0 (144 B) */
float _fdampvalue(float value, float damping, float dt) {
    (void)value;
    (void)damping;
    (void)dt;
    float result = 0.0f;
    (void)result;
    result = value - ((damping * value) * dt);
    if (result < 0.0f) {
        result = 0.0f;
    }
    return result;
}

/* _floadskybox @ 0x006580 (2976 B) */
int32_t _floadskybox(BBStr * base_path, BBStr * ext, float scale, float offset_y) {
    (void)base_path;
    (void)ext;
    (void)scale;
    (void)offset_y;
    int32_t _ret = 0;
    float v_max = 0.0f;
    (void)v_max;
    int32_t mesh = 0;
    (void)mesh;
    int32_t brush = 0;
    (void)brush;
    int32_t surf = 0;
    (void)surf;
    v_max = 1.0f;
    mesh = _fcreatemesh(0);
    brush = _floadbrush(__bbStrConcat(__bbStrConcat(__bbStrLoad(&base_path), __bbStrConst("_FR")), __bbStrLoad(&ext)), 49, 1.0f, 1.0f);
    surf = _fcreatesurface(mesh, brush);
    (void)_faddvertex(surf, -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, -1.0f, -1.0f, 1.0f, v_max, 1.0f);
    (void)_faddvertex(surf, -1.0f, -1.0f, -1.0f, 0.0f, v_max, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    _ffreebrush(brush);
    brush = _floadbrush(__bbStrConcat(__bbStrConcat(__bbStrLoad(&base_path), __bbStrConst("_LF")), __bbStrLoad(&ext)), 49, 1.0f, 1.0f);
    surf = _fcreatesurface(mesh, brush);
    (void)_faddvertex(surf, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, -1.0f, 1.0f, 1.0f, v_max, 1.0f);
    (void)_faddvertex(surf, 1.0f, -1.0f, -1.0f, 0.0f, v_max, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    _ffreebrush(brush);
    brush = _floadbrush(__bbStrConcat(__bbStrConcat(__bbStrLoad(&base_path), __bbStrConst("_BK")), __bbStrLoad(&ext)), 49, 1.0f, 1.0f);
    surf = _fcreatesurface(mesh, brush);
    (void)_faddvertex(surf, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, -1.0f, 1.0f, 1.0f, v_max, 1.0f);
    (void)_faddvertex(surf, 1.0f, -1.0f, 1.0f, 0.0f, v_max, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    _ffreebrush(brush);
    brush = _floadbrush(__bbStrConcat(__bbStrConcat(__bbStrLoad(&base_path), __bbStrConst("_RT")), __bbStrLoad(&ext)), 49, 1.0f, 1.0f);
    surf = _fcreatesurface(mesh, brush);
    (void)_faddvertex(surf, -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, -1.0f, -1.0f, 1.0f, v_max, 1.0f);
    (void)_faddvertex(surf, -1.0f, -1.0f, 1.0f, 0.0f, v_max, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    _ffreebrush(brush);
    brush = _floadbrush(__bbStrConcat(__bbStrConcat(__bbStrLoad(&base_path), __bbStrConst("_UP")), __bbStrLoad(&ext)), 49, 1.0f, 1.0f);
    surf = _fcreatesurface(mesh, brush);
    (void)_faddvertex(surf, -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    _ffreebrush(brush);
    _fscalemesh(mesh, scale, scale, scale);
    _fpositionmesh(mesh, 0.0f, offset_y, 0.0f);
    _fflipmesh(mesh);
    _fentityfx(mesh, 9);
    _fentityorder(mesh, 10);
    _ret = mesh;
    goto L_leave;
L_leave:;
    __bbStrRelease(base_path);
    __bbStrRelease(ext);
    return _ret;
}

/* _fcreateface @ 0x007120 (528 B) */
int32_t _fcreateface(int32_t parent, int32_t double_sided) {
    (void)parent;
    (void)double_sided;
    int32_t mesh = 0;
    (void)mesh;
    int32_t surf = 0;
    (void)surf;
    mesh = _fcreatemesh(parent);
    surf = _fcreatesurface(mesh, 0);
    (void)_faddvertex(surf, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surf, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    (void)_faddvertex(surf, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    (void)_faddtriangle(surf, 0, 1, 2);
    (void)_faddtriangle(surf, 0, 2, 3);
    if (double_sided != 0) {
        (void)_faddtriangle(surf, 2, 1, 0);
        (void)_faddtriangle(surf, 3, 2, 0);
    }
    return mesh;
}

/* _fgetseqfilename @ 0x007330 (496 B) */
BBStr * _fgetseqfilename(BBStr * prefix, BBStr * ext) {
    (void)prefix;
    (void)ext;
    BBStr * _ret = NULL;
    int32_t seq_num = 0;
    (void)seq_num;
    BBStr * filename = NULL;
    (void)filename;
    do {
        seq_num = seq_num + 1;
        __bbStrStore(&filename, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrLoad(&prefix), _fstring(__bbStrConst("0"), (3 - _flen(__bbStrFromInt(seq_num))))), __bbStrFromInt(seq_num)), __bbStrLoad(&ext)));
    } while (_ffiletype(__bbStrLoad(&filename)) != 0);
    _ret = __bbStrLoad(&filename);
    goto L_leave;
L_leave:;
    __bbStrRelease(prefix);
    __bbStrRelease(ext);
    __bbStrRelease(filename);
    return _ret;
}

/* _freadinivalue @ 0x007520 (1904 B) */
BBStr * _freadinivalue(BBStr * filename, BBStr * section, BBStr * key, BBStr * default_val) {
    (void)filename;
    (void)section;
    (void)key;
    (void)default_val;
    BBStr * _ret = NULL;
    BBStr * ini_path = NULL;
    (void)ini_path;
    BBStr * contents = NULL;
    (void)contents;
    BBStr * upper_contents = NULL;
    (void)upper_contents;
    BBStr * result = NULL;
    (void)result;
    int32_t sec_pos = 0;
    (void)sec_pos;
    int32_t key_pos = 0;
    (void)key_pos;
    int32_t eq_pos = 0;
    (void)eq_pos;
    int32_t eol_pos = 0;
    (void)eol_pos;
    __bbStrStore(&section, __bbStrConcat(__bbStrConcat(__bbStrConst("["), _fupper(_ftrim(__bbStrLoad(&section)))), __bbStrConst("]")));
    __bbStrStore(&key, _fupper(_ftrim(__bbStrLoad(&key))));
    __bbStrStore(&ini_path, __bbStrLoad(&filename));
    if (_finstr(_fupper(__bbStrLoad(&ini_path)), __bbStrConst(".INI"), 1) == 0) {
        __bbStrStore(&ini_path, __bbStrConcat(__bbStrLoad(&ini_path), __bbStrConst(".ini")));
    }
    __bbStrStore(&contents, _fini_filetostring(__bbStrLoad(&ini_path)));
    __bbStrStore(&upper_contents, _fupper(__bbStrLoad(&contents)));
    __bbStrStore(&result, __bbStrConst(""));
    sec_pos = _finstr(__bbStrLoad(&upper_contents), __bbStrLoad(&section), 1);
    if (sec_pos != 0) {
        key_pos = _finstr(__bbStrLoad(&upper_contents), __bbStrLoad(&key), ((_flen(__bbStrLoad(&section)) + sec_pos) + 1));
        if (key_pos != 0) {
            eq_pos = _finstr(__bbStrLoad(&upper_contents), __bbStrConst("="), (key_pos + 1));
            if (eq_pos != 0) {
                eol_pos = _finstr(__bbStrLoad(&upper_contents), _fchr(0), (eq_pos + 1));
                if (eol_pos != 0) {
                    __bbStrStore(&result, _ftrim(_fmid(__bbStrLoad(&contents), (eq_pos + 1), ((eol_pos - eq_pos) - 1))));
                }
            }
        }
    }
    if (__bbStrCompare(__bbStrLoad(&result), __bbStrConst("")) != 0) {
        _ret = __bbStrLoad(&result);
        goto L_leave;
    }
    _ret = __bbStrLoad(&default_val);
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(section);
    __bbStrRelease(key);
    __bbStrRelease(default_val);
    __bbStrRelease(ini_path);
    __bbStrRelease(contents);
    __bbStrRelease(upper_contents);
    __bbStrRelease(result);
    return _ret;
}

/* _fwriteinivalue @ 0x007c90 (3264 B) */
int32_t _fwriteinivalue(BBStr * filename, BBStr * section, BBStr * key, BBStr * value) {
    (void)filename;
    (void)section;
    (void)key;
    (void)value;
    int32_t _ret = 0;
    BBStr * upper_section = NULL;
    (void)upper_section;
    BBStr * ini_path = NULL;
    (void)ini_path;
    BBStr * contents = NULL;
    (void)contents;
    int32_t key_written = 0;
    (void)key_written;
    int32_t sec_found = 0;
    (void)sec_found;
    BBStr * cur_section = NULL;
    (void)cur_section;
    int32_t file_handle = 0;
    (void)file_handle;
    int32_t line_start = 0;
    (void)line_start;
    int32_t line_end = 0;
    (void)line_end;
    BBStr * cur_line = NULL;
    (void)cur_line;
    int32_t eq_pos = 0;
    (void)eq_pos;
    __bbStrStore(&section, __bbStrConcat(__bbStrConcat(__bbStrConst("["), _ftrim(__bbStrLoad(&section))), __bbStrConst("]")));
    __bbStrStore(&upper_section, _fupper(__bbStrLoad(&section)));
    __bbStrStore(&key, _ftrim(__bbStrLoad(&key)));
    __bbStrStore(&value, _ftrim(__bbStrLoad(&value)));
    __bbStrStore(&ini_path, __bbStrLoad(&filename));
    if (_finstr(_fupper(__bbStrLoad(&ini_path)), __bbStrConst(".INI"), 1) == 0) {
        __bbStrStore(&ini_path, __bbStrConcat(__bbStrLoad(&ini_path), __bbStrConst(".ini")));
    }
    __bbStrStore(&contents, _fini_filetostring(__bbStrLoad(&ini_path)));
    key_written = 0;
    sec_found = 0;
    __bbStrStore(&cur_section, __bbStrConst(""));
    file_handle = _fwritefile(__bbStrLoad(&ini_path));
    if (file_handle == 0) {
        _ret = 0;
        goto L_leave;
    }
    line_start = 1;
    line_end = _finstr(__bbStrLoad(&contents), _fchr(0), 1);
    while (line_end != 0) {
        __bbStrStore(&cur_line, _ftrim(_fmid(__bbStrLoad(&contents), line_start, (line_end - line_start))));
        if (__bbStrCompare(__bbStrLoad(&cur_line), __bbStrConst("")) != 0) {
            if (((__bbStrCompare(_fleft(__bbStrLoad(&cur_line), 1), __bbStrConst("[")) == 0) & (__bbStrCompare(_fright(__bbStrLoad(&cur_line), 1), __bbStrConst("]")) == 0)) != 0) {
                if (((__bbStrCompare(__bbStrLoad(&cur_section), __bbStrLoad(&upper_section)) == 0) & (key_written == 0)) != 0) {
                    key_written = _fini_createkey(file_handle, __bbStrLoad(&key), __bbStrLoad(&value));
                }
                __bbStrStore(&cur_section, _fupper(_fini_createsection(file_handle, __bbStrLoad(&cur_line))));
                if (__bbStrCompare(__bbStrLoad(&cur_section), __bbStrLoad(&upper_section)) == 0) {
                    sec_found = 1;
                }
            } else {
                eq_pos = _finstr(__bbStrLoad(&cur_line), __bbStrConst("="), 1);
                if (eq_pos != 0) {
                    if (((__bbStrCompare(__bbStrLoad(&cur_section), __bbStrLoad(&upper_section)) == 0) & (__bbStrCompare(_fupper(_ftrim(_fleft(__bbStrLoad(&cur_line), (eq_pos - 1)))), _fupper(__bbStrLoad(&key))) == 0)) != 0) {
                        if (__bbStrCompare(__bbStrLoad(&value), __bbStrConst("")) != 0) {
                            (void)_fini_createkey(file_handle, __bbStrLoad(&key), __bbStrLoad(&value));
                        }
                        key_written = 1;
                    } else {
                        _fwriteline(file_handle, __bbStrLoad(&cur_line));
                    }
                }
            }
        }
        line_start = line_end + 1;
        line_end = _finstr(__bbStrLoad(&contents), _fchr(0), line_start);
    }
    if (key_written == 0) {
        if (sec_found == 0) {
            __bbStrRelease(_fini_createsection(file_handle, __bbStrLoad(&section)));
        }
        (void)_fini_createkey(file_handle, __bbStrLoad(&key), __bbStrLoad(&value));
    }
    _fclosefile(file_handle);
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(section);
    __bbStrRelease(key);
    __bbStrRelease(value);
    __bbStrRelease(upper_section);
    __bbStrRelease(ini_path);
    __bbStrRelease(contents);
    __bbStrRelease(cur_section);
    __bbStrRelease(cur_line);
    return _ret;
}

/* _fini_filetostring @ 0x008950 (480 B) */
BBStr * _fini_filetostring(BBStr * filename) {
    (void)filename;
    BBStr * _ret = NULL;
    BBStr * contents = NULL;
    (void)contents;
    int32_t file_handle = 0;
    (void)file_handle;
    __bbStrStore(&contents, __bbStrConst(""));
    file_handle = _freadfile(__bbStrLoad(&filename));
    if (file_handle != 0) {
        while (_feof(file_handle) == 0) {
            __bbStrStore(&contents, __bbStrConcat(__bbStrConcat(__bbStrLoad(&contents), _freadline(file_handle)), _fchr(0)));
        }
        _fclosefile(file_handle);
    }
    _ret = __bbStrLoad(&contents);
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(contents);
    return _ret;
}

/* _fini_createsection @ 0x008b30 (272 B) */
BBStr * _fini_createsection(int32_t file_handle, BBStr * section) {
    (void)file_handle;
    (void)section;
    BBStr * _ret = NULL;
    if (_ffilepos(file_handle) != 0) {
        _fwriteline(file_handle, __bbStrConst(""));
    }
    _fwriteline(file_handle, __bbStrLoad(&section));
    _ret = __bbStrLoad(&section);
    goto L_leave;
L_leave:;
    __bbStrRelease(section);
    return _ret;
}

/* _fini_createkey @ 0x008c40 (272 B) */
int32_t _fini_createkey(int32_t file_handle, BBStr * key, BBStr * value) {
    (void)file_handle;
    (void)key;
    (void)value;
    int32_t _ret = 0;
    _fwriteline(file_handle, __bbStrConcat(__bbStrConcat(__bbStrLoad(&key), __bbStrConst("=")), __bbStrLoad(&value)));
    _ret = 1;
    goto L_leave;
L_leave:;
    __bbStrRelease(key);
    __bbStrRelease(value);
    return _ret;
}

/* _fbbgetdir @ 0x008d50 (448 B) */
BBStr * _fbbgetdir(BBStr * filepath) {
    (void)filepath;
    BBStr * _ret = NULL;
    int32_t pos = 0;
    (void)pos;
    BBStr * ch = NULL;
    (void)ch;
    for (pos = _flen(__bbStrLoad(&filepath)); pos >= 1; pos = pos + (-1)) {
        __bbStrStore(&ch, _fmid(__bbStrLoad(&filepath), pos, 1));
        if (__bbStrCompare(__bbStrLoad(&ch), __bbStrConst("\\")) == 0) {
            _ret = _fleft(__bbStrLoad(&filepath), pos);
            goto L_leave;
        }
    }
    _ret = __bbStrConst("");
    goto L_leave;
L_leave:;
    __bbStrRelease(filepath);
    __bbStrRelease(ch);
    return _ret;
}

/* _fbbgetfile @ 0x008f10 (496 B) */
BBStr * _fbbgetfile(BBStr * filepath) {
    (void)filepath;
    BBStr * _ret = NULL;
    int32_t pos = 0;
    (void)pos;
    BBStr * ch = NULL;
    (void)ch;
    for (pos = _flen(__bbStrLoad(&filepath)); pos >= 1; pos = pos + (-1)) {
        __bbStrStore(&ch, _fmid(__bbStrLoad(&filepath), pos, 1));
        if (__bbStrCompare(__bbStrLoad(&ch), __bbStrConst("\\")) == 0) {
            _ret = _fright(__bbStrLoad(&filepath), (_flen(__bbStrLoad(&filepath)) - pos));
            goto L_leave;
        }
    }
    _ret = __bbStrLoad(&filepath);
    goto L_leave;
L_leave:;
    __bbStrRelease(filepath);
    __bbStrRelease(ch);
    return _ret;
}

/* _ffloatstring @ 0x009100 (624 B) */
BBStr * _ffloatstring(float value, int32_t decimals) {
    (void)value;
    (void)decimals;
    BBStr * _ret = NULL;
    BBStr * digits = NULL;
    (void)digits;
    int32_t digits_len = 0;
    (void)digits_len;
    __bbStrStore(&digits, __bbStrFromInt(bb_f2i((__bbFPow(10.0f, (float)(decimals)) * value))));
    digits_len = _flen(__bbStrLoad(&digits));
    if (digits_len <= decimals) {
        __bbStrStore(&digits, __bbStrConcat(_fright(__bbStrConst("000000"), ((decimals + 1) - digits_len)), __bbStrLoad(&digits)));
    }
    _ret = __bbStrConcat(__bbStrConcat(_fleft(__bbStrLoad(&digits), (_flen(__bbStrLoad(&digits)) - decimals)), __bbStrConst(".")), _fright(__bbStrLoad(&digits), decimals));
    goto L_leave;
L_leave:;
    __bbStrRelease(digits);
    return _ret;
}

/* _fformat @ 0x009370 (1104 B) */
BBStr * _fformat(float value, int32_t int_width, int32_t decimals) {
    (void)value;
    (void)int_width;
    (void)decimals;
    BBStr * _ret = NULL;
    float abs_val = 0.0f;
    (void)abs_val;
    int32_t frac_part = 0;
    (void)frac_part;
    BBStr * frac_str = NULL;
    (void)frac_str;
    int32_t int_part = 0;
    (void)int_part;
    BBStr * sign_str = NULL;
    (void)sign_str;
    BBStr * int_str = NULL;
    (void)int_str;
    abs_val = value * __bbFSgn(value);
    if (decimals > 0) {
        frac_part = bb_f2i(((abs_val - _ffloor(abs_val)) * __bbFPow(10.0f, (float)(decimals))));
        __bbStrStore(&frac_str, __bbStrConcat(__bbStrConst("."), _fright(__bbStrConcat(__bbStrConst("000000"), __bbStrFromInt(frac_part)), decimals)));
    }
    if (frac_part > 0) {
        int_part = bb_f2i(_ffloor(abs_val));
    } else {
        int_part = bb_f2i((abs_val + 1e-06f));
    }
    if (value < 0.0f) {
        __bbStrStore(&sign_str, __bbStrConst("-"));
    }
    __bbStrStore(&int_str, __bbStrConcat(__bbStrLoad(&sign_str), __bbStrFromInt(int_part)));
    if (_flen(__bbStrLoad(&int_str)) > int_width) {
        __bbStrStore(&int_str, _fstring(__bbStrConst("*"), int_width));
        if (decimals > 0) {
            __bbStrStore(&frac_str, __bbStrConcat(__bbStrConst("."), _fstring(__bbStrConst("*"), decimals)));
        }
    }
    _ret = __bbStrConcat(_frset(__bbStrLoad(&int_str), int_width), __bbStrLoad(&frac_str));
    goto L_leave;
L_leave:;
    __bbStrRelease(frac_str);
    __bbStrRelease(sign_str);
    __bbStrRelease(int_str);
    return _ret;
}

/* _fval @ 0x0097c0 (1936 B) */
float _fval(BBStr * input_str) {
    (void)input_str;
    float _ret = 0.0f;
    float result = 0.0f;
    (void)result;
    int32_t frac_div = 0;
    (void)frac_div;
    int32_t sign = 0;
    (void)sign;
    int32_t start_pos = 0;
    (void)start_pos;
    int32_t pos = 0;
    (void)pos;
    int32_t ch_code = 0;
    (void)ch_code;
    int32_t base = 0;
    (void)base;
    BBStr * base_ch = NULL;
    (void)base_ch;
    int32_t sel_code = 0;
    (void)sel_code;
    sign = 1;
    base = 10;
    start_pos = _finstr(__bbStrLoad(&input_str), __bbStrConst("-"), 1);
    if (start_pos != 0) {
        sign = -1;
    }
    pos = _finstr(__bbStrLoad(&input_str), __bbStrConst("&"), (start_pos + 1));
    if (pos != 0) {
        __bbStrStore(&base_ch, _fmid(__bbStrLoad(&input_str), (start_pos + 1), 1));
        if (__bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("B")) == 0 || __bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("b")) == 0) {
            base = 2;
            start_pos = pos + 1;
        } else if (__bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("O")) == 0 || __bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("o")) == 0) {
            base = 8;
            start_pos = pos + 1;
        } else if (__bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("H")) == 0 || __bbStrCompare(__bbStrLoad(&base_ch), __bbStrConst("h")) == 0) {
            base = 16;
            start_pos = pos + 1;
        } else {
            base = 10;
        }
    }
    frac_div = 0;
    for (pos = start_pos + 1; pos <= _flen(__bbStrLoad(&input_str)); pos = pos + 1) {
        ch_code = _fasc(_fmid(__bbStrLoad(&input_str), pos, 1));
        sel_code = ch_code;
        switch (sel_code) {
        case 44:
            break;
        case 45:
            sign = -(sign);
            break;
        case 46:
            frac_div = 1;
            break;
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
            result = ((result * (float)(base)) + (float)(ch_code)) - 48.0f;
            if (frac_div != 0) {
                frac_div = frac_div * base;
            }
            break;
        case 65:
        case 66:
        case 67:
        case 68:
        case 69:
        case 60:
            if (base == 16) {
                result = ((result * (float)(base)) + (float)(ch_code)) - 55.0f;
                if (frac_div != 0) {
                    frac_div = frac_div * base;
                }
            } else {
                goto L_7393;
            }
            break;
        case 97:
        case 98:
        case 99:
        case 100:
        case 101:
        case 102:
            if (base == 16) {
                result = ((result * (float)(base)) + (float)(ch_code)) - 87.0f;
                if (frac_div != 0) {
                    frac_div = frac_div * base;
                }
            } else {
                goto L_7393;
            }
            break;
        default:
            goto L_7393;
        }
    }
L_7393:;
    if (frac_div != 0) {
        result = result / (float)(frac_div);
    }
    _ret = result * (float)(sign);
    goto L_leave;
L_leave:;
    __bbStrRelease(input_str);
    __bbStrRelease(base_ch);
    return _ret;
}

/* _fnew_trim @ 0x009f50 (960 B) */
BBStr * _fnew_trim(BBStr * input_str) {
    (void)input_str;
    BBStr * _ret = NULL;
    int32_t start_pos = 0;
    (void)start_pos;
    BBStr * ch = NULL;
    (void)ch;
    int32_t end_pos = 0;
    (void)end_pos;
    if (__bbStrCompare(__bbStrLoad(&input_str), __bbStrConst(" ")) == 0) {
        __bbStrStore(&input_str, __bbStrConst(""));
    }
    if (_flen(__bbStrLoad(&input_str)) > 0) {
        do {
            start_pos = start_pos + 1;
            __bbStrStore(&ch, _fmid(__bbStrLoad(&input_str), start_pos, 1));
        } while (((__bbStrCompare(__bbStrLoad(&ch), __bbStrConst(" ")) != 0) | (start_pos == _flen(__bbStrLoad(&input_str)))) == 0);
        end_pos = _flen(__bbStrLoad(&input_str)) + 1;
        do {
            end_pos = end_pos - 1;
            __bbStrStore(&ch, _fmid(__bbStrLoad(&input_str), end_pos, 1));
        } while (((__bbStrCompare(__bbStrLoad(&ch), __bbStrConst(" ")) != 0) | (end_pos == 1)) == 0);
        _ret = _fmid(__bbStrLoad(&input_str), start_pos, (end_pos - (start_pos - 1)));
        goto L_leave;
    }
    _ret = __bbStrConst("");
    goto L_leave;
L_leave:;
    __bbStrRelease(input_str);
    __bbStrRelease(ch);
    return _ret;
}

/* _fparsestring @ 0x00a310 (688 B) */
int32_t _fparsestring(BBStr * input_str, BBStr * delim) {
    (void)input_str;
    (void)delim;
    int32_t _ret = 0;
    int32_t delim_pos = 0;
    (void)delim_pos;
    _vgnumparsed = 0;
    __bbUndimArray(&_agparsedstr);
    _agparsedstr.scales[0] = 20;
    __bbDimArray(&_agparsedstr);
    while (_flen(__bbStrLoad(&input_str)) > 0) {
        delim_pos = _finstr(__bbStrLoad(&input_str), __bbStrLoad(&delim), 1);
        if (delim_pos == 0) {
            delim_pos = _flen(__bbStrLoad(&input_str)) + 1;
        }
        __bbStrStore(&(((BBStr * *)_agparsedstr.data)[_vgnumparsed]), _fmid(__bbStrLoad(&input_str), 1, (delim_pos - 1)));
        __bbStrStore(&(((BBStr * *)_agparsedstr.data)[_vgnumparsed]), _fnew_trim(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[_vgnumparsed]))));
        __bbStrStore(&input_str, _fmid(__bbStrLoad(&input_str), (delim_pos + 1), (-1)));
        _vgnumparsed = _vgnumparsed + 1;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(input_str);
    __bbStrRelease(delim);
    return _ret;
}

/* _fgetparsedstringcount @ 0x00a5c0 (48 B) */
int32_t _fgetparsedstringcount(void) {
    return _vgnumparsed;
}

/* _fgetparsedstring @ 0x00a5f0 (80 B) */
BBStr * _fgetparsedstring(int32_t idx) {
    (void)idx;
    return __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[idx]));
}

/* _fgetrelativepath @ 0x00a640 (1440 B) */
BBStr * _fgetrelativepath(BBStr * base_path, BBStr * target_path) {
    (void)base_path;
    (void)target_path;
    BBStr * _ret = NULL;
    int32_t match_pos = 0;
    (void)match_pos;
    int32_t slash_pos = 0;
    (void)slash_pos;
    int32_t up_count = 0;
    (void)up_count;
    int32_t i = 0;
    (void)i;
    BBStr * rel_path = NULL;
    (void)rel_path;
    slash_pos = __bbStrToInt(_finstrrev(__bbStrLoad(&base_path), __bbStrConst("\\")));
    if (slash_pos > 0) {
        __bbStrStore(&base_path, _fleft(__bbStrLoad(&base_path), (slash_pos - 1)));
    }
    match_pos = _finstr(__bbStrLoad(&target_path), __bbStrLoad(&base_path), 1);
    while (_flen(__bbStrLoad(&base_path)) > 0) {
        if (match_pos > 0) {
            for (i = 1; i <= up_count; i = i + 1) {
                __bbStrStore(&rel_path, __bbStrConcat(__bbStrLoad(&rel_path), __bbStrConst("..\\")));
            }
            __bbStrStore(&rel_path, __bbStrConcat(__bbStrLoad(&rel_path), _fmid(__bbStrLoad(&target_path), ((_flen(__bbStrLoad(&base_path)) + match_pos) + 1), (-1))));
            break;
        }
        if (__bbStrCompare(_fright(__bbStrLoad(&base_path), 1), __bbStrConst(":")) == 0) {
            __bbStrStore(&rel_path, __bbStrLoad(&target_path));
            break;
        }
        slash_pos = __bbStrToInt(_finstrrev(__bbStrLoad(&base_path), __bbStrConst("\\")));
        if (slash_pos == 0) {
            if (__bbStrCompare(_fright(__bbStrLoad(&base_path), 1), __bbStrConst(":")) != 0) {
                break;
            }
        }
        up_count = up_count + 1;
        __bbStrStore(&base_path, _fleft(__bbStrLoad(&base_path), (slash_pos - 1)));
        match_pos = _finstr(__bbStrLoad(&target_path), __bbStrLoad(&base_path), 1);
    }
    _ret = __bbStrLoad(&rel_path);
    goto L_leave;
L_leave:;
    __bbStrRelease(base_path);
    __bbStrRelease(target_path);
    __bbStrRelease(rel_path);
    return _ret;
}

/* _finstrrev @ 0x00abe0 (976 B) */
BBStr * _finstrrev(BBStr * haystack, BBStr * needle) {
    (void)haystack;
    (void)needle;
    BBStr * _ret = NULL;
    BBStr * remaining = NULL;
    (void)remaining;
    BBStr * prefix = NULL;
    (void)prefix;
    __bbStrStore(&remaining, __bbStrLoad(&haystack));
    __bbStrStore(&prefix, __bbStrConst(""));
    while (_finstr(__bbStrLoad(&haystack), __bbStrLoad(&needle), 1) > 0) {
        if (_finstr(__bbStrLoad(&haystack), __bbStrLoad(&needle), 1) > 0) {
            __bbStrStore(&prefix, __bbStrConcat(__bbStrLoad(&prefix), _fleft(__bbStrLoad(&remaining), _finstr(__bbStrLoad(&haystack), __bbStrLoad(&needle), 1))));
            __bbStrStore(&haystack, _fmid(__bbStrLoad(&haystack), (_finstr(__bbStrLoad(&haystack), __bbStrLoad(&needle), 1) + 1), (-1)));
            __bbStrStore(&remaining, __bbStrLoad(&haystack));
        }
    }
    _ret = __bbStrFromInt(_flen(__bbStrLoad(&prefix)));
    goto L_leave;
L_leave:;
    __bbStrRelease(haystack);
    __bbStrRelease(needle);
    __bbStrRelease(remaining);
    __bbStrRelease(prefix);
    return _ret;
}

/* _fsformat @ 0x00afb0 (1152 B) */
BBStr * _fsformat(BBStr * fmt, BBStr * arg1, BBStr * arg2, BBStr * arg3, BBStr * arg4, BBStr * arg5, BBStr * arg6) {
    (void)fmt;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    BBStr * _ret = NULL;
    BBStr * result = NULL;
    (void)result;
    __bbStrStore(&result, _freplace(__bbStrLoad(&fmt), __bbStrConst("%1"), __bbStrLoad(&arg1)));
    __bbStrStore(&result, _freplace(__bbStrLoad(&result), __bbStrConst("%2"), __bbStrLoad(&arg2)));
    __bbStrStore(&result, _freplace(__bbStrLoad(&result), __bbStrConst("%3"), __bbStrLoad(&arg3)));
    __bbStrStore(&result, _freplace(__bbStrLoad(&result), __bbStrConst("%4"), __bbStrLoad(&arg4)));
    __bbStrStore(&result, _freplace(__bbStrLoad(&result), __bbStrConst("%5"), __bbStrLoad(&arg5)));
    __bbStrStore(&result, _freplace(__bbStrLoad(&result), __bbStrConst("%6"), __bbStrLoad(&arg6)));
    _ret = __bbStrLoad(&result);
    goto L_leave;
L_leave:;
    __bbStrRelease(fmt);
    __bbStrRelease(arg1);
    __bbStrRelease(arg2);
    __bbStrRelease(arg3);
    __bbStrRelease(arg4);
    __bbStrRelease(arg5);
    __bbStrRelease(arg6);
    __bbStrRelease(result);
    return _ret;
}
