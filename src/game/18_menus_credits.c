/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 18_menus_credits (functions 582..600) */
#include "vog_funcs.h"

/* _fscrolltext_initialize @ 0x057390 (576 B) */
int32_t _fscrolltext_initialize(float step_delay_sec, int32_t loop_scroll, int32_t text_x) {
    (void)step_delay_sec;
    (void)loop_scroll;
    (void)text_x;
    int32_t _ret = 0;
    BBStr * line_text = NULL;
    (void)line_text;
    int32_t line_index = 0;
    (void)line_index;
    __bbObjStore(&_vg_scrolltimer, (BBObj *)((struct _ttscrollsets *)__bbObjNew(&_ttscrollsets_type)));
    __bbRestore(BB_DATA_SCROLLTEXT_INITIALIZE);
    while (1) {
        __bbStrStore(&line_text, __bbReadStr());
        if (__bbStrCompare(_flower(__bbStrLoad(&line_text)), __bbStrConst("#end#")) == 0) {
            (_vg_scrolltimer)->loop_scroll = loop_scroll;
            (_vg_scrolltimer)->text_x = text_x;
            (_vg_scrolltimer)->step_delay_sec = step_delay_sec;
            (_vg_scrolltimer)->last_tick_ms = _fmillisecs();
            _ret = 1;
            goto L_leave;
        }
        __bbObjStore(&_vg_scrolltext, (BBObj *)((struct _ttscrolltext *)__bbObjNew(&_ttscrolltext_type)));
        __bbStrStore(&(_vg_scrolltext)->line_text, __bbStrLoad(&line_text));
        (_vg_scrolltext)->y = (_fgraphicsheight() + (_ffontheight() * line_index)) + 1;
        line_index = line_index + 1;
    }
L_leave:;
    __bbStrRelease(line_text);
    return _ret;
}

/* _fscrolltext_update @ 0x0575d0 (816 B) */
int32_t _fscrolltext_update(void) {
    int32_t line_index = 0;
    (void)line_index;
    if ((((_vg_scrolltimer)->step_delay_sec * 1000.0f) + (float)((_vg_scrolltimer)->last_tick_ms)) < (float)(_fmillisecs())) {
        (_vg_scrolltimer)->last_tick_ms = _fmillisecs();
        for (int32_t _each_1 = __bbObjEachFirst(&_vg_scrolltext, &_ttscrolltext_type); _each_1; _each_1 = __bbObjEachNext(&_vg_scrolltext)) {
            (_vg_scrolltext)->y = (_vg_scrolltext)->y - 1;
        }
        __bbObjStore(&_vg_scrolltext, (BBObj *)((struct _ttscrolltext *)__bbObjLast(&_ttscrolltext_type)));
        if ((_vg_scrolltimer)->loop_scroll != 0) {
            if (((float)(_ffontheight()) * 0.1f) > (float)((_vg_scrolltext)->y)) {
                line_index = 0;
                for (int32_t _each_2 = __bbObjEachFirst(&_vg_scrolltext, &_ttscrolltext_type); _each_2; _each_2 = __bbObjEachNext(&_vg_scrolltext)) {
                    (_vg_scrolltext)->y = (_fgraphicsheight() + (_ffontheight() * line_index)) + 1;
                    line_index = line_index + 1;
                }
            }
        } else if ((_vg_scrolltext)->y == (-1)) {
            return 1;
        }
    }
    for (int32_t _each_3 = __bbObjEachFirst(&_vg_scrolltext, &_ttscrolltext_type); _each_3; _each_3 = __bbObjEachNext(&_vg_scrolltext)) {
        _fcolor(252, 168, 76);
        _ftext((_vg_scrolltimer)->text_x, (_vg_scrolltext)->y, __bbStrLoad(&(_vg_scrolltext)->line_text), (_vg_scrolltimer)->text_x, 0);
    }
    return 0;
}

/* _fscrolltext_finalize @ 0x057900 (112 B) */
int32_t _fscrolltext_finalize(void) {
    for (int32_t _each_1 = __bbObjEachFirst(&_vg_scrolltext, &_ttscrolltext_type); _each_1; _each_1 = __bbObjEachNext(&_vg_scrolltext)) {
        __bbObjDelete((BBObj *)(_vg_scrolltext));
    }
    return 0;
}

/* _fmenu_initialize @ 0x057970 (240 B) */
int32_t _fmenu_initialize(void) {
    int32_t mode_exists = 0;
    (void)mode_exists;
    mode_exists = _fgfxmodeexists(800, 600, 16);
    if (mode_exists == 0) {
        return 0;
    }
    (void)_fsavegame_initialize(__bbStrConcat(_fcurrentdir(), __bbStrConst("savegame")), __bbStrConst("vog.sav"));
    _fchargecreditsimage();
    return 1;
}

/* _fmenu_fontsetup @ 0x057a60 (880 B) */
int32_t _fmenu_fontsetup(void) {
    int32_t _ret = 0;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    int32_t unused_font_name = 0;
    (void)unused_font_name;
    BBStr * prev_dir = NULL;
    (void)prev_dir;
    int32_t unused_font_dir = 0;
    (void)unused_font_dir;
    BBStr * t_12;
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
    if (__bbStrCompare(__bbStrFromInt(unused_font_name), __bbStrConst("")) != 0) {
        __bbStrStore(&prev_dir, _fcurrentdir());
        _fchangedir(__bbStrConst("gfx"));
        if ((menu_info)->font_handle != 0) {
            _ffreefont((menu_info)->font_handle);
        }
        (menu_info)->font_handle = _floadfont(__bbStrLoad(&(menu_info)->font_name), (menu_info)->font_height, (menu_info)->font_bold, (menu_info)->font_italic, (menu_info)->font_underline);
        _fchangedir(__bbStrLoad(&prev_dir));
        if ((menu_info)->font_handle == 0) {
            t_12 = __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(_fmsg(__bbStrConst("fontnotfound")), __bbStrConst("")), __bbStrFromInt(unused_font_dir)), __bbStrConst("\\")), __bbStrFromInt(unused_font_name));
            (void)t_12;
            (void)_fglruntimeerror(t_12);
        }
        _fsetfont((menu_info)->font_handle);
        _ret = 1;
        goto L_leave;
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(prev_dir);
    __bbObjRelease((BBObj *)menu_info);
    return _ret;
}

