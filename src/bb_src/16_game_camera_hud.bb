; Auto-lifted from vog.exe RT_RCDATA/1111 — module 16_game_camera_hud (functions 528..558)

; === _fcreategame @ 0x049b00 (560 B) ===
Function creategame(start_level, game_time_ms, rng_seed)
    Local local_player.player*
    g_game = New game
    g_controls = New controls
    g_walkmode = 2
    If rng_seed = 0
        g_game\rng_seed = MilliSecs()
    Else
        g_game\rng_seed = rng_seed
    EndIf
    SeedRnd(g_game\rng_seed)
    MoveMouse(g_iscrwidth Sar 1, g_iscrheight Sar 1)
    start_if(Float(g_iscrwidth), Float(g_iscrheight))
    setupcamera()
    loadresources()
    setupcollisions()
    local_player = gamecreateplayer(g_playername)
    g_game\local_player = local_player
    g_game\game_time_ms = game_time_ms
    gamechangelevel(start_level, 1)
    Return
End Function

; === _ffreegame @ 0x049d30 (224 B) ===
Function freegame()
    If g_game <> Null
        vcr_stop()
        clearscrmessages()
        clearuntweened()
        gamefreeworld()
        freecamera()
        freeresources()
        free_if()
        deleteplayer(g_game\player_list, g_game\local_player)
        Delete g_controls
        Delete g_game
        g_game = Null
    EndIf
    Return
End Function

; === _fgamequeuelevelchange @ 0x049e10 (928 B) ===
Function gamequeuelevelchange(target_level, completed)
    If g_game\level_fade_out = 0.0
        g_game\queued_level = target_level
        g_game\level_fade_out = 1.0
        If completed <> 0
            t_3 = sformat(msg("level_complete"), Str(g_game\current_level), "", "", "", "", "")
            addscrmessage(t_3, 2.0, 1)
        Else
            t_7 = sformat(msg("level_failed"), Str(g_game\current_level), "", "", "", "", "")
            addscrmessage(t_7, 2.0, 1)
        EndIf
        fullhudcolor(0.0, 0.0, 0.0)
        fullhudalpha(0.0)
        playgsound(g_res\end_level_sound, 0, 0.0, 1.0, 0.0, 0)
    EndIf
    Return 0
End Function

; === _fgamechangelevel @ 0x04a1b0 (2256 B) ===
Function gamechangelevel(level, save_progress)
    Local sel_level
    Local demo_path$
    Local cur_time$
    If save_progress <> 0
        savegame_initialize(".\savegame", "vog.sav")
        savegame_putslot(g_savegamecurrentslot, level, g_game\game_time_ms)
        savegame_finalize()
    EndIf
    If iscd_inserted() = 0
        endgame()
        Return 0
    EndIf
    gamefreeworld()
    sel_level = level
    Select sel_level
        Case 1
            hqplayer_play("gfx\hqs\story.s01")
            gamechangemap("gfx\levels\city\city.glw", level)
        Case 2
            hqplayer_play("gfx\hqs\story.s02")
            gamechangemap("gfx\levels\forest\forest.glw", level)
        Case 3
            hqplayer_play("gfx\hqs\story.s03")
            gamechangemap("gfx\levels\forest\river.glw", level)
        Case 4
            hqplayer_play("gfx\hqs\story.s04")
            gamechangemap("gfx\levels\mine\mine.glw", level)
        Case 5
            hqplayer_play("gfx\hqs\story.s05")
            gamechangemap("gfx\levels\snow\snow.glw", level)
        Case 6
            hqplayer_play("gfx\hqs\story.s06")
            gamechangemap("gfx\levels\cemetery\cemetery.glw", level)
        Case 7
            hqplayer_play("gfx\hqs\story.s07")
            gamechangemap("gfx\levels\underground\underground.glw", level)
        Case 8
            hqplayer_play("gfx\hqs\story.s08")
            gamechangemap("gfx\levels\bridges\bridges.glw", level)
        Case 9
            hqplayer_play("gfx\hqs\story.s09")
            gamechangemap("gfx\levels\bighall\bighall.glw", level)
        Case 10
            hqplayer_play("gfx\hqs\story.s10")
            gamechangemap("gfx\levels\endgame\endgame.glw", level)
        Case 11
            endgame()
            Return 0
    End Select
    g_game\current_level = level
    g_game\level_started = 0
    demo_path = ((("demos\level" + Str(level)) + " ") + CurrentDate()) + " - "
    cur_time = CurrentTime()
    demo_path = (demo_path + Mid(cur_time, 1, 2)) + "h"
    demo_path = (demo_path + Mid(cur_time, 4, 2)) + "m"
    demo_path = (demo_path + Mid(cur_time, 7, 2)) + "s"
    demo_path = Lower(demo_path) + ".vcr"
    Return 0
End Function

; === _fcreatefullhud @ 0x04aa80 (352 B) ===
Function createfullhud()
    If g_game\fullhud_sprite = 0
        g_game\fullhud_sprite = CreateSprite(g_game\world\camera)
        ScaleSprite(g_game\fullhud_sprite, 1.1, 1.1)
        PositionEntity(g_game\fullhud_sprite, 0.0, 0.0, 1.0, 0)
        EntityColor(g_game\fullhud_sprite, 0.0, 0.0, 0.0)
        EntityAlpha(g_game\fullhud_sprite, 1.0)
        EntityOrder(g_game\fullhud_sprite, -20)
    EndIf
    Return 0
End Function

; === _fdestroyfullhud @ 0x04abe0 (112 B) ===
Function destroyfullhud()
    If g_game\fullhud_sprite <> 0
        FreeEntity(g_game\fullhud_sprite)
        g_game\fullhud_sprite = 0
    EndIf
    Return
End Function

