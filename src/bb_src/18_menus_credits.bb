; Auto-lifted from vog.exe RT_RCDATA/1111 — module 18_menus_credits (functions 582..600)

; === _fscrolltext_initialize @ 0x057390 (576 B) ===
Function scrolltext_initialize(step_delay_sec#, loop_scroll, text_x)
    Local line_text$
    Local line_index
    g_scrolltimer = New tscrollsets
    Restore BB_DATA_SCROLLTEXT_INITIALIZE
    Repeat
        line_text = ReadStrData$()
        If Lower(line_text) = "#end#"
            g_scrolltimer\loop_scroll = loop_scroll
            g_scrolltimer\text_x = text_x
            g_scrolltimer\step_delay_sec = step_delay_sec
            g_scrolltimer\last_tick_ms = MilliSecs()
            Return 1
        EndIf
        g_scrolltext = New tscrolltext
        g_scrolltext\line_text = line_text
        g_scrolltext\y = (GraphicsHeight() + (FontHeight() * line_index)) + 1
        line_index = line_index + 1
    Forever
End Function

; === _fscrolltext_update @ 0x0575d0 (816 B) ===
Function scrolltext_update()
    Local line_index
    If ((g_scrolltimer\step_delay_sec * 1000.0) + Float(g_scrolltimer\last_tick_ms)) < Float(MilliSecs())
        g_scrolltimer\last_tick_ms = MilliSecs()
        For g_scrolltext = Each tscrolltext
            g_scrolltext\y = g_scrolltext\y - 1
        Next
        g_scrolltext = Last tscrolltext
        If g_scrolltimer\loop_scroll <> 0
            If (Float(FontHeight()) * 0.1) > Float(g_scrolltext\y)
                line_index = 0
                For g_scrolltext = Each tscrolltext
                    g_scrolltext\y = (GraphicsHeight() + (FontHeight() * line_index)) + 1
                    line_index = line_index + 1
                Next
            EndIf
        ElseIf g_scrolltext\y = -1
            Return 1
        EndIf
    EndIf
    For g_scrolltext = Each tscrolltext
        Color(252, 168, 76)
        Text(g_scrolltimer\text_x, g_scrolltext\y, g_scrolltext\line_text, g_scrolltimer\text_x, 0)
    Next
    Return 0
End Function

; === _fscrolltext_finalize @ 0x057900 (112 B) ===
Function scrolltext_finalize()
    For g_scrolltext = Each tscrolltext
        Delete g_scrolltext
    Next
    Return 0
End Function

; === _fmenu_initialize @ 0x057970 (240 B) ===
Function menu_initialize()
    Local mode_exists
    mode_exists = GfxModeExists(800, 600, 16)
    If mode_exists = 0
        Return 0
    EndIf
    savegame_initialize((CurrentDir() + "savegame"), "vog.sav")
    chargecreditsimage()
    Return 1
End Function

; === _fmenu_fontsetup @ 0x057a60 (880 B) ===
Function menu_fontsetup()
    Local menu_info.tmenuinfo*
    Local unused_font_name
    Local prev_dir$
    Local unused_font_dir
    menu_info = First tmenuinfo
    If Str(unused_font_name) <> ""
        prev_dir = CurrentDir()
        ChangeDir("gfx")
        If menu_info\font_handle <> 0
            FreeFont(menu_info\font_handle)
        EndIf
        menu_info\font_handle = LoadFont(menu_info\font_name, menu_info\font_height, menu_info\font_bold, menu_info\font_italic, menu_info\font_underline)
        ChangeDir(prev_dir)
        If menu_info\font_handle = 0
            t_12 = (((msg("fontnotfound") + "") + Str(unused_font_dir)) + "\") + Str(unused_font_name)
            glruntimeerror(t_12)
        EndIf
        SetFont(menu_info\font_handle)
        Return 1
    EndIf
    Return 0
End Function

; === _fmenu_charge @ 0x057dd0 (7840 B) ===
Function menu_charge(target_menu$)
    Local menu_count
    Local menu_info.tmenuinfo*
    Local asset_dir$
    Local filename$
    Local center_pointer
    Local music_path$
    Local menu_idx
    Local menu_name$
    Local menu_root.tmenuroot*
    Local image_count
    Local button_count
    Local checkbox_count
    Local progressbar_count
    Local itembox_count
    Local image_idx
    Local menu_image.tmenuimage*
    Local button_idx
    Local menu_button.tmenubutton*
    Local checkbox_idx
    Local menu_checkbox.tmenucheckbox*
    Local progressbar_idx
    Local menu_progressbar.tmenuprogressbar*
    Local itembox_idx
    Local menu_itembox.tmenuitembox*
    Restore BB_DATA_MENU_CHARGE
    menu_count = ReadIntData()
    If menu_count < 1
        Return 0
    EndIf
    menu_info = New tmenuinfo
    menu_info\menu_count = menu_count
    asset_dir = ReadStrData$()
    filename = ReadStrData$()
    If filename <> ""
        menu_info\pointer_hit_img = menu_load_image((asset_dir + filename))
        HidePointer()
    Else
        ShowPointer()
    EndIf
    filename = ReadStrData$()
    menu_info\pointer_img = menu_load_image((asset_dir + filename))
    MaskImage(menu_info\pointer_img, 0, 0, 0)
    center_pointer = ReadIntData()
    If center_pointer <> 0
        MidHandle(menu_info\pointer_img)
    EndIf
    menu_info\font_name = ReadStrData$()
    menu_info\font_height = ReadIntData()
    menu_info\font_bold = ReadIntData()
    menu_info\font_italic = ReadIntData()
    menu_info\font_underline = ReadIntData()
    If target_menu = "ingame_options_menu"
        menu_info\font_height = 16
        menu_info\font_bold = 0
    EndIf
    menu_videocard_charge()
    menu_videomode_charge()
    menu_fontsetup()
    menu_info\text_r = ReadIntData()
    menu_info\text_g = ReadIntData()
    menu_info\text_b = ReadIntData()
    Color(menu_info\text_r, menu_info\text_g, menu_info\text_b)
    asset_dir = ReadStrData$()
    filename = ReadStrData$()
    music_path = ReadStrData$()
    If music_path <> ""
        music_path = asset_dir + music_path
    EndIf
    For menu_idx = 1 To menu_count
        If target_menu <> ""
            Repeat
                menu_name = ReadStrData$()
            Until menu_name = target_menu
        Else
            menu_name = ReadStrData$()
        EndIf
        menu_root = New tmenuroot
        menu_root\name = menu_name
        menu_root\x = ReadIntData()
        menu_root\y = ReadIntData()
        asset_dir = ReadStrData$()
        filename = ReadStrData$()
        image_count = ReadIntData()
        button_count = ReadIntData()
        checkbox_count = ReadIntData()
        progressbar_count = ReadIntData()
        itembox_count = ReadIntData()
        menu_root\bg_img = menu_load_image((asset_dir + filename))
        If image_count > 0
            For image_idx = 1 To image_count
                menu_image = New tmenuimage
                menu_image\name = ReadStrData$()
                menu_image\parent_menu = menu_root\name
                menu_image\x = ReadIntData()
                menu_image\y = ReadIntData()
                filename = ReadStrData$()
                menu_image\img = menu_load_image((asset_dir + filename))
                menu_image\visible = ReadIntData()
            Next
        EndIf
        If button_count > 0
            For button_idx = 1 To button_count
                menu_button = New tmenubutton
                menu_button\name = ReadStrData$()
                menu_button\parent_menu = menu_root\name
                menu_button\x = ReadIntData()
                menu_button\y = ReadIntData()
                filename = ReadStrData$()
                menu_button\img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                If filename = "="
                    menu_button\img_on = menu_button\img_off
                Else
                    menu_button\img_on = menu_load_image((asset_dir + filename))
                EndIf
                menu_button\hovered = 0
                menu_button\target_menu = ReadStrData$()
                menu_button\visible = ReadIntData()
                If Left(menu_button\target_menu, 1) = "!"
                    menu_button\target_menu = Right(menu_button\target_menu, (Len(menu_button\target_menu) - 1))
                EndIf
            Next
        EndIf
        If checkbox_count > 0
            For checkbox_idx = 1 To checkbox_count
                menu_checkbox = New tmenucheckbox
                menu_checkbox\name = ReadStrData$()
                menu_checkbox\parent_menu = menu_root\name
                menu_checkbox\x = ReadIntData()
                menu_checkbox\y = ReadIntData()
                filename = ReadStrData$()
                menu_checkbox\img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                menu_checkbox\img_on = menu_load_image((asset_dir + filename))
                menu_checkbox\checked = ReadIntData()
                menu_checkbox\enabled = ReadIntData()
                menu_checkbox\linked_bar = ReadStrData$()
                If (((menu_checkbox\name = "voice") Or (menu_checkbox\name = "music")) Or (menu_checkbox\name = "effect")) <> 0
                    menu_checkbox\enabled = g_sound\available
                    If menu_checkbox\enabled = 0
                        menu_checkbox\checked = 0
                    EndIf
                EndIf
            Next
        EndIf
        If progressbar_count > 0
            For progressbar_idx = 1 To progressbar_count
                menu_progressbar = New tmenuprogressbar
                menu_progressbar\name = ReadStrData$()
                menu_progressbar\parent_menu = menu_root\name
                menu_progressbar\dec_x = ReadIntData()
                menu_progressbar\dec_y = ReadIntData()
                filename = ReadStrData$()
                menu_progressbar\dec_img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                menu_progressbar\dec_img_on = menu_load_image((asset_dir + filename))
                menu_progressbar\dec_hovered = 0
                menu_progressbar\inc_x = ReadIntData()
                menu_progressbar\inc_y = ReadIntData()
                filename = ReadStrData$()
                menu_progressbar\inc_img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                menu_progressbar\inc_img_on = menu_load_image((asset_dir + filename))
                menu_progressbar\inc_hovered = 0
                menu_progressbar\min_value = ReadIntData()
                menu_progressbar\max_value = ReadIntData()
                menu_progressbar\value = ReadIntData()
                menu_progressbar\step_size = ReadIntData()
                menu_progressbar\show_value = ReadIntData()
                menu_progressbar\bar_r = ReadIntData()
                menu_progressbar\bar_g = ReadIntData()
                menu_progressbar\bar_b = ReadIntData()
                menu_progressbar\text_r = ReadIntData()
                menu_progressbar\text_g = ReadIntData()
                menu_progressbar\text_b = ReadIntData()
                menu_progressbar\linked_checkbox = ReadStrData$()
            Next
        EndIf
        If itembox_count > 0
            For itembox_idx = 1 To itembox_count
                menu_itembox = New tmenuitembox
                menu_itembox\name = ReadStrData$()
                menu_itembox\parent_menu = menu_root\name
                menu_itembox\dec_x = ReadIntData()
                menu_itembox\dec_y = ReadIntData()
                filename = ReadStrData$()
                menu_itembox\dec_img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                menu_itembox\dec_img_on = menu_load_image((asset_dir + filename))
                menu_itembox\dec_hovered = 0
                menu_itembox\inc_x = ReadIntData()
                menu_itembox\inc_y = ReadIntData()
                filename = ReadStrData$()
                menu_itembox\inc_img_off = menu_load_image((asset_dir + filename))
                filename = ReadStrData$()
                menu_itembox\inc_img_on = menu_load_image((asset_dir + filename))
                menu_itembox\inc_hovered = 0
                menu_itembox\text_x = ReadIntData()
                menu_itembox\text_y = ReadIntData()
                menu_itembox\min_index = 0
                menu_itembox\max_index = 0
                menu_itembox\selected_index = 0
                If menu_itembox\name = "videocard"
                    menu_itembox\min_index = 1
                    menu_itembox\max_index = CountGfxDrivers()
                    menu_itembox\selected_index = 1
                    menu_info\current_driver = 1
                EndIf
                If menu_itembox\name = "graphics"
                    menu_itembox\min_index = 1
                    menu_itembox\max_index = menu_info\video_mode_count
                    menu_itembox\selected_index = 1
                EndIf
            Next
        EndIf
        If target_menu <> ""
            If ((target_menu = "options_menu") Or (target_menu = "ingame_options_menu")) <> 0
                menu_loadconfig()
            EndIf
            If menu_root\name = target_menu
                Return 0
            EndIf
        EndIf
    Next
    menu_loadconfig()
    If music_path <> ""
        stopgmusic()
        playgmusic(music_path, 1.0)
    EndIf
    Return 0
End Function

; === _fmenu_load_image @ 0x059c70 (288 B) ===
Function menu_load_image(image_path$)
    Local img_handle
    img_handle = LoadImage(("" + image_path))
    If img_handle = 0
        t_4 = msg("imagenotfound") + image_path
        glruntimeerror(t_4)
    EndIf
    Return img_handle
End Function

; === _fmenu_show @ 0x059d90 (14928 B) ===
Function menu_show$(current_menu$)
    Local main_img_timer_ms
    Local menu_image.tmenuimage*
    Local credits_scrolling
    Local unused_credits_timer_ms
    Local credits_image.tcreditsimage*
    Local prev_menu$
    Local mouse_clicked
    Local menu_info.tmenuinfo*
    Local menu_root.tmenuroot*
    Local credits_timer_ms
    Local menu_button.tmenubutton*
    Local clicked_action$
    Local menu_checkbox.tmenucheckbox*
    Local other_checkbox.tmenucheckbox*
    Local menu_progressbar.tmenuprogressbar*
    Local bar_width#
    Local bar_half_width
    Local bar_height
    Local progressbar_name$
    Local menu_itembox.tmenuitembox*
    Local itembox_name$
    Local video_card.tvideocardlist*
    Local driver_changed
    Local video_mode.tvideomodelist*
    Local action_name$
    main_img_timer_ms = MilliSecs()
    menu_image = First tmenuimage
    credits_scrolling = 0
    unused_credits_timer_ms = MilliSecs()
    credits_image = First tcreditsimage
    If current_menu = "main_menu"
        stopgmusic()
        playgmusic("sfx\bgm\intro.ogg", 1.0)
    EndIf
    Repeat
        Cls()
        prev_menu = current_menu
        mouse_clicked = MouseHit(1)
        menu_info = First tmenuinfo
        For menu_root = Each tmenuroot
            If Lower(menu_root\name) = Lower(current_menu)
                If ImageWidth(menu_root\bg_img) <> GraphicsWidth()
                    menu_info\origin_x = (GraphicsWidth() - ImageWidth(menu_root\bg_img)) Sar 1
                    menu_info\origin_y = (GraphicsHeight() - ImageHeight(menu_root\bg_img)) Sar 1
                    Origin(menu_info\origin_x, menu_info\origin_y)
                EndIf
                DrawBlock(menu_root\bg_img, menu_root\x, menu_root\y, 0)
                Exit
            EndIf
        Next
        If menu_root\name = "credits_menu"
            If credits_scrolling = 0
                scrolltext_initialize(0.02, 1, 580)
                credits_scrolling = 1
                stopgmusic()
                playgmusic("sfx\bgm\ingame.ogg", 1.0)
            EndIf
            DrawBlock(credits_image\top_img, credits_image\top_x, credits_image\top_y, 0)
            DrawBlock(credits_image\bottom_img, credits_image\bottom_x, credits_image\bottom_y, 0)
            If MilliSecs() > (credits_timer_ms + 5000)
                credits_timer_ms = MilliSecs()
                credits_image = After credits_image
                If credits_image = Null
                    credits_image = First tcreditsimage
                EndIf
            EndIf
        EndIf
        If menu_root\name = "main_menu"
            DrawBlock(menu_image\img, menu_image\x, menu_image\y, 0)
            If MilliSecs() > (main_img_timer_ms + 3000)
                menu_image = After menu_image
                If menu_image = Null
                    menu_image = First tmenuimage
                EndIf
                main_img_timer_ms = MilliSecs()
            EndIf
        EndIf
        If menu_root\name = "history_menu"
            For menu_button = Each tmenubutton
                If Left(Lower(menu_button\name), 5) = "story"
                    savegame_getmemoryslot(g_savegamecurrentslot)
                    If Int(Mid(menu_button\name, 8, 2)) <= g_savegame\level
                        menu_button\visible = 1
                    Else
                        menu_button\visible = 0
                    EndIf
                EndIf
            Next
        EndIf
        clicked_action = ""
        For menu_button = Each tmenubutton
            If menu_button\parent_menu = menu_root\name
                If menu_button\visible <> 0
                    If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_button\img_off, menu_button\x, menu_button\y, 0) <> 0
                        menu_button\hovered = 1
                        If mouse_clicked <> 0
                            If menu_button\target_menu = ""
                                clicked_action = menu_button\name
                            Else
                                current_menu = menu_button\target_menu
                            EndIf
                            FlushMouse()
                        EndIf
                    Else
                        menu_button\hovered = 0
                    EndIf
                    If menu_button\hovered <> 0
                        DrawBlock(menu_button\img_on, menu_button\x, menu_button\y, 0)
                    Else
                        DrawBlock(menu_button\img_off, menu_button\x, menu_button\y, 0)
                    EndIf
                EndIf
            EndIf
        Next
        For menu_checkbox = Each tmenucheckbox
            If menu_checkbox\parent_menu = menu_root\name
                If menu_checkbox\enabled <> 0
                    If menu_checkbox\checked <> 0
                        If (ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_checkbox\img_on, menu_checkbox\x, menu_checkbox\y, 0) And mouse_clicked) <> 0
                            If Left(menu_checkbox\name, 4) <> "slot"
                                menu_checkbox\checked = 0
                            EndIf
                        EndIf
                    ElseIf (ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_checkbox\img_off, menu_checkbox\x, menu_checkbox\y, 0) And mouse_clicked) <> 0
                        If Left(menu_checkbox\name, 4) = "slot"
                            If menu_checkbox\checked = 0
                                For other_checkbox = Each tmenucheckbox
                                    If Left(other_checkbox\name, 4) = "slot"
                                        If other_checkbox\name <> menu_checkbox\name
                                            other_checkbox\checked = 0
                                        EndIf
                                    EndIf
                                Next
                            EndIf
                            g_savegamecurrentslot = Int(Mid(menu_checkbox\name, 5, 2))
                        EndIf
                        menu_checkbox\checked = 1
                    EndIf
                EndIf
                If menu_checkbox\checked <> 0
                    DrawBlock(menu_checkbox\img_on, menu_checkbox\x, menu_checkbox\y, 0)
                Else
                    DrawBlock(menu_checkbox\img_off, menu_checkbox\x, menu_checkbox\y, 0)
                EndIf
                If Left(menu_checkbox\name, 4) = "slot"
                    savegame_getmemoryslot(Int(Mid(menu_checkbox\name, 5, 2)))
                    __bbStrRelease(savegame_getgametime(g_savegame\game_time_ms))
                    t_78 = savegame_getgametime(g_savegame\game_time_ms) + ", "
                    Text(menu_checkbox\x + 4, menu_checkbox\y + 6, ((t_78 + savegame_getlevelname(g_savegame\level)) + ", ") + Str(g_savegame\level), 0, 0)
                EndIf
            EndIf
            If ((menu_checkbox\linked_bar <> "") And (menu_checkbox\parent_menu = current_menu)) <> 0
                For menu_progressbar = Each tmenuprogressbar
                    If ((menu_progressbar\parent_menu = current_menu) And (menu_progressbar\name = menu_checkbox\linked_bar)) <> 0
                        If menu_checkbox\checked = 0
                            menu_progressbar\value = 0
                        EndIf
                        Exit
                    EndIf
                Next
            EndIf
        Next
        For menu_progressbar = Each tmenuprogressbar
            If menu_progressbar\parent_menu = menu_root\name
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_progressbar\dec_img_off, menu_progressbar\dec_x, menu_progressbar\dec_y, 0) <> 0
                    menu_progressbar\dec_hovered = 1
                Else
                    menu_progressbar\dec_hovered = 0
                EndIf
                If menu_progressbar\dec_hovered <> 0
                    DrawBlock(menu_progressbar\dec_img_on, menu_progressbar\dec_x, menu_progressbar\dec_y, 0)
                    If mouse_clicked <> 0
                        menu_progressbar\value = menu_progressbar\value - menu_progressbar\step_size
                        If menu_progressbar\value <= menu_progressbar\min_value
                            menu_progressbar\value = menu_progressbar\min_value
                            If menu_progressbar\linked_checkbox <> ""
                                For menu_checkbox = Each tmenucheckbox
                                    If menu_checkbox\name = menu_progressbar\linked_checkbox
                                        menu_checkbox\checked = 0
                                        Exit
                                    EndIf
                                Next
                            EndIf
                        EndIf
                    EndIf
                Else
                    DrawBlock(menu_progressbar\dec_img_off, menu_progressbar\dec_x, menu_progressbar\dec_y, 0)
                EndIf
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_progressbar\inc_img_off, menu_progressbar\inc_x, menu_progressbar\inc_y, 0) <> 0
                    menu_progressbar\inc_hovered = 1
                Else
                    menu_progressbar\inc_hovered = 0
                EndIf
                If menu_progressbar\inc_hovered <> 0
                    DrawBlock(menu_progressbar\inc_img_on, menu_progressbar\inc_x, menu_progressbar\inc_y, 0)
                    If mouse_clicked <> 0
                        menu_progressbar\value = menu_progressbar\value + menu_progressbar\step_size
                        If menu_progressbar\value > menu_progressbar\max_value
                            menu_progressbar\value = menu_progressbar\max_value
                        EndIf
                    EndIf
                Else
                    DrawBlock(menu_progressbar\inc_img_off, menu_progressbar\inc_x, menu_progressbar\inc_y, 0)
                EndIf
                If menu_progressbar\value > 0
                    bar_width = Float(((menu_progressbar\inc_x - menu_progressbar\dec_x) - ImageWidth(menu_progressbar\dec_img_off)))
                    bar_half_width = Int((bar_width / 2.0))
                    bar_height = ImageHeight(menu_progressbar\dec_img_off)
                    bar_width = (bar_width / Float(menu_progressbar\max_value)) * Float(menu_progressbar\value)
                    Color(menu_progressbar\bar_r, menu_progressbar\bar_g, menu_progressbar\bar_b)
                    Rect(menu_progressbar\dec_x + ImageWidth(menu_progressbar\dec_img_off), menu_progressbar\dec_y, Int(bar_width), bar_height, 1)
                    If menu_progressbar\show_value <> 0
                        Color(menu_progressbar\text_r, menu_progressbar\text_g, menu_progressbar\text_b)
                        Text(menu_progressbar\dec_x + bar_half_width, menu_progressbar\dec_y, Str(menu_progressbar\value), 0, 0)
                    EndIf
                EndIf
                progressbar_name = menu_progressbar\name
                Select progressbar_name
                    Case "musicvolume"
                        If menu_progressbar\parent_menu = current_menu
                            gmusicvolume(Float(menu_progressbar\value) / 100.0)
                        EndIf
                    Case "effectvolume"
                        If menu_progressbar\parent_menu = current_menu
                            gsoundgroupvolume(1, Float(menu_progressbar\value) / 100.0)
                        EndIf
                End Select
            EndIf
        Next
        For menu_itembox = Each tmenuitembox
            If menu_itembox\parent_menu = menu_root\name
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_itembox\dec_img_off, menu_itembox\dec_x, menu_itembox\dec_y, 0) <> 0
                    menu_itembox\dec_hovered = 1
                Else
                    menu_itembox\dec_hovered = 0
                EndIf
                If menu_itembox\dec_hovered <> 0
                    DrawBlock(menu_itembox\dec_img_on, menu_itembox\dec_x, menu_itembox\dec_y, 0)
                    If mouse_clicked <> 0
                        menu_itembox\selected_index = menu_itembox\selected_index - 1
                        If menu_itembox\selected_index < menu_itembox\min_index
                            menu_itembox\selected_index = menu_itembox\min_index
                        EndIf
                    EndIf
                Else
                    DrawBlock(menu_itembox\dec_img_off, menu_itembox\dec_x, menu_itembox\dec_y, 0)
                EndIf
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, menu_itembox\inc_img_off, menu_itembox\inc_x, menu_itembox\inc_y, 0) <> 0
                    menu_itembox\inc_hovered = 1
                Else
                    menu_itembox\inc_hovered = 0
                EndIf
                If menu_itembox\inc_hovered <> 0
                    DrawBlock(menu_itembox\inc_img_on, menu_itembox\inc_x, menu_itembox\inc_y, 0)
                    If mouse_clicked <> 0
                        menu_itembox\selected_index = menu_itembox\selected_index + 1
                        If menu_itembox\selected_index > menu_itembox\max_index
                            menu_itembox\selected_index = menu_itembox\max_index
                        EndIf
                    EndIf
                Else
                    DrawBlock(menu_itembox\inc_img_off, menu_itembox\inc_x, menu_itembox\inc_y, 0)
                EndIf
            EndIf
            If ((current_menu = "options_menu") Or (current_menu = "ingame_options_menu")) <> 0
                itembox_name = menu_itembox\name
                Select itembox_name
                    Case "videocard"
                        For video_card = Each tvideocardlist
                            If ((video_card\driver_index = menu_itembox\selected_index) And (menu_itembox\parent_menu = current_menu)) <> 0
                                Color(menu_info\text_r, menu_info\text_g, menu_info\text_b)
                                Text(menu_itembox\text_x, menu_itembox\text_y, video_card\driver_name, 0, 0)
                                driver_changed = 0
                                If menu_info\current_driver <> video_card\driver_index
                                    SetGfxDriver(video_card\driver_index)
                                    menu_info\current_driver = video_card\driver_index
                                    menu_videomode_charge()
                                    driver_changed = 1
                                EndIf
                                Exit
                            EndIf
                        Next
                    Case "graphics"
                        If driver_changed <> 0
                            menu_itembox\selected_index = 1
                        EndIf
                        For video_mode = Each tvideomodelist
                            If ((video_mode\list_index = menu_itembox\selected_index) And (menu_itembox\parent_menu = current_menu)) <> 0
                                Color(menu_info\text_r, menu_info\text_g, menu_info\text_b)
                                Text(menu_itembox\text_x, menu_itembox\text_y, ((((Str(video_mode\width) + "x") + Str(video_mode\height)) + " ") + Str(video_mode\depth)) + "bits de cor", 0, 0)
                                Exit
                            EndIf
                        Next
                End Select
            EndIf
        Next
        If clicked_action <> ""
            action_name = clicked_action
            Select action_name
                Case "quit"
                    If popup_message(msg("exitgame"), "question") <> 0
                        Return "_quit"
                    EndIf
                Case "save_option"
                    menu_saveconfig(current_menu)
                    If current_menu = "options_menu"
                        t_154 = msg("saveconfig")
                        popup_message(t_154, "ok")
                    Else
                        t_156 = msg("saveconfigongame")
                        popup_message(t_156, "ok")
                    EndIf
                Case "restore_option"
                    menu_loadconfig()
                    t_159 = msg("restoreconfig")
                    popup_message(t_159, "ok")
                Case "del_game"
                    If popup_message(msg("removegame"), "question") <> 0
                        savegame_putslot(g_savegamecurrentslot, 0, 0)
                        t_164 = msg("removegameok")
                        popup_message(t_164, "ok")
                    EndIf
                Case "play_game"
                    stopgmusic()
                    Return "_play"
                Case "credits_exit"
                    scrolltext_finalize()
                    credits_scrolling = 0
                    current_menu = "main_menu"
                    stopgmusic()
                    playgmusic("sfx\bgm\intro.ogg", 1.0)
                Case "read_all"
                    For menu_button = Each tmenubutton
                        If Left(menu_button\name, 6) = "story."
                            If menu_button\visible <> 0
                                stopgmusic()
                                If Mid(menu_button\name, 8, 2) = "10"
                                    hqplayer_play("gfx\hqs\story.s10")
                                    hqplayer_play("gfx\hqs\story.s11")
                                Else
                                    hqplayer_play(("gfx\hqs\" + menu_button\name))
                                EndIf
                            EndIf
                            menu_fontsetup()
                            stopgmusic()
                            playgmusic("sfx\bgm\intro.ogg", 1.0)
                        EndIf
                    Next
                Case "abandon_game"
                    If popup_message(msg("abandongame"), "question") <> 0
                        Return "_abandon"
                    EndIf
                Case "resume_game"
                    Return "_resume"
            End Select
            If Left(clicked_action, 6) = "story."
                stopgmusic()
                If Mid(clicked_action, 8, 2) = "10"
                    hqplayer_play("gfx\hqs\story.s10")
                    hqplayer_play("gfx\hqs\story.s11")
                Else
                    hqplayer_play(("gfx\hqs\" + clicked_action))
                EndIf
                menu_fontsetup()
                stopgmusic()
                playgmusic("sfx\bgm\intro.ogg", 1.0)
            EndIf
        EndIf
        If credits_scrolling <> 0
            scrolltext_update()
        EndIf
        If menu_info\pointer_hit_img <> 0
            DrawImage(menu_info\pointer_hit_img, MouseX(), MouseY(), 0)
            DrawImage(menu_info\pointer_img, MouseX(), MouseY(), 0)
        EndIf
        Flip(1)
    Forever
End Function

; === _fmenu_saveconfig @ 0x05d7e0 (4752 B) ===
Function menu_saveconfig(menu_name$)
    Local menu_itembox.tmenuitembox*
    Local video_mode.tvideomodelist*
    Local menu_checkbox.tmenucheckbox*
    Local menu_progressbar.tmenuprogressbar*
    For menu_itembox = Each tmenuitembox
        If ((menu_itembox\name = "videocard") And (menu_itembox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Graphics", "VideoCard", Str(menu_itembox\selected_index))
        EndIf
        If ((menu_itembox\name = "graphics") And (menu_itembox\parent_menu = menu_name)) <> 0
            For video_mode = Each tvideomodelist
                If video_mode\list_index = menu_itembox\selected_index
                    writeinivalue("VOG", "Graphics", "Mode", ((((Str(video_mode\width) + "x") + Str(video_mode\height)) + "x") + Str(video_mode\depth)))
                    Exit
                EndIf
            Next
        EndIf
    Next
    For menu_checkbox = Each tmenucheckbox
        If ((menu_checkbox\name = "subtitle") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Graphics", "Subtitle", Str(menu_checkbox\checked))
            g_hq_subtitle = menu_checkbox\checked
        EndIf
        If ((menu_checkbox\name = "detailmap") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Graphics", "DetailMap", Str(menu_checkbox\checked))
        EndIf
        If ((menu_checkbox\name = "mirror") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Graphics", "Mirror", Str(menu_checkbox\checked))
        EndIf
    Next
    For menu_checkbox = Each tmenucheckbox
        If ((menu_checkbox\name = "voice") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Audio", "Voice", Str(menu_checkbox\checked))
            g_hq_sound = menu_checkbox\checked
        EndIf
        If ((menu_checkbox\name = "music") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Audio", "Music", Str(menu_checkbox\checked))
        EndIf
        If ((menu_checkbox\name = "effect") And (menu_checkbox\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Audio", "Effects", Str(menu_checkbox\checked))
        EndIf
    Next
    For menu_progressbar = Each tmenuprogressbar
        If ((menu_progressbar\name = "musicvolume") And (menu_progressbar\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Audio", "MusicVolume", Str(menu_progressbar\value))
        EndIf
        If ((menu_progressbar\name = "effectvolume") And (menu_progressbar\parent_menu = menu_name)) <> 0
            writeinivalue("VOG", "Audio", "EffectsVolume", Str(menu_progressbar\value))
        EndIf
    Next
    Return 0
End Function

; === _fmenu_loadconfig @ 0x05ea70 (4240 B) ===
Function menu_loadconfig()
    Local menu_info.tmenuinfo*
    Local menu_itembox.tmenuitembox*
    Local mode_str$
    Local video_mode.tvideomodelist*
    Local menu_checkbox.tmenucheckbox*
    Local menu_progressbar.tmenuprogressbar*
    If FileType("vog.ini") = 0
        Return 0
    EndIf
    menu_info = First tmenuinfo
    For menu_itembox = Each tmenuitembox
        If menu_itembox\name = "videocard"
            menu_itembox\selected_index = Int(readinivalue("VOG", "Graphics", "VideoCard", "1"))
            menu_info\current_driver = menu_itembox\selected_index
            If menu_itembox\selected_index > CountGfxDrivers()
                menu_itembox\selected_index = 1
                SetGfxDriver(1)
                menu_videomode_charge()
            EndIf
        EndIf
        If menu_itembox\name = "graphics"
            mode_str = readinivalue("VOG", "Graphics", "Mode", "640x480x16")
            parsestring(mode_str, "x")
            For video_mode = Each tvideomodelist
                If (((Str(video_mode\width) = gparsedstr(0)) And (Str(video_mode\height) = gparsedstr(1))) And (Str(video_mode\depth) = gparsedstr(2))) <> 0
                    menu_itembox\selected_index = video_mode\list_index
                    Exit
                EndIf
            Next
        EndIf
    Next
    For menu_checkbox = Each tmenucheckbox
        If menu_checkbox\name = "subtitle"
            menu_checkbox\checked = Int(readinivalue("VOG", "Graphics", "Subtitle", "1"))
            g_hq_subtitle = menu_checkbox\checked
        EndIf
        If menu_checkbox\name = "detailmap"
            menu_checkbox\checked = Int(readinivalue("VOG", "Graphics", "DetailMap", "1"))
        EndIf
        If menu_checkbox\name = "mirror"
            menu_checkbox\checked = Int(readinivalue("VOG", "Graphics", "Mirror", "1"))
        EndIf
    Next
    For menu_checkbox = Each tmenucheckbox
        If menu_checkbox\name = "voice"
            menu_checkbox\checked = Int(readinivalue("VOG", "Audio", "Voice", "1"))
            If g_sound\available = 0
                menu_checkbox\checked = 0
            EndIf
            g_hq_sound = menu_checkbox\checked
        EndIf
        If menu_checkbox\name = "music"
            menu_checkbox\checked = Int(readinivalue("VOG", "Audio", "Music", "1"))
            If g_sound\available = 0
                menu_checkbox\checked = 0
            EndIf
        EndIf
        If menu_checkbox\name = "effect"
            menu_checkbox\checked = Int(readinivalue("VOG", "Audio", "Effects", "1"))
            If g_sound\available = 0
                menu_checkbox\checked = 0
            EndIf
        EndIf
    Next
    For menu_progressbar = Each tmenuprogressbar
        If menu_progressbar\name = "musicvolume"
            menu_progressbar\value = Int(readinivalue("VOG", "Audio", "MusicVolume", "80"))
            If g_sound\available = 0
                menu_progressbar\value = 0
            EndIf
        EndIf
        If menu_progressbar\name = "effectvolume"
            menu_progressbar\value = Int(readinivalue("VOG", "Audio", "EffectsVolume", "90"))
            If g_sound\available = 0
                menu_progressbar\value = 0
            EndIf
        EndIf
    Next
    Return 0
End Function

; === _fpopup_message @ 0x05fb00 (3328 B) ===
Function popup_message(message_text$, popup_type$)
    Local popup_dir$
    Local bg_img
    Local menu_info.tmenuinfo*
    Local popup_x
    Local popup_y
    Local load_popup_type$
    Local yes_btn_off_img
    Local yes_btn_on_img
    Local no_btn_off_img
    Local no_btn_on_img
    Local ok_btn_off_img
    Local ok_btn_on_img
    Local screen_capture_img
    Local mouse_clicked
    Local loop_popup_type$
    Local line_idx
    Local text_x
    popup_dir = "gfx\menus\popup\"
    bg_img = menu_load_image((popup_dir + "bg_popup.jpg"))
    menu_info = First tmenuinfo
    popup_x = ((GraphicsWidth() - ImageWidth(bg_img)) Sar 1) - menu_info\origin_x
    popup_y = ((GraphicsHeight() - ImageHeight(bg_img)) Sar 1) - menu_info\origin_y
    load_popup_type = popup_type
    Select load_popup_type
        Case "question"
            yes_btn_off_img = menu_load_image((popup_dir + "button_02_off.jpg"))
            yes_btn_on_img = menu_load_image((popup_dir + "button_02_on.jpg"))
            no_btn_off_img = menu_load_image((popup_dir + "button_03_off.jpg"))
            no_btn_on_img = menu_load_image((popup_dir + "button_03_on.jpg"))
        Case "ok"
            ok_btn_off_img = menu_load_image((popup_dir + "button_01_off.jpg"))
            ok_btn_on_img = menu_load_image((popup_dir + "button_01_on.jpg"))
    End Select
    screen_capture_img = CreateImage(GraphicsWidth(), GraphicsHeight(), 1)
    GrabImage(screen_capture_img, 0, 0, 0)
    menu_info = First tmenuinfo
    Repeat
        DrawBlock(screen_capture_img, 0, 0, 0)
        DrawBlock(bg_img, popup_x, popup_y, 0)
        mouse_clicked = MouseHit(1)
        loop_popup_type = popup_type
        Select loop_popup_type
            Case "question"
                DrawBlock(yes_btn_off_img, popup_x + 51, popup_y + 119, 0)
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, yes_btn_off_img, (popup_x + 51), (popup_y + 119), 0) <> 0
                    DrawBlock(yes_btn_on_img, popup_x + 51, popup_y + 119, 0)
                    If mouse_clicked <> 0
                        FreeImage(screen_capture_img)
                        FreeImage(bg_img)
                        FreeImage(yes_btn_off_img)
                        FreeImage(yes_btn_on_img)
                        FreeImage(no_btn_off_img)
                        FreeImage(no_btn_on_img)
                        Return 1
                    EndIf
                EndIf
                DrawBlock(no_btn_off_img, popup_x + 160, popup_y + 119, 0)
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, no_btn_off_img, (popup_x + 160), (popup_y + 119), 0) <> 0
                    DrawBlock(no_btn_on_img, popup_x + 160, popup_y + 119, 0)
                    If mouse_clicked <> 0
                        FreeImage(screen_capture_img)
                        FreeImage(bg_img)
                        FreeImage(yes_btn_off_img)
                        FreeImage(yes_btn_on_img)
                        FreeImage(no_btn_off_img)
                        FreeImage(no_btn_on_img)
                        Return 0
                    EndIf
                EndIf
            Case "ok"
                DrawBlock(ok_btn_off_img, popup_x + 122, popup_y + 119, 0)
                If ImagesCollide(menu_info\pointer_hit_img, MouseX(), MouseY(), 0, ok_btn_off_img, (popup_x + 122), (popup_y + 119), 0) <> 0
                    DrawBlock(ok_btn_on_img, popup_x + 122, popup_y + 119, 0)
                    If mouse_clicked <> 0
                        FreeImage(screen_capture_img)
                        FreeImage(bg_img)
                        FreeImage(ok_btn_off_img)
                        FreeImage(ok_btn_on_img)
                        Return 0
                    EndIf
                EndIf
        End Select
        parsestring(message_text, "|")
        For line_idx = 0 To gnumparsed
            text_x = StringWidth(gparsedstr(line_idx))
            text_x = ((320 - text_x) Sar 1) + popup_x
            Text(text_x, (popup_y + 40) + (FontHeight() * line_idx), gparsedstr(line_idx), 0, 0)
        Next
        If menu_info\pointer_hit_img <> 0
            DrawImage(menu_info\pointer_hit_img, MouseX(), MouseY(), 0)
            DrawImage(menu_info\pointer_img, MouseX(), MouseY(), 0)
        EndIf
        Flip(1)
    Forever
End Function

; === _fmenu_changebuttonvisible @ 0x060800 (304 B) ===
Function menu_changebuttonvisible(button_name$, visible)
    Local menu_button.tmenubutton*
    For menu_button = Each tmenubutton
        If menu_button\name = button_name
            menu_button\visible = visible
            Return 0
        EndIf
    Next
    Return 0
End Function

; === _fmenu_finalize @ 0x060930 (1632 B) ===
Function menu_finalize()
    Local video_card.tvideocardlist*
    Local video_mode.tvideomodelist*
    Local menu_info.tmenuinfo*
    Local menu_root.tmenuroot*
    Local menu_image.tmenuimage*
    Local menu_button.tmenubutton*
    Local menu_checkbox.tmenucheckbox*
    Local menu_progressbar.tmenuprogressbar*
    Local menu_itembox.tmenuitembox*
    Local credits_image.tcreditsimage*
    savegame_finalize()
    For video_card = Each tvideocardlist
        Delete video_card
    Next
    For video_mode = Each tvideomodelist
        Delete video_mode
    Next
    For menu_info = Each tmenuinfo
        FreeImage(menu_info\pointer_hit_img)
        FreeImage(menu_info\pointer_img)
        FreeFont(menu_info\font_handle)
        Delete menu_info
    Next
    For menu_root = Each tmenuroot
        FreeImage(menu_root\bg_img)
        Delete menu_root
    Next
    For menu_image = Each tmenuimage
        FreeImage(menu_image\img)
        Delete menu_image
    Next
    For menu_button = Each tmenubutton
        FreeImage(menu_button\img_off)
        FreeImage(menu_button\img_on)
        Delete menu_button
    Next
    For menu_checkbox = Each tmenucheckbox
        FreeImage(menu_checkbox\img_off)
        FreeImage(menu_checkbox\img_on)
        Delete menu_checkbox
    Next
    For menu_progressbar = Each tmenuprogressbar
        FreeImage(menu_progressbar\dec_img_off)
        FreeImage(menu_progressbar\dec_img_on)
        FreeImage(menu_progressbar\inc_img_off)
        FreeImage(menu_progressbar\inc_img_on)
        Delete menu_progressbar
    Next
    For menu_itembox = Each tmenuitembox
        FreeImage(menu_itembox\dec_img_off)
        FreeImage(menu_itembox\dec_img_on)
        FreeImage(menu_itembox\inc_img_off)
        FreeImage(menu_itembox\inc_img_on)
        Delete menu_itembox
    Next
    For credits_image = Each tcreditsimage
        FreeImage(credits_image\top_img)
        FreeImage(credits_image\bottom_img)
        Delete credits_image
    Next
    Origin(0, 0)
    Return 0
End Function

; === _fmenu_videocard_charge @ 0x060f90 (256 B) ===
Function menu_videocard_charge()
    Local driver_index
    Local video_card.tvideocardlist*
    For driver_index = 1 To CountGfxDrivers()
        video_card = New tvideocardlist
        video_card\driver_index = driver_index
        video_card\driver_name = GfxDriverName(driver_index)
    Next
    Return
End Function

; === _fmenu_videomode_charge @ 0x061090 (736 B) ===
Function menu_videomode_charge()
    Local video_mode.tvideomodelist*
    Local mode_count
    Local gfx_mode_index
    Local menu_info.tmenuinfo*
    For video_mode = Each tvideomodelist
        Delete video_mode
    Next
    mode_count = 0
    For gfx_mode_index = 1 To CountGfxModes()
        If ((((GfxModeWidth(gfx_mode_index) = 640) And (GfxModeHeight(gfx_mode_index) = 480)) Or (GfxModeWidth(gfx_mode_index) = 800)) Or (GfxModeWidth(gfx_mode_index) = 1024)) <> 0
            mode_count = mode_count + 1
            video_mode = New tvideomodelist
            video_mode\list_index = mode_count
            video_mode\gfx_mode_index = gfx_mode_index
            video_mode\width = GfxModeWidth(gfx_mode_index)
            video_mode\height = GfxModeHeight(gfx_mode_index)
            video_mode\depth = GfxModeDepth(gfx_mode_index)
        EndIf
    Next
    menu_info = First tmenuinfo
    menu_info\video_mode_count = mode_count
    Return 0
End Function

; === _fmenu_showmovie @ 0x061370 (400 B) ===
Function menu_showmovie(movie_path$)
    Local movie_handle
    movie_handle = OpenMovie(movie_path)
    If movie_handle = 0
        t_3 = msg("movienotfound") + movie_path
        glruntimeerror(t_3)
    EndIf
    While MoviePlaying(movie_handle) <> 0
        If KeyHit(1) <> 0
            Exit
        EndIf
        DrawMovie(movie_handle, 0, 0, -1, -1)
        Flip(1)
    Wend
    CloseMovie(movie_handle)
    Return 0
End Function

; === _fmenu_showeastermovie @ 0x061500 (656 B) ===
Function menu_showeastermovie()
    Local movie_handle
    Local unused_movie_path
    Local screen_capture_img
    If iscd_inserted() = 0
        Return 0
    EndIf
    movie_handle = OpenMovie((g_drive_letter + "\setup.glp"))
    If movie_handle = 0
        t_6 = msg("movienotfound") + Str(unused_movie_path)
        glruntimeerror(t_6)
    EndIf
    screen_capture_img = CreateImage(GraphicsWidth(), GraphicsHeight(), 1)
    GrabImage(screen_capture_img, 0, 0, 0)
    While MoviePlaying(movie_handle) <> 0
        If KeyHit(1) <> 0
            Exit
        EndIf
        DrawBlock(screen_capture_img, 0, 0, 0)
        DrawMovie(movie_handle, ((GraphicsWidth() - 320) Sar 1), ((GraphicsHeight() - 213) Sar 1), -1, -1)
        Flip(1)
    Wend
    CloseMovie(movie_handle)
    FreeImage(screen_capture_img)
    Return 1
End Function

; === _fsavescreenshot @ 0x061790 (224 B) ===
Function savescreenshot()
    Local filename$
    filename = getseqfilename("sshot", ".bmp")
    t_2 = FrontBuffer()
    SaveBuffer(t_2, filename)
    Return
End Function

; === _fchargecreditsimage @ 0x061870 (704 B) ===
Function chargecreditsimage()
    Local credits_image.tcreditsimage*
    Local credit_idx
    Local image_file$
    For credits_image = Each tcreditsimage
        FreeImage(credits_image\top_img)
        FreeImage(credits_image\bottom_img)
        Delete credits_image
    Next
    Restore BB_DATA_CHARGECREDITSIMAGE
    For credit_idx = 1 To 9
        credits_image = New tcreditsimage
        image_file = ReadStrData$()
        credits_image\top_img = menu_load_image(("gfx\menus\credits\" + image_file))
        credits_image\top_x = ReadIntData()
        credits_image\top_y = ReadIntData()
        image_file = ReadStrData$()
        credits_image\bottom_img = menu_load_image(("gfx\menus\credits\" + image_file))
        credits_image\bottom_x = ReadIntData()
        credits_image\bottom_y = ReadIntData()
    Next
    Return
End Function
