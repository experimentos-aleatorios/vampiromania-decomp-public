; Auto-lifted from vog.exe RT_RCDATA/1111 — module 20_vcr_controls_app (functions 621..638)

; === _fvcrplaying @ 0x067680 (64 B) ===
Function vcrplaying()
    Return g_vcr\state = 2
End Function

; === _fvcr_record @ 0x0676c0 (864 B) ===
Function vcr_record(file_path$, level, game_time_ms, flags)
    If g_vcr\state = 0
        g_vcr\file = WriteFile(file_path)
        If g_vcr\file <> 0
            g_vcr\state = 1
            g_vcr\flags = flags
            WriteByte(g_vcr\file, Asc("V"))
            WriteByte(g_vcr\file, Asc("M"))
            WriteByte(g_vcr\file, Asc("N"))
            WriteByte(g_vcr\file, Asc("D"))
            WriteInt(g_vcr\file, 3)
            WriteInt(g_vcr\file, g_vcr\flags)
            WriteInt(g_vcr\file, g_iscrwidth)
            WriteInt(g_vcr\file, g_iscrheight)
            WriteByte(g_vcr\file, level)
            WriteInt(g_vcr\file, game_time_ms)
            WriteInt(g_vcr\file, g_game\rng_seed)
            Return 1
        EndIf
    EndIf
    Return 0
End Function

; === _fvcr_play @ 0x067a20 (1376 B) ===
Function vcr_play(file_path$)
    Local magic$
    Local version
    Local scr_width
    Local scr_height
    Local level
    Local game_time_ms
    Local rng_seed
    If g_vcr\state = 0
        g_vcr\file = ReadFile(file_path)
        If g_vcr\file <> 0
            magic = ""
            magic = magic + Chr(ReadByte(g_vcr\file))
            magic = magic + Chr(ReadByte(g_vcr\file))
            magic = magic + Chr(ReadByte(g_vcr\file))
            magic = magic + Chr(ReadByte(g_vcr\file))
            version = ReadInt(g_vcr\file)
            If ((magic <> "VMND") Or (version <> 3)) <> 0
                CloseFile(g_vcr\file)
                Return 0
            EndIf
            g_vcr\state = 2
            g_vcr\flags = ReadInt(g_vcr\file)
            scr_width = ReadInt(g_vcr\file)
            scr_height = ReadInt(g_vcr\file)
            level = ReadByte(g_vcr\file)
            game_time_ms = ReadInt(g_vcr\file)
            rng_seed = ReadInt(g_vcr\file)
            readpreferences()
            g_iscrwidth = scr_width
            g_iscrheight = scr_height
            applypreferences()
            creategame(level, game_time_ms, rng_seed)
            Return 1
        EndIf
    EndIf
    Return 0
End Function