/* _fmenu_charge @ 0x057dd0 (7840 B) */
int32_t _fmenu_charge(BBStr * target_menu) {
    (void)target_menu;
    int32_t _ret = 0;
    int32_t menu_count = 0;
    (void)menu_count;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    BBStr * asset_dir = NULL;
    (void)asset_dir;
    BBStr * filename = NULL;
    (void)filename;
    int32_t center_pointer = 0;
    (void)center_pointer;
    BBStr * music_path = NULL;
    (void)music_path;
    int32_t menu_idx = 0;
    (void)menu_idx;
    BBStr * menu_name = NULL;
    (void)menu_name;
    struct _ttmenuroot * menu_root = NULL;
    (void)menu_root;
    int32_t image_count = 0;
    (void)image_count;
    int32_t button_count = 0;
    (void)button_count;
    int32_t checkbox_count = 0;
    (void)checkbox_count;
    int32_t progressbar_count = 0;
    (void)progressbar_count;
    int32_t itembox_count = 0;
    (void)itembox_count;
    int32_t image_idx = 0;
    (void)image_idx;
    struct _ttmenuimage * menu_image = NULL;
    (void)menu_image;
    int32_t button_idx = 0;
    (void)button_idx;
    struct _ttmenubutton * menu_button = NULL;
    (void)menu_button;
    int32_t checkbox_idx = 0;
    (void)checkbox_idx;
    struct _ttmenucheckbox * menu_checkbox = NULL;
    (void)menu_checkbox;
    int32_t progressbar_idx = 0;
    (void)progressbar_idx;
    struct _ttmenuprogressbar * menu_progressbar = NULL;
    (void)menu_progressbar;
    int32_t itembox_idx = 0;
    (void)itembox_idx;
    struct _ttmenuitembox * menu_itembox = NULL;
    (void)menu_itembox;
    __bbRestore(BB_DATA_MENU_CHARGE);
    menu_count = __bbReadInt();
    if (menu_count < 1) {
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjNew(&_ttmenuinfo_type)));
    (menu_info)->menu_count = menu_count;
    __bbStrStore(&asset_dir, __bbReadStr());
    __bbStrStore(&filename, __bbReadStr());
    if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("")) != 0) {
        (menu_info)->pointer_hit_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
        _fhidepointer();
    } else {
        _fshowpointer();
    }
    __bbStrStore(&filename, __bbReadStr());
    (menu_info)->pointer_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
    _fmaskimage((menu_info)->pointer_img, 0, 0, 0);
    center_pointer = __bbReadInt();
    if (center_pointer != 0) {
        _fmidhandle((menu_info)->pointer_img);
    }
    __bbStrStore(&(menu_info)->font_name, __bbReadStr());
    (menu_info)->font_height = __bbReadInt();
    (menu_info)->font_bold = __bbReadInt();
    (menu_info)->font_italic = __bbReadInt();
    (menu_info)->font_underline = __bbReadInt();
    if (__bbStrCompare(__bbStrLoad(&target_menu), __bbStrConst("ingame_options_menu")) == 0) {
        (menu_info)->font_height = 16;
        (menu_info)->font_bold = 0;
    }
    _fmenu_videocard_charge();
    (void)_fmenu_videomode_charge();
    (void)_fmenu_fontsetup();
    (menu_info)->text_r = __bbReadInt();
    (menu_info)->text_g = __bbReadInt();
    (menu_info)->text_b = __bbReadInt();
    _fcolor((menu_info)->text_r, (menu_info)->text_g, (menu_info)->text_b);
    __bbStrStore(&asset_dir, __bbReadStr());
    __bbStrStore(&filename, __bbReadStr());
    __bbStrStore(&music_path, __bbReadStr());
    if (__bbStrCompare(__bbStrLoad(&music_path), __bbStrConst("")) != 0) {
        __bbStrStore(&music_path, __bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&music_path)));
    }
    for (menu_idx = 1; menu_idx <= menu_count; menu_idx = menu_idx + 1) {
        if (__bbStrCompare(__bbStrLoad(&target_menu), __bbStrConst("")) != 0) {
            do {
                __bbStrStore(&menu_name, __bbReadStr());
            } while (__bbStrCompare(__bbStrLoad(&menu_name), __bbStrLoad(&target_menu)) != 0);
        } else {
            __bbStrStore(&menu_name, __bbReadStr());
        }
        __bbObjStore(&menu_root, (BBObj *)((struct _ttmenuroot *)__bbObjNew(&_ttmenuroot_type)));
        __bbStrStore(&(menu_root)->name, __bbStrLoad(&menu_name));
        (menu_root)->x = __bbReadInt();
        (menu_root)->y = __bbReadInt();
        __bbStrStore(&asset_dir, __bbReadStr());
        __bbStrStore(&filename, __bbReadStr());
        image_count = __bbReadInt();
        button_count = __bbReadInt();
        checkbox_count = __bbReadInt();
        progressbar_count = __bbReadInt();
        itembox_count = __bbReadInt();
        (menu_root)->bg_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
        if (image_count > 0) {
            for (image_idx = 1; image_idx <= image_count; image_idx = image_idx + 1) {
                __bbObjStore(&menu_image, (BBObj *)((struct _ttmenuimage *)__bbObjNew(&_ttmenuimage_type)));
                __bbStrStore(&(menu_image)->name, __bbReadStr());
                __bbStrStore(&(menu_image)->parent_menu, __bbStrLoad(&(menu_root)->name));
                (menu_image)->x = __bbReadInt();
                (menu_image)->y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_image)->img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_image)->visible = __bbReadInt();
            }
        }
        if (button_count > 0) {
            for (button_idx = 1; button_idx <= button_count; button_idx = button_idx + 1) {
                __bbObjStore(&menu_button, (BBObj *)((struct _ttmenubutton *)__bbObjNew(&_ttmenubutton_type)));
                __bbStrStore(&(menu_button)->name, __bbReadStr());
                __bbStrStore(&(menu_button)->parent_menu, __bbStrLoad(&(menu_root)->name));
                (menu_button)->x = __bbReadInt();
                (menu_button)->y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_button)->img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                if (__bbStrCompare(__bbStrLoad(&filename), __bbStrConst("=")) == 0) {
                    (menu_button)->img_on = (menu_button)->img_off;
                } else {
                    (menu_button)->img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                }
                (menu_button)->hovered = 0;
                __bbStrStore(&(menu_button)->target_menu, __bbReadStr());
                (menu_button)->visible = __bbReadInt();
                if (__bbStrCompare(_fleft(__bbStrLoad(&(menu_button)->target_menu), 1), __bbStrConst("!")) == 0) {
                    __bbStrStore(&(menu_button)->target_menu, _fright(__bbStrLoad(&(menu_button)->target_menu), (_flen(__bbStrLoad(&(menu_button)->target_menu)) - 1)));
                }
            }
        }
        if (checkbox_count > 0) {
            for (checkbox_idx = 1; checkbox_idx <= checkbox_count; checkbox_idx = checkbox_idx + 1) {
                __bbObjStore(&menu_checkbox, (BBObj *)((struct _ttmenucheckbox *)__bbObjNew(&_ttmenucheckbox_type)));
                __bbStrStore(&(menu_checkbox)->name, __bbReadStr());
                __bbStrStore(&(menu_checkbox)->parent_menu, __bbStrLoad(&(menu_root)->name));
                (menu_checkbox)->x = __bbReadInt();
                (menu_checkbox)->y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_checkbox)->img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                (menu_checkbox)->img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_checkbox)->checked = __bbReadInt();
                (menu_checkbox)->enabled = __bbReadInt();
                __bbStrStore(&(menu_checkbox)->linked_bar, __bbReadStr());
                if ((((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("voice")) == 0) | (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("music")) == 0)) | (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("effect")) == 0)) != 0) {
                    (menu_checkbox)->enabled = (_vg_sound)->available;
                    if ((menu_checkbox)->enabled == 0) {
                        (menu_checkbox)->checked = 0;
                    }
                }
            }
        }
        if (progressbar_count > 0) {
            for (progressbar_idx = 1; progressbar_idx <= progressbar_count; progressbar_idx = progressbar_idx + 1) {
                __bbObjStore(&menu_progressbar, (BBObj *)((struct _ttmenuprogressbar *)__bbObjNew(&_ttmenuprogressbar_type)));
                __bbStrStore(&(menu_progressbar)->name, __bbReadStr());
                __bbStrStore(&(menu_progressbar)->parent_menu, __bbStrLoad(&(menu_root)->name));
                (menu_progressbar)->dec_x = __bbReadInt();
                (menu_progressbar)->dec_y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_progressbar)->dec_img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                (menu_progressbar)->dec_img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_progressbar)->dec_hovered = 0;
                (menu_progressbar)->inc_x = __bbReadInt();
                (menu_progressbar)->inc_y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_progressbar)->inc_img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                (menu_progressbar)->inc_img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_progressbar)->inc_hovered = 0;
                (menu_progressbar)->min_value = __bbReadInt();
                (menu_progressbar)->max_value = __bbReadInt();
                (menu_progressbar)->value = __bbReadInt();
                (menu_progressbar)->step_size = __bbReadInt();
                (menu_progressbar)->show_value = __bbReadInt();
                (menu_progressbar)->bar_r = __bbReadInt();
                (menu_progressbar)->bar_g = __bbReadInt();
                (menu_progressbar)->bar_b = __bbReadInt();
                (menu_progressbar)->text_r = __bbReadInt();
                (menu_progressbar)->text_g = __bbReadInt();
                (menu_progressbar)->text_b = __bbReadInt();
                __bbStrStore(&(menu_progressbar)->linked_checkbox, __bbReadStr());
            }
        }
        if (itembox_count > 0) {
            for (itembox_idx = 1; itembox_idx <= itembox_count; itembox_idx = itembox_idx + 1) {
                __bbObjStore(&menu_itembox, (BBObj *)((struct _ttmenuitembox *)__bbObjNew(&_ttmenuitembox_type)));
                __bbStrStore(&(menu_itembox)->name, __bbReadStr());
                __bbStrStore(&(menu_itembox)->parent_menu, __bbStrLoad(&(menu_root)->name));
                (menu_itembox)->dec_x = __bbReadInt();
                (menu_itembox)->dec_y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_itembox)->dec_img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                (menu_itembox)->dec_img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_itembox)->dec_hovered = 0;
                (menu_itembox)->inc_x = __bbReadInt();
                (menu_itembox)->inc_y = __bbReadInt();
                __bbStrStore(&filename, __bbReadStr());
                (menu_itembox)->inc_img_off = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                __bbStrStore(&filename, __bbReadStr());
                (menu_itembox)->inc_img_on = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&asset_dir), __bbStrLoad(&filename)));
                (menu_itembox)->inc_hovered = 0;
                (menu_itembox)->text_x = __bbReadInt();
                (menu_itembox)->text_y = __bbReadInt();
                (menu_itembox)->min_index = 0;
                (menu_itembox)->max_index = 0;
                (menu_itembox)->selected_index = 0;
                if (__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("videocard")) == 0) {
                    (menu_itembox)->min_index = 1;
                    (menu_itembox)->max_index = _fcountgfxdrivers();
                    (menu_itembox)->selected_index = 1;
                    (menu_info)->current_driver = 1;
                }
                if (__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("graphics")) == 0) {
                    (menu_itembox)->min_index = 1;
                    (menu_itembox)->max_index = (menu_info)->video_mode_count;
                    (menu_itembox)->selected_index = 1;
                }
            }
        }
        if (__bbStrCompare(__bbStrLoad(&target_menu), __bbStrConst("")) != 0) {
            if (((__bbStrCompare(__bbStrLoad(&target_menu), __bbStrConst("options_menu")) == 0) | (__bbStrCompare(__bbStrLoad(&target_menu), __bbStrConst("ingame_options_menu")) == 0)) != 0) {
                (void)_fmenu_loadconfig();
            }
            if (__bbStrCompare(__bbStrLoad(&(menu_root)->name), __bbStrLoad(&target_menu)) == 0) {
                _ret = 0;
                goto L_leave;
            }
        }
    }
    (void)_fmenu_loadconfig();
    if (__bbStrCompare(__bbStrLoad(&music_path), __bbStrConst("")) != 0) {
        (void)_fstopgmusic();
        (void)_fplaygmusic(__bbStrLoad(&music_path), 1.0f);
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(target_menu);
    __bbStrRelease(asset_dir);
    __bbStrRelease(filename);
    __bbStrRelease(music_path);
    __bbStrRelease(menu_name);
    __bbObjRelease((BBObj *)menu_info);
    __bbObjRelease((BBObj *)menu_root);
    __bbObjRelease((BBObj *)menu_image);
    __bbObjRelease((BBObj *)menu_button);
    __bbObjRelease((BBObj *)menu_checkbox);
    __bbObjRelease((BBObj *)menu_progressbar);
    __bbObjRelease((BBObj *)menu_itembox);
    return _ret;
}

