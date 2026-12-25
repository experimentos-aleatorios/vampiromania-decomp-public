/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 00_main (functions 0..0) */
#include "vog_funcs.h"

/* __MAIN @ 0x000000 (2624 B) */
void __MAIN(void) {
    int32_t loading_img = 0;
    (void)loading_img;
    BBStr * menu_action = NULL;
    (void)menu_action;
    int32_t level = 0;
    (void)level;
    int32_t game_time_ms = 0;
    (void)game_time_ms;
    BBStr * t_12;
    __bbRestore(BB_DATA_FILESIZE_CHECKLIST);
    _fapptitle(__bbStrConst("Vampiromania - O Game"), __bbStrConst(""));
    __bbObjStore(&_vg_gameskeleton, (BBObj *)((struct _tgameskeleton *)__bbObjNew(&_tgameskeleton_type)));
    __bbUndimArray(&_agparsedstr);
    _agparsedstr.scales[0] = 20;
    __bbDimArray(&_agparsedstr);
    _vgnumparsed = 0;
    __bbObjStore(&_vg_otempmeshes, NULL);
    __bbUndimArray(&_aglw_stack);
    _aglw_stack.scales[0] = 100;
    __bbDimArray(&_aglw_stack);
    __bbObjStore(&_vgcurgent, NULL);
    __bbObjStore(&_vgcurglworld, NULL);
    _vcurguid8 = 0;
    _vcurguid16 = 0;
    _vcurguid32 = 0;
    __bbObjStore(&_vg_sound, (BBObj *)((struct _tsoundparams *)__bbObjNew(&_tsoundparams_type)));
    _vg_hq_exitnow = 0;
    _vg_hq_subtitle = 1;
    _vg_hq_sound = 1;
    _vg_hq_width = 0;
    _vg_hq_height = 0;
    __bbStrStore(&_vsblitzsysdllnamea101b6, __bbStrConst("blitzsys"));
    __bbStrStore(&_vsblitzsysdllversiona101b6, __bbStrConst("1.05"));
    _vbchoosecolorfailedflaga101b6 = 0;
    _viblitzsyslasterrornumbera101b6 = 0;
    __bbStrStore(&_vsblitzsyslasterrordescriptiona101b6, __bbStrConst(""));
    _vg_showcredits = 0;
    __bbObjStore(&_vg_interface, (BBObj *)((struct _tinterface *)__bbObjNew(&_tinterface_type)));
    __bbObjStore(&_vg_savegame, (BBObj *)((struct _ttsavegame *)__bbObjNew(&_ttsavegame_type)));
    __bbStrStore(&_vg_savegamepath, __bbStrConst(""));
    __bbStrStore(&_vg_savegamefilename, __bbStrConst(""));
    _vg_savegamecurrentslot = 1;
    __bbUndimArray(&_amd5_x);
    _amd5_x.scales[0] = 0;
    __bbDimArray(&_amd5_x);
    _vg_fcamheight = 0.80000001f;
    _vg_fcamdist = 2.0f;
    __bbObjStore(&_vg_vcr, (BBObj *)((struct _tvcr *)__bbObjNew(&_tvcr_type)));
    _vg_iscrmode = 0;
    _vg_bscrinfo = 0;
    _vg_bwire = 0;
    _vg_bwbuffer = 0;
    _vg_bhwmultitex = 1;
    _vg_bdither = 1;
    _vg_mirror = 1;
    _vg_detail = 1;
    __bbStrStore(&_vg_drive_letter, __bbStrConst(""));
    (void)_floadlanguagefile(__bbStrConst("pt-br.lng"));
    (void)_finitializesoundsys(__bbStrConst("sfx\\test.wav"));
    if (_fmenu_initialize() != 0) {
        _fgraphics(640, 480, 16, 1);
        _fsetbuffer(_fbackbuffer());
        (void)_fmenu_showmovie(__bbStrConst("gfx\\movies\\brasoft_studios.avi"));
        (void)_fmenu_showmovie(__bbStrConst("gfx\\movies\\green_land_studios.avi"));
    } else {
        t_12 = _fmsg(__bbStrConst("novideoboard"));
        (void)t_12;
        (void)_fglruntimeerror(t_12);
    }
    _fgraphics(800, 600, 16, 0);
    _fsetbuffer(_fbackbuffer());
    if (_fiscd_inserted() == 0) {
        _fend();
    }
    loading_img = _floadimage(__bbStrConst("gfx\\menus\\common\\bg_loading.jpg"));
    _fdrawblock(loading_img, 0, 0, 0);
    _fflip(1);
    _fdrawblock(loading_img, 0, 0, 0);
    if (_ffilesize_checklist(__bbStrConst("")) == 0) {
        (void)_fglruntimeerror(__bbStrConst("A jogo detectou um ou mais arquivos corrompidos ou modificados, por favor reinstale o mesmo do CD original"));
        _fend();
    }
    do {
        _fdrawblock(loading_img, 0, 0, 0);
        _fflip(1);
        (void)_fmenu_initialize();
        (void)_fmenu_charge(__bbStrConst(""));
        __bbStrStore(&menu_action, _fmenu_show(__bbStrConst("main_menu")));
        if (__bbStrCompare(__bbStrLoad(&menu_action), __bbStrConst("_play")) == 0) {
            (void)_fsavegame_getmemoryslot(_vg_savegamecurrentslot);
            level = (_vg_savegame)->level;
            game_time_ms = (_vg_savegame)->game_time_ms;
            (void)_fmenu_finalize();
            _ffreeimage(loading_img);
            if (level == 0) {
                level = 1;
            }
            (void)_freadpreferences();
            (void)_fapplypreferences();
            _fcreategame(level, game_time_ms, 0);
            _frungame(30, 1, 1, 1);
            _ffreegame();
            _fgraphics(800, 600, 16, 0);
            _fsetbuffer(_fbackbuffer());
            loading_img = _floadimage(__bbStrConst("gfx\\menus\\common\\bg_loading.jpg"));
        }
    } while (__bbStrCompare(__bbStrLoad(&menu_action), __bbStrConst("_quit")) != 0);
    _ffreeimage(loading_img);
    _fsoundsysoff();
    _fend();
    goto L_leave;
L_leave:;
    __bbStrRelease(menu_action);
}
