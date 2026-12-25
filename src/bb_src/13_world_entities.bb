; Auto-lifted from vog.exe RT_RCDATA/1111 — module 13_world_entities (functions 252..387)

; === _fworldparse @ 0x01f850 (400 B) ===
Function worldparse(world.glworld*)
    Local ent.gentity*
    Local user_data.gentusr*
    ent = glworldgetgentities(world)
    While ent <> Null
        user_data = ent\user_data
        parseentity(ent)
        ent = glworldnextgentity(ent)
    Wend
    t_5 = glworldgetgentities(world)
    entityshout(t_5, "worldspawn")
    Return
End Function

; === _fworlddelete @ 0x01f9e0 (320 B) ===
Function worlddelete(world.glworld*)
    Local ent.gentity*
    Local next_ent.gentity*
    ent = glworldgetgentities(world)
    While ent <> Null
        next_ent = glworldnextgentity(ent)
        deleteentity(ent)
        ent = next_ent
    Wend
    Return 0
End Function

; === _fparseentity @ 0x01fb20 (4816 B) ===
Function parseentity(ent.gentity*)
    Local user_data.gentusr*
    Local class_name$
    Local parent_name$
    Local parent_ent.gentity*
    Local sel_class$
    user_data = ent\user_data
    If ent\user_data\parsed = 0
        If ((((ent\mesh_type = 0) Or (ent\mesh_type = 1)) Or (ent\mesh_type = 3)) Or (ent\mesh_type = 2)) <> 0
            If ent\mesh_type <> 2
                EntityPickMode(ent\entity, 2, 1)
            EndIf
            EntityType(ent\entity, 2, 1)
        EndIf
        class_name = Lower(gentitygetfieldvalue(ent, "class"))
        user_data\target = Lower(gentitygetfieldvalue(ent, "target"))
        user_data\target_name = Lower(gentitygetfieldvalue(ent, "targetname"))
        user_data\kill_target = Lower(gentitygetfieldvalue(ent, "killtarget"))
        parent_name = gentitygetfieldvalue(ent, "parent")
        If parent_name <> ""
            parent_ent = findgentity(ent\world, parent_name)
            If parent_ent <> Null
                gentitysetparent(ent, parent_ent\entity)
            EndIf
        EndIf
        sel_class = class_name
        Select sel_class
            Case "player_spawn"
                player_spawn_parse(ent)
            Case "func_skyplane"
                func_skyplane_parse(ent)
            Case "particle_emitter"
                particle_emitter_parse(ent)
            Case "trigger_touch"
                trigger_touch_parse(ent)
            Case "mana_fountain"
                mana_fountain_parse(ent)
            Case "func_animate"
                func_animate_parse(ent)
            Case "message"
                message_parse(ent)
            Case "func_item"
                func_item_parse(ent)
            Case "func_button"
                func_button_parse(ent)
            Case "monster_eyes"
                monster_eyes_parse(ent)
            Case "func_changelevel"
                func_changelevel_parse(ent)
            Case "func_waterplane"
                func_waterplane_parse(ent)
            Case "func_sound"
                func_sound_parse(ent)
            Case "trigger_hurt"
                trigger_hurt_parse(ent)
            Case "monster_spitplant"
                monster_spitplant_parse(ent)
            Case "monster_magictree"
                monster_magictree_parse(ent)
            Case "func_looserocks"
                func_looserocks_parse(ent)
            Case "func_keyfit"
                func_keyfit_parse(ent)
            Case "monster_ghost"
                monster_ghost_parse(ent)
            Case "monster_zombie"
                monster_zombie_parse(ent)
            Case "trigger_count"
                trigger_count_parse(ent)
            Case "func_coltype"
                func_coltype_parse(ent)
            Case "monster_vlad"
                monster_vlad_parse(ent)
            Case "path_point"
                path_point_parse(ent)
            Case "func_env"
                func_env_parse(ent)
            Case "func_glass"
                func_glass_parse(ent)
            Case "func_portal"
                func_portal_parse(ent)
            Case "monster_batdemon"
                monster_batdemon_parse(ent)
            Case "func_endgame"
                func_endgame_parse(ent)
            Case "trigger_spawnlevel"
                trigger_spawnlevel_parse(ent)
        End Select
        user_data\parsed = 1
    EndIf
    Return 0
End Function

; === _fdeleteentity @ 0x020df0 (1376 B) ===
Function deleteentity(ent.gentity*)
    Local user_data.gentusr*
    Local class_id
    user_data = ent\user_data
    class_id = user_data\class_id
    Select class_id
        Case 1
            player_spawn_delete(ent)
        Case 2
            func_skyplane_delete(ent)
        Case 3
            particle_emitter_delete(ent)
        Case 4
            trigger_touch_delete(ent)
        Case 5
            mana_fountain_delete(ent)
        Case 6
            func_animate_delete(ent)
        Case 7
            message_delete(ent)
        Case 8
            func_item_delete(ent)
        Case 9
            func_button_delete(ent)
        Case 10
            monster_eyes_delete(ent)
        Case 11
            func_changelevel_delete(ent)
        Case 12
            func_waterplane_delete(ent)
        Case 13
            func_sound_delete(ent)
        Case 14
            trigger_hurt_delete(ent)
        Case 15
            monster_spitplant_delete(ent)
        Case 16
            monster_magictree_delete(ent)
        Case 17
            func_looserocks_delete(ent)
        Case 18
            func_keyfit_delete(ent)
        Case 19
            monster_ghost_delete(ent)
        Case 20
            monster_zombie_delete(ent)
        Case 21
            trigger_count_delete(ent)
        Case 22
            func_coltype_delete(ent)
        Case 23
            monster_vlad_delete(ent)
        Case 24
            path_point_delete(ent)
        Case 25
            func_env_delete(ent)
        Case 26
            func_glass_delete(ent)
        Case 27
            func_portal_delete(ent)
        Case 28
            monster_batdemon_delete(ent)
        Case 29
            func_endgame_delete(ent)
        Case 30
            trigger_spawnlevel_delete(ent)
    End Select
    Return 0
End Function

; === _fworldloop @ 0x021350 (1568 B) ===
Function worldloop(world.glworld*)
    Local ent.gentity*
    Local class_id
    glworldupdate(world, 1)
    ent = glworldgetgentities(world)
    While ent <> Null
        If ent\user_data\killed = 0
            class_id = ent\user_data\class_id
            Select class_id
                Case 1
                    player_spawn_loop(ent)
                Case 2
                    func_skyplane_loop(ent)
                Case 3
                    particle_emitter_loop(ent)
                Case 4
                    trigger_touch_loop(ent)
                Case 5
                    mana_fountain_loop(ent)
                Case 6
                    func_animate_loop(ent)
                Case 7
                    message_loop(ent)
                Case 8
                    func_item_loop(ent)
                Case 9
                    func_button_loop(ent)
                Case 10
                    monster_eyes_loop(ent)
                Case 11
                    func_changelevel_loop(ent)
                Case 12
                    func_waterplane_loop(ent)
                Case 13
                    func_sound_loop(ent)
                Case 14
                    trigger_hurt_loop(ent)
                Case 15
                    monster_spitplant_loop(ent)
                Case 16
                    monster_magictree_loop(ent)
                Case 17
                    func_looserocks_loop(ent)
                Case 18
                    func_keyfit_loop(ent)
                Case 19
                    monster_ghost_loop(ent)
                Case 20
                    monster_zombie_loop(ent)
                Case 21
                    trigger_count_loop(ent)
                Case 22
                    func_coltype_loop(ent)
                Case 23
                    monster_vlad_loop(ent)
                Case 24
                    path_point_loop(ent)
                Case 25
                    func_env_loop(ent)
                Case 26
                    func_glass_loop(ent)
                Case 27
                    func_portal_loop(ent)
                Case 28
                    monster_batdemon_loop(ent)
                Case 29
                    func_endgame_loop(ent)
                Case 30
                    trigger_spawnlevel_loop(ent)
            End Select
        EndIf
        ent = glworldnextgentity(ent)
    Wend
    Return 0
End Function

; === _factivategentity @ 0x021970 (1408 B) ===
Function activategentity(ent.gentity*)
    Local user_data.gentusr*
    Local class_id
    If ent\user_data\killed = 0
        user_data = ent\user_data
        class_id = user_data\class_id
        Select class_id
            Case 1
                player_spawn_activate(ent)
            Case 2
                func_skyplane_activate(ent)
            Case 3
                particle_emitter_activate(ent)
            Case 4
                trigger_touch_activate(ent)
            Case 5
                mana_fountain_activate(ent)
            Case 6
                func_animate_activate(ent)
            Case 7
                message_activate(ent)
            Case 8
                func_item_activate(ent)
            Case 9
                func_button_activate(ent)
            Case 10
                monster_eyes_activate(ent)
            Case 11
                func_changelevel_activate(ent)
            Case 12
                func_waterplane_activate(ent)
            Case 13
                func_sound_activate(ent)
            Case 14
                trigger_hurt_activate(ent)
            Case 15
                monster_spitplant_activate(ent)
            Case 16
                monster_magictree_activate(ent)
            Case 17
                func_looserocks_activate(ent)
            Case 18
                func_keyfit_activate(ent)
            Case 19
                monster_ghost_activate(ent)
            Case 20
                monster_zombie_activate(ent)
            Case 21
                trigger_count_activate(ent)
            Case 22
                func_coltype_activate(ent)
            Case 23
                monster_vlad_activate(ent)
            Case 24
                path_point_activate(ent)
            Case 25
                func_env_activate(ent)
            Case 26
                func_glass_activate(ent)
            Case 27
                func_portal_activate(ent)
            Case 28
                monster_batdemon_activate(ent)
            Case 29
                func_endgame_activate(ent)
            Case 30
                trigger_spawnlevel_activate(ent)
        End Select
    EndIf
    Return 0
End Function

; === _fentityshout @ 0x021ef0 (672 B) ===
Function entityshout(ent.gentity*, target$)
    Local cur_ent.gentity*
    If target = ""
        target = ent\user_data\target
    EndIf
    If target <> ""
        cur_ent = ent\world\entities
        While cur_ent <> Null
            If cur_ent\user_data\target_name = target
                activategentity(cur_ent)
                entitykilltarget(cur_ent, "")
            EndIf
            cur_ent = cur_ent\next_entity
        Wend
    EndIf
    Return 0
End Function