/* _fmenu_load_image @ 0x059c70 (288 B) */
int32_t _fmenu_load_image(BBStr * image_path) {
    (void)image_path;
    int32_t _ret = 0;
    int32_t img_handle = 0;
    (void)img_handle;
    BBStr * t_4;
    img_handle = _floadimage(__bbStrConcat(__bbStrConst(""), __bbStrLoad(&image_path)));
    if (img_handle == 0) {
        t_4 = __bbStrConcat(_fmsg(__bbStrConst("imagenotfound")), __bbStrLoad(&image_path));
        (void)t_4;
        (void)_fglruntimeerror(t_4);
    }
    _ret = img_handle;
    goto L_leave;
L_leave:;
    __bbStrRelease(image_path);
    return _ret;
}

/* _fmenu_show @ 0x059d90 (14928 B) */
BBStr * _fmenu_show(BBStr * current_menu) {
    (void)current_menu;
    BBStr * _ret = NULL;
    int32_t main_img_timer_ms = 0;
    (void)main_img_timer_ms;
    struct _ttmenuimage * menu_image = NULL;
    (void)menu_image;
    int32_t credits_scrolling = 0;
    (void)credits_scrolling;
    int32_t unused_credits_timer_ms = 0;
    (void)unused_credits_timer_ms;
    struct _ttcreditsimage * credits_image = NULL;
    (void)credits_image;
    BBStr * prev_menu = NULL;
    (void)prev_menu;
    int32_t mouse_clicked = 0;
    (void)mouse_clicked;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    struct _ttmenuroot * menu_root = NULL;
    (void)menu_root;
    int32_t credits_timer_ms = 0;
    (void)credits_timer_ms;
    struct _ttmenubutton * menu_button = NULL;
    (void)menu_button;
    BBStr * clicked_action = NULL;
    (void)clicked_action;
    struct _ttmenucheckbox * menu_checkbox = NULL;
    (void)menu_checkbox;
    struct _ttmenucheckbox * other_checkbox = NULL;
    (void)other_checkbox;
    struct _ttmenuprogressbar * menu_progressbar = NULL;
    (void)menu_progressbar;
    float bar_width = 0.0f;
    (void)bar_width;
    int32_t bar_half_width = 0;
    (void)bar_half_width;
    int32_t bar_height = 0;
    (void)bar_height;
    BBStr * progressbar_name = NULL;
    (void)progressbar_name;
    struct _ttmenuitembox * menu_itembox = NULL;
    (void)menu_itembox;
    BBStr * itembox_name = NULL;
    (void)itembox_name;
    struct _ttvideocardlist * video_card = NULL;
    (void)video_card;
    int32_t driver_changed = 0;
    (void)driver_changed;
    struct _ttvideomodelist * video_mode = NULL;
    (void)video_mode;
    BBStr * action_name = NULL;
    (void)action_name;
    BBStr * t_78;
    BBStr * t_154;
    BBStr * t_156;
    BBStr * t_159;
    BBStr * t_164;
    main_img_timer_ms = _fmillisecs();
    __bbObjStore(&menu_image, (BBObj *)((struct _ttmenuimage *)__bbObjFirst(&_ttmenuimage_type)));
    credits_scrolling = 0;
    unused_credits_timer_ms = _fmillisecs();
    __bbObjStore(&credits_image, (BBObj *)((struct _ttcreditsimage *)__bbObjFirst(&_ttcreditsimage_type)));
    if (__bbStrCompare(__bbStrLoad(&current_menu), __bbStrConst("main_menu")) == 0) {
        (void)_fstopgmusic();
        (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\intro.ogg"), 1.0f);
    }
    while (1) {
        _fcls();
        __bbStrStore(&prev_menu, __bbStrLoad(&current_menu));
        mouse_clicked = _fmousehit(1);
        __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
        for (int32_t _each_1 = __bbObjEachFirst(&menu_root, &_ttmenuroot_type); _each_1; _each_1 = __bbObjEachNext(&menu_root)) {
            if (__bbStrCompare(_flower(__bbStrLoad(&(menu_root)->name)), _flower(__bbStrLoad(&current_menu))) == 0) {
                if (_fimagewidth((menu_root)->bg_img) != _fgraphicswidth()) {
                    (menu_info)->origin_x = (_fgraphicswidth() - _fimagewidth((menu_root)->bg_img)) >> 1;
                    (menu_info)->origin_y = (_fgraphicsheight() - _fimageheight((menu_root)->bg_img)) >> 1;
                    _forigin((menu_info)->origin_x, (menu_info)->origin_y);
                }
                _fdrawblock((menu_root)->bg_img, (menu_root)->x, (menu_root)->y, 0);
                break;
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_root)->name), __bbStrConst("credits_menu")) == 0) {
            if (credits_scrolling == 0) {
                (void)_fscrolltext_initialize(0.02f, 1, 580);
                credits_scrolling = 1;
                (void)_fstopgmusic();
                (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\ingame.ogg"), 1.0f);
            }
            _fdrawblock((credits_image)->top_img, (credits_image)->top_x, (credits_image)->top_y, 0);
            _fdrawblock((credits_image)->bottom_img, (credits_image)->bottom_x, (credits_image)->bottom_y, 0);
            if (_fmillisecs() > (credits_timer_ms + 5000)) {
                credits_timer_ms = _fmillisecs();
                __bbObjStore(&credits_image, (BBObj *)((struct _ttcreditsimage *)__bbObjNext((BBObj *)(credits_image))));
                if (__bbObjCompare((BBObj *)(credits_image), NULL) == 0) {
                    __bbObjStore(&credits_image, (BBObj *)((struct _ttcreditsimage *)__bbObjFirst(&_ttcreditsimage_type)));
                }
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_root)->name), __bbStrConst("main_menu")) == 0) {
            _fdrawblock((menu_image)->img, (menu_image)->x, (menu_image)->y, 0);
            if (_fmillisecs() > (main_img_timer_ms + 3000)) {
                __bbObjStore(&menu_image, (BBObj *)((struct _ttmenuimage *)__bbObjNext((BBObj *)(menu_image))));
                if (__bbObjCompare((BBObj *)(menu_image), NULL) == 0) {
                    __bbObjStore(&menu_image, (BBObj *)((struct _ttmenuimage *)__bbObjFirst(&_ttmenuimage_type)));
                }
                main_img_timer_ms = _fmillisecs();
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_root)->name), __bbStrConst("history_menu")) == 0) {
            for (int32_t _each_2 = __bbObjEachFirst(&menu_button, &_ttmenubutton_type); _each_2; _each_2 = __bbObjEachNext(&menu_button)) {
                if (__bbStrCompare(_fleft(_flower(__bbStrLoad(&(menu_button)->name)), 5), __bbStrConst("story")) == 0) {
                    (void)_fsavegame_getmemoryslot(_vg_savegamecurrentslot);
                    if (__bbStrToInt(_fmid(__bbStrLoad(&(menu_button)->name), 8, 2)) <= (_vg_savegame)->level) {
                        (menu_button)->visible = 1;
                    } else {
                        (menu_button)->visible = 0;
                    }
                }
            }
        }
        __bbStrStore(&clicked_action, __bbStrConst(""));
        for (int32_t _each_3 = __bbObjEachFirst(&menu_button, &_ttmenubutton_type); _each_3; _each_3 = __bbObjEachNext(&menu_button)) {
            if (__bbStrCompare(__bbStrLoad(&(menu_button)->parent_menu), __bbStrLoad(&(menu_root)->name)) == 0) {
                if ((menu_button)->visible != 0) {
                    if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_button)->img_off, (menu_button)->x, (menu_button)->y, 0) != 0) {
                        (menu_button)->hovered = 1;
                        if (mouse_clicked != 0) {
                            if (__bbStrCompare(__bbStrLoad(&(menu_button)->target_menu), __bbStrConst("")) == 0) {
                                __bbStrStore(&clicked_action, __bbStrLoad(&(menu_button)->name));
                            } else {
                                __bbStrStore(&current_menu, __bbStrLoad(&(menu_button)->target_menu));
                            }
                            _fflushmouse();
                        }
                    } else {
                        (menu_button)->hovered = 0;
                    }
                    if ((menu_button)->hovered != 0) {
                        _fdrawblock((menu_button)->img_on, (menu_button)->x, (menu_button)->y, 0);
                    } else {
                        _fdrawblock((menu_button)->img_off, (menu_button)->x, (menu_button)->y, 0);
                    }
                }
            }
        }
        for (int32_t _each_4 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_4; _each_4 = __bbObjEachNext(&menu_checkbox)) {
            if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&(menu_root)->name)) == 0) {
                if ((menu_checkbox)->enabled != 0) {
                    if ((menu_checkbox)->checked != 0) {
                        if ((_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_checkbox)->img_on, (menu_checkbox)->x, (menu_checkbox)->y, 0) & mouse_clicked) != 0) {
                            if (__bbStrCompare(_fleft(__bbStrLoad(&(menu_checkbox)->name), 4), __bbStrConst("slot")) != 0) {
                                (menu_checkbox)->checked = 0;
                            }
                        }
                    } else if ((_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_checkbox)->img_off, (menu_checkbox)->x, (menu_checkbox)->y, 0) & mouse_clicked) != 0) {
                        if (__bbStrCompare(_fleft(__bbStrLoad(&(menu_checkbox)->name), 4), __bbStrConst("slot")) == 0) {
                            if ((menu_checkbox)->checked == 0) {
                                for (int32_t _each_5 = __bbObjEachFirst(&other_checkbox, &_ttmenucheckbox_type); _each_5; _each_5 = __bbObjEachNext(&other_checkbox)) {
                                    if (__bbStrCompare(_fleft(__bbStrLoad(&(other_checkbox)->name), 4), __bbStrConst("slot")) == 0) {
                                        if (__bbStrCompare(__bbStrLoad(&(other_checkbox)->name), __bbStrLoad(&(menu_checkbox)->name)) != 0) {
                                            (other_checkbox)->checked = 0;
                                        }
                                    }
                                }
                            }
                            _vg_savegamecurrentslot = __bbStrToInt(_fmid(__bbStrLoad(&(menu_checkbox)->name), 5, 2));
                        }
                        (menu_checkbox)->checked = 1;
                    }
                }
                if ((menu_checkbox)->checked != 0) {
                    _fdrawblock((menu_checkbox)->img_on, (menu_checkbox)->x, (menu_checkbox)->y, 0);
                } else {
                    _fdrawblock((menu_checkbox)->img_off, (menu_checkbox)->x, (menu_checkbox)->y, 0);
                }
                if (__bbStrCompare(_fleft(__bbStrLoad(&(menu_checkbox)->name), 4), __bbStrConst("slot")) == 0) {
                    (void)_fsavegame_getmemoryslot(__bbStrToInt(_fmid(__bbStrLoad(&(menu_checkbox)->name), 5, 2)));
                    __bbStrRelease(_fsavegame_getgametime((_vg_savegame)->game_time_ms));
                    t_78 = __bbStrConcat(_fsavegame_getgametime((_vg_savegame)->game_time_ms), __bbStrConst(", "));
                    (void)t_78;
                    _ftext(((menu_checkbox)->x + 4), ((menu_checkbox)->y + 6), __bbStrConcat(__bbStrConcat(__bbStrConcat(t_78, _fsavegame_getlevelname((_vg_savegame)->level)), __bbStrConst(", ")), __bbStrFromInt((_vg_savegame)->level)), 0, 0);
                }
            }
            if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->linked_bar), __bbStrConst("")) != 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&current_menu)) == 0)) != 0) {
                for (int32_t _each_6 = __bbObjEachFirst(&menu_progressbar, &_ttmenuprogressbar_type); _each_6; _each_6 = __bbObjEachNext(&menu_progressbar)) {
                    if (((__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&current_menu)) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->name), __bbStrLoad(&(menu_checkbox)->linked_bar)) == 0)) != 0) {
                        if ((menu_checkbox)->checked == 0) {
                            (menu_progressbar)->value = 0;
                        }
                        break;
                    }
                }
            }
        }
        for (int32_t _each_7 = __bbObjEachFirst(&menu_progressbar, &_ttmenuprogressbar_type); _each_7; _each_7 = __bbObjEachNext(&menu_progressbar)) {
            if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&(menu_root)->name)) == 0) {
                if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_progressbar)->dec_img_off, (menu_progressbar)->dec_x, (menu_progressbar)->dec_y, 0) != 0) {
                    (menu_progressbar)->dec_hovered = 1;
                } else {
                    (menu_progressbar)->dec_hovered = 0;
                }
                if ((menu_progressbar)->dec_hovered != 0) {
                    _fdrawblock((menu_progressbar)->dec_img_on, (menu_progressbar)->dec_x, (menu_progressbar)->dec_y, 0);
                    if (mouse_clicked != 0) {
                        (menu_progressbar)->value = (menu_progressbar)->value - (menu_progressbar)->step_size;
                        if ((menu_progressbar)->value <= (menu_progressbar)->min_value) {
                            (menu_progressbar)->value = (menu_progressbar)->min_value;
                            if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->linked_checkbox), __bbStrConst("")) != 0) {
                                for (int32_t _each_8 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_8; _each_8 = __bbObjEachNext(&menu_checkbox)) {
                                    if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrLoad(&(menu_progressbar)->linked_checkbox)) == 0) {
                                        (menu_checkbox)->checked = 0;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    _fdrawblock((menu_progressbar)->dec_img_off, (menu_progressbar)->dec_x, (menu_progressbar)->dec_y, 0);
                }
                if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_progressbar)->inc_img_off, (menu_progressbar)->inc_x, (menu_progressbar)->inc_y, 0) != 0) {
                    (menu_progressbar)->inc_hovered = 1;
                } else {
                    (menu_progressbar)->inc_hovered = 0;
                }
                if ((menu_progressbar)->inc_hovered != 0) {
                    _fdrawblock((menu_progressbar)->inc_img_on, (menu_progressbar)->inc_x, (menu_progressbar)->inc_y, 0);
                    if (mouse_clicked != 0) {
                        (menu_progressbar)->value = (menu_progressbar)->value + (menu_progressbar)->step_size;
                        if ((menu_progressbar)->value > (menu_progressbar)->max_value) {
                            (menu_progressbar)->value = (menu_progressbar)->max_value;
                        }
                    }
                } else {
                    _fdrawblock((menu_progressbar)->inc_img_off, (menu_progressbar)->inc_x, (menu_progressbar)->inc_y, 0);
                }
                if ((menu_progressbar)->value > 0) {
                    bar_width = (float)((((menu_progressbar)->inc_x - (menu_progressbar)->dec_x) - _fimagewidth((menu_progressbar)->dec_img_off)));
                    bar_half_width = bb_f2i((bar_width / 2.0f));
                    bar_height = _fimageheight((menu_progressbar)->dec_img_off);
                    bar_width = (bar_width / (float)((menu_progressbar)->max_value)) * (float)((menu_progressbar)->value);
                    _fcolor((menu_progressbar)->bar_r, (menu_progressbar)->bar_g, (menu_progressbar)->bar_b);
                    _frect(((menu_progressbar)->dec_x + _fimagewidth((menu_progressbar)->dec_img_off)), (menu_progressbar)->dec_y, bb_f2i(bar_width), bar_height, 1);
                    if ((menu_progressbar)->show_value != 0) {
                        _fcolor((menu_progressbar)->text_r, (menu_progressbar)->text_g, (menu_progressbar)->text_b);
                        _ftext(((menu_progressbar)->dec_x + bar_half_width), (menu_progressbar)->dec_y, __bbStrFromInt((menu_progressbar)->value), 0, 0);
                    }
                }
                __bbStrStore(&progressbar_name, __bbStrLoad(&(menu_progressbar)->name));
                if (__bbStrCompare(__bbStrLoad(&progressbar_name), __bbStrConst("musicvolume")) == 0) {
                    if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&current_menu)) == 0) {
                        _fgmusicvolume(((float)((menu_progressbar)->value) / 100.0f));
                    }
                } else if (__bbStrCompare(__bbStrLoad(&progressbar_name), __bbStrConst("effectvolume")) == 0) {
                    if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&current_menu)) == 0) {
                        _fgsoundgroupvolume(1, ((float)((menu_progressbar)->value) / 100.0f));
                    }
                }
            }
        }
        for (int32_t _each_9 = __bbObjEachFirst(&menu_itembox, &_ttmenuitembox_type); _each_9; _each_9 = __bbObjEachNext(&menu_itembox)) {
            if (__bbStrCompare(__bbStrLoad(&(menu_itembox)->parent_menu), __bbStrLoad(&(menu_root)->name)) == 0) {
                if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_itembox)->dec_img_off, (menu_itembox)->dec_x, (menu_itembox)->dec_y, 0) != 0) {
                    (menu_itembox)->dec_hovered = 1;
                } else {
                    (menu_itembox)->dec_hovered = 0;
                }
                if ((menu_itembox)->dec_hovered != 0) {
                    _fdrawblock((menu_itembox)->dec_img_on, (menu_itembox)->dec_x, (menu_itembox)->dec_y, 0);
                    if (mouse_clicked != 0) {
                        (menu_itembox)->selected_index = (menu_itembox)->selected_index - 1;
                        if ((menu_itembox)->selected_index < (menu_itembox)->min_index) {
                            (menu_itembox)->selected_index = (menu_itembox)->min_index;
                        }
                    }
                } else {
                    _fdrawblock((menu_itembox)->dec_img_off, (menu_itembox)->dec_x, (menu_itembox)->dec_y, 0);
                }
                if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, (menu_itembox)->inc_img_off, (menu_itembox)->inc_x, (menu_itembox)->inc_y, 0) != 0) {
                    (menu_itembox)->inc_hovered = 1;
                } else {
                    (menu_itembox)->inc_hovered = 0;
                }
                if ((menu_itembox)->inc_hovered != 0) {
                    _fdrawblock((menu_itembox)->inc_img_on, (menu_itembox)->inc_x, (menu_itembox)->inc_y, 0);
                    if (mouse_clicked != 0) {
                        (menu_itembox)->selected_index = (menu_itembox)->selected_index + 1;
                        if ((menu_itembox)->selected_index > (menu_itembox)->max_index) {
                            (menu_itembox)->selected_index = (menu_itembox)->max_index;
                        }
                    }
                } else {
                    _fdrawblock((menu_itembox)->inc_img_off, (menu_itembox)->inc_x, (menu_itembox)->inc_y, 0);
                }
            }
            if (((__bbStrCompare(__bbStrLoad(&current_menu), __bbStrConst("options_menu")) == 0) | (__bbStrCompare(__bbStrLoad(&current_menu), __bbStrConst("ingame_options_menu")) == 0)) != 0) {
                __bbStrStore(&itembox_name, __bbStrLoad(&(menu_itembox)->name));
                if (__bbStrCompare(__bbStrLoad(&itembox_name), __bbStrConst("videocard")) == 0) {
                    for (int32_t _each_10 = __bbObjEachFirst(&video_card, &_ttvideocardlist_type); _each_10; _each_10 = __bbObjEachNext(&video_card)) {
                        if ((((video_card)->driver_index == (menu_itembox)->selected_index) & (__bbStrCompare(__bbStrLoad(&(menu_itembox)->parent_menu), __bbStrLoad(&current_menu)) == 0)) != 0) {
                            _fcolor((menu_info)->text_r, (menu_info)->text_g, (menu_info)->text_b);
                            _ftext((menu_itembox)->text_x, (menu_itembox)->text_y, __bbStrLoad(&(video_card)->driver_name), 0, 0);
                            driver_changed = 0;
                            if ((menu_info)->current_driver != (video_card)->driver_index) {
                                _fsetgfxdriver((video_card)->driver_index);
                                (menu_info)->current_driver = (video_card)->driver_index;
                                (void)_fmenu_videomode_charge();
                                driver_changed = 1;
                            }
                            break;
                        }
                    }
                } else if (__bbStrCompare(__bbStrLoad(&itembox_name), __bbStrConst("graphics")) == 0) {
                    if (driver_changed != 0) {
                        (menu_itembox)->selected_index = 1;
                    }
                    for (int32_t _each_11 = __bbObjEachFirst(&video_mode, &_ttvideomodelist_type); _each_11; _each_11 = __bbObjEachNext(&video_mode)) {
                        if ((((video_mode)->list_index == (menu_itembox)->selected_index) & (__bbStrCompare(__bbStrLoad(&(menu_itembox)->parent_menu), __bbStrLoad(&current_menu)) == 0)) != 0) {
                            _fcolor((menu_info)->text_r, (menu_info)->text_g, (menu_info)->text_b);
                            _ftext((menu_itembox)->text_x, (menu_itembox)->text_y, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrFromInt((video_mode)->width), __bbStrConst("x")), __bbStrFromInt((video_mode)->height)), __bbStrConst(" ")), __bbStrFromInt((video_mode)->depth)), __bbStrConst("bits de cor")), 0, 0);
                            break;
                        }
                    }
                }
            }
        }
        if (__bbStrCompare(__bbStrLoad(&clicked_action), __bbStrConst("")) != 0) {
            __bbStrStore(&action_name, __bbStrLoad(&clicked_action));
            if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("quit")) == 0) {
                if (_fpopup_message(_fmsg(__bbStrConst("exitgame")), __bbStrConst("question")) != 0) {
                    _ret = __bbStrConst("_quit");
                    goto L_leave;
                }
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("save_option")) == 0) {
                (void)_fmenu_saveconfig(__bbStrLoad(&current_menu));
                if (__bbStrCompare(__bbStrLoad(&current_menu), __bbStrConst("options_menu")) == 0) {
                    t_154 = _fmsg(__bbStrConst("saveconfig"));
                    (void)t_154;
                    (void)_fpopup_message(t_154, __bbStrConst("ok"));
                } else {
                    t_156 = _fmsg(__bbStrConst("saveconfigongame"));
                    (void)t_156;
                    (void)_fpopup_message(t_156, __bbStrConst("ok"));
                }
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("restore_option")) == 0) {
                (void)_fmenu_loadconfig();
                t_159 = _fmsg(__bbStrConst("restoreconfig"));
                (void)t_159;
                (void)_fpopup_message(t_159, __bbStrConst("ok"));
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("del_game")) == 0) {
                if (_fpopup_message(_fmsg(__bbStrConst("removegame")), __bbStrConst("question")) != 0) {
                    (void)_fsavegame_putslot(_vg_savegamecurrentslot, 0, 0);
                    t_164 = _fmsg(__bbStrConst("removegameok"));
                    (void)t_164;
                    (void)_fpopup_message(t_164, __bbStrConst("ok"));
                }
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("play_game")) == 0) {
                (void)_fstopgmusic();
                _ret = __bbStrConst("_play");
                goto L_leave;
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("credits_exit")) == 0) {
                (void)_fscrolltext_finalize();
                credits_scrolling = 0;
                __bbStrStore(&current_menu, __bbStrConst("main_menu"));
                (void)_fstopgmusic();
                (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\intro.ogg"), 1.0f);
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("read_all")) == 0) {
                for (int32_t _each_12 = __bbObjEachFirst(&menu_button, &_ttmenubutton_type); _each_12; _each_12 = __bbObjEachNext(&menu_button)) {
                    if (__bbStrCompare(_fleft(__bbStrLoad(&(menu_button)->name), 6), __bbStrConst("story.")) == 0) {
                        if ((menu_button)->visible != 0) {
                            (void)_fstopgmusic();
                            if (__bbStrCompare(_fmid(__bbStrLoad(&(menu_button)->name), 8, 2), __bbStrConst("10")) == 0) {
                                (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s10"));
                                (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s11"));
                            } else {
                                (void)_fhqplayer_play(__bbStrConcat(__bbStrConst("gfx\\hqs\\"), __bbStrLoad(&(menu_button)->name)));
                            }
                        }
                        (void)_fmenu_fontsetup();
                        (void)_fstopgmusic();
                        (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\intro.ogg"), 1.0f);
                    }
                }
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("abandon_game")) == 0) {
                if (_fpopup_message(_fmsg(__bbStrConst("abandongame")), __bbStrConst("question")) != 0) {
                    _ret = __bbStrConst("_abandon");
                    goto L_leave;
                }
            } else if (__bbStrCompare(__bbStrLoad(&action_name), __bbStrConst("resume_game")) == 0) {
                _ret = __bbStrConst("_resume");
                goto L_leave;
            }
            if (__bbStrCompare(_fleft(__bbStrLoad(&clicked_action), 6), __bbStrConst("story.")) == 0) {
                (void)_fstopgmusic();
                if (__bbStrCompare(_fmid(__bbStrLoad(&clicked_action), 8, 2), __bbStrConst("10")) == 0) {
                    (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s10"));
                    (void)_fhqplayer_play(__bbStrConst("gfx\\hqs\\story.s11"));
                } else {
                    (void)_fhqplayer_play(__bbStrConcat(__bbStrConst("gfx\\hqs\\"), __bbStrLoad(&clicked_action)));
                }
                (void)_fmenu_fontsetup();
                (void)_fstopgmusic();
                (void)_fplaygmusic(__bbStrConst("sfx\\bgm\\intro.ogg"), 1.0f);
            }
        }
        if (credits_scrolling != 0) {
            (void)_fscrolltext_update();
        }
        if ((menu_info)->pointer_hit_img != 0) {
            _fdrawimage((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0);
            _fdrawimage((menu_info)->pointer_img, _fmousex(), _fmousey(), 0);
        }
        _fflip(1);
    }
L_leave:;
    __bbStrRelease(current_menu);
    __bbStrRelease(prev_menu);
    __bbStrRelease(clicked_action);
    __bbStrRelease(progressbar_name);
    __bbStrRelease(itembox_name);
    __bbStrRelease(action_name);
    __bbObjRelease((BBObj *)menu_image);
    __bbObjRelease((BBObj *)credits_image);
    __bbObjRelease((BBObj *)menu_info);
    __bbObjRelease((BBObj *)menu_root);
    __bbObjRelease((BBObj *)menu_button);
    __bbObjRelease((BBObj *)menu_checkbox);
    __bbObjRelease((BBObj *)other_checkbox);
    __bbObjRelease((BBObj *)menu_progressbar);
    __bbObjRelease((BBObj *)menu_itembox);
    __bbObjRelease((BBObj *)video_card);
    __bbObjRelease((BBObj *)video_mode);
    return _ret;
}

/* _fmenu_saveconfig @ 0x05d7e0 (4752 B) */
int32_t _fmenu_saveconfig(BBStr * menu_name) {
    (void)menu_name;
    int32_t _ret = 0;
    struct _ttmenuitembox * menu_itembox = NULL;
    (void)menu_itembox;
    struct _ttvideomodelist * video_mode = NULL;
    (void)video_mode;
    struct _ttmenucheckbox * menu_checkbox = NULL;
    (void)menu_checkbox;
    struct _ttmenuprogressbar * menu_progressbar = NULL;
    (void)menu_progressbar;
    for (int32_t _each_1 = __bbObjEachFirst(&menu_itembox, &_ttmenuitembox_type); _each_1; _each_1 = __bbObjEachNext(&menu_itembox)) {
        if (((__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("videocard")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_itembox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("VideoCard"), __bbStrFromInt((menu_itembox)->selected_index));
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("graphics")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_itembox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            for (int32_t _each_2 = __bbObjEachFirst(&video_mode, &_ttvideomodelist_type); _each_2; _each_2 = __bbObjEachNext(&video_mode)) {
                if ((video_mode)->list_index == (menu_itembox)->selected_index) {
                    (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mode"), __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrFromInt((video_mode)->width), __bbStrConst("x")), __bbStrFromInt((video_mode)->height)), __bbStrConst("x")), __bbStrFromInt((video_mode)->depth)));
                    break;
                }
            }
        }
    }
    for (int32_t _each_3 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_3; _each_3 = __bbObjEachNext(&menu_checkbox)) {
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("subtitle")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Subtitle"), __bbStrFromInt((menu_checkbox)->checked));
            _vg_hq_subtitle = (menu_checkbox)->checked;
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("detailmap")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("DetailMap"), __bbStrFromInt((menu_checkbox)->checked));
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("mirror")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mirror"), __bbStrFromInt((menu_checkbox)->checked));
        }
    }
    for (int32_t _each_4 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_4; _each_4 = __bbObjEachNext(&menu_checkbox)) {
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("voice")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Voice"), __bbStrFromInt((menu_checkbox)->checked));
            _vg_hq_sound = (menu_checkbox)->checked;
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("music")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Music"), __bbStrFromInt((menu_checkbox)->checked));
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("effect")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Effects"), __bbStrFromInt((menu_checkbox)->checked));
        }
    }
    for (int32_t _each_5 = __bbObjEachFirst(&menu_progressbar, &_ttmenuprogressbar_type); _each_5; _each_5 = __bbObjEachNext(&menu_progressbar)) {
        if (((__bbStrCompare(__bbStrLoad(&(menu_progressbar)->name), __bbStrConst("musicvolume")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("MusicVolume"), __bbStrFromInt((menu_progressbar)->value));
        }
        if (((__bbStrCompare(__bbStrLoad(&(menu_progressbar)->name), __bbStrConst("effectvolume")) == 0) & (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->parent_menu), __bbStrLoad(&menu_name)) == 0)) != 0) {
            (void)_fwriteinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("EffectsVolume"), __bbStrFromInt((menu_progressbar)->value));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(menu_name);
    __bbObjRelease((BBObj *)menu_itembox);
    __bbObjRelease((BBObj *)video_mode);
    __bbObjRelease((BBObj *)menu_checkbox);
    __bbObjRelease((BBObj *)menu_progressbar);
    return _ret;
}

/* _fmenu_loadconfig @ 0x05ea70 (4240 B) */
int32_t _fmenu_loadconfig(void) {
    int32_t _ret = 0;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    struct _ttmenuitembox * menu_itembox = NULL;
    (void)menu_itembox;
    BBStr * mode_str = NULL;
    (void)mode_str;
    struct _ttvideomodelist * video_mode = NULL;
    (void)video_mode;
    struct _ttmenucheckbox * menu_checkbox = NULL;
    (void)menu_checkbox;
    struct _ttmenuprogressbar * menu_progressbar = NULL;
    (void)menu_progressbar;
    if (_ffiletype(__bbStrConst("vog.ini")) == 0) {
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
    for (int32_t _each_1 = __bbObjEachFirst(&menu_itembox, &_ttmenuitembox_type); _each_1; _each_1 = __bbObjEachNext(&menu_itembox)) {
        if (__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("videocard")) == 0) {
            (menu_itembox)->selected_index = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("VideoCard"), __bbStrConst("1")));
            (menu_info)->current_driver = (menu_itembox)->selected_index;
            if ((menu_itembox)->selected_index > _fcountgfxdrivers()) {
                (menu_itembox)->selected_index = 1;
                _fsetgfxdriver(1);
                (void)_fmenu_videomode_charge();
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_itembox)->name), __bbStrConst("graphics")) == 0) {
            __bbStrStore(&mode_str, _freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mode"), __bbStrConst("640x480x16")));
            (void)_fparsestring(__bbStrLoad(&mode_str), __bbStrConst("x"));
            for (int32_t _each_2 = __bbObjEachFirst(&video_mode, &_ttvideomodelist_type); _each_2; _each_2 = __bbObjEachNext(&video_mode)) {
                if ((((__bbStrCompare(__bbStrFromInt((video_mode)->width), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[0]))) == 0) & (__bbStrCompare(__bbStrFromInt((video_mode)->height), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[1]))) == 0)) & (__bbStrCompare(__bbStrFromInt((video_mode)->depth), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[2]))) == 0)) != 0) {
                    (menu_itembox)->selected_index = (video_mode)->list_index;
                    break;
                }
            }
        }
    }
    for (int32_t _each_3 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_3; _each_3 = __bbObjEachNext(&menu_checkbox)) {
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("subtitle")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Subtitle"), __bbStrConst("1")));
            _vg_hq_subtitle = (menu_checkbox)->checked;
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("detailmap")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("DetailMap"), __bbStrConst("1")));
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("mirror")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Graphics"), __bbStrConst("Mirror"), __bbStrConst("1")));
        }
    }
    for (int32_t _each_4 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_4; _each_4 = __bbObjEachNext(&menu_checkbox)) {
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("voice")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Voice"), __bbStrConst("1")));
            if ((_vg_sound)->available == 0) {
                (menu_checkbox)->checked = 0;
            }
            _vg_hq_sound = (menu_checkbox)->checked;
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("music")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Music"), __bbStrConst("1")));
            if ((_vg_sound)->available == 0) {
                (menu_checkbox)->checked = 0;
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_checkbox)->name), __bbStrConst("effect")) == 0) {
            (menu_checkbox)->checked = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("Effects"), __bbStrConst("1")));
            if ((_vg_sound)->available == 0) {
                (menu_checkbox)->checked = 0;
            }
        }
    }
    for (int32_t _each_5 = __bbObjEachFirst(&menu_progressbar, &_ttmenuprogressbar_type); _each_5; _each_5 = __bbObjEachNext(&menu_progressbar)) {
        if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->name), __bbStrConst("musicvolume")) == 0) {
            (menu_progressbar)->value = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("MusicVolume"), __bbStrConst("80")));
            if ((_vg_sound)->available == 0) {
                (menu_progressbar)->value = 0;
            }
        }
        if (__bbStrCompare(__bbStrLoad(&(menu_progressbar)->name), __bbStrConst("effectvolume")) == 0) {
            (menu_progressbar)->value = __bbStrToInt(_freadinivalue(__bbStrConst("VOG"), __bbStrConst("Audio"), __bbStrConst("EffectsVolume"), __bbStrConst("90")));
            if ((_vg_sound)->available == 0) {
                (menu_progressbar)->value = 0;
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(mode_str);
    __bbObjRelease((BBObj *)menu_info);
    __bbObjRelease((BBObj *)menu_itembox);
    __bbObjRelease((BBObj *)video_mode);
    __bbObjRelease((BBObj *)menu_checkbox);
    __bbObjRelease((BBObj *)menu_progressbar);
    return _ret;
}

/* _fpopup_message @ 0x05fb00 (3328 B) */
int32_t _fpopup_message(BBStr * message_text, BBStr * popup_type) {
    (void)message_text;
    (void)popup_type;
    int32_t _ret = 0;
    BBStr * popup_dir = NULL;
    (void)popup_dir;
    int32_t bg_img = 0;
    (void)bg_img;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    int32_t popup_x = 0;
    (void)popup_x;
    int32_t popup_y = 0;
    (void)popup_y;
    BBStr * load_popup_type = NULL;
    (void)load_popup_type;
    int32_t yes_btn_off_img = 0;
    (void)yes_btn_off_img;
    int32_t yes_btn_on_img = 0;
    (void)yes_btn_on_img;
    int32_t no_btn_off_img = 0;
    (void)no_btn_off_img;
    int32_t no_btn_on_img = 0;
    (void)no_btn_on_img;
    int32_t ok_btn_off_img = 0;
    (void)ok_btn_off_img;
    int32_t ok_btn_on_img = 0;
    (void)ok_btn_on_img;
    int32_t screen_capture_img = 0;
    (void)screen_capture_img;
    int32_t mouse_clicked = 0;
    (void)mouse_clicked;
    BBStr * loop_popup_type = NULL;
    (void)loop_popup_type;
    int32_t line_idx = 0;
    (void)line_idx;
    int32_t text_x = 0;
    (void)text_x;
    __bbStrStore(&popup_dir, __bbStrConst("gfx\\menus\\popup\\"));
    bg_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("bg_popup.jpg")));
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
    popup_x = ((_fgraphicswidth() - _fimagewidth(bg_img)) >> 1) - (menu_info)->origin_x;
    popup_y = ((_fgraphicsheight() - _fimageheight(bg_img)) >> 1) - (menu_info)->origin_y;
    __bbStrStore(&load_popup_type, __bbStrLoad(&popup_type));
    if (__bbStrCompare(__bbStrLoad(&load_popup_type), __bbStrConst("question")) == 0) {
        yes_btn_off_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_02_off.jpg")));
        yes_btn_on_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_02_on.jpg")));
        no_btn_off_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_03_off.jpg")));
        no_btn_on_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_03_on.jpg")));
    } else if (__bbStrCompare(__bbStrLoad(&load_popup_type), __bbStrConst("ok")) == 0) {
        ok_btn_off_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_01_off.jpg")));
        ok_btn_on_img = _fmenu_load_image(__bbStrConcat(__bbStrLoad(&popup_dir), __bbStrConst("button_01_on.jpg")));
    }
    screen_capture_img = _fcreateimage(_fgraphicswidth(), _fgraphicsheight(), 1);
    _fgrabimage(screen_capture_img, 0, 0, 0);
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
    while (1) {
        _fdrawblock(screen_capture_img, 0, 0, 0);
        _fdrawblock(bg_img, popup_x, popup_y, 0);
        mouse_clicked = _fmousehit(1);
        __bbStrStore(&loop_popup_type, __bbStrLoad(&popup_type));
        if (__bbStrCompare(__bbStrLoad(&loop_popup_type), __bbStrConst("question")) == 0) {
            _fdrawblock(yes_btn_off_img, (popup_x + 51), (popup_y + 119), 0);
            if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, yes_btn_off_img, (popup_x + 51), (popup_y + 119), 0) != 0) {
                _fdrawblock(yes_btn_on_img, (popup_x + 51), (popup_y + 119), 0);
                if (mouse_clicked != 0) {
                    _ffreeimage(screen_capture_img);
                    _ffreeimage(bg_img);
                    _ffreeimage(yes_btn_off_img);
                    _ffreeimage(yes_btn_on_img);
                    _ffreeimage(no_btn_off_img);
                    _ffreeimage(no_btn_on_img);
                    _ret = 1;
                    goto L_leave;
                }
            }
            _fdrawblock(no_btn_off_img, (popup_x + 160), (popup_y + 119), 0);
            if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, no_btn_off_img, (popup_x + 160), (popup_y + 119), 0) != 0) {
                _fdrawblock(no_btn_on_img, (popup_x + 160), (popup_y + 119), 0);
                if (mouse_clicked != 0) {
                    _ffreeimage(screen_capture_img);
                    _ffreeimage(bg_img);
                    _ffreeimage(yes_btn_off_img);
                    _ffreeimage(yes_btn_on_img);
                    _ffreeimage(no_btn_off_img);
                    _ffreeimage(no_btn_on_img);
                    _ret = 0;
                    goto L_leave;
                }
            }
        } else if (__bbStrCompare(__bbStrLoad(&loop_popup_type), __bbStrConst("ok")) == 0) {
            _fdrawblock(ok_btn_off_img, (popup_x + 122), (popup_y + 119), 0);
            if (_fimagescollide((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0, ok_btn_off_img, (popup_x + 122), (popup_y + 119), 0) != 0) {
                _fdrawblock(ok_btn_on_img, (popup_x + 122), (popup_y + 119), 0);
                if (mouse_clicked != 0) {
                    _ffreeimage(screen_capture_img);
                    _ffreeimage(bg_img);
                    _ffreeimage(ok_btn_off_img);
                    _ffreeimage(ok_btn_on_img);
                    _ret = 0;
                    goto L_leave;
                }
            }
        }
        (void)_fparsestring(__bbStrLoad(&message_text), __bbStrConst("|"));
        for (line_idx = 0; line_idx <= _vgnumparsed; line_idx = line_idx + 1) {
            text_x = _fstringwidth(__bbStrLoad(&(((BBStr * *)_agparsedstr.data)[line_idx])));
            text_x = ((320 - text_x) >> 1) + popup_x;
            _ftext(text_x, ((popup_y + 40) + (_ffontheight() * line_idx)), __bbStrLoad(&(((BBStr * *)_agparsedstr.data)[line_idx])), 0, 0);
        }
        if ((menu_info)->pointer_hit_img != 0) {
            _fdrawimage((menu_info)->pointer_hit_img, _fmousex(), _fmousey(), 0);
            _fdrawimage((menu_info)->pointer_img, _fmousex(), _fmousey(), 0);
        }
        _fflip(1);
    }