; === _fvcr_startframe @ 0x067f80 (4400 B) ===
Function vcr_startframe()
    Local cheat_matched
    Local cheat_code$
    Local avatar_idx
    Local cur_avatar.avatar*
    If g_vcr\state = 2
        If Eof(g_vcr\file) = 0
            loadcontrols(g_vcr\file, g_vcr\flags And 1)
        Else
            vcr_stop()
            Return 0
        EndIf
    Else
        grabcontrols()
    EndIf
    If g_controls\key_char <> 0
        g_controls\cheat_buffer = g_controls\cheat_buffer + Lower(Chr(g_controls\key_char))
        cheat_matched = 0
        If Instr("\soumuitotanga", g_controls\cheat_buffer, 1) <> 0
            cheat_matched = 1
        EndIf
        If cheat_matched = 0
            If Instr("\mulhersuperpoderosa", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched = 0
            If Instr("\aimeucalo", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched = 0
            If Instr("\ajudapapainoel", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched = 0
            If Instr("\pipocosnaomeafetam", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched = 0
            If Instr("\querotomarpipocos", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched = 0
            If Instr("\jesusmeacuda", g_controls\cheat_buffer, 1) <> 0
                cheat_matched = 1
            EndIf
        EndIf
        If cheat_matched <> 0
            cheat_code = g_controls\cheat_buffer
            Select cheat_code
                Case "\soumuitotanga"
                    If g_game\current_level <> 10
                        gamequeuelevelchange((g_game\current_level + 1), 1)
                        g_controls\cheat_buffer = ""
                    EndIf
                Case "\mulhersuperpoderosa"
                    g_game\local_player\avatars(1)\mana = 100.0
                    spawneffectent(g_game\local_player\avatars(1)\entity)
                    playgsound(g_res\ecaterina_charge_life_sound, g_game\local_player\avatars(1)\entity, 0.0, 1.0, 0.0, 0)
                    g_controls\cheat_buffer = ""
                Case "\aimeucalo"
                    For avatar_idx = 0 To 2
                        cur_avatar = g_game\local_player\avatars(avatar_idx)
                        If cur_avatar\selected <> 0
                            g_game\local_player\avatars(avatar_idx)\health = 100.0
                            spawneffectent(g_game\local_player\avatars(avatar_idx)\entity)
                            playgsound(g_res\ecaterina_charge_life_sound, g_game\local_player\avatars(avatar_idx)\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Next
                    g_controls\cheat_buffer = ""
                Case "\ajudapapainoel"
                    For avatar_idx = 0 To 2
                        cur_avatar = g_game\local_player\avatars(avatar_idx)
                        If cur_avatar\selected <> 0
                            If cur_avatar\avatar_class = 1
                                avatarpetrugetcrossbow(cur_avatar)
                            EndIf
                            If cur_avatar\avatar_class = 3
                                avatarteodorgetshield(cur_avatar)
                            EndIf
                            func_item_pick(cur_avatar, 3)
                            func_item_pick(cur_avatar, 4)
                            func_item_pick(cur_avatar, 5)
                            func_item_pick(cur_avatar, 6)
                            spawneffectent(g_game\local_player\avatars(avatar_idx)\entity)
                            playgsound(g_res\ecaterina_charge_life_sound, g_game\local_player\avatars(avatar_idx)\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Next
                    g_controls\cheat_buffer = ""
                Case "\pipocosnaomeafetam"
                    For avatar_idx = 0 To 2
                        cur_avatar = g_game\local_player\avatars(avatar_idx)
                        If cur_avatar\selected <> 0
                            cur_avatar\invulnerable = 1
                            spawneffectent(g_game\local_player\avatars(avatar_idx)\entity)
                            playgsound(g_res\ecaterina_charge_life_sound, g_game\local_player\avatars(avatar_idx)\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Next
                    g_controls\cheat_buffer = ""
                Case "\querotomarpipocos"
                    For avatar_idx = 0 To 2
                        cur_avatar = g_game\local_player\avatars(avatar_idx)
                        If cur_avatar\selected <> 0
                            cur_avatar\invulnerable = 0
                            spawneffectent(g_game\local_player\avatars(avatar_idx)\entity)
                            playgsound(g_res\ecaterina_charge_life_sound, g_game\local_player\avatars(avatar_idx)\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Next
                    g_controls\cheat_buffer = ""
                Case "\jesusmeacuda"
                    If menu_showeastermovie() <> 0
                        resumegame()
                    Else
                        endgame()
                    EndIf
                    g_controls\cheat_buffer = ""
            End Select
        Else
            g_controls\cheat_buffer = ""
        EndIf
    EndIf
    Return 1
End Function

; === _fvcr_endframe @ 0x0690b0 (128 B) ===
Function vcr_endframe()
    If g_vcr\state = 1
        savecontrols(g_vcr\file, g_vcr\flags And 1)
    EndIf
    Return 0
End Function

; === _fvcr_stop @ 0x069130 (128 B) ===
Function vcr_stop()
    If g_vcr\state <> 0
        CloseFile(g_vcr\file)
        g_vcr\file = 0
        g_vcr\state = 0
    EndIf
    Return
End Function

; === _fgrabcontrols @ 0x0691b0 (1968 B) ===
Function grabcontrols()
    Local cam_yaw#
    Local cam_pitch#
    Local mouse_x
    Local mouse_y
    Local key_up
    Local key_down
    Local key_left
    Local key_right
    g_controls\mouse_x = MouseX()
    g_controls\mouse_y = MouseY()
    g_controls\mouse_left_hit = MouseHit(1)
    g_controls\mouse_right_hit = MouseHit(2)
    If KeyHit(58) <> 0
        g_controls\always_run = g_controls\always_run = 0
    EndIf
    If g_controls\always_run <> 0
        If (KeyDown(42) Or KeyDown(54)) <> 0
            g_controls\walk_mode = 2
        ElseIf (KeyDown(29) Or KeyDown(157)) <> 0
            g_controls\walk_mode = 1
        Else
            g_controls\walk_mode = 3
        EndIf
    ElseIf (KeyDown(42) Or KeyDown(54)) <> 0
        g_controls\walk_mode = 3
    ElseIf (KeyDown(29) Or KeyDown(157)) <> 0
        g_controls\walk_mode = 1
    Else
        g_controls\walk_mode = 2
    EndIf
    g_controls\jump = KeyHit(57)
    g_controls\select_next_avatar = KeyHit(15)
    t_16 = KeyHit(2)
    g_controls\select_avatar_1 = t_16 Or KeyHit(211)
    t_18 = KeyHit(3)
    g_controls\select_avatar_2 = t_18 Or KeyHit(207)
    t_20 = KeyHit(4)
    g_controls\select_avatar_3 = t_20 Or KeyHit(209)
    g_controls\multi_select = KeyDown(42) Or KeyDown(54)
    cam_yaw = 0.0
    cam_pitch = 0.0
    mouse_x = g_controls\mouse_x
    mouse_y = g_controls\mouse_y
    If (Float(g_iscrwidth) - 30.0) < Float(mouse_x)
        cam_yaw = (-((Float(mouse_x) - (Float(g_iscrwidth) - 30.0)) / 30.0)) * 150.0
    EndIf
    If Float(mouse_x) < 30.0
        cam_yaw = ((30.0 - Float(mouse_x)) / 30.0) * 150.0
    EndIf
    If (Float(g_iscrheight) - 30.0) < Float(mouse_y)
        cam_pitch = ((Float(mouse_y) - (Float(g_iscrheight) - 30.0)) / 30.0) * 150.0
    EndIf
    If Float(mouse_y) < 30.0
        cam_pitch = (-((30.0 - Float(mouse_y)) / 30.0)) * 150.0
    EndIf
    key_up = KeyDown(200)
    key_down = KeyDown(208)
    key_left = KeyDown(203)
    key_right = KeyDown(205)
    cam_yaw = (Float((key_left - key_right)) * 150.0) + cam_yaw
    cam_pitch = (Float((key_up - key_down)) * 150.0) + cam_pitch
    g_controls\cam_yaw = cam_yaw
    g_controls\cam_pitch = cam_pitch
    g_controls\cam_zoom_in = KeyDown(30)
    g_controls\cam_zoom_out = KeyDown(44)
    g_controls\cam_height_up = KeyDown(31)
    g_controls\cam_height_down = KeyDown(45)
    g_controls\key_char = GetKey()
    Return 0
End Function

; === _floadcontrols @ 0x069960 (800 B) ===
Function loadcontrols(file_handle, enabled)
    Local packed_bits
    Local bit_pos
    If enabled <> 0
        g_controls\mouse_x = ReadInt(file_handle)
        g_controls\mouse_y = ReadInt(file_handle)
        packed_bits = ReadInt(file_handle)
        bit_pos = 0
        g_controls\mouse_left_hit = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\mouse_right_hit = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\walk_mode = (packed_bits And (3 Shl bit_pos)) Shr bit_pos
        bit_pos = bit_pos + 2
        g_controls\jump = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\select_next_avatar = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\select_avatar_1 = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\select_avatar_2 = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\select_avatar_3 = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\multi_select = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\cam_zoom_in = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\cam_zoom_out = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\cam_height_up = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\cam_height_down = packed_bits And (1 Shl bit_pos)
        bit_pos = bit_pos + 1
        g_controls\key_char = ReadByte(file_handle)
        g_controls\cam_yaw = ReadFloat(file_handle)
        g_controls\cam_pitch = ReadFloat(file_handle)
    EndIf
    Return
End Function

; === _fsavecontrols @ 0x069c80 (736 B) ===
Function savecontrols(file_handle, enabled)
    Local bit_pos
    Local packed_bits
    If enabled <> 0
        WriteInt(file_handle, g_controls\mouse_x)
        WriteInt(file_handle, g_controls\mouse_y)
        bit_pos = 0
        packed_bits = 0
        packed_bits = packed_bits Or (g_controls\mouse_left_hit Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\mouse_right_hit Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\walk_mode Shl bit_pos)
        bit_pos = bit_pos + 2
        packed_bits = packed_bits Or (g_controls\jump Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\select_next_avatar Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\select_avatar_1 Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\select_avatar_2 Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\select_avatar_3 Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\multi_select Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\cam_zoom_in Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\cam_zoom_out Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\cam_height_up Shl bit_pos)
        bit_pos = bit_pos + 1
        packed_bits = packed_bits Or (g_controls\cam_height_down Shl bit_pos)
        bit_pos = bit_pos + 1
        WriteInt(file_handle, packed_bits)
        WriteByte(file_handle, g_controls\key_char)
        WriteFloat(file_handle, g_controls\cam_yaw)
        WriteFloat(file_handle, g_controls\cam_pitch)
    EndIf
    Return
End Function

; === _freadpreferences @ 0x069f60 (3296 B) ===
Function readpreferences()
    Local ini_value$
    ini_value = readinivalue("VOG", "Graphics", "Mode", "640x480x16")
    parsestring(ini_value, "x")
    If getparsedstringcount() = 3
        g_iscrwidth = Int(val(getparsedstring(0)))
        g_iscrheight = Int(val(getparsedstring(1)))
        g_iscrdepth = Int(val(getparsedstring(2)))
    Else
        g_iscrwidth = 640
        g_iscrheight = 480
        g_iscrdepth = 16
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "Windowed", "False"))
    If ini_value = "TRUE"
        g_iscrmode = 2
    Else
        g_iscrmode = 0
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "Info", "False"))
    If ini_value = "TRUE"
        g_bscrinfo = 1
    Else
        g_bscrinfo = 0
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "Wireframe", "False"))
    If ini_value = "TRUE"
        g_bwire = 1
    Else
        g_bwire = 0
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "WBuffer", "True"))
    If ini_value = "TRUE"
        g_bwbuffer = 1
    Else
        g_bwbuffer = 0
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "HWMultiTex", "True"))
    If ini_value = "TRUE"
        g_bhwmultitex = 1
    Else
        g_bhwmultitex = 0
    EndIf
    ini_value = Upper(readinivalue("VOG", "Graphics", "Dither", "True"))
    If ini_value = "TRUE"
        g_bdither = 1
    Else
        g_bdither = 0
    EndIf
    g_playername = Left(Trim(readinivalue("VOG", "Network", "Nick", "Tanga")), 30)
    g_voiceon = Int(readinivalue("VOG", "Audio", "Voice", "1"))
    g_musicon = Int(readinivalue("VOG", "Audio", "Music", "1"))
    g_sfxon = Int(readinivalue("VOG", "Audio", "Effects", "1"))
    g_imusicvolume = Int(readinivalue("VOG", "Audio", "MusicVolume", "100"))
    g_isfxvolume = Int(readinivalue("VOG", "Audio", "EffectsVolume", "100"))
    Return 0