; === _fentitykilltarget @ 0x022190 (624 B) ===
Function entitykilltarget(ent.gentity*, kill_target$)
    Local cur_ent.gentity*
    If kill_target = ""
        kill_target = ent\user_data\kill_target
    EndIf
    If kill_target <> ""
        cur_ent = ent\world\entities
        While cur_ent <> Null
            If cur_ent\user_data\target_name = kill_target
                cur_ent\user_data\killed = 1
            EndIf
            cur_ent = cur_ent\next_entity
        Wend
    EndIf
    Return 0
End Function

; === _fentityhurt @ 0x022400 (288 B) ===
Function entityhurt(ent.gentity*, damage#, dmg_type)
    If ent\user_data\health = 0.0
        Return 0
    EndIf
    If (dmg_type And ent\user_data\dmg_types) <> 0
        ent\user_data\health = ent\user_data\health - damage
        If ent\user_data\health < 0.0
            ent\user_data\health = -1.0
        EndIf
    EndIf
    Return 0
End Function

; === _fplayer_spawn_parse @ 0x022520 (848 B) ===
Function player_spawn_parse(ent.gentity*)
    Local spawn.tplayer_spawn*
    Local spawn_type$
    Local sel_type$
    ent\user_data\class_id = 1
    ent\user_data\player_spawn = New tplayer_spawn
    spawn = ent\user_data\player_spawn
    spawn_type = Lower(gentitygetfieldvalue(ent, "type"))
    sel_type = spawn_type
    Select sel_type
        Case "petru"
            spawn\avatar_type = 1
        Case "ecaterina"
            spawn\avatar_type = 2
        Case "teodor"
            spawn\avatar_type = 3
    End Select
    spawn\spawn_level = Int(gentitygetfieldvalue(ent, "level"))
    Return
End Function

; === _fplayer_spawn_delete @ 0x022870 (144 B) ===
Function player_spawn_delete(ent.gentity*)
    Local spawn.tplayer_spawn*
    spawn = ent\user_data\player_spawn
    Delete spawn
    Return
End Function

; === _fplayer_spawn_loop @ 0x022900 (128 B) ===
Function player_spawn_loop(ent.gentity*)
    Local spawn.tplayer_spawn*
    spawn = ent\user_data\player_spawn
    Return
End Function

; === _fplayer_spawn_activate @ 0x022980 (128 B) ===
Function player_spawn_activate(ent.gentity*)
    Local spawn.tplayer_spawn*
    spawn = ent\user_data\player_spawn
    Return
End Function

; === _ffindplayerspawn @ 0x022a00 (352 B) ===
Function findplayerspawn.gentity*(world.glworld*, avatar_type, spawn_level)
    Local ent.gentity*
    ent = world\entities
    While ent <> Null
        If ent\user_data\class_id = 1
            If ((ent\user_data\player_spawn\avatar_type = avatar_type) And (ent\user_data\player_spawn\spawn_level = spawn_level)) <> 0
                Return ent
            EndIf
        EndIf
        ent = ent\next_entity
    Wend
    Return Null
End Function

; === _ffunc_skyplane_parse @ 0x022b60 (560 B) ===
Function func_skyplane_parse(ent.gentity*)
    Local skyplane.tfunc_skyplane*
    ent\user_data\class_id = 2
    ent\user_data\func_skyplane = New tfunc_skyplane
    skyplane = ent\user_data\func_skyplane
    t_2 = gentitygetfieldvalue(ent, "speed")
    parsestring(t_2, " ")
    If getparsedstringcount() > 0
        skyplane\speed_x = Float(getparsedstring(0))
    EndIf
    If getparsedstringcount() > 1
        skyplane\speed_z = Float(getparsedstring(0))
    EndIf
    EntityType(ent\entity, 0, 0)
    EntityPickMode(ent\entity, 0, 1)
    Return
End Function

; === _ffunc_skyplane_loop @ 0x022d90 (240 B) ===
Function func_skyplane_loop(ent.gentity*)
    Local skyplane.tfunc_skyplane*
    skyplane = ent\user_data\func_skyplane
    MoveEntity(ent\entity, skyplane\speed_x * g_fdeltatime, 0.0, skyplane\speed_z * g_fdeltatime)
    Return
End Function

; === _ffunc_skyplane_activate @ 0x022e80 (128 B) ===
Function func_skyplane_activate(ent.gentity*)
    Local skyplane.tfunc_skyplane*
    skyplane = ent\user_data\func_skyplane
    Return
End Function

; === _ffunc_skyplane_delete @ 0x022f00 (144 B) ===
Function func_skyplane_delete(ent.gentity*)
    Local skyplane.tfunc_skyplane*
    skyplane = ent\user_data\func_skyplane
    Delete skyplane
    Return
End Function

; === _fparticle_emitter_parse @ 0x022f90 (4144 B) ===
Function particle_emitter_parse(ent.gentity*)
    Local particle_emitter.tparticle_emitter*
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    Local src_ent.gentity*
    Local particle_entity
    ent\user_data\class_id = 3
    ent\user_data\particle_emitter = New tparticle_emitter
    particle_emitter = ent\user_data\particle_emitter
    emitter = createemitter(ent\entity, 0)
    particle_def = emittergetparticledef(emitter)
    src_ent = findgentity(ent\world, gentitygetfieldvalue(ent, "entity"))
    particle_entity = 0
    If src_ent <> Null
        particle_entity = src_ent\entity
    EndIf
    If particle_entity = 0
        particle_entity = CreateSprite(0)
    EndIf
    If Int(gentitygetfieldvalue(ent, "collision")) <> 0
        EntityType(particle_entity, 5, 0)
    Else
        EntityType(particle_entity, 0, 0)
    EndIf
    particledefentity(particle_def, particle_entity)
    t_11 = gentitygetfieldvalue(ent, "sizes")
    parsestring(t_11, " ")
    t_14 = Float(getparsedstring(2))
    t_16 = Float(getparsedstring(3))
    t_18 = Float(getparsedstring(1))
    t_20 = Float(getparsedstring(0))
    particledefsizes(particle_def, t_20, t_18, t_14, t_16)
    t_22 = gentitygetfieldvalue(ent, "colors")
    parsestring(t_22, " ")
    t_25 = Float(getparsedstring(4))
    t_27 = Float(getparsedstring(5))
    t_29 = Float(getparsedstring(3))
    t_31 = Float(getparsedstring(2))
    t_33 = Float(getparsedstring(1))
    t_35 = Float(getparsedstring(0))
    particledefcolors(particle_def, t_35, t_33, t_31, t_29, t_25, t_27)
    t_37 = gentitygetfieldvalue(ent, "lifes")
    parsestring(t_37, " ")
    t_40 = Float(getparsedstring(0))
    t_42 = Float(getparsedstring(1))
    particledeflifes(particle_def, t_40, t_42)
    t_44 = gentitygetfieldvalue(ent, "alphas")
    parsestring(t_44, " ")
    t_47 = Float(getparsedstring(0))
    t_49 = Float(getparsedstring(1))
    particledefalphas(particle_def, t_47, t_49)
    t_52 = Float(gentitygetfieldvalue(ent, "damping"))
    particledefdamping(particle_def, t_52)
    t_55 = Float(gentitygetfieldvalue(ent, "chaos"))
    particledefchaos(particle_def, t_55)
    t_58 = Float(gentitygetfieldvalue(ent, "bounce"))
    particledefbounce(particle_def, t_58)
    t_61 = Float(gentitygetfieldvalue(ent, "strech"))
    particledefstrech(particle_def, t_61)
    t_64 = Int(gentitygetfieldvalue(ent, "rotate"))
    particledefrotate(particle_def, t_64)
    t_67 = Float(gentitygetfieldvalue(ent, "rate"))
    emittersetrate(emitter, t_67)
    t_69 = gentitygetfieldvalue(ent, "pos_offset")
    parsestring(t_69, " ")
    t_72 = Float(getparsedstring(4))
    t_74 = Float(getparsedstring(5))
    t_76 = Float(getparsedstring(3))
    t_78 = Float(getparsedstring(2))
    t_80 = Float(getparsedstring(1))
    t_82 = Float(getparsedstring(0))
    emittersetposoffset(emitter, t_82, t_80, t_78, t_76, t_72, t_74)
    t_84 = gentitygetfieldvalue(ent, "speed_offset")
    parsestring(t_84, " ")
    t_87 = Float(getparsedstring(4))
    t_89 = Float(getparsedstring(5))
    t_91 = Float(getparsedstring(3))
    t_93 = Float(getparsedstring(2))
    t_95 = Float(getparsedstring(1))
    t_97 = Float(getparsedstring(0))
    emittersetspeedoffset(emitter, t_97, t_95, t_93, t_91, t_87, t_89)
    t_99 = gentitygetfieldvalue(ent, "global_speed")
    parsestring(t_99, " ")
    t_102 = Float(getparsedstring(1))
    t_104 = Float(getparsedstring(2))
    t_106 = Float(getparsedstring(0))
    emittersetglobalspeed(emitter, t_106, t_102, t_104)
    particle_emitter\emitter = emitter
    emitterplay(particle_emitter\emitter, 9999999.0, 0)
    Return
End Function

; === _fparticle_emitter_delete @ 0x023fc0 (160 B) ===
Function particle_emitter_delete(ent.gentity*)
    Local particle_emitter.tparticle_emitter*
    particle_emitter = ent\user_data\particle_emitter
    freeemitter(particle_emitter\emitter)
    Delete particle_emitter
    Return
End Function

; === _fparticle_emitter_loop @ 0x024060 (128 B) ===
Function particle_emitter_loop(ent.gentity*)
    Local particle_emitter.tparticle_emitter*
    particle_emitter = ent\user_data\particle_emitter
    Return
End Function

; === _fparticle_emitter_activate @ 0x0240e0 (176 B) ===
Function particle_emitter_activate(ent.gentity*)
    Local particle_emitter.tparticle_emitter*
    particle_emitter = ent\user_data\particle_emitter
    entityshout(ent, "")
    Return
End Function

; === _ftrigger_touch_parse @ 0x024190 (1008 B) ===
Function trigger_touch_parse(ent.gentity*)
    Local trigger.ttrigger_touch*
    ent\user_data\class_id = 4
    ent\user_data\trigger_touch = New ttrigger_touch
    trigger = ent\user_data\trigger_touch
    trigger\wait_time = Float(gentitygetfieldvalue(ent, "wait"))
    trigger\wait_timer = 0.0
    trigger\retouch = Int(gentitygetfieldvalue(ent, "retouch"))
    trigger\touched = 0
    trigger\no_sneak = Int(gentitygetfieldvalue(ent, "nosneak"))
    trigger\remaining_count = Int(gentitygetfieldvalue(ent, "count"))
    If trigger\remaining_count = 0
        trigger\remaining_count = 999999
    EndIf
    trigger\msg_key = gentitygetfieldvalue(ent, "msg")
    ent\user_data\health = Float(gentitygetfieldvalue(ent, "health"))
    ent\user_data\dmg_types = Int(gentitygetfieldvalue(ent, "dmgtypes"))
    If ent\user_data\dmg_types = 0
        ent\user_data\dmg_types = 1
    EndIf
    Return
End Function

; === _ftrigger_touch_delete @ 0x024580 (144 B) ===
Function trigger_touch_delete(ent.gentity*)
    Local trigger.ttrigger_touch*
    trigger = ent\user_data\trigger_touch
    Delete trigger
    Return
End Function

; === _ftrigger_touch_loop @ 0x024610 (1200 B) ===
Function trigger_touch_loop(ent.gentity*)
    Local trigger.ttrigger_touch*
    Local was_touched
    Local av.avatar*
    trigger = ent\user_data\trigger_touch
    was_touched = 0
    av = g_game\avatar_list
    While av <> Null
        If av\owner <> Null
            If ((ent\mesh_type = 6) Or (ent\mesh_type = 7)) <> 0
                If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                    If trigger\no_sneak <> 0
                        If av\cur_action <> Null
                            If ((av\cur_action\action_type = 1) And (av\cur_action\mode <> 1)) <> 0
                                trigger_touch_activate(ent)
                                was_touched = 1
                            EndIf
                        EndIf
                    Else
                        trigger_touch_activate(ent)
                        was_touched = 1
                    EndIf
                EndIf
            ElseIf ent\user_data\health < 0.0
                ent\user_data\health = Float(gentitygetfieldvalue(ent, "health"))
                trigger_touch_activate(ent)
                was_touched = 1
            EndIf
        EndIf
        av = av\next_avatar
    Wend
    If was_touched = 0
        trigger\touched = 0
    EndIf
    trigger\wait_timer = trigger\wait_timer - g_fdeltatime
    If trigger\wait_timer < 0.0
        trigger\wait_timer = 0.0
    EndIf
    Return
End Function

; === _ftrigger_touch_activate @ 0x024ac0 (608 B) ===
Function trigger_touch_activate(ent.gentity*)
    Local trigger.ttrigger_touch*
    trigger = ent\user_data\trigger_touch
    If ((trigger\wait_timer = 0.0) And (trigger\remaining_count > 0)) <> 0
        If (trigger\retouch And trigger\touched) = 0
            entityshout(ent, "")
            entitykilltarget(ent, "")
            If trigger\msg_key <> ""
                t_4 = msg(trigger\msg_key)
                addscrmessage(t_4, 0.0, 1)
            EndIf
            trigger\wait_timer = trigger\wait_time
            trigger\touched = 1
            trigger\remaining_count = trigger\remaining_count - 1
        EndIf
    EndIf
    Return 0
End Function

; === _fmana_fountain_parse @ 0x024d20 (1296 B) ===
Function mana_fountain_parse(ent.gentity*)
    Local fountain.tmana_fountain*
    Local beam_tex
    ent\user_data\class_id = 5
    ent\user_data\mana_fountain = New tmana_fountain
    fountain = ent\user_data\mana_fountain
    fountain\amount = Float(gentitygetfieldvalue(ent, "amount"))
    fountain\max_amount = Float(gentitygetfieldvalue(ent, "maxamount"))
    fountain\recharge_rate = Float(gentitygetfieldvalue(ent, "recharge"))
    fountain\fountain_type = Int(gentitygetfieldvalue(ent, "type"))
    fountain\emitter = createmanafountainemitter(ent\entity, 10)
    fountain\base_emit_rate = fountain\emitter\rate
    fountain\base_chaos = fountain\emitter\particle_def\chaos
    If fountain\fountain_type = 0
        emitterplay(fountain\emitter, 9999999.0, 0)
        fountain\active = 1
    Else
        emittersetrate(fountain\emitter, 20.0)
        fountain\base_emit_rate = fountain\emitter\rate
        fountain\beam_entity = CreateCylinder(12, 0, ent\entity)
        beam_tex = LoadTexture("gfx\whitegrad.png", 41)
        EntityTexture(fountain\beam_entity, beam_tex, 0, 0)
        PositionMesh(fountain\beam_entity, 0.0, 0.94999999, 0.0)
        ScaleMesh(fountain\beam_entity, 2.45, 8.0, 2.45)
        FreeTexture(beam_tex)
        EntityBlend(fountain\beam_entity, 3)
        EntityAlpha(fountain\beam_entity, 0.0)
        EntityFX(fountain\beam_entity, 17)
        fountain\beam_fade_timer = 2.0
    EndIf
    Return
End Function

; === _fmana_fountain_delete @ 0x025230 (160 B) ===
Function mana_fountain_delete(ent.gentity*)
    Local fountain.tmana_fountain*
    fountain = ent\user_data\mana_fountain
    freeemitter(fountain\emitter)
    Delete fountain
    Return
End Function

; === _fmana_fountain_loop @ 0x0252d0 (1584 B) ===
Function mana_fountain_loop(ent.gentity*)
    Local fountain.tmana_fountain*
    Local fade_progress#
    Local av.avatar*
    fountain = ent\user_data\mana_fountain
    If fountain\active = 0
        Return 0
    EndIf
    If fountain\fountain_type <> 0
        If fountain\beam_fade_timer <> 0.0
            fade_progress = 1.0 - (fountain\beam_fade_timer / 2.0)
            EntityAlpha(fountain\beam_entity, fade_progress * 0.69999999)
            ScaleEntity(fountain\beam_entity, 1.0, fade_progress, 1.0, 0)
            fountain\beam_fade_timer = fountain\beam_fade_timer - g_fdeltatime
            If fountain\beam_fade_timer < 0.0
                fountain\beam_fade_timer = 0.0
            EndIf
        EndIf
    EndIf
    av = g_game\avatar_list
    While av <> Null
        If ((ent\mesh_type = 6) Or (ent\mesh_type = 7)) <> 0
            If av\avatar_class = 2
                If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                    avataractionmana(av, ent, fountain\fountain_type)
                EndIf
            EndIf
        EndIf
        av = av\next_avatar
    Wend
    If fountain\amount < 0.0
        fountain\amount = 0.0
        fountain\recharge_delay = 10.0
    EndIf
    If fountain\recharge_delay = 0.0
        fountain\amount = (fountain\recharge_rate * g_fdeltatime) + fountain\amount
        If fountain\amount > fountain\max_amount
            fountain\amount = fountain\max_amount
        EndIf
    Else
        fountain\recharge_delay = fountain\recharge_delay - g_fdeltatime
        If fountain\recharge_delay < 0.0
            fountain\recharge_delay = 0.0
        EndIf
    EndIf
    If fountain\emitter <> Null
        emittersetrate(fountain\emitter, ((fountain\amount / fountain\max_amount) * fountain\base_emit_rate))
    EndIf
    Return 0
End Function

; === _fmana_fountain_activate @ 0x025900 (224 B) ===
Function mana_fountain_activate(ent.gentity*)
    Local fountain.tmana_fountain*
    fountain = ent\user_data\mana_fountain
    If fountain\active = 0
        emitterplay(fountain\emitter, 9999999.0, 0)
        fountain\active = 1
    EndIf
    Return
End Function

; === _fcreatemanafountainemitter @ 0x0259e0 (704 B) ===
Function createmanafountainemitter.temitter*(parent_entity, rate)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 1.0, 1.2, 0.5, 0.80000001)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 255.0)
    particledeflifes(particle_def, 1.2, 1.4)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.60000002)
    emittersetrate(emitter, Float(rate))
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 1.5, 1.5, 1.5)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.30000001, 0.1, 0.30000001)
    emittersetglobalspeed(emitter, 0.0, 3.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _ffunc_animate_parse @ 0x025ca0 (1248 B) ===
Function func_animate_parse(ent.gentity*)
    Local anim.tfunc_animate*
    Local sound_path$
    ent\user_data\class_id = 6
    ent\user_data\func_animate = New tfunc_animate
    anim = ent\user_data\func_animate
    anim\target_entity = findgentity(ent\world, gentitygetfieldvalue(ent, "entity"))
    If anim\target_entity = Null
        anim\target_entity = ent
    EndIf
    anim\anim_mode = Int(gentitygetfieldvalue(ent, "mode"))
    anim\anim_time = Float(gentitygetfieldvalue(ent, "time"))
    anim\anim_speed = Float(gentitygetfieldvalue(ent, "speed"))
    If anim\anim_speed = 0.0
        anim\anim_speed = 1.0
    EndIf
    ent\anim_speed = anim\anim_speed
    If anim\anim_mode = 4
        anim\target_entity\anim_forward = 0
    EndIf
    sound_path = gentitygetfieldvalue(ent, "sound")
    If sound_path <> ""
        anim\map_sound = addmapsound(sound_path, 1)
    EndIf
    anim\volume = Int(gentitygetfieldvalue(ent, "volume"))
    If anim\volume = 0
        anim\volume = 1
    EndIf
    Return
End Function

; === _ffunc_animate_delete @ 0x026180 (144 B) ===
Function func_animate_delete(ent.gentity*)
    Local anim.tfunc_animate*
    anim = ent\user_data\func_animate
    Delete anim
    Return
End Function

; === _ffunc_animate_loop @ 0x026210 (336 B) ===
Function func_animate_loop(ent.gentity*)
    Local anim.tfunc_animate*
    anim = ent\user_data\func_animate
    If anim\target_entity\anim_playing = 0
        stopgchannel(anim\sound_channel)
    ElseIf gchannelplaying(anim\sound_channel) = 0
        anim\sound_channel = playmapsound(anim\map_sound, anim\target_entity\entity, Float(anim\volume))
    EndIf
    Return
End Function

; === _ffunc_animate_activate @ 0x026360 (480 B) ===
Function func_animate_activate(ent.gentity*)
    Local anim.tfunc_animate*
    anim = ent\user_data\func_animate
    If anim\anim_mode = 4
        anim\target_entity\anim_playing = 1
        anim\target_entity\anim_mode = 3
        anim\target_entity\anim_forward = anim\target_entity\anim_forward = 0
    Else
        animategentity(anim\target_entity, anim\anim_mode, anim\target_entity\anim_time)
    EndIf
    If gchannelplaying(anim\sound_channel) = 0
        anim\sound_channel = playmapsound(anim\map_sound, anim\target_entity\entity, Float(anim\volume))
    EndIf
    Return
End Function

; === _fmessage_parse @ 0x026540 (480 B) ===
Function message_parse(ent.gentity*)
    Local msg_data.tmessage*
    ent\user_data\class_id = 7
    ent\user_data\message = New tmessage
    msg_data = ent\user_data\message
    msg_data\msg_key = gentitygetfieldvalue(ent, "msg")
    msg_data\wait_time = Float(gentitygetfieldvalue(ent, "wait"))
    msg_data\broadcast = Int(gentitygetfieldvalue(ent, "broadcast"))
    Return
End Function

; === _fmessage_delete @ 0x026720 (144 B) ===
Function message_delete(ent.gentity*)
    Local msg_data.tmessage*
    msg_data = ent\user_data\message
    Delete msg_data
    Return
End Function

; === _fmessage_loop @ 0x0267b0 (128 B) ===
Function message_loop(ent.gentity*)
    Local msg_data.tmessage*
    msg_data = ent\user_data\message
    Return
End Function

; === _fmessage_activate @ 0x026830 (208 B) ===
Function message_activate(ent.gentity*)
    Local msg_data.tmessage*
    msg_data = ent\user_data\message
    t_1 = msg(msg_data\msg_key)
    addscrmessage(t_1, msg_data\wait_time, 1)
    Return
End Function

; === _ffunc_item_parse @ 0x026900 (816 B) ===
Function func_item_parse(ent.gentity*)
    Local item.tfunc_item*
    Local sound_path$
    ent\user_data\class_id = 8
    ent\user_data\func_item = New tfunc_item
    item = ent\user_data\func_item
    item\item_id = Int(gentitygetfieldvalue(ent, "item"))
    item\msg_key = gentitygetfieldvalue(ent, "msg")
    ent\user_data\usable = 1
    sound_path = gentitygetfieldvalue(ent, "sound")
    If sound_path = ""
        sound_path = "shared\getitem.wav"
    EndIf
    item\pickup_sound = addmapsound(sound_path, 1)
    EntityType(ent\entity, 0, 0)
    Return
End Function

; === _ffunc_item_delete @ 0x026c30 (144 B) ===
Function func_item_delete(ent.gentity*)
    Local item.tfunc_item*
    item = ent\user_data\func_item
    Delete item
    Return
End Function

; === _ffunc_item_loop @ 0x026cc0 (400 B) ===
Function func_item_loop(ent.gentity*)
    Local item.tfunc_item*
    Local av.avatar*
    item = ent\user_data\func_item
    av = g_game\avatar_list
    While av <> Null
        If EntityDistance(av\entity, ent\entity) < 1.2
            func_item_pick(av, item\item_id)
        EndIf
        av = av\next_avatar
    Wend
    Return
End Function

; === _ffunc_item_activate @ 0x026e50 (128 B) ===
Function func_item_activate(ent.gentity*)
    Local item.tfunc_item*
    item = ent\user_data\func_item
    Return
End Function

; === _ffunc_item_pick @ 0x026ed0 (736 B) ===
Function func_item_pick(av.avatar*, item_id)
    Local ent.gentity*
    Local item.tfunc_item*
    ent = g_game\world\entities
    While ent <> Null
        If ent\user_data\class_id = 8
            item = ent\user_data\func_item
            If ((item\item_id = item_id) And (item\picked_up = 0)) <> 0
                If avatargetitem(av, item\item_id) <> 0
                    HideEntity(ent\entity)
                    item\picked_up = 1
                    playmapsound(item\pickup_sound, ent\entity, 1.0)
                    If item\msg_key <> ""
                        t_4 = msg(item\msg_key)
                        addscrmessage(t_4, 0.0, 1)
                    EndIf
                    Return 1
                EndIf
            EndIf
        EndIf
        ent = ent\next_entity
    Wend
    Return 0
End Function

; === _ffunc_button_parse @ 0x0271b0 (592 B) ===
Function func_button_parse(ent.gentity*)
    Local button.tfunc_button*
    Local sound_path$
    ent\user_data\class_id = 9
    ent\user_data\func_button = New tfunc_button
    button = ent\user_data\func_button
    ent\user_data\usable = 1
    sound_path = gentitygetfieldvalue(ent, "sound")
    If sound_path = ""
        sound_path = "shared\activated.wav"
    EndIf
    button\activate_sound = addmapsound(sound_path, 1)
    Return
End Function

; === _ffunc_button_delete @ 0x027400 (144 B) ===
Function func_button_delete(ent.gentity*)
    Local button.tfunc_button*
    button = ent\user_data\func_button
    Delete button
    Return
End Function

; === _ffunc_button_loop @ 0x027490 (128 B) ===
Function func_button_loop(ent.gentity*)
    Local button.tfunc_button*
    button = ent\user_data\func_button
    Return
End Function

; === _ffunc_button_activate @ 0x027510 (304 B) ===
Function func_button_activate(ent.gentity*)
    Local button.tfunc_button*
    button = ent\user_data\func_button
    If ent\anim_playing = 0
        animategentity(ent, 3, 0.0)
        entityshout(ent, "")
        playmapsound(button\activate_sound, ent\entity, 1.0)
    EndIf
    Return
End Function

; === _fmonster_eyes_parse @ 0x027640 (496 B) ===
Function monster_eyes_parse(ent.gentity*)
    Local eyes.tmonster_eyes*
    ent\user_data\class_id = 10
    ent\user_data\monster_eyes = New tmonster_eyes
    eyes = ent\user_data\monster_eyes
    eyes\emitter = createeyesemitter(ent\entity, 0.40000001, Float(gentitygetfieldvalue(ent, "rate")), ent\base_frame\scale_x, ent\base_frame\scale_y, ent\base_frame\scale_z)
    emitterplay(eyes\emitter, 9999999.0, 0)
    Return
End Function

; === _fmonster_eyes_delete @ 0x027830 (160 B) ===
Function monster_eyes_delete(ent.gentity*)
    Local eyes.tmonster_eyes*
    eyes = ent\user_data\monster_eyes
    freeemitter(eyes\emitter)
    Delete eyes
    Return
End Function

; === _fcreateeyesemitter @ 0x0278d0 (800 B) ===
Function createeyesemitter.temitter*(parent_entity, size#, rate#, scale_x#, scale_y#, scale_z#)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\eyes_sprite)
    particledefsizes(particle_def, size, size, size, size)
    particledefcolors(particle_def, 255.0, 180.0, 0.0, 0.0, 0.0, 0.0)
    particledeflifes(particle_def, 1.2, 2.5)
    particledefalphas(particle_def, 0.0, 2.5)
    particledefdamping(particle_def, 0.0)
    particledefchaos(particle_def, 0.0)
    If rate = 0.0
        rate = 0.5
    EndIf
    emittersetrate(emitter, rate)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, (scale_x / 2.0), (scale_y / 4.0), (scale_z / 2.0))
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0)
    emittersetglobalspeed(emitter, 0.0, 0.0, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fmonster_eyes_loop @ 0x027bf0 (688 B) ===
Function monster_eyes_loop(ent.gentity*)
    Local eyes.tmonster_eyes*
    Local i
    Local av.avatar*
    eyes = ent\user_data\monster_eyes
    If eyes\cooldown_timer = 0.0
        For i = 0 To g_game\local_player\avatar_count - 1
            av = g_game\local_player\avatars(i)
            If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                eyes\cooldown_timer = 1.0
                Exit
            EndIf
        Next
    Else
        eyes\cooldown_timer = eyes\cooldown_timer - g_fdeltatime
        If eyes\cooldown_timer < 0.0
            eyes\cooldown_timer = 0.0
        EndIf
    EndIf
    Return
End Function

; === _fmonster_eyes_activate @ 0x027ea0 (128 B) ===
Function monster_eyes_activate(ent.gentity*)
    Local eyes.tmonster_eyes*
    eyes = ent\user_data\monster_eyes
    Return
End Function

; === _ffunc_changelevel_parse @ 0x027f20 (416 B) ===
Function func_changelevel_parse(ent.gentity*)
    Local changelevel.tfunc_changelevel*
    ent\user_data\class_id = 11
    ent\user_data\func_changelevel = New tfunc_changelevel
    changelevel = ent\user_data\func_changelevel
    changelevel\target_level = Int(gentitygetfieldvalue(ent, "level"))
    changelevel\remain_msg_count = 1
    changelevel\remain_msg_key = gentitygetfieldvalue(ent, "remain_msg")
    Return
End Function

; === _ffunc_changelevel_delete @ 0x0280c0 (144 B) ===
Function func_changelevel_delete(ent.gentity*)
    Local changelevel.tfunc_changelevel*
    changelevel = ent\user_data\func_changelevel
    Delete changelevel
    Return
End Function

; === _ffunc_changelevel_loop @ 0x028150 (1328 B) ===
Function func_changelevel_loop(ent.gentity*)
    Local changelevel.tfunc_changelevel*
    Local avatars_inside
    Local i
    Local av.avatar*
    Local can_change
    Local target_level
    changelevel = ent\user_data\func_changelevel
    avatars_inside = 0
    For i = 0 To g_game\local_player\avatar_count - 1
        av = g_game\local_player\avatars(i)
        If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
            avatars_inside = avatars_inside + 1
        EndIf
    Next
    can_change = 1
    target_level = changelevel\target_level
    Select target_level
        Case 2
            av = getplayeravatarbyclass(g_game\local_player, 3)
            If av <> Null
                If av\has_shield = 0
                    can_change = 0
                EndIf
            EndIf
            av = getplayeravatarbyclass(g_game\local_player, 1)
            If av <> Null
                If av\has_crossbow = 0
                    can_change = 0
                EndIf
            EndIf
        Case 10
            av = g_game\avatar_list
            While av <> Null
                If av\avatar_class = 15
                    can_change = 0
                EndIf
                av = av\next_avatar
            Wend
    End Select
    If can_change <> 0
        If ((avatars_inside <> 0) And (changelevel\remain_msg_count > 0)) <> 0
            changelevel\remain_msg_count = changelevel\remain_msg_count - 1
            If changelevel\remain_msg_key <> ""
                t_11 = msg(changelevel\remain_msg_key)
                addscrmessage(t_11, 0.0, 1)
            EndIf
        EndIf
        If avatars_inside = 3
            gamequeuelevelchange(changelevel\target_level, 1)
        EndIf
    EndIf
    Return
End Function

; === _ffunc_changelevel_activate @ 0x028680 (128 B) ===
Function func_changelevel_activate(ent.gentity*)
    Local changelevel.tfunc_changelevel*
    changelevel = ent\user_data\func_changelevel
    Return
End Function

; === _ffunc_waterplane_parse @ 0x028700 (1984 B) ===
Function func_waterplane_parse(ent.gentity*)
    Local waterplane.tfunc_waterplane*
    Local anim_tex_path$
    Local frame_width
    Local frame_height
    Local first_frame
    Local frame_count
    Local tex_scale_u#
    Local tex_scale_v#
    Local tex_rotation#
    ent\user_data\class_id = 12
    ent\user_data\func_waterplane = New tfunc_waterplane
    waterplane = ent\user_data\func_waterplane
    anim_tex_path = gentitygetfieldvalue(ent, "anmtex")
    If anim_tex_path <> ""
        waterplane\anim_speed = Float(gentitygetfieldvalue(ent, "speed"))
        waterplane\depth = Float(gentitygetfieldvalue(ent, "depth"))
        waterplane\anim_mode = Int(gentitygetfieldvalue(ent, "mode"))
        waterplane\forward_dir = 1
        waterplane\last_frame = Int(gentitygetfieldvalue(ent, "lastframe"))
        t_12 = gentitygetfieldvalue(ent, "anmsize")
        parsestring(t_12, " ")
        frame_width = Int(getparsedstring(0))
        frame_height = Int(getparsedstring(1))
        t_18 = gentitygetfieldvalue(ent, "anmrange")
        parsestring(t_18, " ")
        first_frame = Int(getparsedstring(0))
        frame_count = Int(getparsedstring(1))
        waterplane\anim_texture = LoadAnimTexture(("" + anim_tex_path), Int(gentitygetfieldvalue(ent, "anmtexflags")), frame_width, frame_height, first_frame, frame_count)
        t_28 = gentitygetfieldvalue(ent, "anmtexsize")
        parsestring(t_28, " ")
        tex_scale_u = Float(getparsedstring(0))
        tex_scale_v = Float(getparsedstring(1))
        EntityTexture(ent\entity, waterplane\anim_texture, 0, 0)
        ScaleTexture(waterplane\anim_texture, tex_scale_u, tex_scale_v)
        tex_rotation = Float(gentitygetfieldvalue(ent, "rotation"))
        RotateTexture(waterplane\anim_texture, tex_rotation)
        waterplane\cur_frame = 0
        waterplane\frame_accum = 0.0
        waterplane\has_anim_tex = 1
    EndIf
    EntityType(ent\entity, 0, 0)
    EntityPickMode(ent\entity, 0, 1)
    Return
End Function

; === _ffunc_waterplane_delete @ 0x028ec0 (160 B) ===
Function func_waterplane_delete(ent.gentity*)
    Local waterplane.tfunc_waterplane*
    waterplane = ent\user_data\func_waterplane
    FreeTexture(waterplane\anim_texture)
    Delete waterplane
    Return
End Function

; === _ffunc_waterplane_loop @ 0x028f60 (768 B) ===
Function func_waterplane_loop(ent.gentity*)
    Local waterplane.tfunc_waterplane*
    waterplane = ent\user_data\func_waterplane
    If waterplane\has_anim_tex <> 0
        waterplane\frame_accum = (g_fdeltatime * waterplane\anim_speed) + waterplane\frame_accum
        While waterplane\frame_accum >= 1.0
            EntityTexture(ent\entity, waterplane\anim_texture, waterplane\cur_frame, 0)
            If waterplane\forward_dir <> 0
                waterplane\cur_frame = waterplane\cur_frame + 1
                If waterplane\cur_frame > waterplane\last_frame
                    If waterplane\anim_mode = 0
                        waterplane\cur_frame = 0
                    Else
                        waterplane\cur_frame = waterplane\last_frame - 1
                        waterplane\forward_dir = waterplane\forward_dir = 0
                    EndIf
                EndIf
            Else
                waterplane\cur_frame = waterplane\cur_frame - 1
                If waterplane\cur_frame < 0
                    If waterplane\anim_mode = 0
                        waterplane\cur_frame = waterplane\last_frame
                    Else
                        waterplane\cur_frame = 1
                        waterplane\forward_dir = waterplane\forward_dir = 0
                    EndIf
                EndIf
            EndIf
            waterplane\frame_accum = waterplane\frame_accum - 1.0
        Wend
    EndIf
    Return
End Function

; === _ffunc_waterplane_activate @ 0x029260 (128 B) ===
Function func_waterplane_activate(ent.gentity*)
    Local waterplane.tfunc_waterplane*
    waterplane = ent\user_data\func_waterplane
    Return
End Function

; === _ffunc_sound_parse @ 0x0292e0 (1104 B) ===
Function func_sound_parse(ent.gentity*)
    Local sound_data.tfunc_sound*
    Local sound_path$
    ent\user_data\class_id = 13
    ent\user_data\func_sound = New tfunc_sound
    sound_data = ent\user_data\func_sound
    sound_data\source_entity = findgentity(ent\world, gentitygetfieldvalue(ent, "entity"))
    If sound_data\source_entity = Null
        sound_data\source_entity = ent
    EndIf
    sound_path = gentitygetfieldvalue(ent, "sound_3d")
    If sound_path <> ""
        sound_data\map_sound = addmapsound(sound_path, 1)
    Else
        sound_path = gentitygetfieldvalue(ent, "sound")
        If sound_path <> ""
            sound_data\map_sound = addmapsound(sound_path, 0)
        EndIf
    EndIf
    sound_data\volume = Float(gentitygetfieldvalue(ent, "volume"))
    If sound_data\volume = 0.0
        sound_data\volume = 1.0
    EndIf
    Return
End Function

; === _ffunc_sound_delete @ 0x029730 (224 B) ===
Function func_sound_delete(ent.gentity*)
    Local sound_data.tfunc_sound*
    sound_data = ent\user_data\func_sound
    If sound_data\sound_channel <> 0
        stopgchannel(sound_data\sound_channel)
        sound_data\sound_channel = 0
    EndIf
    Delete sound_data
    Return
End Function

; === _ffunc_sound_loop @ 0x029810 (128 B) ===
Function func_sound_loop(ent.gentity*)
    Local sound_data.tfunc_sound*
    sound_data = ent\user_data\func_sound
    Return
End Function

; === _ffunc_sound_activate @ 0x029890 (208 B) ===
Function func_sound_activate(ent.gentity*)
    Local sound_data.tfunc_sound*
    sound_data = ent\user_data\func_sound
    sound_data\sound_channel = playmapsound(sound_data\map_sound, sound_data\source_entity\entity, sound_data\volume)
    Return
End Function

; === _ftrigger_hurt_parse @ 0x029960 (400 B) ===
Function trigger_hurt_parse(ent.gentity*)
    Local trigger.ttrigger_hurt*
    ent\user_data\class_id = 14
    ent\user_data\trigger_hurt = New ttrigger_hurt
    trigger = ent\user_data\trigger_hurt
    trigger\damage = Float(gentitygetfieldvalue(ent, "amount"))
    trigger\wait_time = Float(gentitygetfieldvalue(ent, "wait"))
    Return
End Function

; === _ftrigger_hurt_delete @ 0x029af0 (144 B) ===
Function trigger_hurt_delete(ent.gentity*)
    Local trigger.ttrigger_hurt*
    trigger = ent\user_data\trigger_hurt
    Delete trigger
    Return
End Function

; === _ftrigger_hurt_loop @ 0x029b80 (752 B) ===
Function trigger_hurt_loop(ent.gentity*)
    Local trigger.ttrigger_hurt*
    Local av.avatar*
    trigger = ent\user_data\trigger_hurt
    If trigger\wait_timer = 0.0
        av = g_game\avatar_list
        While av <> Null
            If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                avatarhurt(av, trigger\damage, 0)
                trigger\wait_timer = trigger\wait_time
                Exit
            EndIf
            av = av\next_avatar
        Wend
    Else
        trigger\wait_timer = trigger\wait_timer - g_fdeltatime
        If trigger\wait_timer < 0.0
            trigger\wait_timer = 0.0
        EndIf
    EndIf
    Return
End Function

; === _ftrigger_hurt_activate @ 0x029e70 (128 B) ===
Function trigger_hurt_activate(ent.gentity*)
    Local trigger_hurt.ttrigger_hurt*
    trigger_hurt = ent\user_data\trigger_hurt
    Return
End Function

; === _fmonster_spitplant_parse @ 0x029ef0 (896 B) ===
Function monster_spitplant_parse(ent.gentity*)
    Local spitplant.tmonster_spitplant*
    Local av.avatar*
    ent\user_data\class_id = 15
    ent\user_data\monster_spitplant = New tmonster_spitplant
    spitplant = ent\user_data\monster_spitplant
    av = createavatar(g_game\avatar_list, 10, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    av\ai_gentity = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    Return
End Function

; === _fmonster_spitplant_delete @ 0x02a270 (144 B) ===
Function monster_spitplant_delete(ent.gentity*)
    Local spitplant.tmonster_spitplant*
    spitplant = ent\user_data\monster_spitplant
    Delete spitplant
    Return
End Function

; === _fmonster_spitplant_loop @ 0x02a300 (128 B) ===
Function monster_spitplant_loop(ent.gentity*)
    Local spitplant.tmonster_spitplant*
    spitplant = ent\user_data\monster_spitplant
    Return
End Function

; === _fmonster_spitplant_activate @ 0x02a380 (128 B) ===
Function monster_spitplant_activate(ent.gentity*)
    Local spitplant.tmonster_spitplant*
    spitplant = ent\user_data\monster_spitplant
    Return
End Function

; === _fmonster_magictree_parse @ 0x02a400 (896 B) ===
Function monster_magictree_parse(ent.gentity*)
    Local magictree.tmonster_magictree*
    Local av.avatar*
    ent\user_data\class_id = 16
    ent\user_data\monster_magictree = New tmonster_magictree
    magictree = ent\user_data\monster_magictree
    av = createavatar(g_game\avatar_list, 11, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    av\ai_gentity = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    Return
End Function

; === _fmonster_magictree_delete @ 0x02a780 (144 B) ===
Function monster_magictree_delete(ent.gentity*)
    Local magictree.tmonster_magictree*
    magictree = ent\user_data\monster_magictree
    Delete magictree
    Return
End Function

; === _fmonster_magictree_loop @ 0x02a810 (128 B) ===
Function monster_magictree_loop(ent.gentity*)
    Local magictree.tmonster_magictree*
    magictree = ent\user_data\monster_magictree
    Return
End Function

; === _fmonster_magictree_activate @ 0x02a890 (128 B) ===
Function monster_magictree_activate(ent.gentity*)
    Local magictree.tmonster_magictree*
    magictree = ent\user_data\monster_magictree
    Return
End Function

; === _ffunc_looserocks_parse @ 0x02a910 (608 B) ===
Function func_looserocks_parse(ent.gentity*)
    Local looserocks.tfunc_looserocks*
    ent\user_data\class_id = 17
    ent\user_data\func_looserocks = New tfunc_looserocks
    looserocks = ent\user_data\func_looserocks
    looserocks\trigger_box = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    looserocks\spawn_rate = Float(gentitygetfieldvalue(ent, "rate"))
    looserocks\half_extent_x = ent\base_frame\scale_x / 2.0
    looserocks\half_extent_y = ent\base_frame\scale_y / 2.0
    looserocks\half_extent_z = ent\base_frame\scale_z / 2.0
    Return
End Function

; === _ffunc_looserocks_delete @ 0x02ab70 (144 B) ===
Function func_looserocks_delete(ent.gentity*)
    Local looserocks.tfunc_looserocks*
    looserocks = ent\user_data\func_looserocks
    Delete looserocks
    Return
End Function

; === _ffunc_looserocks_loop @ 0x02ac00 (1312 B) ===
Function func_looserocks_loop(ent.gentity*)
    Local looserocks.tfunc_looserocks*
    Local triggered
    Local i
    Local av.avatar*
    Local action.avataraction*
    Local offset_x#
    Local offset_y#
    Local offset_z#
    looserocks = ent\user_data\func_looserocks
    triggered = 0
    For i = 0 To g_game\local_player\avatar_count - 1
        av = g_game\local_player\avatars(i)
        action = av\cur_action
        If ((av\is_dead = 0) And (action <> Null)) <> 0
            If ((action\action_type <> 1) Or ((action\action_type = 1) And (action\mode <> 1))) <> 0
                If gentityspheretest(looserocks\trigger_box, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                    triggered = 1
                    Exit
                EndIf
            EndIf
        EndIf
    Next
    If triggered <> 0
        looserocks\spawn_accum = (g_fdeltatime * looserocks\spawn_rate) + looserocks\spawn_accum
        While looserocks\spawn_accum >= 1.0
            offset_x = Rnd((-looserocks\half_extent_x), looserocks\half_extent_x)
            offset_y = Rnd((-looserocks\half_extent_y), looserocks\half_extent_y)
            offset_z = Rnd((-looserocks\half_extent_z), looserocks\half_extent_z)
            TFormPoint(offset_x, offset_y, offset_z, ent\entity, 0)
            shotfallingrock(TFormedX(), TFormedY(), TFormedZ())
            looserocks\spawn_accum = looserocks\spawn_accum - 1.0
        Wend
    EndIf
    Return
End Function

; === _ffunc_looserocks_activate @ 0x02b120 (128 B) ===
Function func_looserocks_activate(ent.gentity*)
    Local looserocks.tfunc_looserocks*
    looserocks = ent\user_data\func_looserocks
    Return
End Function

; === _ffunc_keyfit_parse @ 0x02b1a0 (640 B) ===
Function func_keyfit_parse(ent.gentity*)
    Local keyfit.tfunc_keyfit*
    ent\user_data\class_id = 18
    ent\user_data\func_keyfit = New tfunc_keyfit
    keyfit = ent\user_data\func_keyfit
    keyfit\item_id = Int(gentitygetfieldvalue(ent, "item"))
    keyfit\no_key_msg_key = gentitygetfieldvalue(ent, "nokeymsg")
    keyfit\clear_msg_key = gentitygetfieldvalue(ent, "clearmsg")
    keyfit\notify_on_fit = Int(gentitygetfieldvalue(ent, "notify"))
    keyfit\locked = 1
    keyfit\touched = 0
    HideEntity(ent\entity)
    Return
End Function

; === _ffunc_keyfit_delete @ 0x02b420 (144 B) ===
Function func_keyfit_delete(ent.gentity*)
    Local keyfit.tfunc_keyfit*
    keyfit = ent\user_data\func_keyfit
    Delete keyfit
    Return
End Function

; === _ffunc_keyfit_loop @ 0x02b4b0 (1008 B) ===
Function func_keyfit_loop(ent.gentity*)
    Local keyfit.tfunc_keyfit*
    Local touching
    Local av.avatar*
    keyfit = ent\user_data\func_keyfit
    If keyfit\locked <> 0
        touching = 0
        av = g_game\avatar_list
        While av <> Null
            If EntityDistance(av\entity, ent\entity) < 1.2
                If keyfit\touched = 0
                    If avatardropitem(av, keyfit\item_id) <> 0
                        keyfit\locked = 0
                        ShowEntity(ent\entity)
                        If keyfit\clear_msg_key <> ""
                            t_4 = msg(keyfit\clear_msg_key)
                            addscrmessage(t_4, 0.0, 1)
                        EndIf
                        If keyfit\notify_on_fit <> 0
                            entityshout(ent, "")
                        EndIf
                    ElseIf keyfit\no_key_msg_key <> ""
                        t_8 = msg(keyfit\no_key_msg_key)
                        addscrmessage(t_8, 0.0, 1)
                    EndIf
                    keyfit\touched = 1
                EndIf
                touching = 1
            EndIf
            av = av\next_avatar
        Wend
        If touching = 0
            keyfit\touched = 0
        EndIf
    EndIf
    Return
End Function

; === _ffunc_keyfit_activate @ 0x02b8a0 (208 B) ===
Function func_keyfit_activate(ent.gentity*)
    Local keyfit.tfunc_keyfit*
    keyfit = ent\user_data\func_keyfit
    If keyfit\locked = 0
        entityshout(ent, "")
    EndIf
    Return
End Function

; === _fmonster_ghost_parse @ 0x02b970 (896 B) ===
Function monster_ghost_parse(ent.gentity*)
    Local ghost.tmonster_ghost*
    Local av.avatar*
    ent\user_data\class_id = 19
    ent\user_data\monster_ghost = New tmonster_ghost
    ghost = ent\user_data\monster_ghost
    av = createavatar(g_game\avatar_list, 12, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    av\ai_gentity = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    Return
End Function

; === _fmonster_ghost_delete @ 0x02bcf0 (144 B) ===
Function monster_ghost_delete(ent.gentity*)
    Local ghost.tmonster_ghost*
    ghost = ent\user_data\monster_ghost
    Delete ghost
    Return
End Function

; === _fmonster_ghost_loop @ 0x02bd80 (128 B) ===
Function monster_ghost_loop(ent.gentity*)
    Local ghost.tmonster_ghost*
    ghost = ent\user_data\monster_ghost
    Return
End Function

; === _fmonster_ghost_activate @ 0x02be00 (128 B) ===
Function monster_ghost_activate(ent.gentity*)
    Local ghost.tmonster_ghost*
    ghost = ent\user_data\monster_ghost
    Return
End Function

; === _fmonster_zombie_parse @ 0x02be80 (896 B) ===
Function monster_zombie_parse(ent.gentity*)
    Local zombie.tmonster_zombie*
    Local av.avatar*
    ent\user_data\class_id = 20
    ent\user_data\monster_zombie = New tmonster_zombie
    zombie = ent\user_data\monster_zombie
    av = createavatar(g_game\avatar_list, 13, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    av\ai_gentity = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    Return
End Function

; === _fmonster_zombie_delete @ 0x02c200 (144 B) ===
Function monster_zombie_delete(ent.gentity*)
    Local zombie.tmonster_zombie*
    zombie = ent\user_data\monster_zombie
    Delete zombie
    Return
End Function

; === _fmonster_zombie_loop @ 0x02c290 (128 B) ===
Function monster_zombie_loop(ent.gentity*)
    Local zombie.tmonster_zombie*
    zombie = ent\user_data\monster_zombie
    Return
End Function

; === _fmonster_zombie_activate @ 0x02c310 (128 B) ===
Function monster_zombie_activate(ent.gentity*)
    Local zombie.tmonster_zombie*
    zombie = ent\user_data\monster_zombie
    Return
End Function

; === _ftrigger_count_parse @ 0x02c390 (304 B) ===
Function trigger_count_parse(ent.gentity*)
    Local trigger_count.ttrigger_count*
    ent\user_data\class_id = 21
    ent\user_data\trigger_count = New ttrigger_count
    trigger_count = ent\user_data\trigger_count
    trigger_count\remaining_count = Int(gentitygetfieldvalue(ent, "count"))
    Return
End Function

; === _ftrigger_count_delete @ 0x02c4c0 (144 B) ===
Function trigger_count_delete(ent.gentity*)
    Local trigger_count.ttrigger_count*
    trigger_count = ent\user_data\trigger_count
    Delete trigger_count
    Return
End Function

; === _ftrigger_count_loop @ 0x02c550 (128 B) ===
Function trigger_count_loop(ent.gentity*)
    Local trigger_count.ttrigger_count*
    trigger_count = ent\user_data\trigger_count
    Return
End Function

; === _ftrigger_count_activate @ 0x02c5d0 (288 B) ===
Function trigger_count_activate(ent.gentity*)
    Local trigger_count.ttrigger_count*
    trigger_count = ent\user_data\trigger_count
    If trigger_count\triggered = 0
        trigger_count\remaining_count = trigger_count\remaining_count - 1
        If trigger_count\remaining_count = 0
            entityshout(ent, "")
            trigger_count\triggered = 1
        EndIf
    EndIf
    Return
End Function

; === _ffunc_coltype_parse @ 0x02c6f0 (368 B) ===
Function func_coltype_parse(ent.gentity*)
    Local coltype.tfunc_coltype*
    ent\user_data\class_id = 22
    ent\user_data\func_coltype = New tfunc_coltype
    coltype = ent\user_data\func_coltype
    coltype\col_type = Int(gentitygetfieldvalue(ent, "type"))
    EntityType(ent\entity, coltype\col_type, 0)
    Return
End Function

; === _ffunc_coltype_delete @ 0x02c860 (144 B) ===
Function func_coltype_delete(ent.gentity*)
    Local coltype.tfunc_coltype*
    coltype = ent\user_data\func_coltype
    Delete coltype
    Return
End Function

; === _ffunc_coltype_loop @ 0x02c8f0 (128 B) ===
Function func_coltype_loop(ent.gentity*)
    Local coltype.tfunc_coltype*
    coltype = ent\user_data\func_coltype
    Return
End Function

; === _ffunc_coltype_activate @ 0x02c970 (128 B) ===
Function func_coltype_activate(ent.gentity*)
    Local coltype.tfunc_coltype*
    coltype = ent\user_data\func_coltype
    Return
End Function

; === _fmonster_vlad_parse @ 0x02c9f0 (880 B) ===
Function monster_vlad_parse(ent.gentity*)
    Local vlad.tmonster_vlad*
    Local av.avatar*
    ent\user_data\class_id = 23
    ent\user_data\monster_vlad = New tmonster_vlad
    vlad = ent\user_data\monster_vlad
    av = createavatar(g_game\avatar_list, 15, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    vlad\path_name = gentitygetfieldvalue(ent, "path")
    av\ai_gentity = ent
    Return
End Function

; === _fmonster_vlad_delete @ 0x02cd60 (144 B) ===
Function monster_vlad_delete(ent.gentity*)
    Local vlad.tmonster_vlad*
    vlad = ent\user_data\monster_vlad
    Delete vlad
    Return
End Function

; === _fmonster_vlad_loop @ 0x02cdf0 (128 B) ===
Function monster_vlad_loop(ent.gentity*)
    Local vlad.tmonster_vlad*
    vlad = ent\user_data\monster_vlad
    Return
End Function

; === _fmonster_vlad_activate @ 0x02ce70 (128 B) ===
Function monster_vlad_activate(ent.gentity*)
    Local vlad.tmonster_vlad*
    vlad = ent\user_data\monster_vlad
    Return
End Function

; === _fpath_point_parse @ 0x02cef0 (304 B) ===
Function path_point_parse(ent.gentity*)
    Local path_point.tpath_point*
    ent\user_data\class_id = 24
    ent\user_data\path_point = New tpath_point
    path_point = ent\user_data\path_point
    path_point\path_type = gentitygetfieldvalue(ent, "type")
    Return
End Function

; === _fpath_point_delete @ 0x02d020 (144 B) ===
Function path_point_delete(ent.gentity*)
    Local path_point.tpath_point*
    path_point = ent\user_data\path_point
    Delete path_point
    Return
End Function

; === _fpath_point_loop @ 0x02d0b0 (128 B) ===
Function path_point_loop(ent.gentity*)
    Local path_point.tpath_point*
    path_point = ent\user_data\path_point
    Return
End Function

; === _fpath_point_activate @ 0x02d130 (128 B) ===
Function path_point_activate(ent.gentity*)
    Local path_point.tpath_point*
    path_point = ent\user_data\path_point
    Return
End Function

; === _fassemblypath @ 0x02d1b0 (912 B) ===
Function assemblypath.waypoint*(world.glworld*, path_type$)
    Local head.waypoint*
    Local tail.waypoint*
    Local ent.gentity*
    Local wp.waypoint*
    head = Null
    tail = Null
    ent = world\entities
    While ent <> Null
        If ent\user_data\class_id = 24
            If ent\user_data\path_point\path_type = path_type
                wp = New waypoint
                wp\x = EntityX(ent\entity, 1)
                wp\y = EntityY(ent\entity, 1)
                wp\z = EntityZ(ent\entity, 1)
                If head = Null
                    head = wp
                Else
                    tail\next_waypoint = wp
                EndIf
                tail = wp
            EndIf
        EndIf
        ent = ent\next_entity
    Wend
    Return head
End Function

; === _fgetnearestwaypoint @ 0x02d540 (608 B) ===
Function getnearestwaypoint.waypoint*(waypoints.waypoint*, x#, y#, z#)
    Local cur.waypoint*
    Local nearest.waypoint*
    Local min_dist#
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    cur = waypoints
    nearest = Null
    min_dist = 99999.0
    While cur <> Null
        dx = cur\x - x
        dy = cur\y - y
        dz = cur\z - z
        dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
        If dist < min_dist
            min_dist = dist
            nearest = cur
        EndIf
        cur = cur\next_waypoint
    Wend
    Return nearest
End Function

; === _ffunc_env_parse @ 0x02d7a0 (704 B) ===
Function func_env_parse(ent.gentity*)
    Local env.tfunc_env*
    ent\user_data\class_id = 25
    ent\user_data\func_env = New tfunc_env
    env = ent\user_data\func_env
    t_2 = gentitygetfieldvalue(ent, "color")
    parsestring(t_2, " ")
    env\fog_r = Float(getparsedstring(0))
    env\fog_g = Float(getparsedstring(1))
    env\fog_b = Float(getparsedstring(2))
    t_10 = gentitygetfieldvalue(ent, "ranges")
    parsestring(t_10, " ")
    env\fog_near = Float(getparsedstring(0))
    env\fog_far = Float(getparsedstring(1))
    Return
End Function

; === _ffunc_env_delete @ 0x02da60 (144 B) ===
Function func_env_delete(ent.gentity*)
    Local env.tfunc_env*
    env = ent\user_data\func_env
    Delete env
    Return
End Function

; === _ffunc_env_loop @ 0x02daf0 (1280 B) ===
Function func_env_loop(ent.gentity*)
    Local env.tfunc_env*
    Local world.glworld*
    env = ent\user_data\func_env
    world = ent\world
    If gentityspheretest(ent, EntityX(world\camera, 1), EntityY(world\camera, 1), EntityZ(world\camera, 1), 0.001) <> 0
        If env\active = 0
            env\active = 1
            CameraFogMode(world\camera, 1)
            CameraFogColor(world\camera, env\fog_r, env\fog_g, env\fog_b)
            CameraFogRange(world\camera, env\fog_near, env\fog_far)
            CameraClsColor(gcurglworld\camera, env\fog_r, env\fog_g, env\fog_b)
            CameraRange(gcurglworld\camera, gcurglworld\env\cam_near, env\fog_far + 1.0)
        EndIf
    ElseIf env\active <> 0
        env\active = 0
        CameraFogMode(world\camera, world\env\fog_mode)
        CameraFogColor(world\camera, world\env\fog_r, world\env\fog_g, world\env\fog_b)
        CameraFogRange(world\camera, world\env\fog_near, world\env\fog_far)
        CameraClsColor(gcurglworld\camera, gcurglworld\env\cls_r, gcurglworld\env\cls_g, gcurglworld\env\cls_b)
        CameraRange(gcurglworld\camera, gcurglworld\env\cam_near, gcurglworld\env\cam_far)
    EndIf
    Return
End Function

; === _ffunc_env_activate @ 0x02dff0 (128 B) ===
Function func_env_activate(ent.gentity*)
    Local env.tfunc_env*
    env = ent\user_data\func_env
    Return
End Function

; === _ffunc_glass_parse @ 0x02e070 (320 B) ===
Function func_glass_parse(ent.gentity*)
    Local glass.tfunc_glass*
    ent\user_data\class_id = 26
    ent\user_data\func_glass = New tfunc_glass
    glass = ent\user_data\func_glass
    EntityPickMode(ent\entity, 2, 1)
    ent\user_data\health = 5.0
    ent\user_data\dmg_types = 1
    Return
End Function

; === _ffunc_glass_delete @ 0x02e1b0 (144 B) ===
Function func_glass_delete(ent.gentity*)
    Local glass.tfunc_glass*
    glass = ent\user_data\func_glass
    Delete glass
    Return
End Function

; === _ffunc_glass_loop @ 0x02e240 (1312 B) ===
Function func_glass_loop(ent.gentity*)
    Local glass.tfunc_glass*
    Local world.glworld*
    Local emitter.temitter*
    Local av.avatar*
    glass = ent\user_data\func_glass
    If ent\user_data\health < 0.0
        ent\user_data\health = 0.0
        HideEntity(ent\entity)
        world = ent\world
        world\env\ambient_r = world\env\ambient_r + 10.0
        If world\env\ambient_r > 255.0
            world\env\ambient_r = 255.0
        EndIf
        world\env\ambient_g = world\env\ambient_g + 10.0
        If world\env\ambient_g > 255.0
            world\env\ambient_g = 255.0
        EndIf
        world\env\ambient_b = world\env\ambient_b + 10.0
        If world\env\ambient_b > 255.0
            world\env\ambient_b = 255.0
        EndIf
        AmbientLight(gcurglworld\env\ambient_r, gcurglworld\env\ambient_g, gcurglworld\env\ambient_b)
        emitter = createbrokenglassemitter(ent\entity)
        emitterplay(emitter, 0.5, 0)
        av = g_game\avatar_list
        While av <> Null
            If av\avatar_class = 15
                avatarhurt(av, 1000.0, 3)
            EndIf
            av = av\next_avatar
        Wend
        playgsound(g_res\glass_break_sound, ent\entity, 0.0, 1.0, 0.0, 0)
    EndIf
    Return
End Function

; === _ffunc_glass_activate @ 0x02e760 (128 B) ===
Function func_glass_activate(ent.gentity*)
    Local glass.tfunc_glass*
    glass = ent\user_data\func_glass
    Return
End Function

; === _fcreatebrokenglassemitter @ 0x02e7e0 (656 B) ===
Function createbrokenglassemitter.temitter*(parent)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getglasspiecesprite()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.1, 0.30000001, 0.1, 0.2)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 255.0, 255.0, 255.0)
    particledeflifes(particle_def, 0.5, 1.0)
    particledefalphas(particle_def, 1.0, 0.0)
    particledefdamping(particle_def, 0.0)
    particledefchaos(particle_def, 0.0)
    emittersetrate(emitter, 50.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.5, 3.0, 0.5)
    emittersetspeedoffset(emitter, 0.0, 0.0, -1.0, 0.1, 0.1, 0.2)
    emittersetglobalspeed(emitter, 0.0, -9.8000002, 0.0)
    Return emitter
End Function

; === _ffunc_portal_parse @ 0x02ea70 (880 B) ===
Function func_portal_parse(ent.gentity*)
    Local portal.tfunc_portal*
    Local sphere
    Local preload_mesh
    ent\user_data\class_id = 27
    ent\user_data\func_portal = New tfunc_portal
    portal = ent\user_data\func_portal
    sphere = CreateSphere(3, ent\entity)
    EntityParent(sphere, 0, 1)
    FreeEntity(ent\entity)
    ent\entity = sphere
    EntityAlpha(ent\entity, 0.0)
    EntityPickMode(ent\entity, 2, 1)
    EntityType(ent\entity, 2, 1)
    ent\user_data\dmg_types = 1
    portal\sprite_entity = CreateSprite(ent\entity)
    EntityFX(portal\sprite_entity, 9)
    EntityBlend(portal\sprite_entity, 3)
    ScaleSprite(portal\sprite_entity, 3.0, 3.0)
    portal\anim_texture = LoadAnimTexture("gfx\portal.png", 11, 64, 64, 0, 4)
    portal\spawn_timer = 6.0
    ent\user_data\health = 160.0
    portal\prev_health = 160.0
    preload_mesh = CopyEntity(getzombiemesh(), 0)
    FreeEntity(preload_mesh)
    preload_mesh = getghostmesh()
    FreeEntity(preload_mesh)
    Return
End Function

; === _ffunc_portal_delete @ 0x02ede0 (160 B) ===
Function func_portal_delete(ent.gentity*)
    Local portal.tfunc_portal*
    portal = ent\user_data\func_portal
    FreeTexture(portal\anim_texture)
    Delete portal
    Return
End Function

; === _ffunc_portal_loop @ 0x02ee80 (2928 B) ===
Function func_portal_loop(ent.gentity*)
    Local portal.tfunc_portal*
    Local i
    Local av.avatar*
    Local hurt_progress#
    Local sprite_scale#
    Local avatar_class
    Local spawn_x#
    Local spawn_y#
    Local spawn_z#
    portal = ent\user_data\func_portal
    If portal\destroyed <> 0
        Return 0
    EndIf
    portal\frame_accum = (g_fdeltatime * 20.0) + portal\frame_accum
    While portal\frame_accum >= 1.0
        portal\cur_frame = portal\cur_frame + 1
        If portal\cur_frame > 3
            portal\cur_frame = 0
        EndIf
        EntityTexture(portal\sprite_entity, portal\anim_texture, portal\cur_frame, 0)
        portal\frame_accum = portal\frame_accum - 1.0
    Wend
    If portal\prev_health <> ent\user_data\health
        portal\hurt_timer = 2.0
        portal\prev_health = ent\user_data\health
        For i = 0 To 3
            If portal\spawned_handles(i) <> 0
                av = Object.avatar(portal\spawned_handles(i))
                If av <> Null
                    avatarhurt(av, 10.0, 4)
                EndIf
            EndIf
        Next
    EndIf
    If ent\user_data\health < 0.0
        portal\hurt_timer = 2.0
        portal\prev_health = 0.0
        ent\user_data\health = 0.0
    EndIf
    If portal\hurt_timer <> 0.0
        portal\hurt_timer = portal\hurt_timer - g_fdeltatime
        If portal\hurt_timer < 0.0
            portal\hurt_timer = 0.0
        EndIf
        hurt_progress = 1.0 - (portal\hurt_timer / 2.0)
        EntityAlpha(portal\sprite_entity, 1.0 - Sin((hurt_progress * 180.0)))
        If hurt_progress <= 0.5
            If ent\user_data\health = 0.0
                portal\destroyed = 1
                entityshout(ent, "")
                HideEntity(portal\sprite_entity)
                HideEntity(ent\entity)
                Return 0
            EndIf
            sprite_scale = ((ent\user_data\health / 160.0) * 3.0) + 0.5
            ScaleSprite(portal\sprite_entity, sprite_scale, sprite_scale)
        EndIf
    EndIf
    If portal\spawned_count < 4
        If portal\spawn_timer = 0.0
            avatar_class = 13
            If Rand(0, 100) > 80
                avatar_class = 12
            EndIf
            av = createavatar(g_game\avatar_list, avatar_class, Null)
            If g_game\avatar_list = Null
                g_game\avatar_list = av
            EndIf
            spawn_x = EntityX(ent\entity, 1) + Float(Rand(-3, 3))
            spawn_y = EntityY(ent\entity, 1) - 0.5
            spawn_z = EntityZ(ent\entity, 1) + Float(Rand(-3, 3))
            positionavatar(av, spawn_x, spawn_y, spawn_z)
            rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
            spawneffect(spawn_x, spawn_y, spawn_z)
            portal\spawned_count = portal\spawned_count + 1
            portal\spawn_timer = 6.0
            For i = 0 To 3
                If portal\spawned_handles(i) = 0
                    portal\spawned_handles(i) = Handle(av)
                    Exit
                EndIf
            Next
        Else
            portal\spawn_timer = portal\spawn_timer - g_fdeltatime
            If portal\spawn_timer < 0.0
                portal\spawn_timer = 0.0
            EndIf
        EndIf
    EndIf
    For i = 0 To 3
        If portal\spawned_handles(i) <> 0
            av = Object.avatar(portal\spawned_handles(i))
            If av = Null
                portal\spawned_handles(i) = 0
                portal\spawned_count = portal\spawned_count - 1
            EndIf
        EndIf
    Next
    Return 0
End Function

; === _ffunc_portal_activate @ 0x02f9f0 (128 B) ===
Function func_portal_activate(ent.gentity*)
    Local portal.tfunc_portal*
    portal = ent\user_data\func_portal
    Return
End Function

; === _fmonster_batdemon_parse @ 0x02fa70 (1008 B) ===
Function monster_batdemon_parse(ent.gentity*)
    Local batdemon.tmonster_batdemon*
    Local av.avatar*
    ent\user_data\class_id = 28
    ent\user_data\monster_batdemon = New tmonster_batdemon
    batdemon = ent\user_data\monster_batdemon
    av = createavatar(g_game\avatar_list, 14, Null)
    If g_game\avatar_list = Null
        g_game\avatar_list = av
    EndIf
    positionavatar(av, EntityX(ent\entity, 1), EntityY(ent\entity, 1), EntityZ(ent\entity, 1))
    rotateavatar(av, EntityPitch(ent\entity, 0), EntityYaw(ent\entity, 0), EntityRoll(ent\entity, 0))
    batdemon\path_name = gentitygetfieldvalue(ent, "path")
    av\ai_gentity = ent
    av\box_gentity = findgentity(ent\world, gentitygetfieldvalue(ent, "box"))
    Return
End Function

; === _fmonster_batdemon_delete @ 0x02fe60 (144 B) ===
Function monster_batdemon_delete(ent.gentity*)
    Local batdemon.tmonster_batdemon*
    batdemon = ent\user_data\monster_batdemon
    Delete batdemon
    Return
End Function

; === _fmonster_batdemon_loop @ 0x02fef0 (128 B) ===
Function monster_batdemon_loop(ent.gentity*)
    Local batdemon.tmonster_batdemon*
    batdemon = ent\user_data\monster_batdemon
    Return
End Function

; === _fmonster_batdemon_activate @ 0x02ff70 (128 B) ===
Function monster_batdemon_activate(ent.gentity*)
    Local batdemon.tmonster_batdemon*
    batdemon = ent\user_data\monster_batdemon
    Return
End Function

; === _ffunc_endgame_parse @ 0x02fff0 (224 B) ===
Function func_endgame_parse(ent.gentity*)
    Local func_endgame.tfunc_endgame*
    ent\user_data\class_id = 29
    ent\user_data\func_endgame = New tfunc_endgame
    func_endgame = ent\user_data\func_endgame
    Return
End Function

; === _ffunc_endgame_delete @ 0x0300d0 (176 B) ===
Function func_endgame_delete(ent.gentity*)
    Local func_endgame.tfunc_endgame*
    func_endgame = ent\user_data\func_endgame
    If g_showcredits <> 0
        scrolltext_finalize()
        g_showcredits = 0
    EndIf
    Delete func_endgame
    Return
End Function

; === _ffunc_endgame_loop @ 0x030180 (880 B) ===
Function func_endgame_loop(ent.gentity*)
    Local func_endgame.tfunc_endgame*
    Local i
    Local av.avatar*
    func_endgame = ent\user_data\func_endgame
    If func_endgame\state = 0
        For i = 0 To g_game\local_player\avatar_count - 1
            av = g_game\local_player\avatars(i)
            If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                soundsysoff()
                soundsyson()
                hqplayer_play("gfx\hqs\story.s11")
                resumegame()
                func_endgame\state = 1
                fullhudalpha(0.60000002)
                fullhudcolor(0.0, 0.0, 0.0)
                lockfullhud()
                playgmusic("sfx\bgm\theend.ogg", 1.0)
            EndIf
        Next
    ElseIf func_endgame\state = 1
        scrolltext_initialize(0.02, 0, (GraphicsWidth() Sar 1))
        g_showcredits = 1
        func_endgame\state = 2
    ElseIf func_endgame\state = 2
        If g_showcredits = 0
            func_endgame\state = 3
        EndIf
    Else
        scrolltext_finalize()
        endgame()
    EndIf
    Return
End Function

; === _ffunc_endgame_activate @ 0x0304f0 (128 B) ===
Function func_endgame_activate(ent.gentity*)
    Local func_endgame.tfunc_endgame*
    func_endgame = ent\user_data\func_endgame
    Return
End Function

; === _ftrigger_spawnlevel_parse @ 0x030570 (304 B) ===
Function trigger_spawnlevel_parse(ent.gentity*)
    Local trigger_spawnlevel.ttrigger_spawnlevel*
    ent\user_data\class_id = 30
    ent\user_data\trigger_spawnlevel = New ttrigger_spawnlevel
    trigger_spawnlevel = ent\user_data\trigger_spawnlevel
    trigger_spawnlevel\spawn_level = Int(gentitygetfieldvalue(ent, "level"))
    Return
End Function

; === _ftrigger_spawnlevel_delete @ 0x0306a0 (144 B) ===
Function trigger_spawnlevel_delete(ent.gentity*)
    Local trigger_spawnlevel.ttrigger_spawnlevel*
    trigger_spawnlevel = ent\user_data\trigger_spawnlevel
    Delete trigger_spawnlevel
    Return
End Function

; === _ftrigger_spawnlevel_loop @ 0x030730 (592 B) ===
Function trigger_spawnlevel_loop(ent.gentity*)
    Local trigger_spawnlevel.ttrigger_spawnlevel*
    Local i
    Local av.avatar*
    trigger_spawnlevel = ent\user_data\trigger_spawnlevel
    For i = 0 To g_game\local_player\avatar_count - 1
        av = g_game\local_player\avatars(i)
        If av\spawn_level < trigger_spawnlevel\spawn_level
            If gentityspheretest(ent, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) <> 0
                av\spawn_level = trigger_spawnlevel\spawn_level
                g_game\spawn_level = trigger_spawnlevel\spawn_level
            EndIf
        EndIf
    Next
    Return
End Function

; === _ftrigger_spawnlevel_activate @ 0x030980 (128 B) ===
Function trigger_spawnlevel_activate(ent.gentity*)
    Local trigger_spawnlevel.ttrigger_spawnlevel*
    trigger_spawnlevel = ent\user_data\trigger_spawnlevel
    Return
End Function