L_leave:;
    __bbStrRelease(message_text);
    __bbStrRelease(popup_type);
    __bbStrRelease(popup_dir);
    __bbStrRelease(load_popup_type);
    __bbStrRelease(loop_popup_type);
    __bbObjRelease((BBObj *)menu_info);
    return _ret;
}

/* _fmenu_changebuttonvisible @ 0x060800 (304 B) */
int32_t _fmenu_changebuttonvisible(BBStr * button_name, int32_t visible) {
    (void)button_name;
    (void)visible;
    int32_t _ret = 0;
    struct _ttmenubutton * menu_button = NULL;
    (void)menu_button;
    for (int32_t _each_1 = __bbObjEachFirst(&menu_button, &_ttmenubutton_type); _each_1; _each_1 = __bbObjEachNext(&menu_button)) {
        if (__bbStrCompare(__bbStrLoad(&(menu_button)->name), __bbStrLoad(&button_name)) == 0) {
            (menu_button)->visible = visible;
            _ret = 0;
            goto L_leave;
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(button_name);
    __bbObjRelease((BBObj *)menu_button);
    return _ret;
}

/* _fmenu_finalize @ 0x060930 (1632 B) */
int32_t _fmenu_finalize(void) {
    int32_t _ret = 0;
    struct _ttvideocardlist * video_card = NULL;
    (void)video_card;
    struct _ttvideomodelist * video_mode = NULL;
    (void)video_mode;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    struct _ttmenuroot * menu_root = NULL;
    (void)menu_root;
    struct _ttmenuimage * menu_image = NULL;
    (void)menu_image;
    struct _ttmenubutton * menu_button = NULL;
    (void)menu_button;
    struct _ttmenucheckbox * menu_checkbox = NULL;
    (void)menu_checkbox;
    struct _ttmenuprogressbar * menu_progressbar = NULL;
    (void)menu_progressbar;
    struct _ttmenuitembox * menu_itembox = NULL;
    (void)menu_itembox;
    struct _ttcreditsimage * credits_image = NULL;
    (void)credits_image;
    (void)_fsavegame_finalize();
    for (int32_t _each_1 = __bbObjEachFirst(&video_card, &_ttvideocardlist_type); _each_1; _each_1 = __bbObjEachNext(&video_card)) {
        __bbObjDelete((BBObj *)(video_card));
    }
    for (int32_t _each_2 = __bbObjEachFirst(&video_mode, &_ttvideomodelist_type); _each_2; _each_2 = __bbObjEachNext(&video_mode)) {
        __bbObjDelete((BBObj *)(video_mode));
    }
    for (int32_t _each_3 = __bbObjEachFirst(&menu_info, &_ttmenuinfo_type); _each_3; _each_3 = __bbObjEachNext(&menu_info)) {
        _ffreeimage((menu_info)->pointer_hit_img);
        _ffreeimage((menu_info)->pointer_img);
        _ffreefont((menu_info)->font_handle);
        __bbObjDelete((BBObj *)(menu_info));
    }
    for (int32_t _each_4 = __bbObjEachFirst(&menu_root, &_ttmenuroot_type); _each_4; _each_4 = __bbObjEachNext(&menu_root)) {
        _ffreeimage((menu_root)->bg_img);
        __bbObjDelete((BBObj *)(menu_root));
    }
    for (int32_t _each_5 = __bbObjEachFirst(&menu_image, &_ttmenuimage_type); _each_5; _each_5 = __bbObjEachNext(&menu_image)) {
        _ffreeimage((menu_image)->img);
        __bbObjDelete((BBObj *)(menu_image));
    }
    for (int32_t _each_6 = __bbObjEachFirst(&menu_button, &_ttmenubutton_type); _each_6; _each_6 = __bbObjEachNext(&menu_button)) {
        _ffreeimage((menu_button)->img_off);
        _ffreeimage((menu_button)->img_on);
        __bbObjDelete((BBObj *)(menu_button));
    }
    for (int32_t _each_7 = __bbObjEachFirst(&menu_checkbox, &_ttmenucheckbox_type); _each_7; _each_7 = __bbObjEachNext(&menu_checkbox)) {
        _ffreeimage((menu_checkbox)->img_off);
        _ffreeimage((menu_checkbox)->img_on);
        __bbObjDelete((BBObj *)(menu_checkbox));
    }
    for (int32_t _each_8 = __bbObjEachFirst(&menu_progressbar, &_ttmenuprogressbar_type); _each_8; _each_8 = __bbObjEachNext(&menu_progressbar)) {
        _ffreeimage((menu_progressbar)->dec_img_off);
        _ffreeimage((menu_progressbar)->dec_img_on);
        _ffreeimage((menu_progressbar)->inc_img_off);
        _ffreeimage((menu_progressbar)->inc_img_on);
        __bbObjDelete((BBObj *)(menu_progressbar));
    }
    for (int32_t _each_9 = __bbObjEachFirst(&menu_itembox, &_ttmenuitembox_type); _each_9; _each_9 = __bbObjEachNext(&menu_itembox)) {
        _ffreeimage((menu_itembox)->dec_img_off);
        _ffreeimage((menu_itembox)->dec_img_on);
        _ffreeimage((menu_itembox)->inc_img_off);
        _ffreeimage((menu_itembox)->inc_img_on);
        __bbObjDelete((BBObj *)(menu_itembox));
    }
    for (int32_t _each_10 = __bbObjEachFirst(&credits_image, &_ttcreditsimage_type); _each_10; _each_10 = __bbObjEachNext(&credits_image)) {
        _ffreeimage((credits_image)->top_img);
        _ffreeimage((credits_image)->bottom_img);
        __bbObjDelete((BBObj *)(credits_image));
    }
    _forigin(0, 0);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)video_card);
    __bbObjRelease((BBObj *)video_mode);
    __bbObjRelease((BBObj *)menu_info);
    __bbObjRelease((BBObj *)menu_root);
    __bbObjRelease((BBObj *)menu_image);
    __bbObjRelease((BBObj *)menu_button);
    __bbObjRelease((BBObj *)menu_checkbox);
    __bbObjRelease((BBObj *)menu_progressbar);
    __bbObjRelease((BBObj *)menu_itembox);
    __bbObjRelease((BBObj *)credits_image);
    return _ret;
}