End Function

; === _fapplysubprefs @ 0x06ac40 (1040 B) ===
Function applysubprefs()
    Local world_ent.gentity*
    Local mirror_ent
    g_mirror = Int(readinivalue("VOG", "Graphics", "Mirror", "1"))
    g_detail = Int(readinivalue("VOG", "Graphics", "DetailMap", "1"))
    If g_game = Null
        Return 0
    EndIf
    If g_game\world <> Null
        world_ent = g_game\world\entities
        While world_ent <> Null
            mirror_ent = FindChild(world_ent\entity, "mirror")
            If mirror_ent <> 0
                If g_mirror <> 0
                    ShowEntity(mirror_ent)
                Else
                    HideEntity(mirror_ent)
                EndIf
            EndIf
            If ((world_ent\mesh_type = 1) And (world_ent\detail_texture <> 0)) <> 0
                If g_detail <> 0
                    TextureBlend(world_ent\detail_texture, 2)
                Else
                    TextureBlend(world_ent\detail_texture, 0)
                EndIf
                EntityTexture(world_ent\entity, world_ent\detail_texture, 0, 1)
            EndIf
            world_ent = world_ent\next_entity
        Wend
    EndIf
    Return 0
End Function

; === _fapplypreferences @ 0x06b050 (448 B) ===
Function applypreferences()
    Graphics3D(g_iscrwidth, g_iscrheight, g_iscrdepth, g_iscrmode)
    HidePointer()
    LoaderMatrix("3ds", -1.0, 0.0, 0.0, 0.0, 0.0, -1.0, 0.0, 1.0, 0.0)
    If g_voiceon <> 0
        gsoundgroupon(2)
    Else
        gsoundgroupoff(2)
    EndIf
    If g_sfxon <> 0
        gsoundgroupon(1)
        gsoundgroupvolume(1, Float(g_isfxvolume) / 100.0)
    Else
        gsoundgroupoff(1)
    EndIf
    If g_musicon <> 0
        gmusicvolume(Float(g_imusicvolume) / 100.0)
    EndIf
    Return 0
