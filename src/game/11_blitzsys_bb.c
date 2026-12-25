/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 11_blitzsys_bb (functions 175..244) */
#include "vog_funcs.h"

/* _fdllblitzsysinitialise @ 0x0195c0 (144 B) */
int32_t _fdllblitzsysinitialise(void) {
    return _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("InitialiseDLL"), 0, 0);
}

/* _fdllwriteprivateprofilestring @ 0x019650 (928 B) */
int32_t _fdllwriteprivateprofilestring(BBStr * filename, BBStr * section, BBStr * key, BBStr * value) {
    (void)filename;
    (void)section;
    (void)key;
    (void)value;
    int32_t _ret = 0;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    int32_t offset = 0;
    (void)offset;
    bank_size = (((_flen(__bbStrLoad(&filename)) + _flen(__bbStrLoad(&section))) + _flen(__bbStrLoad(&key))) + _flen(__bbStrLoad(&value))) + 4;
    in_bank = _fcreatebank(bank_size);
    (void)_fpokestring(in_bank, __bbStrLoad(&filename), 0);
    offset = _flen(__bbStrLoad(&filename)) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&section), offset);
    offset = (_flen(__bbStrLoad(&section)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&key), offset);
    offset = (_flen(__bbStrLoad(&key)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&value), offset);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("WPPSWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    _ret = result;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(section);
    __bbStrRelease(key);
    __bbStrRelease(value);
    return _ret;
}

/* _fdllgetprivateprofilestring @ 0x0199f0 (1168 B) */
BBStr * _fdllgetprivateprofilestring(BBStr * filename, BBStr * section, BBStr * key, BBStr * default_value, int32_t buffer_size) {
    (void)filename;
    (void)section;
    (void)key;
    (void)default_value;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    int32_t offset = 0;
    (void)offset;
    BBStr * value_str = NULL;
    (void)value_str;
    bank_size = (((_flen(__bbStrLoad(&filename)) + _flen(__bbStrLoad(&section))) + _flen(__bbStrLoad(&key))) + _flen(__bbStrLoad(&default_value))) + 4;
    in_bank = _fcreatebank(bank_size);
    out_bank = _fcreatebank(buffer_size);
    (void)_fpokestring(in_bank, __bbStrLoad(&filename), 0);
    offset = _flen(__bbStrLoad(&filename)) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&section), offset);
    offset = (_flen(__bbStrLoad(&section)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&key), offset);
    offset = (_flen(__bbStrLoad(&key)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&default_value), offset);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GPPSWrapper"), in_bank, out_bank);
    if (result != 0) {
        __bbStrStore(&value_str, _fpeekstring(out_bank, 0));
    } else {
        __bbStrStore(&value_str, __bbStrLoad(&default_value));
    }
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&value_str);
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(section);
    __bbStrRelease(key);
    __bbStrRelease(default_value);
    __bbStrRelease(value_str);
    return _ret;
}

/* _fdllmessagebox @ 0x019e80 (608 B) */
int32_t _fdllmessagebox(BBStr * title, BBStr * message, int32_t flags) {
    (void)title;
    (void)message;
    (void)flags;
    int32_t _ret = 0;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    int32_t offset = 0;
    (void)offset;
    bank_size = (_flen(__bbStrLoad(&title)) + _flen(__bbStrLoad(&message))) + 6;
    in_bank = _fcreatebank(bank_size);
    (void)_fpokestring(in_bank, __bbStrLoad(&title), 0);
    offset = _flen(__bbStrLoad(&title)) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&message), offset);
    offset = (_flen(__bbStrLoad(&message)) + offset) + 1;
    _fpokeint(in_bank, offset, flags);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("MsgBoxWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    _ret = result;
    goto L_leave;
L_leave:;
    __bbStrRelease(title);
    __bbStrRelease(message);
    return _ret;
}