/* _fmenu_videocard_charge @ 0x060f90 (256 B) */
void _fmenu_videocard_charge(void) {
    int32_t driver_index = 0;
    (void)driver_index;
    struct _ttvideocardlist * video_card = NULL;
    (void)video_card;
    for (driver_index = 1; driver_index <= _fcountgfxdrivers(); driver_index = driver_index + 1) {
        __bbObjStore(&video_card, (BBObj *)((struct _ttvideocardlist *)__bbObjNew(&_ttvideocardlist_type)));
        (video_card)->driver_index = driver_index;
        __bbStrStore(&(video_card)->driver_name, _fgfxdrivername(driver_index));
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)video_card);
}

/* _fmenu_videomode_charge @ 0x061090 (736 B) */
int32_t _fmenu_videomode_charge(void) {
    int32_t _ret = 0;
    struct _ttvideomodelist * video_mode = NULL;
    (void)video_mode;
    int32_t mode_count = 0;
    (void)mode_count;
    int32_t gfx_mode_index = 0;
    (void)gfx_mode_index;
    struct _ttmenuinfo * menu_info = NULL;
    (void)menu_info;
    for (int32_t _each_1 = __bbObjEachFirst(&video_mode, &_ttvideomodelist_type); _each_1; _each_1 = __bbObjEachNext(&video_mode)) {
        __bbObjDelete((BBObj *)(video_mode));
    }
    mode_count = 0;
    for (gfx_mode_index = 1; gfx_mode_index <= _fcountgfxmodes(); gfx_mode_index = gfx_mode_index + 1) {
        if (((((_fgfxmodewidth(gfx_mode_index) == 640) & (_fgfxmodeheight(gfx_mode_index) == 480)) | (_fgfxmodewidth(gfx_mode_index) == 800)) | (_fgfxmodewidth(gfx_mode_index) == 1024)) != 0) {
            mode_count = mode_count + 1;
            __bbObjStore(&video_mode, (BBObj *)((struct _ttvideomodelist *)__bbObjNew(&_ttvideomodelist_type)));
            (video_mode)->list_index = mode_count;
            (video_mode)->gfx_mode_index = gfx_mode_index;
            (video_mode)->width = _fgfxmodewidth(gfx_mode_index);
            (video_mode)->height = _fgfxmodeheight(gfx_mode_index);
            (video_mode)->depth = _fgfxmodedepth(gfx_mode_index);
        }
    }
    __bbObjStore(&menu_info, (BBObj *)((struct _ttmenuinfo *)__bbObjFirst(&_ttmenuinfo_type)));
    (menu_info)->video_mode_count = mode_count;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)video_mode);
    __bbObjRelease((BBObj *)menu_info);
    return _ret;
}