End Function

; === _fcdrom_exists @ 0x06b210 (912 B) ===
Function cdrom_exists(volume_label$, check_file$)
    Local drive_ascii
    Local drive_root$
    If dllblitzsysinitialise() < 104
        glruntimeerror("blitzsys.dll not found or incorrect version!")
    EndIf
    For drive_ascii = 67 To 90
        drive_root = Chr(drive_ascii) + ":\"
        g_drive_letter = Left(drive_root, 2)
        If dllgetvolumeinfo(drive_root, 2, 512) = "0"
            Return 0
        EndIf
        If dllgetvolumeinfo(drive_root, 1, 512) = "CDFS"
            If dllgetvolumeinfo(drive_root, 0, 512) <> volume_label
                Return 0
            EndIf
            If FileType((drive_root + check_file)) = 0
                Return 0
            EndIf
            Return 1
        EndIf
    Next
    Return 0
End Function

; === _fiscd_inserted @ 0x06b5a0 (1152 B) ===
Function iscd_inserted()
    Local bg_img
    If cdrom_exists("VAMPIROMANIA", "vog_instalar.exe") <> 0
        If cdrom_exists("VAMPIROMANIA", "setup.glp") <> 0
            If FileSize((g_drive_letter + "\setup.glp")) = 32793648
                Return 1
            EndIf
        EndIf
    EndIf
    bg_img = LoadImage("gfx\menus\common\bg_cdrom.jpg")
    If bg_img = 0
        t_7 = msg("imagenotfound") + "BG_CDROM"
        glruntimeerror(t_7)
    EndIf
    Color(252, 168, 76)
    Repeat
        If KeyHit(28) <> 0
            If cdrom_exists("VAMPIROMANIA", "vog_instalar.exe") <> 0
                If cdrom_exists("VAMPIROMANIA", "setup.glp") <> 0
                    If FileSize((g_drive_letter + "\setup.glp")) = 32793648
                        FreeImage(bg_img)
                        Return 1
                    EndIf
                EndIf
            EndIf
        EndIf
        If KeyHit(1) <> 0
            FreeImage(bg_img)
            Return 0
        EndIf
        Cls()
        DrawImage(bg_img, (GraphicsWidth() - 640) Sar 1, (GraphicsHeight() - 480) Sar 1, 0)
        Text(((GraphicsWidth() - 640) Sar 1) + 320, ((GraphicsHeight() - 480) Sar 1) + 345, g_drive_letter, 1, 0)
        Flip(1)
    Forever
