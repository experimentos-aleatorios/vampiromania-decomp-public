; Auto-lifted from vog.exe RT_RCDATA/1111 — module 00_main (functions 0..0)

; === __MAIN @ 0x000000 (2624 B) ===
; [Main Program Entry]
    Local loading_img
    Local menu_action$
    Local level
    Local game_time_ms
    Restore BB_DATA_FILESIZE_CHECKLIST
    AppTitle("Vampiromania - O Game", "")
    g_gameskeleton = New gameskeleton
    ; __bbUndimArray(gparsedstr)
    ; Dim gparsedstr(20)
    ; __bbDimArray(gparsedstr)
    gnumparsed = 0
    g_otempmeshes = Null
    ; __bbUndimArray(glw_stack)
    ; Dim glw_stack(100)
    ; __bbDimArray(glw_stack)
    gcurgent = Null
    gcurglworld = Null
    curguid8 = 0
    curguid16 = 0
    curguid32 = 0
    g_sound = New soundparams
    g_hq_exitnow = 0
    g_hq_subtitle = 1
    g_hq_sound = 1
    g_hq_width = 0
    g_hq_height = 0
    sblitzsysdllnamea101b6 = "blitzsys"
    sblitzsysdllversiona101b6 = "1.05"
    bchoosecolorfailedflaga101b6 = 0
    iblitzsyslasterrornumbera101b6 = 0
    sblitzsyslasterrordescriptiona101b6 = ""
    g_showcredits = 0
    g_interface = New interface
    g_savegame = New tsavegame
    g_savegamepath = ""
    g_savegamefilename = ""
    g_savegamecurrentslot = 1
    ; __bbUndimArray(md5_x)
    ; Dim md5_x(0)
    ; __bbDimArray(md5_x)
    g_fcamheight = 0.80000001
    g_fcamdist = 2.0
    g_vcr = New vcr
    g_iscrmode = 0
    g_bscrinfo = 0
    g_bwire = 0
    g_bwbuffer = 0
    g_bhwmultitex = 1
    g_bdither = 1
    g_mirror = 1
    g_detail = 1
    g_drive_letter = ""
    loadlanguagefile("pt-br.lng")
    initializesoundsys("sfx\test.wav")
    If menu_initialize() <> 0
        Graphics(640, 480, 16, 1)
        SetBuffer(BackBuffer())
        menu_showmovie("gfx\movies\brasoft_studios.avi")
        menu_showmovie("gfx\movies\green_land_studios.avi")
    Else
        t_12 = msg("novideoboard")
        glruntimeerror(t_12)
    EndIf
    Graphics(800, 600, 16, 0)
    SetBuffer(BackBuffer())
    If iscd_inserted() = 0
        End()
    EndIf
    loading_img = LoadImage("gfx\menus\common\bg_loading.jpg")
    DrawBlock(loading_img, 0, 0, 0)
    Flip(1)
    DrawBlock(loading_img, 0, 0, 0)
    If filesize_checklist("") = 0
        glruntimeerror("A jogo detectou um ou mais arquivos corrompidos ou modificados, por favor reinstale o mesmo do CD original")
        End()
    EndIf
    Repeat
        DrawBlock(loading_img, 0, 0, 0)
        Flip(1)
        menu_initialize()
        menu_charge("")
        menu_action = menu_show("main_menu")
        If menu_action = "_play"
            savegame_getmemoryslot(g_savegamecurrentslot)
            level = g_savegame\level
            game_time_ms = g_savegame\game_time_ms
            menu_finalize()
            FreeImage(loading_img)
            If level = 0
                level = 1
            EndIf
            readpreferences()
            applypreferences()
            creategame(level, game_time_ms, 0)
            rungame(30, 1, 1, 1)
            freegame()
            Graphics(800, 600, 16, 0)
            SetBuffer(BackBuffer())
            loading_img = LoadImage("gfx\menus\common\bg_loading.jpg")
        EndIf
    Until menu_action = "_quit"
    FreeImage(loading_img)
    soundsysoff()
    End()
    Return