/* _fmenu_showmovie @ 0x061370 (400 B) */
int32_t _fmenu_showmovie(BBStr * movie_path) {
    (void)movie_path;
    int32_t _ret = 0;
    int32_t movie_handle = 0;
    (void)movie_handle;
    BBStr * t_3;
    movie_handle = _fopenmovie(__bbStrLoad(&movie_path));
    if (movie_handle == 0) {
        t_3 = __bbStrConcat(_fmsg(__bbStrConst("movienotfound")), __bbStrLoad(&movie_path));
        (void)t_3;
        (void)_fglruntimeerror(t_3);
    }
    while (_fmovieplaying(movie_handle) != 0) {
        if (_fkeyhit(1) != 0) {
            break;
        }
        (void)_fdrawmovie(movie_handle, 0, 0, (-1), (-1));
        _fflip(1);
    }
    _fclosemovie(movie_handle);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(movie_path);
    return _ret;
}

/* _fmenu_showeastermovie @ 0x061500 (656 B) */
int32_t _fmenu_showeastermovie(void) {
    int32_t movie_handle = 0;
    (void)movie_handle;
    int32_t unused_movie_path = 0;
    (void)unused_movie_path;
    int32_t screen_capture_img = 0;
    (void)screen_capture_img;
    BBStr * t_6;
    if (_fiscd_inserted() == 0) {
        return 0;
    }
    movie_handle = _fopenmovie(__bbStrConcat(__bbStrLoad(&_vg_drive_letter), __bbStrConst("\\setup.glp")));
    if (movie_handle == 0) {
        t_6 = __bbStrConcat(_fmsg(__bbStrConst("movienotfound")), __bbStrFromInt(unused_movie_path));
        (void)t_6;
        (void)_fglruntimeerror(t_6);
    }
    screen_capture_img = _fcreateimage(_fgraphicswidth(), _fgraphicsheight(), 1);
    _fgrabimage(screen_capture_img, 0, 0, 0);
    while (_fmovieplaying(movie_handle) != 0) {
        if (_fkeyhit(1) != 0) {
            break;
        }
        _fdrawblock(screen_capture_img, 0, 0, 0);
        (void)_fdrawmovie(movie_handle, ((_fgraphicswidth() - 320) >> 1), ((_fgraphicsheight() - 213) >> 1), (-1), (-1));
        _fflip(1);
    }
    _fclosemovie(movie_handle);
    _ffreeimage(screen_capture_img);
    return 1;
}