; === _ffullhudalpha @ 0x04ac50 (96 B) ===
Function fullhudalpha(alpha#)
    If g_game\fullhud_locked = 0
        EntityAlpha(g_game\fullhud_sprite, alpha)
    EndIf
    Return 0
End Function

; === _flockfullhud @ 0x04acb0 (48 B) ===
Function lockfullhud()
    g_game\fullhud_locked = 1
    Return 0
End Function

; === _funlockfullhud @ 0x04ace0 (48 B) ===
Function unlockfullhud()
    g_game\fullhud_locked = 0
    Return
End Function

; === _ffullhudcolor @ 0x04ad10 (112 B) ===
Function fullhudcolor(r#, g#, b#)
    If g_game\fullhud_locked = 0
        EntityColor(g_game\fullhud_sprite, r, g, b)
    EndIf
    Return
End Function

; === _ffullhudflash @ 0x04ad80 (192 B) ===
Function fullhudflash(r#, g#, b#)
    If g_game\fullhud_locked = 0
        EntityColor(g_game\fullhud_sprite, r, g, b)
        EntityAlpha(g_game\fullhud_sprite, 0.80000001)
        entityalphaut(g_game\fullhud_sprite, 0.0, 1)
    EndIf
    Return 0
End Function

; === _fgamefreeworld @ 0x04ae40 (352 B) ===
Function gamefreeworld()
    If g_game\world <> Null
        g_game\local_player\avatar_count = 0
        clearavatars(g_game\avatar_list)
        g_game\avatar_list = Null
        destroyfullhud()
        freemapresources()
        clearmapssounds()
        worlddelete(g_game\world)
        freeglworld(g_game\world)
        clearhomingbats()
        clearfireballs()
        clearfallingrocks()
        clearfirebolts()
        clearmanabolts()
        clearspitslimes()
        freeparticles()
        soundsysoff()
        soundsyson()
        g_game\world = Null
    EndIf
    Return 0
End Function

; === _fgamechangemap @ 0x04afa0 (832 B) ===
Function gamechangemap(map_path$, level)
    If g_game\world <> Null
        gamefreeworld()
    EndIf
    clearscrmessages()
    ClsColor(0, 0, 0)
    Cls()
    drawscrmsg(sformat(msg("loading"), Str(level), "", "", "", "", ""))
    Flip(1)
    g_game\world = loadglworld(map_path)
    If g_game\world <> Null
        CreateListener(g_game\world\camera, 0.30000001, 1.0, 1.0)
        createfullhud()
        g_game\level_fade_in = 1.0
        worldparse(g_game\world)
        g_game\spawn_level = 0
        gameassignavatars(g_game\local_player, level)
        applysubprefs()
    EndIf
    resumegame()
    Return
End Function

; === _fgameassignavatars @ 0x04b2e0 (3264 B) ===
Function gameassignavatars(plr.player*, level)
    Local spawn_entity.gentity*
    Local new_avatar.avatar*
    spawn_entity = findplayerspawn(g_game\world, 1, g_game\spawn_level)
    If spawn_entity <> Null
        new_avatar = createavatar(g_game\avatar_list, 1, plr)
        If g_game\avatar_list = Null
            g_game\avatar_list = new_avatar
        EndIf
        positionavatar(new_avatar, EntityX(spawn_entity\entity, 1), EntityY(spawn_entity\entity, 1), EntityZ(spawn_entity\entity, 1))
        rotateavatar(new_avatar, EntityPitch(spawn_entity\entity, 0), EntityYaw(spawn_entity\entity, 0), EntityRoll(spawn_entity\entity, 0))
        HideEntity(g_camtarget)
        PositionEntity(g_camtarget, EntityX(spawn_entity\entity, 1), EntityY(spawn_entity\entity, 1), EntityZ(spawn_entity\entity, 1), 0)
        RotateEntity(g_camtarget, 0.0, EntityYaw(spawn_entity\entity, 1), 0.0, 0)
        ShowEntity(g_camtarget)
        MoveEntity(g_camtarget, 0.0, g_fcamheight, -g_fcamdist)
        g_controls\cam_yaw = 0.0
        g_controls\cam_pitch = 0.0
        HideEntity(g_game\world\camera)
        PositionEntity(g_game\world\camera, EntityX(g_camtarget, 1), EntityY(g_camtarget, 1), EntityZ(g_camtarget, 1), 0)
        RotateEntity(g_game\world\camera, EntityPitch(g_camtarget, 1), EntityYaw(g_camtarget, 1), EntityRoll(g_camtarget, 1), 0)
        ShowEntity(g_game\world\camera)
        new_avatar\selected = 1
        plr\avatars(plr\avatar_count) = new_avatar
        plr\avatar_count = plr\avatar_count + 1
        If level > 1
            avatarpetrugetcrossbow(new_avatar)
        EndIf
    EndIf
    spawn_entity = findplayerspawn(g_game\world, 2, g_game\spawn_level)
    If spawn_entity <> Null
        new_avatar = createavatar(g_game\avatar_list, 2, plr)
        If g_game\avatar_list = Null
            g_game\avatar_list = new_avatar
        EndIf
        positionavatar(new_avatar, EntityX(spawn_entity\entity, 1), EntityY(spawn_entity\entity, 1), EntityZ(spawn_entity\entity, 1))
        rotateavatar(new_avatar, EntityPitch(spawn_entity\entity, 0), EntityYaw(spawn_entity\entity, 0), EntityRoll(spawn_entity\entity, 0))
        plr\avatars(plr\avatar_count) = new_avatar
        plr\avatar_count = plr\avatar_count + 1
    EndIf
    spawn_entity = findplayerspawn(g_game\world, 3, g_game\spawn_level)
    If spawn_entity <> Null
        new_avatar = createavatar(g_game\avatar_list, 3, plr)
        If g_game\avatar_list = Null
            g_game\avatar_list = new_avatar
        EndIf
        positionavatar(new_avatar, EntityX(spawn_entity\entity, 1), EntityY(spawn_entity\entity, 1), EntityZ(spawn_entity\entity, 1))
        rotateavatar(new_avatar, EntityPitch(spawn_entity\entity, 0), EntityYaw(spawn_entity\entity, 0), EntityRoll(spawn_entity\entity, 0))
        plr\avatars(plr\avatar_count) = new_avatar
        plr\avatar_count = plr\avatar_count + 1
        If level > 1
            avatarteodorgetshield(new_avatar)
        EndIf
    EndIf
    g_numselavatars = 1
    Return
End Function

; === _fupdategame @ 0x04bfa0 (1856 B) ===
Function updategame()
    Local cur_avatar.avatar*
    Local next_avatar.avatar*
    Local i
    Local unused_str$
    If g_game\world <> Null
        If g_game\queued_level <> 0
            fullhudalpha((1.0 - g_game\level_fade_out))
            g_game\level_fade_out = g_game\level_fade_out - (g_fdeltatime * 0.13)
            If g_game\level_fade_out < 0.0
                g_game\level_fade_out = 0.0
            EndIf
            If g_game\level_fade_out = 0.0
                gamechangelevel(g_game\queued_level, 1)
                g_game\queued_level = 0
                Return 0
            EndIf
        EndIf
        If g_game\level_started = 0
            If g_game\level_fade_in > 0.0
                g_game\level_fade_in = g_game\level_fade_in - (g_fdeltatime * 0.5)
                fullhudalpha(g_game\level_fade_in)
            Else
                fullhudalpha(0.0)
                g_game\level_started = 1
            EndIf
        Else
            g_game\game_time_ms = g_game\game_time_ms + g_ideltatime
        EndIf
        cur_avatar = g_game\avatar_list
        While cur_avatar <> Null
            next_avatar = cur_avatar\next_avatar
            avatarloop(cur_avatar, 0)
            cur_avatar = next_avatar
        Wend
        updatemanabolts(0)
        updatefirebolts(0)
        updatespitslimes(0)
        updatefallingrocks(0)
        updatefireballs(0)
        updatehomingbats(0)
        UpdateWorld(0.0)
        cur_avatar = g_game\avatar_list
        While cur_avatar <> Null
            next_avatar = cur_avatar\next_avatar
            avatarloop(cur_avatar, 1)
            cur_avatar = next_avatar
        Wend
        worldloop(g_game\world)
        cur_avatar = g_game\avatar_list
        While cur_avatar <> Null
            next_avatar = cur_avatar\next_avatar
            avatarrestore(cur_avatar)
            cur_avatar = next_avatar
        Wend
        updatemanabolts(1)
        updatefirebolts(1)
        updatespitslimes(1)
        updatefallingrocks(1)
        updatefireballs(1)
        updatehomingbats(1)
        vcr_startframe()
        updatescrmessages()
        updatesoundssys()
        g_curavatar = Null
        For i = 0 To 2
            If g_game\local_player\avatars(i)\selected <> 0
                If g_curavatar = Null
                    g_curavatar = g_game\local_player\avatars(i)
                Else
                    g_curavatar = Null
                EndIf
            EndIf
        Next
        playercontrol()
        gameselavatars()
        getselcenter()
        updatecamera()
        vcr_endframe()
        updateparticlestween(g_fdeltatime)
    EndIf
    Return 0
End Function

; === _fgameupdatescreen @ 0x04c6e0 (4480 B) ===
Function gameupdatescreen()
    Local ecaterina_health#
    Local ecaterina_mana#
    Local teodor_health#
    Local petru_health#
    Local unused_int
    Local info_y
    Local time_ms
    Local hours_str$
    Local mins_str$
    Local secs_str$
    Local centisecs_str$
    Local time_str$
    Local i
    Local cur_avatar.avatar*
    Local cursor_x
    Local cursor_y
    If g_bscrinfo <> 0
        info_y = g_iscrheight - 72
        Text(0, info_y, "FPS Avg: " + Str(getavgfps()), 0, 0)
        info_y = info_y + 12
        Text(0, info_y, "FPS Cur: " + Str(getcurfps()), 0, 0)
        info_y = info_y + 12
        Text(0, info_y, "Tris:" + Str(TrisRendered()), 0, 0)
        info_y = info_y + 12
        Text(0, info_y, "Vid used: " + Str((TotalVidMem() - AvailVidMem())), 0, 0)
        info_y = info_y + 12
        Text(0, info_y, "Vid avail: " + Str(AvailVidMem()), 0, 0)
        info_y = info_y + 12
    EndIf
    If getavgfps() < 20.0
        gamesetfps(15)
    ElseIf getavgfps() > 45.0
        gamesetfps(30)
    EndIf
    SetFont(g_res\font_bold)
    Color(252, 168, 76)
    time_ms = g_game\game_time_ms
    hours_str = Str((time_ms / 3600000))
    mins_str = Str(((time_ms Mod 3600000) / 60000))
    secs_str = Str(((time_ms Mod 60000) / 1000))
    centisecs_str = Str(((time_ms Mod 1000) / 10))
    time_str = (((((((((("" + String("0", (2 - Len(hours_str)))) + hours_str) + ":") + String("0", (2 - Len(mins_str)))) + mins_str) + ":") + String("0", (2 - Len(secs_str)))) + secs_str) + ".") + String("0", (2 - Len(centisecs_str)))) + centisecs_str
    If vcrplaying() <> 0
        Text(0, 164, "Game Speed:" + Str(g_gameskeleton\game_speed), 0, 0)
        If g_ijumptotime <> 0
            time_ms = g_ijumptotime
            hours_str = Str((time_ms / 3600000))
            mins_str = Str(((time_ms Mod 3600000) / 60000))
            secs_str = Str(((time_ms Mod 60000) / 1000))
            centisecs_str = Str(((time_ms Mod 1000) / 10))
            Text(0, 178, (((((((((("Jumping to :" + String("0", (2 - Len(hours_str)))) + hours_str) + ":") + String("0", (2 - Len(mins_str)))) + mins_str) + ":") + String("0", (2 - Len(secs_str)))) + secs_str) + ".") + String("0", (2 - Len(centisecs_str)))) + centisecs_str, 0, 0)
        EndIf
    EndIf
    SetFont(g_res\font_regular)
    drawscrmessages()
    For i = 0 To 2
        cur_avatar = g_game\local_player\avatars(i)
        If cur_avatar <> Null
            If cur_avatar\avatar_class = 1
                petru_health = cur_avatar\health
                cur_avatar = cur_avatar\next_avatar
            ElseIf cur_avatar\avatar_class = 2
                ecaterina_health = cur_avatar\health
                ecaterina_mana = cur_avatar\mana
                cur_avatar = cur_avatar\next_avatar
            ElseIf cur_avatar\avatar_class = 3
                teodor_health = cur_avatar\health
                cur_avatar = cur_avatar\next_avatar
            EndIf
        EndIf
    Next
    paint_if(Float(g_iscrwidth), Float(g_iscrheight), Int(ecaterina_health), Int(ecaterina_mana), Int(teodor_health), Int(petru_health))
    cursor_x = Int(((Float((g_controls\mouse_x - g_mousex)) * g_gameskeleton\tween) + Float(g_mousex)))
    cursor_y = Int(((Float((g_controls\mouse_y - g_mousey)) * g_gameskeleton\tween) + Float(g_mousey)))
    Color(255, 255, 255)
    Line(cursor_x - 3, cursor_y, cursor_x + 3, cursor_y)
    Line(cursor_x, cursor_y - 3, cursor_x, cursor_y + 3)
    Return
End Function

; === _fgamecreateplayer @ 0x04d860 (288 B) ===
Function gamecreateplayer.player*(name$)
    Local new_player.player*
    new_player = createplayer(g_game\player_list, name, 0)
    If g_game\player_list = Null
        g_game\player_list = new_player
    EndIf
    Return new_player
End Function

; === _fgameselavatars @ 0x04d980 (2288 B) ===
Function gameselavatars()
    Local sound_pan#
    Local cam_pitch#
    Local cam_yaw#
    Local last_selected
    Local i
    Local sel_count#
    If (((g_controls\select_avatar_1 Or g_controls\select_avatar_2) Or g_controls\select_avatar_3) Or g_controls\select_next_avatar) <> 0
        sound_pan = 0.0
        cam_pitch = EntityPitch(g_camtarget, 1)
        cam_yaw = EntityYaw(g_camtarget, 1)
        last_selected = 0
        For i = 0 To 2
            If g_game\local_player\avatars(i)\selected <> 0
                g_game\local_player\avatars(i)\cam_pitch = cam_pitch
                g_game\local_player\avatars(i)\cam_yaw = cam_yaw
                last_selected = i
            EndIf
            If ((g_controls\multi_select = 0) Or g_controls\select_next_avatar) <> 0
                g_game\local_player\avatars(i)\selected = 0
            EndIf
        Next
        If g_controls\select_next_avatar <> 0
            last_selected = last_selected + 1
            If last_selected > 2
                last_selected = 0
            EndIf
            g_game\local_player\avatars(last_selected)\selected = 1
            sound_pan = Float(last_selected) - 1.0
        Else
            If g_controls\select_avatar_1 <> 0
                g_game\local_player\avatars(0)\selected = g_game\local_player\avatars(0)\selected = 0
                sound_pan = sound_pan - 1.0
            EndIf
            If g_controls\select_avatar_2 <> 0
                g_game\local_player\avatars(1)\selected = g_game\local_player\avatars(1)\selected = 0
            EndIf
            If g_controls\select_avatar_3 <> 0
                g_game\local_player\avatars(2)\selected = g_game\local_player\avatars(2)\selected = 0
                sound_pan = sound_pan + 1.0
            EndIf
        EndIf
        If ((g_game\local_player\avatars(0)\selected Or g_game\local_player\avatars(1)\selected) Or g_game\local_player\avatars(2)\selected) = 0
            If g_controls\select_avatar_1 <> 0
                g_game\local_player\avatars(0)\selected = g_game\local_player\avatars(0)\selected = 0
            EndIf
            If g_controls\select_avatar_2 <> 0
                g_game\local_player\avatars(1)\selected = g_game\local_player\avatars(1)\selected = 0
            EndIf
            If g_controls\select_avatar_3 <> 0
                g_game\local_player\avatars(2)\selected = g_game\local_player\avatars(2)\selected = 0
            EndIf
        EndIf
        g_bcancenter = 0
        If EntityVisible(g_game\local_player\avatars(0)\entity, g_game\local_player\avatars(1)\entity) <> 0
            If EntityVisible(g_game\local_player\avatars(1)\entity, g_game\local_player\avatars(2)\entity) <> 0
                g_bcancenter = 1
            EndIf
        EndIf
        g_numselavatars = 0
        sel_count = 0.0
        cam_pitch = 0.0
        cam_yaw = 0.0
        For i = 0 To 2
            If g_game\local_player\avatars(i)\selected <> 0
                cam_pitch = g_game\local_player\avatars(i)\cam_pitch + cam_pitch
                cam_yaw = g_game\local_player\avatars(i)\cam_yaw + cam_yaw
                sel_count = sel_count + 1.0
                g_numselavatars = g_numselavatars + 1
            EndIf
        Next
        cam_pitch = cam_pitch / sel_count
        cam_yaw = cam_yaw / sel_count
        g_bdirtyangle = 1
        g_fcampitch = cam_pitch
        g_fcamyaw = cam_yaw
        playgsound(g_res\select_avatar_sound, 0, 0.0, 1.0, sound_pan, 0)
    EndIf
    Return
End Function

; === _fplayercontrol @ 0x04e270 (4352 B) ===
Function playercontrol()
    Local mouse_x
    Local mouse_y
    Local camera
    Local left_click
    Local right_click
    Local pick_x#
    Local pick_y#
    Local pick_z#
    Local pick_nx#
    Local pick_ny#
    Local pick_nz#
    Local can_walk
    Local action_issued
    Local cur_entity.gentity*
    Local picked_entity.gentity*
    Local pick_pivot
    Local walk_mode
    Local i
    Local cur_avatar.avatar*
    Local off_x#
    Local off_y#
    Local off_z#
    Local off_len#
    Local dest_x#
    Local dest_y#
    Local dest_z#
    mouse_x = g_controls\mouse_x
    mouse_y = g_controls\mouse_y
    camera = g_game\world\camera
    left_click = g_controls\mouse_left_hit
    right_click = g_controls\mouse_right_hit
    If left_click <> 0
        If interact_if(Float(mouse_x), Float(mouse_y), Float(g_iscrwidth), Float(g_iscrheight)) = 1
            Return 1
        EndIf
    EndIf
    If CameraPick(camera, Float(mouse_x), Float(mouse_y)) <> 0
        pick_x = PickedX()
        pick_y = PickedY()
        pick_z = PickedZ()
        pick_nx = PickedNX()
        pick_ny = PickedNY()
        pick_nz = PickedNZ()
        can_walk = 0
        If pick_ny > 0.5
            can_walk = 1
        EndIf
        action_issued = 0
        cur_entity = g_game\world\entities
        picked_entity = Null
        If g_curavatar <> Null
            While cur_entity <> Null
                If cur_entity\mesh_type = 0
                    If (cur_entity\user_data\usable And (PickedEntity() = cur_entity\entity)) <> 0
                        If EntityDistance(g_curavatar\entity, cur_entity\entity) < 1.5
                            EntityColor(cur_entity\entity, 255.0, 30.0, 30.0)
                        EndIf
                        EntityFX(cur_entity\entity, 1)
                        can_walk = 0
                        picked_entity = cur_entity
                    Else
                        EntityColor(cur_entity\entity, cur_entity\color_r, cur_entity\color_g, cur_entity\color_b)
                        EntityFX(cur_entity\entity, 0)
                    EndIf
                EndIf
                cur_entity = cur_entity\next_entity
            Wend
            If ((picked_entity <> Null) And left_click) <> 0
                avataractionuse(g_curavatar, picked_entity)
                action_issued = 1
            EndIf
        EndIf
        pick_pivot = CreatePivot(0)
        PositionEntity(pick_pivot, pick_x, pick_y, pick_z, 0)
        AlignToVector(pick_pivot, -pick_nx, -pick_ny, -pick_nz, 3, 1.0)
        MoveEntity(pick_pivot, 0.0, 0.0, -0.0099999998)
        If can_walk <> 0
            picked_entity = Null
            cur_entity = g_game\world\entities
            While cur_entity <> Null
                If PickedEntity() = cur_entity\entity
                    picked_entity = cur_entity
                    Exit
                EndIf
                cur_entity = cur_entity\next_entity
            Wend
            If picked_entity <> Null
                entityalphaut(g_res\move_target_sprite, 1.0, 1)
                PositionEntity(g_res\move_target_sprite, EntityX(pick_pivot, 1), EntityY(pick_pivot, 1), EntityZ(pick_pivot, 1), 0)
                RotateEntity(g_res\move_target_sprite, EntityPitch(pick_pivot, 0), EntityYaw(pick_pivot, 0), EntityRoll(pick_pivot, 0), 0)
                If (left_click And (g_controls\jump = 0)) <> 0
                    walk_mode = g_controls\walk_mode
                    For i = 0 To 2
                        cur_avatar = g_game\local_player\avatars(i)
                        If cur_avatar\selected <> 0
                            off_x = EntityX(cur_avatar\entity, 1) - g_selcenterx
                            off_y = EntityY(cur_avatar\entity, 1) - g_selcentery
                            off_z = EntityZ(cur_avatar\entity, 1) - g_selcenterz
                            off_len = Sqr((((off_x ^ 2.0) + (off_y ^ 2.0)) + (off_z ^ 2.0)))
                            If off_len > 1.5
                                off_x = (off_x / off_len) * 1.5
                                off_y = (off_y / off_len) * 1.5
                                off_z = (off_z / off_len) * 1.5
                            EndIf
                            dest_x = pick_x + off_x
                            dest_y = pick_y + off_y
                            dest_z = pick_z + off_z
                            avataractionwalk(cur_avatar, dest_x, dest_y, dest_z, walk_mode, picked_entity)
                            action_issued = 1
                        EndIf
                    Next
                EndIf
            EndIf
        Else
            entityalphaut(g_res\move_target_sprite, 0.0, 1)
        EndIf
        If g_controls\jump <> 0
            For i = 0 To 2
                cur_avatar = g_game\local_player\avatars(i)
                If cur_avatar\selected <> 0
                    dest_x = (EntityX(cur_avatar\entity, 1) - g_selcenterx) + pick_x
                    dest_y = (EntityY(cur_avatar\entity, 1) - g_selcentery) + pick_y
                    dest_z = (EntityZ(cur_avatar\entity, 1) - g_selcenterz) + pick_z
                    avataractionjump(cur_avatar, dest_x, dest_y, dest_z)
                    action_issued = 1
                EndIf
            Next
        EndIf
        If right_click <> 0
            For i = 0 To 2
                cur_avatar = g_game\local_player\avatars(i)
                If cur_avatar\selected <> 0
                    avataractionshot(cur_avatar, pick_x, pick_y, pick_z, 0, Null, 0)
                    action_issued = 1
                EndIf
            Next
        EndIf
        If action_issued <> 0
            g_res\anchor_alpha = 1.0
            positionentityut(g_res\anchor_sprite, pick_x, pick_y, pick_z, 0, 1)
        EndIf
        FreeEntity(pick_pivot)
    Else
        entityalphaut(g_res\move_target_sprite, 0.0, 1)
        If g_controls\jump <> 0
            For i = 0 To 2
                cur_avatar = g_game\local_player\avatars(i)
                If cur_avatar\selected <> 0
                    TFormPoint(0.0, 0.0, 6.0, cur_avatar\entity, 0)
                    avataractionjump(cur_avatar, TFormedX(), TFormedY(), TFormedZ())
                    action_issued = 1
                EndIf
            Next
        EndIf
    EndIf
    entityalphaut(g_res\anchor_sprite, g_res\anchor_alpha, 1)
    g_res\anchor_alpha = g_res\anchor_alpha - g_fdeltatime
    If g_res\anchor_alpha < 0.0
        g_res\anchor_alpha = 0.0
    EndIf
    Return 0
End Function

; === _fupdatecamera @ 0x04f370 (3184 B) ===
Function updatecamera()
    Local camera
    Local pitch#
    Local target_x#
    Local target_y#
    Local target_z#
    Local last_cam_pivot
    Local use_last_cam
    Local cam_dist#
    Local dx#
    Local dy#
    Local dz#
    camera = g_game\world\camera
    TurnEntity(g_camtarget, g_controls\cam_pitch * g_fdeltatime, 0.0, 0.0, 0)
    TurnEntity(g_camtarget, 0.0, g_controls\cam_yaw * g_fdeltatime, 0.0, 1)
    If g_controls\cam_height_up <> 0
        g_fcamheight = (3.0 * g_fdeltatime) + g_fcamheight
        If g_fcamheight > 2.0
            g_fcamheight = 2.0
        EndIf
    EndIf
    If g_controls\cam_height_down <> 0
        g_fcamheight = g_fcamheight - (3.0 * g_fdeltatime)
        If g_fcamheight < 0.0
            g_fcamheight = 0.0
        EndIf
    EndIf
    If g_controls\cam_zoom_in <> 0
        g_fcamdist = g_fcamdist - (3.0 * g_fdeltatime)
        If g_fcamdist < 1.0
            g_fcamdist = 1.0
        EndIf
    EndIf
    If g_controls\cam_zoom_out <> 0
        g_fcamdist = (3.0 * g_fdeltatime) + g_fcamdist
        If g_fcamdist > 4.0
            g_fcamdist = 4.0
        EndIf
    EndIf
    pitch = EntityPitch(g_camtarget, 0)
    If pitch > 40.0
        TurnEntity(g_camtarget, 40.0 - pitch, 0.0, 0.0, 0)
    EndIf
    If pitch < -40.0
        TurnEntity(g_camtarget, -40.0 - pitch, 0.0, 0.0, 0)
    EndIf
    target_x = EntityX(g_camtarget, 1)
    target_y = EntityY(g_camtarget, 1)
    target_z = EntityZ(g_camtarget, 1)
    If (EntityVisible(camera, g_camtarget) And (EntityDistance(camera, g_camtarget) < 15.0)) <> 0
        g_flastcamx = target_x
        g_flastcamy = target_y
        g_flastcamz = target_z
    Else
        last_cam_pivot = CreatePivot(0)
        PositionEntity(last_cam_pivot, g_flastcamx, g_flastcamy, g_flastcamz, 0)
        use_last_cam = 0
        If EntityVisible(last_cam_pivot, g_camtarget) <> 0
            use_last_cam = 1
        EndIf
        cam_dist = EntityDistance(camera, g_camtarget)
        If (((EntityDistance(last_cam_pivot, g_camtarget) > cam_dist) Or (cam_dist >= 15.0)) Or (EntityDistance(camera, last_cam_pivot) < 0.1)) <> 0
            use_last_cam = 0
        EndIf
        FreeEntity(last_cam_pivot)
        If use_last_cam <> 0
            target_x = g_flastcamx
            target_y = g_flastcamy
            target_z = g_flastcamz
        Else
            hideentityut(camera, 1)
            positionentityut(camera, EntityX(g_camtarget, 1), EntityY(g_camtarget, 1), EntityZ(g_camtarget, 1), 0, 1)
            rotateentityut(camera, EntityPitch(g_camtarget, 1), EntityYaw(g_camtarget, 1), EntityRoll(g_camtarget, 1), 0, 1)
            showentityut(camera, 1)
            Return 0
        EndIf
    EndIf
    dx = target_x - EntityX(camera, 1)
    dy = target_y - EntityY(camera, 1)
    dz = target_z - EntityZ(camera, 1)
    TranslateEntity(camera, (dx * g_fdeltatime) * 2.0, (dy * g_fdeltatime) * 2.0, (dz * g_fdeltatime) * 2.0, 0)
    dx = anglediff(EntityPitch(camera, 0), EntityPitch(g_camtarget, 0))
    dy = anglediff(EntityYaw(camera, 0), EntityYaw(g_camtarget, 0))
    dz = anglediff(EntityRoll(camera, 0), EntityRoll(g_camtarget, 0))
    TurnEntity(camera, (dx * g_fdeltatime) * 3.0, (dy * g_fdeltatime) * 3.0, (dz * g_fdeltatime) * 3.0, 0)
    If g_bdirtyangle = 1
        g_bdirtyangle = 0
        RotateEntity(g_camtarget, g_fcampitch, g_fcamyaw, 0.0, 0)
    EndIf
    HideEntity(g_camtarget)
    PositionEntity(g_camtarget, g_selcenterx, g_selcentery, g_selcenterz, 0)
    ShowEntity(g_camtarget)
    MoveEntity(g_camtarget, 0.0, g_fcamheight, -g_fcamdist)
    Return 0
End Function

; === _fgetselcenter @ 0x04ffe0 (560 B) ===
Function getselcenter()
    Local center_x#
    Local center_y#
    Local center_z#
    Local sel_count#
    Local i
    Local cur_avatar.avatar*
    While i <= 2
        cur_avatar = g_game\local_player\avatars(i)
        If cur_avatar\selected <> 0
            center_x = EntityX(cur_avatar\entity, 1) + center_x
            center_y = EntityY(cur_avatar\entity, 1) + center_y
            center_z = EntityZ(cur_avatar\entity, 1) + center_z
            sel_count = sel_count + 1.0
            If g_bcancenter = 0
                Exit
            EndIf
        EndIf
        i = i + 1
    Wend
    center_x = center_x / sel_count
    center_y = center_y / sel_count
    center_z = center_z / sel_count
    g_selcenterx = center_x
    g_selcentery = center_y
    g_selcenterz = center_z
    Return
End Function

; === _faddscrmessage @ 0x050210 (512 B) ===
Function addscrmessage(message$, duration#, clear_existing)
    Local new_msg.scrmessage*
    If clear_existing <> 0
        clearscrmessages()
    EndIf
    new_msg = New scrmessage
    new_msg\message = message
    If duration = 0.0
        duration = Float(Len(message)) * 0.079999998
    EndIf
    new_msg\time_left = duration
    If new_msg = First scrmessage
        playgsound(g_res\screen_message_sound, 0, 0.0, 1.0, 0.0, 0)
    EndIf
    Return 0
End Function

; === _fclearscrmessages @ 0x050410 (160 B) ===
Function clearscrmessages()
    Local cur_msg.scrmessage*
    For cur_msg = Each scrmessage
        Delete cur_msg
    Next
    Return 0
End Function

; === _fupdatescrmessages @ 0x0504b0 (416 B) ===
Function updatescrmessages()
    Local cur_msg.scrmessage*
    cur_msg = First scrmessage
    If cur_msg <> Null
        cur_msg\time_left = cur_msg\time_left - g_fdeltatime
        If cur_msg\time_left < 0.0
            Delete cur_msg
            If First scrmessage <> Null
                playgsound(g_res\screen_message_sound, 0, 0.0, 1.0, 0.0, 0)
            EndIf
        EndIf
    EndIf
    Return
End Function

; === _fdrawscrmessages @ 0x050650 (208 B) ===
Function drawscrmessages()
    Local cur_msg.scrmessage*
    cur_msg = First scrmessage
    If cur_msg <> Null
        drawscrmsg(cur_msg\message)
    EndIf
    Return
End Function

; === _fdrawscrmsg @ 0x050720 (1104 B) ===
Function drawscrmsg(message$)
    Local line_height
    Local line_count
    Local sep_pos
    Local center_x
    Local draw_y
    Local remaining$
    Local split_pos
    Local cur_line$
    SetFont(g_res\font_bold)
    Color(252, 168, 76)
    line_height = FontHeight() + 2
    line_count = 1
    sep_pos = 0
    Repeat
        sep_pos = Instr(message, "|", (sep_pos + 1))
        If sep_pos = 0
            Exit
        EndIf
        line_count = line_count + 1
    Forever
    center_x = GraphicsWidth() Sar 1
    draw_y = (GraphicsHeight() Sar 1) - ((line_count * line_height) Sar 1)
    remaining = message
    While Len(remaining) <> 0
        split_pos = Instr(remaining, "|", 1)
        If split_pos = 0
            split_pos = Len(remaining) + 1
        EndIf
        cur_line = Mid(remaining, 1, (split_pos - 1))
        Color(0, 0, 0)
        Text(center_x + 2, draw_y + 2, cur_line, 1, 0)
        Color(252, 168, 76)
        Text(center_x, draw_y, cur_line, 1, 0)
        draw_y = draw_y + line_height
        remaining = Mid(remaining, (split_pos + 1), -1)
    Wend
    SetFont(g_res\font_regular)
    Return
End Function

; === _fstart_if @ 0x050b70 (2928 B) ===
Function start_if(screen_width#, screen_height#)
    g_interface\scale_x = 1.0
    g_interface\scale_y = 1.0
    g_interface\button_spacing = 20.0
    g_interface\petru_portrait = LoadImage("gfx\game_interface\petru.jpg")
    g_interface\petru_life_icon = LoadImage("gfx\game_interface\symbol_life.png")
    g_interface\petru_life_bar = LoadImage("gfx\game_interface\progressive_bar.png")
    g_interface\ecaterina_portrait = LoadImage("gfx\game_interface\ecaterina.jpg")
    g_interface\ecaterina_life_icon = LoadImage("gfx\game_interface\symbol_life.png")
    g_interface\ecaterina_life_bar = LoadImage("gfx\game_interface\progressive_bar.png")
    g_interface\ecaterina_mana_icon = LoadImage("gfx\game_interface\symbol_mana.png")
    g_interface\ecaterina_mana_bar = LoadImage("gfx\game_interface\progressive_bar.png")
    g_interface\teodor_portrait = LoadImage("gfx\game_interface\teodor.jpg")
    g_interface\teodor_life_icon = LoadImage("gfx\game_interface\symbol_life.png")
    g_interface\teodor_life_bar = LoadImage("gfx\game_interface\progressive_bar.png")
    g_interface\btn_sneak_off = LoadImage("gfx\game_interface\button_sneak_01.png")
    g_interface\btn_walk_off = LoadImage("gfx\game_interface\button_walk_01.png")
    g_interface\btn_run_off = LoadImage("gfx\game_interface\button_run_01.png")
    g_interface\btn_sneak_on = LoadImage("gfx\game_interface\button_sneak_02.png")
    g_interface\btn_walk_on = LoadImage("gfx\game_interface\button_walk_02.png")
    g_interface\btn_run_on = LoadImage("gfx\game_interface\button_run_02.png")
    If screen_width < 800.0
        g_interface\scale_x = screen_width / 800.0
        g_interface\scale_y = screen_height / 600.0
        ScaleImage(g_interface\ecaterina_portrait, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\ecaterina_life_icon, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\ecaterina_mana_icon, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\ecaterina_life_bar, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\ecaterina_mana_bar, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\teodor_portrait, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\teodor_life_icon, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\teodor_life_bar, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\petru_portrait, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\petru_life_icon, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\petru_life_bar, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_sneak_off, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_walk_off, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_run_off, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_sneak_on, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_walk_on, g_interface\scale_x, g_interface\scale_y)
        ScaleImage(g_interface\btn_run_on, g_interface\scale_x, g_interface\scale_y)
    EndIf
    g_interface\item_icons(1) = LoadImage("gfx\game_interface\shield.png")
    ScaleImage(g_interface\item_icons(1), 0.5, 0.5)
    g_interface\item_icons(2) = LoadImage("gfx\game_interface\besta.png")
    ScaleImage(g_interface\item_icons(2), 0.5, 0.5)
    g_interface\item_icons(3) = LoadImage("gfx\game_interface\gear.png")
    ScaleImage(g_interface\item_icons(3), 0.5, 0.5)
    g_interface\item_icons(4) = LoadImage("gfx\game_interface\red_crystal.png")
    ScaleImage(g_interface\item_icons(4), 0.5, 0.5)
    g_interface\item_icons(5) = LoadImage("gfx\game_interface\green_crystal.png")
    ScaleImage(g_interface\item_icons(5), 0.5, 0.5)
    g_interface\item_icons(6) = LoadImage("gfx\game_interface\blue_crystal.png")
    ScaleImage(g_interface\item_icons(6), 0.5, 0.5)
    Return
End Function

; === _ffree_if @ 0x0516e0 (608 B) ===
Function free_if()
    FreeImage(g_interface\petru_portrait)
    FreeImage(g_interface\petru_life_icon)
    FreeImage(g_interface\petru_life_bar)
    FreeImage(g_interface\ecaterina_portrait)
    FreeImage(g_interface\ecaterina_life_icon)
    FreeImage(g_interface\ecaterina_life_bar)
    FreeImage(g_interface\ecaterina_mana_icon)
    FreeImage(g_interface\ecaterina_mana_bar)
    FreeImage(g_interface\teodor_portrait)
    FreeImage(g_interface\teodor_life_icon)
    FreeImage(g_interface\teodor_life_bar)
    FreeImage(g_interface\btn_sneak_off)
    FreeImage(g_interface\btn_walk_off)
    FreeImage(g_interface\btn_run_off)
    FreeImage(g_interface\btn_sneak_on)
    FreeImage(g_interface\btn_walk_on)
    FreeImage(g_interface\btn_run_on)
    FreeImage(g_interface\item_icons(1))
    FreeImage(g_interface\item_icons(2))
    FreeImage(g_interface\item_icons(3))
    FreeImage(g_interface\item_icons(4))
    FreeImage(g_interface\item_icons(5))
    FreeImage(g_interface\item_icons(6))
    Return 0
End Function

; === _finteract_if @ 0x051940 (2400 B) ===
Function interact_if(mouse_x#, mouse_y#, screen_width#, screen_height#)
    Local ecaterina_x#
    Local teodor_x#
    If g_iscrwidth < 800
        ecaterina_x = Float((((g_iscrwidth Sar 1) - (ImageWidth(g_interface\ecaterina_life_bar) Sar 1)) + 24))
    Else
        ecaterina_x = Float(((g_iscrwidth Sar 1) - ((((ImageWidth(g_interface\ecaterina_portrait) + 8) + ImageWidth(g_interface\ecaterina_life_icon)) + ImageWidth(g_interface\ecaterina_life_bar)) Sar 1)))
    EndIf
    If g_iscrwidth < 800
        teodor_x = Float(((g_iscrwidth - ImageWidth(g_interface\teodor_life_bar)) + 14))
    Else
        teodor_x = ((((Float(g_iscrwidth) - (30.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_portrait)) * g_interface\scale_x)) - (10.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_icon)) * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_bar)) * g_interface\scale_x)
    EndIf
    If ((((38.0 * g_interface\scale_x) < mouse_x) And ((81.0 * g_interface\scale_x) > mouse_x)) And (((38.0 * g_interface\scale_y) < mouse_y) And ((88.0 * g_interface\scale_y) > mouse_y))) <> 0
        g_controls\select_avatar_1 = 1
        Return 1
    EndIf
    If ((((ecaterina_x * g_interface\scale_x) < mouse_x) And (((ecaterina_x + 43.0) * g_interface\scale_x) > mouse_x)) And (((38.0 * g_interface\scale_y) < mouse_y) And ((88.0 * g_interface\scale_y) > mouse_y))) <> 0
        g_controls\select_avatar_2 = 1
        Return 1
    EndIf
    If ((((teodor_x * g_interface\scale_x) < mouse_x) And (((teodor_x + 43.0) * g_interface\scale_x) > mouse_x)) And (((38.0 * g_interface\scale_y) < mouse_y) And ((88.0 * g_interface\scale_y) > mouse_y))) <> 0
        g_controls\select_avatar_3 = 1
        Return 1
    EndIf
    If (((((55.0 + g_interface\button_spacing) * g_interface\scale_x) < mouse_x) And ((((55.0 + g_interface\button_spacing) * g_interface\scale_x) + Float(ImageWidth(g_interface\btn_walk_off))) > mouse_x)) And (((((screen_height - 35.0) - Float(ImageHeight(g_interface\btn_walk_off))) - 32.0) < mouse_y) And ((screen_height - 35.0) > mouse_y))) <> 0
        g_controls\always_run = 0
        Return 1
    EndIf
    If ((((((g_interface\button_spacing * 2.0) + 89.0) * g_interface\scale_x) < mouse_x) And (((((g_interface\button_spacing * 2.0) + 89.0) * g_interface\scale_x) + Float(ImageWidth(g_interface\btn_run_off))) > mouse_x)) And ((((screen_height - 67.0) - Float(ImageHeight(g_interface\btn_run_off))) < mouse_y) And ((screen_height - 35.0) > mouse_y))) <> 0
        g_controls\always_run = 1
        Return 1
    EndIf
    Return 0
End Function

; === _fpaint_if @ 0x0522a0 (7552 B) ===
Function paint_if(screen_width#, screen_height#, ecaterina_health, ecaterina_mana, teodor_health, petru_health)
    Local ecaterina_health_w#
    Local ecaterina_mana_w#
    Local teodor_health_w#
    Local petru_health_w#
    Local box_x1#
    Local box_x2#
    Local box_y1#
    Local box_y2#
    Local panel_x#
    Local i
    Local cur_avatar.avatar*
    DrawImage(g_interface\petru_portrait, Int((38.0 * g_interface\scale_x)), Int((38.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\petru_life_icon, Int((88.0 * g_interface\scale_x)), Int((49.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\petru_life_bar, Int((111.0 * g_interface\scale_x)), Int((54.0 * g_interface\scale_y)), 0)
    drawavataritems(g_game\local_player\avatars(0), Int(((38.0 * g_interface\scale_x) + 70.0)), 75)
    Color(255, 0, 0)
    petru_health_w = Float(((petru_health * 139) / 100)) * g_interface\scale_x
    Rect(Int((118.0 * g_interface\scale_x)), Int((57.0 * g_interface\scale_y)), Int(petru_health_w), Int((8.0 * g_interface\scale_y)), 1)
    If screen_width < 800.0
        panel_x = ((screen_width / 2.0) - Float((ImageWidth(g_interface\ecaterina_life_bar) Sar 1))) + 24.0
    Else
        panel_x = (screen_width / 2.0) - Float(((((ImageWidth(g_interface\ecaterina_portrait) + 8) + ImageWidth(g_interface\ecaterina_life_icon)) + ImageWidth(g_interface\ecaterina_life_bar)) Sar 1))
    EndIf
    DrawImage(g_interface\ecaterina_portrait, Int((panel_x * g_interface\scale_x)), Int((38.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\ecaterina_life_icon, Int(((panel_x + 51.0) * g_interface\scale_x)), Int((39.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\ecaterina_life_bar, Int(((panel_x + 73.0) * g_interface\scale_x)), Int((44.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\ecaterina_mana_icon, Int(((panel_x + 51.0) * g_interface\scale_x)), Int((59.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\ecaterina_mana_bar, Int(((panel_x + 73.0) * g_interface\scale_x)), Int((64.0 * g_interface\scale_y)), 0)
    drawavataritems(g_game\local_player\avatars(1), Int(((panel_x * g_interface\scale_x) + 70.0)), 84)
    ecaterina_health_w = Float(((ecaterina_health * 139) / 100)) * g_interface\scale_x
    Rect(Int((((panel_x + 81.0) * g_interface\scale_x) - 1.0)), Int((47.0 * g_interface\scale_y)), Int(ecaterina_health_w), Int((8.0 * g_interface\scale_y)), 1)
    Color(0, 0, 255)
    ecaterina_mana_w = Float(((ecaterina_mana * 139) / 100)) * g_interface\scale_x
    Rect(Int(((panel_x + 81.0) * g_interface\scale_x)), Int((67.0 * g_interface\scale_y)), Int(ecaterina_mana_w), Int((8.0 * g_interface\scale_y)), 1)
    If screen_width < 800.0
        panel_x = (screen_width - Float(ImageWidth(g_interface\teodor_life_bar))) + 14.0
    Else
        panel_x = ((((screen_width - (30.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_portrait)) * g_interface\scale_x)) - (10.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_icon)) * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_bar)) * g_interface\scale_x)
    EndIf
    DrawImage(g_interface\teodor_portrait, Int((panel_x * g_interface\scale_x)), Int((38.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\teodor_life_icon, Int(((panel_x + 51.0) * g_interface\scale_x)), Int((49.0 * g_interface\scale_y)), 0)
    DrawImage(g_interface\teodor_life_bar, Int(((panel_x + 73.0) * g_interface\scale_x)), Int((54.0 * g_interface\scale_y)), 0)
    drawavataritems(g_game\local_player\avatars(2), Int(((panel_x * g_interface\scale_x) + 70.0)), 75)
    Color(255, 0, 0)
    teodor_health_w = Float(((teodor_health * 139) / 100)) * g_interface\scale_x
    Rect(Int((((panel_x + 79.0) * g_interface\scale_x) + 1.0)), Int((57.0 * g_interface\scale_y)), Int(teodor_health_w), Int((8.0 * g_interface\scale_y)), 1)
    If g_controls\walk_mode = 1
        DrawImage(g_interface\btn_sneak_on, Int((35.0 * g_interface\scale_x)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_walk_off, Int((((35.0 + g_interface\button_spacing) + 20.0) * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_run_off, Int(((((g_interface\button_spacing * 2.0) + 35.0) + 54.0) * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
    ElseIf g_controls\walk_mode = 2
        DrawImage(g_interface\btn_sneak_off, Int((35.0 * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_walk_on, Int((((35.0 + g_interface\button_spacing) + 20.0) * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_run_off, Int(((((g_interface\button_spacing * 2.0) + 35.0) + 54.0) * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
    ElseIf g_controls\walk_mode = 3
        DrawImage(g_interface\btn_sneak_off, Int((35.0 * g_interface\scale_y)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_walk_off, Int((((35.0 + g_interface\button_spacing) + 20.0) * g_interface\scale_x)), Int(((screen_height - 35.0) - 32.0)), 0)
        DrawImage(g_interface\btn_run_on, Int(((((g_interface\button_spacing * 2.0) + 35.0) + 54.0) * g_interface\scale_x)), Int(((screen_height - 35.0) - 32.0)), 0)
    EndIf
    For i = 0 To 2
        cur_avatar = g_game\local_player\avatars(i)
        If cur_avatar\selected <> 0
            If i = 0
                box_x1 = 38.0
                box_x2 = 80.0
                box_y1 = 37.0
                box_y2 = 87.0
            ElseIf i = 1
                If screen_width < 800.0
                    panel_x = ((screen_width / 2.0) - Float((ImageWidth(g_interface\ecaterina_life_bar) Sar 1))) + 24.0
                Else
                    panel_x = (screen_width / 2.0) - Float(((((ImageWidth(g_interface\ecaterina_portrait) + 8) + ImageWidth(g_interface\ecaterina_life_icon)) + ImageWidth(g_interface\ecaterina_life_bar)) Sar 1))
                EndIf
                box_x1 = panel_x
                box_x2 = (panel_x + 43.0) - 1.0
                box_y1 = 37.0
                box_y2 = 87.0
            ElseIf i = 2
                If screen_width < 800.0
                    panel_x = (screen_width - Float(ImageWidth(g_interface\teodor_life_bar))) + 14.0
                Else
                    panel_x = ((((screen_width - (30.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_portrait)) * g_interface\scale_x)) - (10.0 * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_icon)) * g_interface\scale_x)) - (Float(ImageWidth(g_interface\teodor_life_bar)) * g_interface\scale_x)
                EndIf
                box_x1 = panel_x
                box_x2 = (panel_x + 43.0) - 1.0
                box_y1 = 37.0
                box_y2 = 87.0
            EndIf
            Line(Int(((box_x1 - 1.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)), Int(((box_x2 + 1.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)))
            Line(Int(((box_x1 - 1.0) * g_interface\scale_x)), Int(((box_y1 - 1.0) * g_interface\scale_y)), Int(((box_x2 + 1.0) * g_interface\scale_x)), Int(((box_y1 - 1.0) * g_interface\scale_y)))
            Line(Int(((box_x2 + 1.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)), Int(((box_x2 + 1.0) * g_interface\scale_y)), Int(((box_y2 + 1.0) * g_interface\scale_y)))
            Line(Int(((box_x2 + 2.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)), Int(((box_x2 + 2.0) * g_interface\scale_y)), Int(((box_y2 + 1.0) * g_interface\scale_y)))
            Line(Int(((box_x1 - 1.0) * g_interface\scale_x)), Int(((box_y2 + 1.0) * g_interface\scale_y)), Int(((box_x2 + 1.0) * g_interface\scale_y)), Int(((box_y2 + 1.0) * g_interface\scale_y)))
            Line(Int(((box_x1 - 1.0) * g_interface\scale_x)), Int(((box_y2 + 2.0) * g_interface\scale_y)), Int(((box_x2 + 1.0) * g_interface\scale_y)), Int(((box_y2 + 2.0) * g_interface\scale_y)))
            Line(Int(((box_x1 - 1.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)), Int(((box_x1 - 1.0) * g_interface\scale_y)), Int(((box_y2 + 1.0) * g_interface\scale_y)))
            Line(Int(((box_x1 - 2.0) * g_interface\scale_x)), Int((box_y1 * g_interface\scale_y)), Int(((box_x1 - 2.0) * g_interface\scale_y)), Int(((box_y2 + 1.0) * g_interface\scale_y)))
        EndIf
    Next
    Return 0
End Function

; === _fdrawavataritems @ 0x054020 (208 B) ===
Function drawavataritems(cur_avatar.avatar*, x, y)
    Local i
    While i <= 2
        If cur_avatar\items(i) <> 0
            DrawImage(g_interface\item_icons(cur_avatar\items(i)), x, y, 0)
            x = x + 16
        EndIf
        i = i + 1
    Wend
    Return
End Function