/* _fdllmessagebeep @ 0x01a0e0 (256 B) */
int32_t _fdllmessagebeep(int32_t beep_type) {
    (void)beep_type;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    int32_t unused_offset = 0;
    (void)unused_offset;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, beep_type);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("MsgBeepWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllfindwindow @ 0x01a1e0 (352 B) */
int32_t _fdllfindwindow(BBStr * window_title) {
    (void)window_title;
    int32_t _ret = 0;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t hwnd = 0;
    (void)hwnd;
    int32_t unused_offset = 0;
    (void)unused_offset;
    bank_size = _flen(__bbStrLoad(&window_title)) + 1;
    in_bank = _fcreatebank(bank_size);
    (void)_fpokestring(in_bank, __bbStrLoad(&window_title), 0);
    hwnd = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("FindWindowWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    _ret = hwnd;
    goto L_leave;
L_leave:;
    __bbStrRelease(window_title);
    return _ret;
}

/* _fdllpositionwindow @ 0x01a340 (304 B) */
int32_t _fdllpositionwindow(int32_t hwnd, int32_t x, int32_t y) {
    (void)hwnd;
    (void)x;
    (void)y;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    int32_t unused_offset = 0;
    (void)unused_offset;
    in_bank = _fcreatebank(12);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, x);
    _fpokeint(in_bank, 8, y);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("PositionWindowWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllsetwindowpos @ 0x01a470 (400 B) */
int32_t _fdllsetwindowpos(int32_t hwnd, int32_t insert_after, int32_t x, int32_t y, int32_t width, int32_t height, int32_t flags) {
    (void)hwnd;
    (void)insert_after;
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)flags;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(28);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, insert_after);
    _fpokeint(in_bank, 8, x);
    _fpokeint(in_bank, 12, y);
    _fpokeint(in_bank, 16, width);
    _fpokeint(in_bank, 20, height);
    _fpokeint(in_bank, 24, flags);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("SetWindowPosWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetwindowx @ 0x01a600 (240 B) */
int32_t _fdllgetwindowx(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetWindowXWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetwindowy @ 0x01a6f0 (240 B) */
int32_t _fdllgetwindowy(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetWindowYWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetwindowwidth @ 0x01a7e0 (240 B) */
int32_t _fdllgetwindowwidth(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetWindowWidthWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetwindowheight @ 0x01a8d0 (240 B) */
int32_t _fdllgetwindowheight(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetWindowHeightWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllshowwindow @ 0x01a9c0 (272 B) */
int32_t _fdllshowwindow(int32_t hwnd, int32_t cmd_show) {
    (void)hwnd;
    (void)cmd_show;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(8);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, cmd_show);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("ShowWindowWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetopenfilename @ 0x01aad0 (944 B) */
BBStr * _fdllgetopenfilename(BBStr * title, BBStr * initial_dir, BBStr * filter, int32_t flags, int32_t buffer_size) {
    (void)title;
    (void)initial_dir;
    (void)filter;
    (void)flags;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    BBStr * filename = NULL;
    (void)filename;
    int32_t offset = 0;
    (void)offset;
    bank_size = (((_flen(__bbStrLoad(&title)) + _flen(__bbStrLoad(&initial_dir))) + _flen(__bbStrLoad(&filter))) + 4) + 4;
    in_bank = _fcreatebank(bank_size);
    out_bank = _fcreatebank(buffer_size);
    _fpokeint(in_bank, 0, flags);
    (void)_fpokestring(in_bank, __bbStrLoad(&initial_dir), 4);
    offset = (_flen(__bbStrLoad(&initial_dir)) + 1) + 4;
    (void)_fpokestring(in_bank, __bbStrLoad(&title), offset);
    offset = (_flen(__bbStrLoad(&title)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&filter), offset);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetOpenFileNameWrapper"), in_bank, out_bank);
    if (result == 1) {
        __bbStrStore(&filename, _fpeekstring(out_bank, 0));
    }
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&filename);
    goto L_leave;
L_leave:;
    __bbStrRelease(title);
    __bbStrRelease(initial_dir);
    __bbStrRelease(filter);
    __bbStrRelease(filename);
    return _ret;
}

/* _fdllgetsavefilename @ 0x01ae80 (944 B) */
BBStr * _fdllgetsavefilename(BBStr * title, BBStr * initial_dir, BBStr * filter, int32_t flags, int32_t buffer_size) {
    (void)title;
    (void)initial_dir;
    (void)filter;
    (void)flags;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    BBStr * filename = NULL;
    (void)filename;
    int32_t offset = 0;
    (void)offset;
    bank_size = (((_flen(__bbStrLoad(&title)) + _flen(__bbStrLoad(&initial_dir))) + _flen(__bbStrLoad(&filter))) + 4) + 4;
    in_bank = _fcreatebank(bank_size);
    out_bank = _fcreatebank(buffer_size);
    _fpokeint(in_bank, 0, flags);
    (void)_fpokestring(in_bank, __bbStrLoad(&initial_dir), 4);
    offset = (_flen(__bbStrLoad(&initial_dir)) + 1) + 4;
    (void)_fpokestring(in_bank, __bbStrLoad(&title), offset);
    offset = (_flen(__bbStrLoad(&title)) + offset) + 1;
    (void)_fpokestring(in_bank, __bbStrLoad(&filter), offset);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetSaveFileNameWrapper"), in_bank, out_bank);
    if (result == 1) {
        __bbStrStore(&filename, _fpeekstring(out_bank, 0));
    }
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&filename);
    goto L_leave;
L_leave:;
    __bbStrRelease(title);
    __bbStrRelease(initial_dir);
    __bbStrRelease(filter);
    __bbStrRelease(filename);
    return _ret;
}

/* _fdllgetspecialfolder @ 0x01b230 (400 B) */
BBStr * _fdllgetspecialfolder(int32_t folder_id, int32_t buffer_size) {
    (void)folder_id;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    BBStr * folder_path = NULL;
    (void)folder_path;
    in_bank = _fcreatebank(4);
    out_bank = _fcreatebank(buffer_size);
    _fpokeint(in_bank, 0, folder_id);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetSpecialFolderWrapper"), in_bank, out_bank);
    __bbStrStore(&folder_path, _fpeekstring(out_bank, 0));
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&folder_path);
    goto L_leave;
L_leave:;
    __bbStrRelease(folder_path);
    return _ret;
}

/* _fdllpostmessage @ 0x01b3c0 (320 B) */
int32_t _fdllpostmessage(int32_t hwnd, int32_t message, int32_t wparam, int32_t lparam) {
    (void)hwnd;
    (void)message;
    (void)wparam;
    (void)lparam;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, message);
    _fpokeint(in_bank, 8, wparam);
    _fpokeint(in_bank, 12, lparam);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("PostMessageWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllchoosecolor @ 0x01b500 (304 B) */
int32_t _fdllchoosecolor(int32_t color_bank, int32_t flags) {
    (void)color_bank;
    (void)flags;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    int32_t selected_color = 0;
    (void)selected_color;
    out_bank = _fcreatebank(4);
    _fpokeint(color_bank, 68, flags);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("ChooseColorWrapper"), color_bank, out_bank);
    if (result != 0) {
        selected_color = _fpeekint(out_bank, 0);
    }
    _vbchoosecolorfailedflaga101b6 = result;
    _ffreebank(out_bank);
    return selected_color;
}

/* _fdlllastchoosecoloursucceeded @ 0x01b630 (48 B) */
int32_t _fdlllastchoosecoloursucceeded(void) {
    return _vbchoosecolorfailedflaga101b6;
}

/* _fdllsimplechoosecolor @ 0x01b660 (128 B) */
int32_t _fdllsimplechoosecolor(int32_t red, int32_t green, int32_t blue, int32_t flags) {
    (void)red;
    (void)green;
    (void)blue;
    (void)flags;
    int32_t color_bank = 0;
    (void)color_bank;
    color_bank = _fdllcreatecolorbank();
    (void)_fdllsetbankcolor(color_bank, 1, red, green, blue);
    return _fdllchoosecolor(color_bank, flags);
}

/* _fdllcreatecolorbank @ 0x01b6e0 (64 B) */
int32_t _fdllcreatecolorbank(void) {
    return _fcreatebank(72);
}

/* _fdllfreecolorbank @ 0x01b720 (64 B) */
void _fdllfreecolorbank(int32_t color_bank) {
    (void)color_bank;
    if (color_bank != 0) {
        _ffreebank(color_bank);
    }
    return;
}

/* _fdllsetbankcolor @ 0x01b760 (144 B) */
int32_t _fdllsetbankcolor(int32_t color_bank, int32_t slot_index, int32_t red, int32_t green, int32_t blue) {
    (void)color_bank;
    (void)slot_index;
    (void)red;
    (void)green;
    (void)blue;
    slot_index = slot_index - 1;
    if (slot_index < 0) {
        slot_index = 0;
    }
    if (slot_index > 16) {
        slot_index = 16;
    }
    _fpokeint(color_bank, (int32_t)((uint32_t)(slot_index) << (2)), _fdllpackcolor(red, green, blue));
    return 0;
}

/* _fdllgetbankcolor @ 0x01b7f0 (112 B) */
int32_t _fdllgetbankcolor(int32_t color_bank, int32_t slot_index) {
    (void)color_bank;
    (void)slot_index;
    slot_index = slot_index - 1;
    if (slot_index < 0) {
        slot_index = 0;
    }
    if (slot_index > 16) {
        slot_index = 16;
    }
    return _fpeekint(color_bank, (int32_t)((uint32_t)(slot_index) << (2)));
}

/* _fdllpackcolor @ 0x01b860 (112 B) */
int32_t _fdllpackcolor(int32_t red, int32_t green, int32_t blue) {
    (void)red;
    (void)green;
    (void)blue;
    int32_t red_bits = 0;
    (void)red_bits;
    int32_t green_bits = 0;
    (void)green_bits;
    int32_t blue_bits = 0;
    (void)blue_bits;
    red_bits = red & 255;
    green_bits = (int32_t)((uint32_t)((green & 255)) << (8));
    blue_bits = (int32_t)((uint32_t)((blue & 255)) << (16));
    return (blue_bits | green_bits) | red_bits;
}

/* _fdllgetcolorred @ 0x01b8d0 (48 B) */
int32_t _fdllgetcolorred(int32_t packed_color) {
    (void)packed_color;
    return packed_color & 255;
}

/* _fdllgetcolorgreen @ 0x01b900 (48 B) */
int32_t _fdllgetcolorgreen(int32_t packed_color) {
    (void)packed_color;
    return (int32_t)((uint32_t)((packed_color & 65280)) >> (8));
}

/* _fdllgetcolorblue @ 0x01b930 (48 B) */
int32_t _fdllgetcolorblue(int32_t packed_color) {
    (void)packed_color;
    return (int32_t)((uint32_t)((packed_color & 16711680)) >> (16));
}

/* _fdllsetclipboardtext @ 0x01b960 (320 B) */
int32_t _fdllsetclipboardtext(BBStr * clip_text) {
    (void)clip_text;
    int32_t _ret = 0;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank((_flen(__bbStrLoad(&clip_text)) + 1));
    (void)_fpokestring(in_bank, __bbStrLoad(&clip_text), 0);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("SetClipboardDataWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    _ret = result;
    goto L_leave;
L_leave:;
    __bbStrRelease(clip_text);
    return _ret;
}

/* _fdllgetclipboardtext @ 0x01baa0 (400 B) */
BBStr * _fdllgetclipboardtext(int32_t buffer_size) {
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t result = 0;
    (void)result;
    BBStr * clip_text = NULL;
    (void)clip_text;
    int32_t out_bank = 0;
    (void)out_bank;
    __bbStrStore(&clip_text, __bbStrConst(""));
    out_bank = _fcreatebank(buffer_size);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClipboardDataWrapper"), 0, out_bank);
    if (result != 0) {
        __bbStrStore(&clip_text, _fpeekstring(out_bank, 0));
    }
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&clip_text);
    goto L_leave;
L_leave:;
    __bbStrRelease(clip_text);
    return _ret;
}

/* _fdllemptyclipboard @ 0x01bc30 (144 B) */
int32_t _fdllemptyclipboard(void) {
    return _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("EmptyClipboardWrapper"), 0, 0);
}

/* _fdllgetclipboardtextdatasize @ 0x01bcc0 (144 B) */
int32_t _fdllgetclipboardtextdatasize(void) {
    return _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClipboardDataSizeWrapper"), 0, 0);
}

/* _fdllezgetclipboardtext @ 0x01bd50 (80 B) */
BBStr * _fdllezgetclipboardtext(void) {
    return _fdllgetclipboardtext(_fdllgetclipboardtextdatasize());
}

/* _fdllchoosefont @ 0x01bda0 (288 B) */
int32_t _fdllchoosefont(int32_t font_bank, int32_t flags, int32_t min_size, int32_t max_size) {
    (void)font_bank;
    (void)flags;
    (void)min_size;
    (void)max_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, flags);
    _fpokeint(in_bank, 4, min_size);
    _fpokeint(in_bank, 8, max_size);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("ChooseFontWrapper"), in_bank, font_bank);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetfontattribute @ 0x01bec0 (992 B) */
BBStr * _fdllgetfontattribute(int32_t font_bank, int32_t attr_id) {
    (void)font_bank;
    (void)attr_id;
    int32_t select_attr = 0;
    (void)select_attr;
    if (font_bank != 0) {
        select_attr = attr_id;
        switch (select_attr) {
        case 2:
            return __bbStrFromInt(_fpeekint(font_bank, 0));
        case 1:
            return __bbStrFromInt(_fpeekint(font_bank, 4));
        case 3:
            return __bbStrFromInt(_fpeekint(font_bank, 8));
        case 4:
            return __bbStrFromInt(_fpeekint(font_bank, 12));
        case 5:
            return __bbStrFromInt(_fpeekint(font_bank, 16));
        case 6:
            return __bbStrFromInt(_fpeekbyte(font_bank, 20));
        case 7:
            return __bbStrFromInt(_fpeekbyte(font_bank, 21));
        case 8:
            return __bbStrFromInt(_fpeekbyte(font_bank, 22));
        case 9:
            return __bbStrFromInt(_fpeekbyte(font_bank, 23));
        case 12:
            return __bbStrFromInt(_fpeekbyte(font_bank, 26));
        case 13:
            return __bbStrFromInt(_fpeekbyte(font_bank, 27));
        case 14:
            return __bbStrFromInt(_fpeekint(font_bank, 61));
        case 15:
            return _fpeekstring(font_bank, 28);
        default:
            return __bbStrConst("0");
        }
    }
    return __bbStrConst("");
}

/* _fdllsetfontattribute @ 0x01c2a0 (1280 B) */
void _fdllsetfontattribute(int32_t font_bank, int32_t attr_id, BBStr * attr_value) {
    (void)font_bank;
    (void)attr_id;
    (void)attr_value;
    int32_t select_attr = 0;
    (void)select_attr;
    if (font_bank != 0) {
        select_attr = attr_id;
        switch (select_attr) {
        case 2:
            _fpokeint(font_bank, 0, bb_f2i((__bbStrToFloat(__bbStrLoad(&attr_value)) * 1.3333334f)));
            break;
        case 1:
            _fpokeint(font_bank, 4, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 3:
            _fpokeint(font_bank, 8, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 4:
            _fpokeint(font_bank, 12, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 5:
            _fpokeint(font_bank, 16, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 6:
            _fpokebyte(font_bank, 20, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 7:
            _fpokebyte(font_bank, 21, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 8:
            _fpokebyte(font_bank, 22, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 9:
            _fpokebyte(font_bank, 23, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 12:
            _fpokebyte(font_bank, 26, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 13:
            _fpokebyte(font_bank, 27, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 14:
            _fpokeint(font_bank, 61, __bbStrToInt(__bbStrLoad(&attr_value)));
            break;
        case 15:
            (void)_fpokestring(font_bank, _fleft(__bbStrLoad(&attr_value), 32), 28);
            break;
        }
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(attr_value);
}

/* _fdllcreatefontbank @ 0x01c7a0 (64 B) */
int32_t _fdllcreatefontbank(void) {
    return _fcreatebank(65);
}

/* _fdllfreefontbank @ 0x01c7e0 (80 B) */
int32_t _fdllfreefontbank(int32_t font_bank) {
    (void)font_bank;
    if (font_bank != 0) {
        _ffreebank(font_bank);
    }
    return 1;
}

/* _fdllsetwindowzorder @ 0x01c830 (224 B) */
int32_t _fdllsetwindowzorder(int32_t hwnd, int32_t z_order) {
    (void)hwnd;
    (void)z_order;
    int32_t win_x = 0;
    (void)win_x;
    int32_t win_y = 0;
    (void)win_y;
    int32_t win_width = 0;
    (void)win_width;
    int32_t win_height = 0;
    (void)win_height;
    win_x = _fdllgetwindowx(hwnd);
    win_y = _fdllgetwindowy(hwnd);
    win_width = _fdllgetwindowwidth(hwnd);
    win_height = _fdllgetwindowheight(hwnd);
    return _fdllsetwindowpos(hwnd, z_order, win_x, win_y, win_width, win_height, 0);
}

/* _fdllcrc32bank @ 0x01c910 (144 B) */
int32_t _fdllcrc32bank(int32_t bank) {
    (void)bank;
    return _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CRCBuffer"), bank, 0);
}

/* _fdllcrc32file @ 0x01c9a0 (320 B) */
int32_t _fdllcrc32file(BBStr * filename) {
    (void)filename;
    int32_t _ret = 0;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank((_flen(__bbStrLoad(&filename)) + 1));
    (void)_fpokestring(in_bank, __bbStrLoad(&filename), 0);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CRCFile"), in_bank, 0);
    _ffreebank(in_bank);
    _ret = result;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    return _ret;
}

/* _fdllgetvolumeinfo @ 0x01cae0 (560 B) */
BBStr * _fdllgetvolumeinfo(BBStr * root_path, int32_t info_mode, int32_t buffer_size) {
    (void)root_path;
    (void)info_mode;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    BBStr * info_str = NULL;
    (void)info_str;
    int32_t select_mode = 0;
    (void)select_mode;
    in_bank = _fcreatebank(buffer_size);
    out_bank = _fcreatebank(buffer_size);
    _fpokeint(in_bank, 0, info_mode);
    (void)_fpokestring(in_bank, __bbStrLoad(&root_path), 4);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetDriveInfoWrapper"), in_bank, out_bank);
    __bbStrStore(&info_str, _fpeekstring(out_bank, 0));
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    select_mode = info_mode;
    switch (select_mode) {
    case 0:
    case 1:
        _ret = __bbStrLoad(&info_str);
        goto L_leave;
    default:
        _ret = __bbStrFromInt(result);
        goto L_leave;
    }
L_leave:;
    __bbStrRelease(root_path);
    __bbStrRelease(info_str);
    return _ret;
}

/* _fdllbrowseforfolder @ 0x01cd10 (592 B) */
BBStr * _fdllbrowseforfolder(BBStr * title, int32_t flags, int32_t buffer_size) {
    (void)title;
    (void)flags;
    (void)buffer_size;
    BBStr * _ret = NULL;
    int32_t bank_size = 0;
    (void)bank_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t out_bank = 0;
    (void)out_bank;
    int32_t result = 0;
    (void)result;
    BBStr * folder_path = NULL;
    (void)folder_path;
    __bbStrStore(&folder_path, __bbStrConst(""));
    bank_size = _flen(__bbStrLoad(&title)) + 5;
    in_bank = _fcreatebank(bank_size);
    out_bank = _fcreatebank(buffer_size);
    _fpokeint(in_bank, 0, flags);
    (void)_fpokestring(in_bank, __bbStrLoad(&title), 4);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("BrowseForFolderWrapper"), in_bank, out_bank);
    if (result != 0) {
        __bbStrStore(&folder_path, _fpeekstring(out_bank, 0));
    }
    _ffreebank(in_bank);
    _ffreebank(out_bank);
    _ret = __bbStrLoad(&folder_path);
    goto L_leave;
L_leave:;
    __bbStrRelease(title);
    __bbStrRelease(folder_path);
    return _ret;
}

/* _fdlldesktopdevicecaps @ 0x01cf60 (240 B) */
int32_t _fdlldesktopdevicecaps(int32_t cap_index) {
    (void)cap_index;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, cap_index);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("DesktopDeviceCaps"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdlldesktopwidth @ 0x01d050 (64 B) */
int32_t _fdlldesktopwidth(void) {
    return _fdlldesktopdevicecaps(8);
}

/* _fdlldesktopheight @ 0x01d090 (64 B) */
int32_t _fdlldesktopheight(void) {
    return _fdlldesktopdevicecaps(10);
}

/* _fdlldesktopdepth @ 0x01d0d0 (64 B) */
int32_t _fdlldesktopdepth(void) {
    return _fdlldesktopdevicecaps(12);
}

/* _fdllfindblitzruntimehwnd @ 0x01d110 (784 B) */
int32_t _fdllfindblitzruntimehwnd(BBStr * app_title, BBStr * close_prompt) {
    (void)app_title;
    (void)close_prompt;
    int32_t _ret = 0;
    int32_t hwnd = 0;
    (void)hwnd;
    BBStr * temp_title = NULL;
    (void)temp_title;
    BBStr * rand_suffix = NULL;
    (void)rand_suffix;
    int32_t i = 0;
    (void)i;
    __bbStrStore(&rand_suffix, __bbStrConst(" "));
    _fseedrnd(_fmillisecs());
    for (i = 0; i <= 50; i = i + 1) {
        __bbStrStore(&rand_suffix, __bbStrConcat(__bbStrLoad(&rand_suffix), _fchr(bb_f2i(_frnd(65.0f, 90.0f)))));
    }
    __bbStrStore(&temp_title, __bbStrConcat(__bbStrLoad(&app_title), __bbStrLoad(&rand_suffix)));
    _fapptitle(__bbStrLoad(&temp_title), __bbStrConst(""));
    hwnd = _fdllfindwindow(__bbStrLoad(&temp_title));
    _fseedrnd(0);
    if (hwnd == 0) {
        _fruntimeerror(__bbStrConst("Blitz window could not be found! Program Terminating!"));
    }
    _fapptitle(__bbStrLoad(&app_title), __bbStrLoad(&close_prompt));
    _ret = hwnd;
    goto L_leave;
L_leave:;
    __bbStrRelease(app_title);
    __bbStrRelease(close_prompt);
    __bbStrRelease(temp_title);
    __bbStrRelease(rand_suffix);
    return _ret;
}

/* _fdllgetwindowthreadprocessid @ 0x01d420 (240 B) */
int32_t _fdllgetwindowthreadprocessid(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetWindowThreadProcessIdWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllsendmessage @ 0x01d510 (320 B) */
int32_t _fdllsendmessage(int32_t hwnd, int32_t message, int32_t wparam, int32_t lparam) {
    (void)hwnd;
    (void)message;
    (void)wparam;
    (void)lparam;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, message);
    _fpokeint(in_bank, 8, wparam);
    _fpokeint(in_bank, 12, lparam);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("SendMessageWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllreleasecapture @ 0x01d650 (144 B) */
int32_t _fdllreleasecapture(void) {
    return _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("ReleaseCaptureWrapper"), 0, 0);
}

/* _fdllsystemmovewindow @ 0x01d6e0 (128 B) */
int32_t _fdllsystemmovewindow(int32_t hwnd) {
    (void)hwnd;
    int32_t result = 0;
    (void)result;
    (void)_fdllreleasecapture();
    result = _fdllsendmessage(hwnd, 161, 2, 0);
    if (result == 0) {
        return 0;
    }
    return 1;
}

/* _fdllcombinergn @ 0x01d760 (320 B) */
int32_t _fdllcombinergn(int32_t dest_rgn, int32_t src_rgn1, int32_t src_rgn2, int32_t combine_mode) {
    (void)dest_rgn;
    (void)src_rgn1;
    (void)src_rgn2;
    (void)combine_mode;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, dest_rgn);
    _fpokeint(in_bank, 4, src_rgn1);
    _fpokeint(in_bank, 8, src_rgn2);
    _fpokeint(in_bank, 12, combine_mode);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CombineRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllcreateellipticrgn @ 0x01d8a0 (320 B) */
int32_t _fdllcreateellipticrgn(int32_t left_x, int32_t top_y, int32_t right_x, int32_t bottom_y) {
    (void)left_x;
    (void)top_y;
    (void)right_x;
    (void)bottom_y;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, left_x);
    _fpokeint(in_bank, 4, top_y);
    _fpokeint(in_bank, 8, right_x);
    _fpokeint(in_bank, 12, bottom_y);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CreateEllipticRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllcreaterectrgn @ 0x01d9e0 (320 B) */
int32_t _fdllcreaterectrgn(int32_t left_x, int32_t top_y, int32_t right_x, int32_t bottom_y) {
    (void)left_x;
    (void)top_y;
    (void)right_x;
    (void)bottom_y;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(16);
    _fpokeint(in_bank, 0, left_x);
    _fpokeint(in_bank, 4, top_y);
    _fpokeint(in_bank, 8, right_x);
    _fpokeint(in_bank, 12, bottom_y);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CreateRectRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllcreateroundrectrgn @ 0x01db20 (384 B) */
int32_t _fdllcreateroundrectrgn(int32_t left_x, int32_t top_y, int32_t right_x, int32_t bottom_y, int32_t ellipse_width, int32_t ellipse_height) {
    (void)left_x;
    (void)top_y;
    (void)right_x;
    (void)bottom_y;
    (void)ellipse_width;
    (void)ellipse_height;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(24);
    _fpokeint(in_bank, 0, left_x);
    _fpokeint(in_bank, 4, top_y);
    _fpokeint(in_bank, 8, right_x);
    _fpokeint(in_bank, 12, bottom_y);
    _fpokeint(in_bank, 16, ellipse_width);
    _fpokeint(in_bank, 20, ellipse_height);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CreateRoundRectRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllequalrgn @ 0x01dca0 (272 B) */
int32_t _fdllequalrgn(int32_t rgn1, int32_t rgn2) {
    (void)rgn1;
    (void)rgn2;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(8);
    _fpokeint(in_bank, 0, rgn1);
    _fpokeint(in_bank, 4, rgn2);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("EqualRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllcreatepolygonrgn @ 0x01ddb0 (304 B) */
int32_t _fdllcreatepolygonrgn(int32_t vertex_bank, int32_t fill_mode) {
    (void)vertex_bank;
    (void)fill_mode;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    int32_t vertex_count = 0;
    (void)vertex_count;
    vertex_count = (_fbanksize(vertex_bank) >> 1) >> 2;
    in_bank = _fcreatebank(8);
    _fpokeint(in_bank, 0, vertex_count);
    _fpokeint(in_bank, 4, fill_mode);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("CreatePolygonRgnWrapper"), in_bank, vertex_bank);
    _ffreebank(in_bank);
    return result;
}

/* _fdllcreatepolygonvertexarray @ 0x01dee0 (64 B) */
int32_t _fdllcreatepolygonvertexarray(int32_t vertex_count) {
    (void)vertex_count;
    return _fcreatebank((int32_t)((uint32_t)((int32_t)((uint32_t)(vertex_count) << (2))) << (1)));
}

/* _fdllsetpolygonvertexpoint @ 0x01df20 (128 B) */
void _fdllsetpolygonvertexpoint(int32_t vertex_bank, int32_t vertex_index, int32_t x, int32_t y) {
    (void)vertex_bank;
    (void)vertex_index;
    (void)x;
    (void)y;
    int32_t offset = 0;
    (void)offset;
    offset = (int32_t)((uint32_t)((int32_t)((uint32_t)(vertex_index) << (2))) << (1));
    _fpokeint(vertex_bank, offset, x);
    _fpokeint(vertex_bank, (offset + 4), y);
    return;
}

/* _fdllfreepolygonvertexarray @ 0x01dfa0 (48 B) */
void _fdllfreepolygonvertexarray(int32_t vertex_bank) {
    (void)vertex_bank;
    _ffreebank(vertex_bank);
    return;
}

/* _fdllsetwindowrgn @ 0x01dfd0 (304 B) */
int32_t _fdllsetwindowrgn(int32_t hwnd, int32_t rgn, int32_t redraw) {
    (void)hwnd;
    (void)rgn;
    (void)redraw;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(12);
    _fpokeint(in_bank, 0, hwnd);
    _fpokeint(in_bank, 4, rgn);
    _fpokeint(in_bank, 8, redraw);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("SetWindowRgnWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdlldeleteobject @ 0x01e100 (240 B) */
int32_t _fdlldeleteobject(int32_t gdi_object) {
    (void)gdi_object;
    int32_t unused_size = 0;
    (void)unused_size;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, gdi_object);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("DeleteObjectWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetclientareax @ 0x01e1f0 (240 B) */
int32_t _fdllgetclientareax(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClientAreaXWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetclientareay @ 0x01e2e0 (240 B) */
int32_t _fdllgetclientareay(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClientAreaYWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetclientareawidth @ 0x01e3d0 (240 B) */
int32_t _fdllgetclientareawidth(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClientAreaWidthWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fdllgetclientareaheight @ 0x01e4c0 (240 B) */
int32_t _fdllgetclientareaheight(int32_t hwnd) {
    (void)hwnd;
    int32_t in_bank = 0;
    (void)in_bank;
    int32_t result = 0;
    (void)result;
    in_bank = _fcreatebank(4);
    _fpokeint(in_bank, 0, hwnd);
    result = _fcalldll(__bbStrLoad(&_vsblitzsysdllnamea101b6), __bbStrConst("GetClientAreaHeightWrapper"), in_bank, 0);
    _ffreebank(in_bank);
    return result;
}

/* _fpokestring @ 0x01e5b0 (288 B) */
int32_t _fpokestring(int32_t bank, BBStr * str_val, int32_t offset) {
    (void)bank;
    (void)str_val;
    (void)offset;
    int32_t _ret = 0;
    int32_t i = 0;
    (void)i;
    for (i = 1; i <= _flen(__bbStrLoad(&str_val)); i = i + 1) {
        _fpokebyte(bank, offset, _fasc(_fmid(__bbStrLoad(&str_val), i, 1)));
        offset = offset + 1;
    }
    _fpokebyte(bank, offset, 0);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(str_val);
    return _ret;
}

/* _fpeekstring @ 0x01e6d0 (400 B) */
BBStr * _fpeekstring(int32_t bank, int32_t offset) {
    (void)bank;
    (void)offset;
    BBStr * _ret = NULL;
    BBStr * out_str = NULL;
    (void)out_str;
    int32_t byte_val = 0;
    (void)byte_val;
    int32_t i = 0;
    (void)i;
    __bbStrStore(&out_str, __bbStrConst(""));
    for (i = 0; i <= _fbanksize(bank); i = i + 1) {
        byte_val = _fpeekbyte(bank, offset);
        if (byte_val != 0) {
            __bbStrStore(&out_str, __bbStrConcat(__bbStrLoad(&out_str), _fchr(byte_val)));
        } else {
            break;
        }
        offset = offset + 1;
    }
    _ret = __bbStrLoad(&out_str);
    goto L_leave;
L_leave:;
    __bbStrRelease(out_str);
    return _ret;
}

/* _foutbank @ 0x01e860 (192 B) */
void _foutbank(BBStr * filename, int32_t bank) {
    (void)filename;
    (void)bank;
    int32_t file_handle = 0;
    (void)file_handle;
    file_handle = _fwritefile(__bbStrLoad(&filename));
    (void)_fwritebytes(bank, file_handle, 0, _fbanksize(bank));
    _fclosefile(file_handle);
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
}