/* _fsavescreenshot @ 0x061790 (224 B) */
void _fsavescreenshot(void) {
    BBStr * filename = NULL;
    (void)filename;
    int32_t t_2;
    __bbStrStore(&filename, _fgetseqfilename(__bbStrConst("sshot"), __bbStrConst(".bmp")));
    t_2 = _ffrontbuffer();
    (void)t_2;
    (void)_fsavebuffer(t_2, __bbStrLoad(&filename));
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
}

/* _fchargecreditsimage @ 0x061870 (704 B) */
void _fchargecreditsimage(void) {
    struct _ttcreditsimage * credits_image = NULL;
    (void)credits_image;
    int32_t credit_idx = 0;
    (void)credit_idx;
    BBStr * image_file = NULL;
    (void)image_file;
    for (int32_t _each_1 = __bbObjEachFirst(&credits_image, &_ttcreditsimage_type); _each_1; _each_1 = __bbObjEachNext(&credits_image)) {
        _ffreeimage((credits_image)->top_img);
        _ffreeimage((credits_image)->bottom_img);
        __bbObjDelete((BBObj *)(credits_image));
    }
    __bbRestore(BB_DATA_CHARGECREDITSIMAGE);
    for (credit_idx = 1; credit_idx <= 9; credit_idx = credit_idx + 1) {
        __bbObjStore(&credits_image, (BBObj *)((struct _ttcreditsimage *)__bbObjNew(&_ttcreditsimage_type)));
        __bbStrStore(&image_file, __bbReadStr());
        (credits_image)->top_img = _fmenu_load_image(__bbStrConcat(__bbStrConst("gfx\\menus\\credits\\"), __bbStrLoad(&image_file)));
        (credits_image)->top_x = __bbReadInt();
        (credits_image)->top_y = __bbReadInt();
        __bbStrStore(&image_file, __bbReadStr());
        (credits_image)->bottom_img = _fmenu_load_image(__bbStrConcat(__bbStrConst("gfx\\menus\\credits\\"), __bbStrLoad(&image_file)));
        (credits_image)->bottom_x = __bbReadInt();
        (credits_image)->bottom_y = __bbReadInt();
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(image_file);
    __bbObjRelease((BBObj *)credits_image);
}