End Function

; === _fshowimage @ 0x06ba20 (352 B) ===
Function showimage(image_path$, duration_ms)
    Local sfx_handle
    Local start_time_ms
    sfx_handle = loadgsound("sfx\shared\beatit.wav", 0, 1)
    t_2 = FrontBuffer()
    LoadBuffer(t_2, image_path)
    playgsound(sfx_handle, 0, 0.0, 1.0, 0.0, 0)
    start_time_ms = MilliSecs()
    While (MilliSecs() - start_time_ms) < duration_ms
        If KeyDown(1) <> 0
            Exit
        EndIf
    Wend
    freegsound(sfx_handle)
    Return
End Function

; === _fupdateappnotween @ 0x06bb80 (64 B) ===
Function updateappnotween()
    processuntweened()
    updateparticlesnotween(g_fdeltatime)
    Return 0
End Function

; === _fupdateapp @ 0x06bbc0 (688 B) ===
Function updateapp(is_tween_tick)
    Local menu_result$
    Local menu_action$
    If KeyHit(88) <> 0
        savescreenshot()
    EndIf
    If KeyHit(87) <> 0
        g_bscrinfo = g_bscrinfo = 0
    EndIf
    If is_tween_tick <> 0
        g_mousex = g_controls\mouse_x
        g_mousey = g_controls\mouse_y
    EndIf
    updategame()
    If KeyHit(1) <> 0
        menu_initialize()
        menu_charge("ingame_options_menu")
        menu_result = menu_show("ingame_options_menu")
        menu_finalize()
        menu_action = menu_result
        Select menu_action
            Case "_abandon"
                endgame()
            Case "_resume"
                applysubprefs()
                resumegame()
        End Select
        FlushKeys()
    EndIf
    Return 0
End Function

; === _fupdatescreen @ 0x06be70 (128 B) ===
Function updatescreen()
    gameupdatescreen()
    displaybbox()
    If g_showcredits <> 0
        SetFont(g_res\font_bold)
        If scrolltext_update() <> 0
            g_showcredits = 0
        EndIf
    EndIf
    Return 0
End Function
