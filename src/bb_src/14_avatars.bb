; Auto-lifted from vog.exe RT_RCDATA/1111 — module 14_avatars (functions 388..493)

; === _favatarpetru_create @ 0x030a00 (112 B) ===
Function avatarpetru_create(av.avatar*)
    av\entity = CopyEntity(g_res\petru_mesh, 0)
    av\radius = 0.5
    Return
End Function

; === _favatarpetru_loop @ 0x030a70 (1488 B) ===
Function avatarpetru_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local sound_idx
    If collision_pass <> 0
        avatardefaultcollisions(av)
    Else
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    avatarfstepssounds(av, action, 0.5, 1.2, 1.8)
                    avatarwalkdefaultloop(av, action, 1.0, 2.3, 4.8000002, 0.0099999998)
                Case 2
                    If avatarshotdefaultloop(av, action, 9, 5.0) <> 0
                        dx = action\target_x - EntityX(av\entity, 0)
                        dy = action\target_y - EntityY(av\entity, 0)
                        dz = action\target_z - EntityZ(av\entity, 0)
                        TFormPoint(0.112, 0.145, 0.30000001, av\entity, 0)
                        shotfirebolt(TFormedX(), TFormedY(), TFormedZ(), dx, dy, dz)
                        playgsound(g_res\petru_fire_sound, av\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                Case 4
                    If avatarjumpdefaultloop(av, action, 5, 2.0) <> 0
                        sound_idx = action\mode - 1
                        If sound_idx < 0
                            sound_idx = 0
                        EndIf
                        stopgchannel(av\sound_channel)
                        av\sound_channel = playgsound(g_res\petru_jump_up_sounds(sound_idx), av\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                Case 6
                    avatarlanddefaultloop(av, action, 6)
                Case 7
                    avatarpaindefaultloop(av, action, 8)
                Case 8
                    avatardeathdefaultloop(av, action)
            End Select
        ElseIf AnimSeq(av\entity) <> 1
            Animate(av\entity, 1, 24.0, 1, 0.2)
        EndIf
        avatarbreathsounds(av, g_res\petru_breath_sound, 0.80000001, 0.1)
        avatarapplygravity(av, 7, 9.8000002)
    EndIf
    Return
End Function

; === _favatarpetru_startaction @ 0x031040 (1056 B) ===
Function avatarpetru_startaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Select action_type
        Case 1
            avatarwalkdefaultstart(av, action, 3, 2, 4)
        Case 2
            If av\has_crossbow <> 0
                avatarshotdefaultstart(av, action, 9)
            Else
                avatarfinishaction(av, action, 1)
            EndIf
        Case 3
            avatarusedefaultstart(av, action)
        Case 4
            avatarjumpdefaultstart(av, action, 5)
        Case 5
            avatarfalldefaultstart(av, action, 7)
        Case 6
            avatarlanddefaultstart(av, action, 6)
            avatarlandsounds(av, action, g_res\petru_jump_down_sounds(0), g_res\petru_jump_down_sounds(1), g_res\petru_jump_down_sounds(2))
        Case 7
            If action\started = 0
                action\started = 1
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\petru_pain_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
                avatarpaindefaultstart(av, action, 8)
            EndIf
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\petru_dead_sound, av\entity, 0.0, 1.0, 0.0, 0)
            avatardeathdefaultstart(av, action, 10)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarpetru_endaction @ 0x031460 (304 B) ===
Function avatarpetru_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Select action_type
        Case 1
            gchannelvolume(av\footstep_channel, 0.0)
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\petru_respawn_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
    End Select
    Return
End Function

; === _favatarpetrugetcrossbow @ 0x031590 (304 B) ===
Function avatarpetrugetcrossbow(av.avatar*)
    Local hand_ent
    Local crossbow_ent
    If av\has_crossbow = 0
        hand_ent = FindChild(av\entity, "hand_right")
        If hand_ent <> 0
            crossbow_ent = CopyEntity(g_res\petru_crossbow_mesh, 0)
            EntityParent(crossbow_ent, hand_ent, 0)
            ShowEntity(crossbow_ent)
        EndIf
        av\has_crossbow = 1
        av\items(0) = 2
    EndIf
    Return 0
End Function

; === _favatarecaterina_create @ 0x0316c0 (112 B) ===
Function avatarecaterina_create(av.avatar*)
    av\entity = CopyEntity(g_res\ecaterina_mesh, 0)
    av\radius = 0.80000001
    Return
End Function

; === _favatarecaterina_loop @ 0x031730 (2304 B) ===
Function avatarecaterina_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local hand_ent
    Local dx#
    Local dy#
    Local dz#
    Local sound_idx
    If collision_pass <> 0
        avatardefaultcollisions(av)
    Else
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    avatarfstepssounds(av, action, 0.60000002, 1.2, 1.6)
                    avatarwalkdefaultloop(av, action, 1.0, 2.3, 4.3000002, 0.0099999998)
                Case 2
                    If ((AnimTime(av\entity) > 16.0) And (action\phase = 0)) <> 0
                        If action\mana_bolt = Null
                            hand_ent = FindChild(av\entity, "hand_right")
                            action\mana_bolt = createmanabolt(av\state)
                            EntityParent(action\mana_bolt\entity, hand_ent, 0)
                            PositionEntity(action\mana_bolt\entity, 0.0, -0.25, -0.050000001, 0)
                            If av\mana_emitter <> Null
                                emittersetseek(av\mana_emitter, action\mana_bolt\entity, 0.14)
                                action\mana_bolt\seek_emitter = av\mana_emitter
                            EndIf
                        EndIf
                    EndIf
                    If avatarshotdefaultloop(av, action, 9, 35.0) <> 0
                        dx = action\target_x - EntityX(av\entity, 0)
                        dy = action\target_y - EntityY(av\entity, 0)
                        dz = action\target_z - EntityZ(av\entity, 0)
                        EntityParent(action\mana_bolt\entity, 0, 1)
                        TFormPoint(-0.050000001, 0.40000001, 0.30000001, av\entity, 0)
                        shotmanabolt(action\mana_bolt, TFormedX(), TFormedY(), TFormedZ(), dx, dy, dz)
                        action\mana_bolt = Null
                        av\state = 0
                        If av\mana_emitter <> Null
                            emitterplay(av\mana_emitter, 1.0, 0)
                            av\mana_emitter = Null
                        EndIf
                    EndIf
                Case 4
                    If avatarjumpdefaultloop(av, action, 5, 2.0) <> 0
                        sound_idx = action\mode - 1
                        If sound_idx < 0
                            sound_idx = 0
                        EndIf
                        stopgchannel(av\sound_channel)
                        av\sound_channel = playgsound(g_res\ecaterina_jump_up_sounds(sound_idx), av\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                Case 6
                    avatarlanddefaultloop(av, action, 6)
                Case 7
                    avatarpaindefaultloop(av, action, 8)
                Case 8
                    avatardeathdefaultloop(av, action)
                Case 9
                    actionmanaloop(av, action)
            End Select
        ElseIf AnimSeq(av\entity) <> 1
            Animate(av\entity, 1, 24.0, 1, 0.2)
        EndIf
        avatarbreathsounds(av, g_res\ecaterina_breath_sound, 0.80000001, 0.1)
        avatarapplygravity(av, 7, 9.8000002)
    EndIf
    Return
End Function

; === _favatarecaterina_startaction @ 0x032030 (1728 B) ===
Function avatarecaterina_startaction(av.avatar*, action.avataraction*)
    Local action_type
    Local mana_cost#
    Local hand_ent
    Local emitter.temitter*
    action_type = action\action_type
    Select action_type
        Case 1
            avatarwalkdefaultstart(av, action, 3, 2, 4)
        Case 2
            mana_cost = 20.0
            If av\state <> 0
                mana_cost = 100.0
            EndIf
            If (av\mana - mana_cost) < 0.0
                avatarfinishaction(av, action, 1)
            Else
                av\mana = av\mana - mana_cost
                avatarshotdefaultstart(av, action, 9)
                hand_ent = FindChild(av\entity, "hand_left")
                If hand_ent <> 0
                    emitter = createecaterinahandsemitter(hand_ent)
                    emitterplay(emitter, 2.0, 1)
                EndIf
                hand_ent = FindChild(av\entity, "hand_right")
                If hand_ent <> 0
                    emitter = createecaterinahandsemitter(hand_ent)
                    emitterplay(emitter, 2.0, 1)
                EndIf
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\ecaterina_fire_sound, av\entity, 0.0, 1.0, 0.0, 0)
            EndIf
        Case 3
            avatarusedefaultstart(av, action)
        Case 4
            avatarjumpdefaultstart(av, action, 5)
        Case 5
            avatarfalldefaultstart(av, action, 7)
        Case 6
            avatarlanddefaultstart(av, action, 6)
            avatarlandsounds(av, action, g_res\ecaterina_jump_down_sounds(0), g_res\ecaterina_jump_down_sounds(1), g_res\ecaterina_jump_down_sounds(2))
        Case 7
            If action\started = 0
                action\started = 1
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\ecaterina_pain_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
                avatarpaindefaultstart(av, action, 8)
            EndIf
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\ecaterina_dead_sound, av\entity, 0.0, 1.0, 0.0, 0)
            avatardeathdefaultstart(av, action, 11)
        Case 9
            actionmanastart(av, action)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarecaterina_endaction @ 0x0326f0 (672 B) ===
Function avatarecaterina_endaction(av.avatar*, action.avataraction*)
    Local action_type
    Local fountain.tmana_fountain*
    action_type = action\action_type
    Select action_type
        Case 1
            gchannelvolume(av\footstep_channel, 0.0)
        Case 2
            If action\mana_bolt <> Null
                destroymanabolt(action\mana_bolt)
                action\mana_bolt = Null
            EndIf
        Case 9
            fountain = action\target_gentity\user_data\mana_fountain
            emittersetseek(fountain\emitter, 0, 0.0)
            particledefchaos(fountain\emitter\particle_def, fountain\base_chaos)
            stopgchannel(av\sound_channel)
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\ecaterina_respawn_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
    End Select
    Return
End Function

; === _favataractionmana @ 0x032990 (464 B) ===
Function avataractionmana.avataraction*(av.avatar*, fountain_gent.gentity*, fountain_type)
    Local amount#
    Local action.avataraction*
    If av\is_dead <> 0
        Return Null
    EndIf
    If av\cur_action <> Null
        Return Null
    EndIf
    amount = manafountaingetamount(av, fountain_gent\user_data\mana_fountain)
    If Abs(amount) < 0.001
        Return Null
    EndIf
    action = New avataraction
    action\action_type = 9
    action\target_gentity = fountain_gent
    action\mode = fountain_type
    avataraddaction(av, action, 1)
    Return action
End Function

; === _factionmanastart @ 0x032b60 (448 B) ===
Function actionmanastart(av.avatar*, action.avataraction*)
    Local fountain.tmana_fountain*
    If AnimSeq(av\entity) <> 10
        Animate(av\entity, 3, 24.0, 10, 0.2)
    EndIf
    fountain = action\target_gentity\user_data\mana_fountain
    emittersetseek(fountain\emitter, av\entity, 0.14)
    particledefchaos(fountain\emitter\particle_def, 0.050000001)
    stopgchannel(av\sound_channel)
    av\sound_channel = playgsound(g_res\ecaterina_mana_charge_sound, av\entity, 0.0, 1.0, 0.0, 0)
    Return
End Function

; === _factionmanaloop @ 0x032d20 (1120 B) ===
Function actionmanaloop(av.avatar*, action.avataraction*)
    Local fountain.tmana_fountain*
    Local amount#
    fountain = action\target_gentity\user_data\mana_fountain
    If gentityspheretest(action\target_gentity, EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), av\radius) = 0
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    amount = manafountaingetamount(av, fountain)
    fountain\amount = fountain\amount - amount
    av\mana = av\mana + amount
    If (action\mode And (av\mana >= 100.0)) <> 0
        av\state = 1
        If av\mana_emitter <> Null
            emitterstop(av\mana_emitter)
            av\mana_emitter = Null
        EndIf
        av\mana_emitter = createmanafountainemitter(av\entity, 10)
        emittersetposoffset(av\mana_emitter, 0.0, 0.0, 0.0, 0.5, 0.5, 0.5)
        emitterplay(av\mana_emitter, 9999999.0, 0)
    EndIf
    If Abs(amount) < 0.001
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    If av\cur_action\next_action <> Null
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    Return 0
End Function

; === _fmanafountaingetamount @ 0x033180 (304 B) ===
Function manafountaingetamount#(av.avatar*, fountain.tmana_fountain*)
    Local amount#
    amount = 8.0 * g_fdeltatime
    If (fountain\amount - amount) < 0.0
        amount = (fountain\amount - amount) + amount
    EndIf
    If (av\mana + amount) > 100.0
        amount = (100.0 - (av\mana + amount)) + amount
    EndIf
    Return amount
End Function

; === _fcreateecaterinahandsemitter @ 0x0332b0 (688 B) ===
Function createecaterinahandsemitter.temitter*(parent_ent)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_ent, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 0.80000001, 1.0, 0.30000001, 0.5)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 255.0)
    particledeflifes(particle_def, 0.5, 0.89999998)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 4.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.1, 0.1, 0.1)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.30000001, 0.1, 0.30000001)
    emittersetglobalspeed(emitter, 0.0, 3.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _favatarteodor_create @ 0x033560 (112 B) ===
Function avatarteodor_create(av.avatar*)
    av\entity = CopyEntity(g_res\teodor_mesh, 0)
    av\radius = 0.80000001
    Return
End Function

; === _favatarteodor_loop @ 0x0335d0 (2480 B) ===
Function avatarteodor_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local sound_idx
    Local shield_energy_ent
    Local shield_col_ent
    If collision_pass <> 0
        avatardefaultcollisions(av)
    Else
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    avatarfstepssounds(av, action, 0.60000002, 1.2, 1.6)
                    avatarwalkdefaultloop(av, action, 1.0, 2.3, 4.0, 0.0099999998)
                Case 4
                    If avatarjumpdefaultloop(av, action, 5, 2.0) <> 0
                        sound_idx = action\mode - 1
                        If sound_idx < 0
                            sound_idx = 0
                        EndIf
                        stopgchannel(av\sound_channel)
                        av\sound_channel = playgsound(g_res\teodor_jump_up_sounds(sound_idx), av\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                Case 6
                    avatarlanddefaultloop(av, action, 6)
                Case 7
                    avatarpaindefaultloop(av, action, 8)
                Case 8
                    avatardeathdefaultloop(av, action)
            End Select
            av\shield_scale = av\shield_scale - (g_fdeltatime * 3.0)
            If av\shield_scale < 0.1
                stopgchannel(av\shield_channel)
                av\shield_scale = 0.1
            EndIf
            shield_energy_ent = FindChild(av\entity, "shieldenergy")
            If shield_energy_ent <> 0
                ScaleEntity(shield_energy_ent, av\shield_scale, av\shield_scale, av\shield_scale, 0)
                shield_col_ent = FindChild(av\entity, "shieldcol")
                If shield_col_ent <> 0
                    HideEntity(shield_col_ent)
                EndIf
            EndIf
        ElseIf av\has_shield <> 0
            If AnimSeq(av\entity) <> 9
                Animate(av\entity, 1, 24.0, 9, 0.2)
            EndIf
            av\shield_scale = (g_fdeltatime * 3.0) + av\shield_scale
            If av\shield_scale > 1.0
                av\shield_scale = 1.0
            EndIf
            shield_energy_ent = FindChild(av\entity, "shieldenergy")
            If shield_energy_ent <> 0
                If av\shield_scale < 0.30000001
                    If gchannelplaying(av\shield_channel) = 0
                        av\shield_channel = playgsound(g_res\teodor_shield_up_sound, av\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                EndIf
                ScaleEntity(shield_energy_ent, av\shield_scale, av\shield_scale, av\shield_scale, 0)
                shield_col_ent = FindChild(av\entity, "shieldcol")
                If shield_col_ent <> 0
                    ShowEntity(shield_col_ent)
                EndIf
            EndIf
        ElseIf AnimSeq(av\entity) <> 1
            Animate(av\entity, 1, 24.0, 1, 0.2)
        EndIf
        avatarbreathsounds(av, g_res\teodor_breath_sound, 0.80000001, 0.1)
        If (av\has_shield And (av\is_dead = 0)) <> 0
            If av\vel_y < -1.5
                avatarapplygravity(av, 7, 0.0)
                TranslateEntity(av\entity, 0.0, 0.050000001 * g_fdeltatime, 0.0, 0)
                av\vel_x = av\vel_x * 0.98000002
                av\vel_z = av\vel_z * 0.98000002
            Else
                avatarapplygravity(av, 7, 9.8000002)
            EndIf
        Else
            avatarapplygravity(av, 7, 9.8000002)
        EndIf
    EndIf
    Return
End Function

; === _favatarteodor_startaction @ 0x033f80 (992 B) ===
Function avatarteodor_startaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Select action_type
        Case 1
            avatarwalkdefaultstart(av, action, 3, 2, 4)
        Case 2
            avatarfinishaction(av, action, 1)
        Case 3
            avatarusedefaultstart(av, action)
        Case 4
            avatarjumpdefaultstart(av, action, 5)
        Case 5
            avatarfalldefaultstart(av, action, 7)
        Case 6
            avatarlanddefaultstart(av, action, 6)
            avatarlandsounds(av, action, g_res\teodor_jump_down_sounds(0), g_res\teodor_jump_down_sounds(1), g_res\teodor_jump_down_sounds(2))
        Case 7
            If action\started = 0
                action\started = 1
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\teodor_pain_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
                avatarpaindefaultstart(av, action, 8)
            EndIf
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\teodor_dead_sound, av\entity, 0.0, 1.0, 0.0, 0)
            avatardeathdefaultstart(av, action, 10)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarteodor_endaction @ 0x034360 (304 B) ===
Function avatarteodor_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Select action_type
        Case 1
            gchannelvolume(av\footstep_channel, 0.0)
        Case 8
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\teodor_respawn_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
    End Select
    Return
End Function

; === _favatarteodorgetshield @ 0x034490 (304 B) ===
Function avatarteodorgetshield(av.avatar*)
    Local arm_ent
    Local shield_ent
    If av\has_shield = 0
        arm_ent = FindChild(av\entity, "uperarm_left")
        If arm_ent <> 0
            shield_ent = CopyEntity(g_res\teodor_shield_mesh, 0)
            EntityParent(shield_ent, arm_ent, 0)
            ShowEntity(shield_ent)
        EndIf
        av\has_shield = 1
        av\items(0) = 1
    EndIf
    Return 0
End Function

; === _favatarspitplant_create @ 0x0345c0 (128 B) ===
Function avatarspitplant_create(av.avatar*)
    av\entity = CopyEntity(getspitplantmesh(), 0)
    av\radius = 0.5
    av\health = 100.0
    av\invulnerable = 1
    Return
End Function

; === _favatarspitplant_loop @ 0x034640 (2048 B) ===
Function avatarspitplant_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    Local unused_dy
    Local spread_angle#
    Local spawn_x#
    Local spawn_y#
    Local spawn_z#
    Local aim_pivot
    Local i
    Local player_av.avatar*
    If collision_pass = 0
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            If action_type <> 2
            ElseIf avatarshotdefaultloop(av, action, 2, 10.0) <> 0
                dx = action\target_x - EntityX(av\entity, 1)
                dy = (action\target_y - EntityY(av\entity, 1)) - 0.2
                dz = action\target_z - EntityZ(av\entity, 1)
                dist = Sqr((((dx ^ 2.0) + (unused_dy ^ 2.0)) + (dz ^ 2.0)))
                If dist > 15.0
                    dist = 15.0
                EndIf
                If dist < 2.0
                    dist = 2.0
                EndIf
                spread_angle = (15.0 - dist) * 0.80000001
                TFormPoint(0.0, 0.5, 1.0, av\entity, 0)
                spawn_x = TFormedX()
                spawn_y = TFormedY()
                spawn_z = TFormedZ()
                aim_pivot = CreatePivot(0)
                AlignToVector(aim_pivot, dx, dy, dz, 3, 1.0)
                TurnEntity(aim_pivot, 0.0, -spread_angle, 0.0, 0)
                TFormVector(0.0, 0.0, 1.0, aim_pivot, 0)
                shotspitslime(spawn_x, spawn_y, spawn_z, TFormedX(), TFormedY(), TFormedZ())
                AlignToVector(aim_pivot, dx, dy, dz, 3, 1.0)
                TurnEntity(aim_pivot, 0.0, spread_angle, 0.0, 0)
                TFormVector(0.0, 0.0, 1.0, aim_pivot, 0)
                shotspitslime(spawn_x, spawn_y, spawn_z, TFormedX(), TFormedY(), TFormedZ())
                FreeEntity(aim_pivot)
            EndIf
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            For i = 0 To g_game\local_player\avatar_count - 1
                player_av = g_game\local_player\avatars(i)
                If player_av\is_dead <> 0
                    dist = EntityDistance(player_av\entity, av\entity)
                    If dist < 10.0
                        If gchannelplaying(av\sound_channel) = 0
                            av\sound_channel = playgsound(g_res\spitplant_laugh_sound, av\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    EndIf
                EndIf
            Next
            If av\owner = Null
                avatarspitplant_ai(av)
            EndIf
        EndIf
    EndIf
    Return
End Function

; === _favatarspitplant_startaction @ 0x034e40 (320 B) ===
Function avatarspitplant_startaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    If action_type <> 2
        avatarfinishaction(av, action, 1)
    Else
        stopgchannel(av\sound_channel)
        av\sound_channel = playgsound(g_res\spitplant_shot_sounds(Rand(0, 1)), av\entity, 0.0, 1.0, 0.0, 0)
        avatarshotdefaultstart(av, action, 2)
    EndIf
    Return
End Function

; === _favatarspitplant_endaction @ 0x034f80 (64 B) ===
Function avatarspitplant_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarspitplant_ai @ 0x034fc0 (864 B) ===
Function avatarspitplant_ai(av.avatar*)
    Local min_dist
    Local target_av.avatar*
    Local i
    Local player_av.avatar*
    Local dist
    If av\ai_gentity = Null
        Return 0
    EndIf
    min_dist = 99999
    target_av = Null
    For i = 0 To g_game\local_player\avatar_count - 1
        player_av = g_game\local_player\avatars(i)
        If player_av\is_dead = 0
            If gentityspheretest(av\ai_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                dist = Int(EntityDistance(player_av\entity, av\entity))
                If dist < min_dist
                    target_av = player_av
                    min_dist = dist
                EndIf
            EndIf
        EndIf
    Next
    If target_av <> Null
        If av\cur_action = Null
            avataractionshot(av, 0.0, 0.0, 0.0, 0, target_av, 0)
        EndIf
    EndIf
    Return 0
End Function

; === _favatarmagictree_create @ 0x035320 (96 B) ===
Function avatarmagictree_create(av.avatar*)
    av\entity = CopyEntity(getmagictreemesh(), 0)
    av\radius = 0.5
    Return
End Function

; === _favatarmagictree_loop @ 0x035380 (1472 B) ===
Function avatarmagictree_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local hit_any
    Local i
    Local player_av.avatar*
    If collision_pass = 0
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            If action_type <> 2
            ElseIf action\timer = 0.0
                hit_any = 0
                For i = 0 To g_game\local_player\avatar_count - 1
                    player_av = g_game\local_player\avatars(i)
                    If player_av\is_dead = 0
                        If gentityspheretest(av\ai_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                            avatarhurt(player_av, 50.0, 0)
                            t_7 = Rand(-1, 1)
                            avatarapplyspeed(player_av, Float((t_7 * 10)), 2.0, Float((Rand(-1, 1) * 10)), 1)
                            hit_any = 1
                        EndIf
                    EndIf
                Next
                action\timer = 1.0
                If hit_any = 0
                    avatarfinishaction(av, action, 1)
                ElseIf gchannelplaying(av\sound_channel) = 0
                    av\sound_channel = playgsound(g_res\magic_tree_hit_sound, av\entity, 0.0, 1.0, 0.0, 0)
                EndIf
            Else
                action\timer = action\timer - g_fdeltatime
                If action\timer < 0.0
                    action\timer = 0.0
                EndIf
            EndIf
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            If gchannelplaying(av\sound_channel) <> 0
                stopgchannel(av\sound_channel)
            EndIf
            If av\owner = Null
                avatarmagictree_ai(av)
            EndIf
        EndIf
    EndIf
    Return
End Function

; === _favatarmagictree_startaction @ 0x035940 (304 B) ===
Function avatarmagictree_startaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    If action_type <> 2
        avatarfinishaction(av, action, 1)
    Else
        av\sound_channel = playgsound(g_res\magic_tree_hit_sound, av\entity, 0.0, 1.0, 0.0, 0)
        Animate(av\entity, 1, 24.0, 2, 0.2)
        action\timer = 0.2
    EndIf
    Return
End Function

; === _favatarmagictree_endaction @ 0x035a70 (64 B) ===
Function avatarmagictree_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarmagictree_ai @ 0x035ab0 (880 B) ===
Function avatarmagictree_ai(av.avatar*)
    Local triggered
    Local i
    Local player_av.avatar*
    Local player_action.avataraction*
    If av\ai_gentity = Null
        Return 0
    EndIf
    triggered = 0
    For i = 0 To g_game\local_player\avatar_count - 1
        player_av = g_game\local_player\avatars(i)
        player_action = player_av\cur_action
        If ((player_av\is_dead = 0) And (player_action <> Null)) <> 0
            If ((player_action\action_type <> 1) Or ((player_action\action_type = 1) And (player_action\mode <> 1))) <> 0
                If gentityspheretest(av\ai_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                    triggered = 1
                    Exit
                EndIf
            EndIf
        EndIf
    Next
    If triggered <> 0
        If av\cur_action = Null
            avataractionshot(av, 0.0, 0.0, 0.0, 0, Null, 0)
        EndIf
    EndIf
    Return 0
End Function

; === _favatarghost_create @ 0x035e20 (192 B) ===
Function avatarghost_create(av.avatar*)
    av\entity = getghostmesh()
    av\radius = 0.62
    av\state = 0
    av\fade_timer = 1.0
    av\ai_counter = 1
    HideEntity(av\entity)
    EntityAlpha(av\entity, 0.0)
    Return
End Function

; === _favatarghost_loop @ 0x035ee0 (3776 B) ===
Function avatarghost_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    Local keep_active
    Local dist_delta#
    Local col_count
    Local i
    Local col_ent
    If collision_pass = 0
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    dx = EntityX(action\target_avatar\entity, 1) - EntityX(av\entity, 1)
                    dy = EntityY(action\target_avatar\entity, 1) - EntityY(av\entity, 1)
                    dz = EntityZ(action\target_avatar\entity, 1) - EntityZ(av\entity, 1)
                    dist = EntityDistance(action\target_avatar\entity, av\entity)
                    keep_active = 1
                    If dist > 1.0
                        dist_delta = Abs((dist - action\last_dist))
                        If dist_delta < 0.0099999998
                            action\stuck_timer = action\stuck_timer + g_fdeltatime
                        EndIf
                        If action\stuck_timer > 0.5
                            keep_active = 0
                        EndIf
                        action\last_dist = dist
                    Else
                        keep_active = 0
                    EndIf
                    If keep_active = 0
                        avatarfinishaction(av, action, 1)
                    Else
                        action\speed = (1.5 * g_fdeltatime) + action\speed
                        If action\speed > 6.0
                            action\speed = 6.0
                        EndIf
                        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
                        dx = (dx / dist) * action\speed
                        dy = (dy / dist) * action\speed
                        dz = (dz / dist) * action\speed
                        TranslateEntity(av\entity, dx * g_fdeltatime, dy * g_fdeltatime, dz * g_fdeltatime, 0)
                    EndIf
                Case 2
                    dx = EntityX(action\target_avatar\entity, 1) - EntityX(av\entity, 1)
                    dy = EntityY(action\target_avatar\entity, 1) - EntityY(av\entity, 1)
                    dz = EntityZ(action\target_avatar\entity, 1) - EntityZ(av\entity, 1)
                    dist = EntityDistance(action\target_avatar\entity, av\entity)
                    keep_active = 1
                    If action\target_avatar\is_dead <> 0
                        keep_active = 0
                    EndIf
                    If dist > 1.5
                        keep_active = 0
                    EndIf
                    If keep_active <> 0
                        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
                        If dist > 1.0
                            dx = (dx / dist) * action\speed
                            dy = (dy / dist) * action\speed
                            dz = (dz / dist) * action\speed
                            TranslateEntity(av\entity, dx * g_fdeltatime, dy * g_fdeltatime, dz * g_fdeltatime, 0)
                        EndIf
                        If action\timer = 0.0
                            action\timer = 1.5
                            avatarhurt(action\target_avatar, 20.0, 0)
                        Else
                            action\timer = action\timer - g_fdeltatime
                            If action\timer < 0.0
                                action\timer = 0.0
                            EndIf
                        EndIf
                        If gchannelplaying(av\sound_channel) = 0
                            av\sound_channel = playgsound(g_res\ghost_attack_sound, av\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Else
                        avatarfinishaction(av, action, 1)
                    EndIf
                Case 7
                    avatarpaindefaultloop(av, action, 3)
                Case 8
                    If action\timer = 0.0
                        avatarcancelactions(av, 0, 0)
                        avatarqueuedelete(av)
                    Else
                        action\timer = action\timer - g_fdeltatime
                        If action\timer < 0.0
                            action\timer = 0.0
                        EndIf
                        EntityAlpha(av\entity, action\timer / 1.0)
                    EndIf
                Case 11
                    avatarblockeddefaultloop(av, action)
            End Select
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            If av\owner = Null
                avatarghost_ai(av)
            EndIf
        EndIf
    Else
        col_count = CountCollisions(av\entity)
        For i = 1 To col_count
            col_ent = CollisionEntity(av\entity, i)
            If ((EntityName(col_ent) = "shieldenergy") Or (EntityName(col_ent) = "shieldcol")) <> 0
                avataractionblocked(av, g_game\local_player\avatars(2))
            EndIf
        Next
    EndIf
    Return
End Function

; === _favatarghost_startaction @ 0x036da0 (1840 B) ===
Function avatarghost_startaction(av.avatar*, action.avataraction*)
    Local action_type
    Local attacker_av.avatar*
    Local fire_bolt.firebolt*
    Local mana_bolt.manabolt*
    action_type = action\action_type
    Select action_type
        Case 1
            If AnimSeq(av\entity) <> 2
                Animate(av\entity, 1, 24.0, 2, 0.2)
            EndIf
            action\speed = 1.0
        Case 2
            If AnimSeq(av\entity) <> 6
                Animate(av\entity, 1, 24.0, 6, 0.2)
            EndIf
            action\speed = 1.0
        Case 7
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\ghost_hurt_sound, av\entity, 0.0, 1.0, 0.0, 0)
            avatarpaindefaultstart(av, action, 3)
            attacker_av = Null
            For fire_bolt = Each firebolt
                If EntityDistance(fire_bolt\entity, av\entity) < 1.5
                    attacker_av = g_game\local_player\avatars(0)
                    Exit
                EndIf
            Next
            For mana_bolt = Each manabolt
                If EntityDistance(mana_bolt\entity, av\entity) < 1.5
                    attacker_av = g_game\local_player\avatars(1)
                    Exit
                EndIf
            Next
            If action\mode = 4
                attacker_av = g_game\local_player\avatars(1)
            EndIf
            If attacker_av <> Null
                action = avataractionwalk(av, 0.0, 0.0, 0.0, 0, Null)
                action\target_avatar = attacker_av
                If av\ai_counter <> 0
                    stopgchannel(av\sound_channel)
                    av\sound_channel = playgsound(g_res\ghost_spawn_sound, av\entity, 0.0, 1.0, 0.0, 0)
                    av\ai_counter = 0
                EndIf
            EndIf
        Case 8
            If AnimSeq(av\entity) <> 4
                Animate(av\entity, 3, 24.0, 4, 0.2)
            EndIf
            action\timer = 1.0
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\ghost_die_sound, av\entity, 0.0, 1.0, 0.0, 0)
        Case 11
            avatarblockeddefaultstart(av, action, 5)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarghost_endaction @ 0x0374d0 (64 B) ===
Function avatarghost_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarghost_ai @ 0x037510 (2192 B) ===
Function avatarghost_ai(av.avatar*)
    Local i
    Local player_av.avatar*
    Local dist#
    Local min_dist
    Local target_av.avatar*
    Local walk_action.avataraction*
    If av\state <> 2
        If av\ai_gentity <> Null
            If av\state = 1
                If av\fade_timer = 0.0
                    av\state = 2
                Else
                    av\fade_timer = av\fade_timer - (g_fdeltatime * 1.5)
                    If av\fade_timer < 0.0
                        av\fade_timer = 0.0
                        EntityAlpha(av\entity, 1.0)
                    Else
                        EntityAlpha(av\entity, 1.0 - (av\fade_timer / 1.0))
                    EndIf
                EndIf
            Else
                HideEntity(av\entity)
                For i = 0 To g_game\local_player\avatar_count - 1
                    player_av = g_game\local_player\avatars(i)
                    If player_av\is_dead = 0
                        If gentityspheretest(av\ai_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                            showentityut(av\entity, 1)
                            av\state = 1
                            Exit
                        EndIf
                    EndIf
                Next
            EndIf
        Else
            For i = 0 To g_game\local_player\avatar_count - 1
                player_av = g_game\local_player\avatars(i)
                If player_av\is_dead = 0
                    dist = EntityDistance(player_av\entity, av\entity)
                    If dist < 30.0
                        ShowEntity(av\entity)
                        EntityAlpha(av\entity, 1.0)
                        av\state = 2
                        Exit
                    EndIf
                EndIf
            Next
        EndIf
        Return 0
    EndIf
    min_dist = 15
    target_av = Null
    For i = 0 To g_game\local_player\avatar_count - 1
        player_av = g_game\local_player\avatars(i)
        If player_av\is_dead = 0
            dist = EntityDistance(player_av\entity, av\entity)
            If dist < Float(min_dist)
                target_av = player_av
                min_dist = Int(dist)
            EndIf
        EndIf
    Next
    If target_av <> Null
        If av\cur_action = Null
            If av\ai_counter <> 0
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\ghost_spawn_sound, av\entity, 0.0, 1.0, 0.0, 0)
                av\ai_counter = 0
            EndIf
            If Float(min_dist) <= 1.0
                avataractionshot(av, 0.0, 0.0, 0.0, 0, target_av, 0)
            Else
                walk_action = avataractionwalk(av, 0.0, 0.0, 0.0, 0, Null)
                walk_action\target_avatar = target_av
            EndIf
        EndIf
    EndIf
    Return 0
End Function

; === _favatarzombie_create @ 0x037da0 (224 B) ===
Function avatarzombie_create(av.avatar*)
    av\entity = CopyEntity(getzombiemesh(), 0)
    av\radius = 0.62
    av\ai_counter = Rand(1, 3)
    av\state = 0
    Animate(av\entity, 3, 720.0, 4, 0.2)
    Return
End Function

; === _favatarzombie_loop @ 0x037e80 (3472 B) ===
Function avatarzombie_loop(av.avatar*, collision_pass)
    Local i
    Local player_av.avatar*
    Local dist#
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local can_attack
    If av\state = 0
        TranslateEntity(av\entity, 0.0, -8.0, 0.0, 0)
        av\state = 1
    ElseIf av\state = 1
        HideEntity(av\entity)
        If av\ai_gentity <> Null
            For i = 0 To g_game\local_player\avatar_count - 1
                player_av = g_game\local_player\avatars(i)
                If player_av\is_dead = 0
                    If gentityspheretest(av\ai_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                        ShowEntity(av\entity)
                        av\state = 2
                        Exit
                    EndIf
                EndIf
            Next
        Else
            For i = 0 To g_game\local_player\avatar_count - 1
                player_av = g_game\local_player\avatars(i)
                If player_av\is_dead = 0
                    dist = EntityDistance(player_av\entity, av\entity)
                    If dist < 40.0
                        ShowEntity(av\entity)
                        av\state = 2
                        Exit
                    EndIf
                EndIf
            Next
        EndIf
        Return 0
    EndIf
    If collision_pass <> 0
        avatardefaultcollisions(av)
    Else
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    avatarwalkdefaultloop(av, action, 0.0, 2.5, 0.0, 1.2)
                Case 2
                    dx = EntityX(action\target_avatar\entity, 1) - EntityX(av\entity, 1)
                    dy = EntityY(action\target_avatar\entity, 1) - EntityY(av\entity, 1)
                    dz = EntityZ(action\target_avatar\entity, 1) - EntityZ(av\entity, 1)
                    dist = EntityDistance(action\target_avatar\entity, av\entity)
                    can_attack = 1
                    If action\target_avatar\is_dead <> 0
                        can_attack = 0
                    EndIf
                    If dist > 1.4
                        can_attack = 0
                    EndIf
                    If can_attack <> 0
                        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
                        If dist > 1.2
                            MoveEntity(av\entity, 0.0, 0.0, 2.5 * g_fdeltatime)
                        EndIf
                        If action\timer = 0.0
                            action\timer = 1.2
                            avatarhurt(action\target_avatar, 30.0, 0)
                        Else
                            action\timer = action\timer - g_fdeltatime
                            If action\timer < 0.0
                                action\timer = 0.0
                            EndIf
                        EndIf
                        If gchannelplaying(av\sound_channel) = 0
                            av\sound_channel = playgsound(g_res\zombie_attack_sound, av\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    Else
                        avatarfinishaction(av, action, 1)
                    EndIf
                Case 7
                    avatarpaindefaultloop(av, action, 3)
                Case 8
                    If action\phase = 0
                        action\timer = action\timer - g_fdeltatime
                        If action\timer < 0.0
                            av\ai_counter = av\ai_counter - 1
                            If av\ai_counter = 0
                                action\phase = 1
                                action\timer = 2.0
                                av\is_dead = 1
                            Else
                                av\health = 100.0
                                av\is_dead = 0
                                av\state = 2
                                avatarfinishaction(av, action, 1)
                            EndIf
                        EndIf
                    ElseIf action\timer = 0.0
                        avatarcancelactions(av, 0, 0)
                        avatarqueuedelete(av)
                    ElseIf Animating(av\entity) = 0
                        action\timer = action\timer - g_fdeltatime
                        If action\timer < 0.0
                            action\timer = 0.0
                        EndIf
                        EntityAlpha(av\entity, action\timer / 2.0)
                    EndIf
                Case 11
                    avatarblockeddefaultloop(av, action)
            End Select
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            If av\owner = Null
                avatarzombie_ai(av)
            EndIf
        EndIf
        avatarapplygravity(av, 0, 9.8000002)
    EndIf
    Return 0
End Function

; === _favatarzombie_startaction @ 0x038c10 (1792 B) ===
Function avatarzombie_startaction(av.avatar*, action.avataraction*)
    Local action_type
    Local attacker_av.avatar*
    Local fire_bolt.firebolt*
    Local mana_bolt.manabolt*
    action_type = action\action_type
    Select action_type
        Case 1
            avatarwalkdefaultstart(av, action, 0, 2, 0)
        Case 2
            If AnimSeq(av\entity) <> 6
                Animate(av\entity, 1, 24.0, 6, 0.2)
            EndIf
            action\timer = 1.2
        Case 7
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\zombie_hurt_sound, av\entity, 0.0, 1.0, 0.0, 0)
            avatarpaindefaultstart(av, action, 3)
            attacker_av = Null
            For fire_bolt = Each firebolt
                If EntityDistance(fire_bolt\entity, av\entity) < 1.5
                    attacker_av = g_game\local_player\avatars(0)
                    Exit
                EndIf
            Next
            For mana_bolt = Each manabolt
                If EntityDistance(mana_bolt\entity, av\entity) < 1.5
                    attacker_av = g_game\local_player\avatars(1)
                    Exit
                EndIf
            Next
            If action\mode = 4
                If Rand(0, 1) <> 0
                    attacker_av = g_game\local_player\avatars(1)
                EndIf
            EndIf
            If attacker_av <> Null
                avatarcancelactions(av, 1, 0)
                avatarcancelactions(av, 2, 1)
                action = New avataraction
                action\action_type = 1
                action\mode = 2
                action\target_avatar = attacker_av
                avataraddaction(av, action, 1)
            EndIf
        Case 8
            If AnimSeq(av\entity) <> 4
                Animate(av\entity, 3, 24.0, 4, 0.2)
            EndIf
            action\timer = Rnd(5.0, 10.0)
            action\phase = 0
            av\is_dead = 0
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\zombie_die_sound, av\entity, 0.0, 1.0, 0.0, 0)
        Case 11
            avatarblockeddefaultstart(av, action, 5)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarzombie_endaction @ 0x039310 (64 B) ===
Function avatarzombie_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarzombie_ai @ 0x039350 (1136 B) ===
Function avatarzombie_ai(av.avatar*)
    Local min_dist
    Local target_av.avatar*
    Local i
    Local player_av.avatar*
    Local dist
    Local walk_action.avataraction*
    min_dist = 30
    target_av = Null
    If target_av = Null
        For i = 0 To g_game\local_player\avatar_count - 1
            player_av = g_game\local_player\avatars(i)
            If player_av\is_dead = 0
                dist = Int(EntityDistance(player_av\entity, av\entity))
                If dist < min_dist
                    If EntityVisible(player_av\entity, av\entity) <> 0
                        target_av = player_av
                        min_dist = dist
                    EndIf
                EndIf
            EndIf
        Next
    EndIf
    If target_av <> Null
        If av\cur_action = Null
            If av\state = 2
                stopgchannel(av\sound_channel)
                av\sound_channel = playgsound(g_res\zombie_spawn_sound, av\entity, 0.0, 1.0, 0.0, 0)
                av\state = 3
            EndIf
            If Float(min_dist) <= 1.2
                avataractionshot(av, 0.0, 0.0, 0.0, 0, target_av, 0)
            Else
                avatarcancelactions(av, 1, 0)
                avatarcancelactions(av, 2, 1)
                walk_action = New avataraction
                walk_action\action_type = 1
                walk_action\mode = 2
                walk_action\target_avatar = target_av
                avataraddaction(av, walk_action, 1)
            EndIf
        EndIf
    EndIf
    Return
End Function

; === _favatarbatdemon_create @ 0x0397c0 (144 B) ===
Function avatarbatdemon_create(av.avatar*)
    av\entity = CopyEntity(getbatdemonmesh(), 0)
    av\radius = 1.2
    av\state = 0
    av\ai_counter = 1
    av\health = 500.0
    Return
End Function

; === _favatarbatdemon_loop @ 0x039850 (3824 B) ===
Function avatarbatdemon_loop(av.avatar*, collision_pass)
    Local i
    Local player_av.avatar*
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    Local keep_moving
    Local dist_delta#
    Local bat_chance
    Local bat_pitch#
    Local bat_yaw#
    Local bat_roll#
    If av\state = 0
        av\waypoints = assemblypath(g_game\world, av\ai_gentity\user_data\monster_batdemon\path_name)
        av\state = 1
        HideEntity(av\entity)
    EndIf
    If av\state = 1
        For i = 0 To g_game\local_player\avatar_count - 1
            player_av = g_game\local_player\avatars(i)
            If player_av\is_dead = 0
                If gentityspheretest(av\box_gentity, EntityX(player_av\entity, 1), EntityY(player_av\entity, 1), EntityZ(player_av\entity, 1), player_av\radius) <> 0
                    ShowEntity(av\entity)
                    av\state = 2
                    Exit
                EndIf
            EndIf
        Next
        Return 0
    EndIf
    If collision_pass = 0
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    dx = action\target_x - EntityX(av\entity, 1)
                    dy = action\target_y - EntityY(av\entity, 1)
                    dz = action\target_z - EntityZ(av\entity, 1)
                    dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
                    keep_moving = 1
                    If dist < 0.1
                        keep_moving = 0
                    EndIf
                    dist_delta = Abs((dist - action\last_dist))
                    If dist_delta < 0.0099999998
                        action\stuck_timer = action\stuck_timer + g_fdeltatime
                    EndIf
                    If action\stuck_timer > 0.2
                        keep_moving = 0
                    EndIf
                    action\last_dist = dist
                    If keep_moving = 0
                        avatarfinishaction(av, action, 1)
                    Else
                        If dist < 1.0
                            action\speed = dampvalue(action\speed, 3.0, g_fdeltatime)
                        EndIf
                        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
                        dx = (dx / dist) * action\speed
                        dy = (dy / dist) * action\speed
                        dz = (dz / dist) * action\speed
                        TranslateEntity(av\entity, dx * g_fdeltatime, dy * g_fdeltatime, dz * g_fdeltatime, 0)
                    EndIf
                Case 2
                    If avatarshotdefaultloop(av, action, 4, 10.0) <> 0
                        dx = (action\target_x - EntityX(av\entity, 0)) * 2.0
                        dy = (action\target_y - EntityY(av\entity, 0)) * 2.0
                        dz = (action\target_z - EntityZ(av\entity, 0)) * 2.0
                        If Rand(0, 100) > bat_chance
                            TFormPoint(0.1, 0.145, 1.5, av\entity, 0)
                            shotfireball(TFormedX(), TFormedY(), TFormedZ(), dx, dy, dz)
                            stopgchannel(av\sound_channel)
                            av\sound_channel = playgsound(g_res\vlad_fire_sounds(1), av\entity, 0.0, 1.0, 0.0, 0)
                        Else
                            For i = 0 To Rand(3, 6)
                                bat_pitch = Rnd(-180.0, 0.0)
                                bat_yaw = Rnd(-180.0, 180.0)
                                bat_roll = Rnd(-180.0, 180.0)
                                shothomingbat(EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), bat_pitch, bat_yaw, bat_roll, action\target_avatar\entity)
                            Next
                            av\sound_channel = playgsound(g_res\vlad_fire_sounds(0), av\entity, 0.0, 1.0, 0.0, 0)
                        EndIf
                    EndIf
                Case 7
                    avatarpaindefaultloop(av, action, 3)
                Case 8
                    If action\timer = 0.0
                        avatarcancelactions(av, 0, 0)
                        avatarqueuedelete(av)
                    Else
                        action\timer = action\timer - g_fdeltatime
                        If action\timer < 0.0
                            action\timer = 0.0
                        EndIf
                        EntityAlpha(av\entity, action\timer / 5.0)
                    EndIf
            End Select
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            If av\owner = Null
                avatarbatdemon_ai(av)
            EndIf
        EndIf
        batdemondodge(av)
    EndIf
    Return 0
End Function

; === _favatarbatdemon_startaction @ 0x03a740 (1120 B) ===
Function avatarbatdemon_startaction(av.avatar*, action.avataraction*)
    Local action_type
    Local action_mode
    action_type = action\action_type
    Select action_type
        Case 1
            If AnimSeq(av\entity) <> 2
                Animate(av\entity, 1, 24.0, 2, 0.2)
            EndIf
            action_mode = action\mode
            Select action_mode
                Case 2
                    action\speed = 8.0
                Case 3
                    action\speed = 8.0
            End Select
        Case 2
            Animate(av\entity, 3, 16.799999, 4, 0.2)
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\batdemon_attack_sounds(Rand(0, 1)), av\entity, 0.0, 1.0, 0.0, 0)
        Case 7
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\batdemon_hurt_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
            avatarpaindefaultstart(av, action, 3)
            If action\mode = 2
                batdemonseektarget(av, g_game\local_player\avatars(0))
            EndIf
        Case 8
            If AnimSeq(av\entity) <> 5
                Animate(av\entity, 3, 24.0, 5, 0.2)
            EndIf
            action\timer = 5.0
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\batdemon_die_sound, av\entity, 0.0, 1.0, 0.0, 0)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarbatdemon_endaction @ 0x03aba0 (64 B) ===
Function avatarbatdemon_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarbatdemon_ai @ 0x03abe0 (480 B) ===
Function avatarbatdemon_ai(av.avatar*)
    Local min_dist
    Local target_av.avatar*
    Local i
    Local player_av.avatar*
    Local dist
    min_dist = 10000
    target_av = Null
    For i = 0 To g_game\local_player\avatar_count - 1
        player_av = g_game\local_player\avatars(i)
        If player_av\is_dead = 0
            dist = Int(EntityDistance(player_av\entity, av\entity))
            If dist < min_dist
                target_av = player_av
                min_dist = dist
            EndIf
        EndIf
    Next
    If target_av <> Null
        batdemonseektarget(av, target_av)
    EndIf
    Return 0
End Function

; === _fbatdemonseektarget @ 0x03adc0 (1664 B) ===
Function batdemonseektarget(av.avatar*, target_av.avatar*)
    Local cur_wp.waypoint*
    Local start_wp.waypoint*
    Local dx#
    Local dy#
    Local dz#
    cur_wp = getnearestwaypoint(av\waypoints, EntityX(target_av\entity, 1), EntityY(target_av\entity, 1), EntityZ(target_av\entity, 1))
    start_wp = cur_wp
    EntityPickMode(av\entity, 0, 1)
    Repeat
        dx = cur_wp\x - EntityX(av\entity, 1)
        dy = cur_wp\y - EntityY(av\entity, 1)
        dz = cur_wp\z - EntityZ(av\entity, 1)
        If LinePick(EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), dx, dy, dz, av\radius) = 0
            Exit
        EndIf
        cur_wp = cur_wp\next_waypoint
        If cur_wp = Null
            cur_wp = av\waypoints
        EndIf
        If cur_wp = start_wp
            TFormPoint(0.0, 0.0, -5.0, av\entity, 0)
            avataractionwalk(av, TFormedX(), TFormedY(), TFormedZ(), 2, Null)
            cur_wp = Null
            Exit
        EndIf
    Forever
    EntityPickMode(av\entity, 1, 1)
    If cur_wp <> Null
        If Rand(0, 1) <> 0
            If gchannelplaying(av\sound_channel) = 0
                av\sound_channel = playgsound(g_res\batdemon_idle_sounds(Rand(0, 1)), av\entity, 0.0, 1.0, 0.0, 0)
            EndIf
        EndIf
        avataractionwalk(av, cur_wp\x, cur_wp\y, cur_wp\z, 2, Null)
        If Rand(0, 1) <> 0
            avataractionshot(av, 0.0, 0.0, 0.0, 0, target_av, 1)
        EndIf
    EndIf
    Return
End Function

; === _fbatdemondodge @ 0x03b440 (1312 B) ===
Function batdemondodge(av.avatar*)
    Local action.avataraction*
    Local unused_obj.Object
    Local fire_bolt.firebolt*
    action = av\cur_action
    If action <> Null
        If ((action\action_type = 1) And (action\mode = 3)) <> 0
            Return 0
        EndIf
    EndIf
    unused_obj = Null
    For fire_bolt = Each firebolt
        If EntityDistance(fire_bolt\entity, av\entity) < 10.0
            TFormVector(0.0, 0.0, 10.0, fire_bolt\entity, 0)
            If LinePick(EntityX(fire_bolt\entity, 0), EntityY(fire_bolt\entity, 0), EntityZ(fire_bolt\entity, 0), TFormedX(), TFormedY(), TFormedZ(), 0.0) <> 0
                If PickedEntity() = av\entity
                    If Rand(0, 100) < 50
                        avatarcancelactions(av, 0, 0)
                        If Rand(0, 1) <> 0
                            TFormPoint(-5.5, Rnd(-0.5, 1.5), 0.0, av\entity, 0)
                        Else
                            TFormPoint(5.5, Rnd(-0.5, 1.5), 0.0, av\entity, 0)
                        EndIf
                        avataractionwalk(av, TFormedX(), TFormedY(), TFormedZ(), 3, Null)
                        avataractionshot(av, 0.0, 0.0, 0.0, 0, g_game\local_player\avatars(0), 1)
                    EndIf
                    Exit
                EndIf
            EndIf
        EndIf
    Next
    Return 0
End Function

; === _favatarvlad_create @ 0x03b960 (144 B) ===
Function avatarvlad_create(av.avatar*)
    av\entity = CopyEntity(getvladmesh(), 0)
    av\radius = 1.2
    av\state = 0
    av\ai_counter = 1
    av\health = 11999.0
    Return
End Function

; === _favatarvlad_loop @ 0x03b9f0 (3408 B) ===
Function avatarvlad_loop(av.avatar*, collision_pass)
    Local action.avataraction*
    Local action_type
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    Local keep_moving
    Local dist_delta#
    Local bat_chance
    Local i
    Local bat_pitch#
    Local bat_yaw#
    Local bat_roll#
    If av\state = 0
        av\waypoints = assemblypath(g_game\world, av\ai_gentity\user_data\monster_vlad\path_name)
        av\state = 1
    EndIf
    If collision_pass = 0
        If av\cur_action <> Null
            action = av\cur_action
            action_type = action\action_type
            Select action_type
                Case 1
                    dx = action\target_x - EntityX(av\entity, 1)
                    dy = action\target_y - EntityY(av\entity, 1)
                    dz = action\target_z - EntityZ(av\entity, 1)
                    dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
                    keep_moving = 1
                    If dist < 0.1
                        keep_moving = 0
                    EndIf
                    dist_delta = Abs((dist - action\last_dist))
                    If dist_delta < 0.0099999998
                        action\stuck_timer = action\stuck_timer + g_fdeltatime
                    EndIf
                    If action\stuck_timer > 0.2
                        keep_moving = 0
                    EndIf
                    action\last_dist = dist
                    If keep_moving = 0
                        avatarfinishaction(av, action, 1)
                    Else
                        If dist < 1.0
                            action\speed = dampvalue(action\speed, 3.0, g_fdeltatime)
                        EndIf
                        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
                        dx = (dx / dist) * action\speed
                        dy = (dy / dist) * action\speed
                        dz = (dz / dist) * action\speed
                        TranslateEntity(av\entity, dx * g_fdeltatime, dy * g_fdeltatime, dz * g_fdeltatime, 0)
                    EndIf
                Case 2
                    If avatarshotdefaultloop(av, action, 5, 26.0) <> 0
                        dx = (action\target_x - EntityX(av\entity, 0)) * 2.0
                        dy = (action\target_y - EntityY(av\entity, 0)) * 2.0
                        dz = (action\target_z - EntityZ(av\entity, 0)) * 2.0
                        bat_chance = 15
                        If action\target_avatar\avatar_class = 3
                            bat_chance = 20
                        EndIf
                        If Rand(0, 100) > bat_chance
                            TFormPoint(0.1, 0.145, 1.5, av\entity, 0)
                            shotfireball(TFormedX(), TFormedY(), TFormedZ(), dx, dy, dz)
                            If gchannelplaying(av\sound_channel) = 0
                                av\sound_channel = playgsound(g_res\vlad_fire_sounds(1), av\entity, 0.0, 1.0, 0.0, 0)
                            EndIf
                        Else
                            For i = 0 To Rand(4, 10)
                                bat_pitch = Rnd(-180.0, 0.0)
                                bat_yaw = Rnd(-180.0, 180.0)
                                bat_roll = Rnd(-180.0, 180.0)
                                shothomingbat(EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), bat_pitch, bat_yaw, bat_roll, action\target_avatar\entity)
                            Next
                            If gchannelplaying(av\sound_channel) = 0
                                av\sound_channel = playgsound(g_res\vlad_fire_sounds(0), av\entity, 0.0, 1.0, 0.0, 0)
                            EndIf
                        EndIf
                    EndIf
                Case 7
                    avatarpaindefaultloop(av, action, 4)
                Case 8
                    If action\timer = 0.0
                        avatarcancelactions(av, 0, 0)
                        avatarqueuedelete(av)
                    Else
                        action\timer = action\timer - g_fdeltatime
                        If action\timer < 0.0
                            action\timer = 0.0
                        EndIf
                        EntityAlpha(av\entity, action\timer / 8.0)
                    EndIf
            End Select
        Else
            If AnimSeq(av\entity) <> 1
                Animate(av\entity, 1, 24.0, 1, 0.2)
            EndIf
            If av\owner = Null
                avatarvlad_ai(av)
            EndIf
        EndIf
        vladdodge(av)
    EndIf
    Return
End Function

; === _favatarvlad_startaction @ 0x03c740 (1456 B) ===
Function avatarvlad_startaction(av.avatar*, action.avataraction*)
    Local action_type
    Local action_mode
    Local emitter.temitter*
    action_type = action\action_type
    Select action_type
        Case 1
            If AnimSeq(av\entity) <> 2
                Animate(av\entity, 1, 24.0, 2, 0.2)
            EndIf
            action_mode = action\mode
            Select action_mode
                Case 2
                    action\speed = 4.5
                Case 3
                    action\speed = 9.0
            End Select
        Case 2
            avatarshotdefaultstart(av, action, 5)
        Case 7
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\vlad_hurt_sounds(Rand(0, 2)), av\entity, 0.0, 1.0, 0.0, 0)
            avatarpaindefaultstart(av, action, 4)
            If action\mode = 3
                vladseektarget(av, g_game\local_player\avatars(1))
                emitter = createvladburnsmoke(av\entity)
                emitterplay(emitter, 1.0, 0)
                emitter = createvladburnfire(av\entity)
                emitterplay(emitter, 1.0, 0)
            ElseIf action\mode = 2
                vladseektarget(av, g_game\local_player\avatars(0))
            EndIf
        Case 8
            If AnimSeq(av\entity) <> 3
                Animate(av\entity, 1, 24.0, 3, 0.2)
            EndIf
            action\timer = 8.0
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(g_res\vlad_die_sound, av\entity, 0.0, 1.0, 0.0, 0)
            emitter = createvladburnsmoke(av\entity)
            emitterplay(emitter, 8.0, 0)
            emitter = createvladburnfire(av\entity)
            emitterplay(emitter, 8.0, 0)
        Default
            avatarfinishaction(av, action, 1)
    End Select
    Return
End Function

; === _favatarvlad_endaction @ 0x03ccf0 (64 B) ===
Function avatarvlad_endaction(av.avatar*, action.avataraction*)
    Local action_type
    action_type = action\action_type
    Return
End Function

; === _favatarvlad_ai @ 0x03cd30 (480 B) ===
Function avatarvlad_ai(av.avatar*)
    Local min_dist
    Local target_av.avatar*
    Local i
    Local player_av.avatar*
    Local dist
    min_dist = 10000
    target_av = Null
    For i = 0 To g_game\local_player\avatar_count - 1
        player_av = g_game\local_player\avatars(i)
        If player_av\is_dead = 0
            dist = Int(EntityDistance(player_av\entity, av\entity))
            If dist < min_dist
                target_av = player_av
                min_dist = dist
            EndIf
        EndIf
    Next
    If target_av <> Null
        vladseektarget(av, target_av)
    EndIf
    Return 0
End Function

; === _fvladseektarget @ 0x03cf10 (1664 B) ===
Function vladseektarget(av.avatar*, target_av.avatar*)
    Local cur_wp.waypoint*
    Local start_wp.waypoint*
    Local dx#
    Local dy#
    Local dz#
    cur_wp = getnearestwaypoint(av\waypoints, EntityX(target_av\entity, 1), EntityY(target_av\entity, 1), EntityZ(target_av\entity, 1))
    start_wp = cur_wp
    EntityPickMode(av\entity, 0, 1)
    Repeat
        dx = cur_wp\x - EntityX(av\entity, 1)
        dy = cur_wp\y - EntityY(av\entity, 1)
        dz = cur_wp\z - EntityZ(av\entity, 1)
        If LinePick(EntityX(av\entity, 1), EntityY(av\entity, 1), EntityZ(av\entity, 1), dx, dy, dz, av\radius) = 0
            Exit
        EndIf
        cur_wp = cur_wp\next_waypoint
        If cur_wp = Null
            cur_wp = av\waypoints
        EndIf
        If cur_wp = start_wp
            TFormPoint(0.0, 0.0, -5.0, av\entity, 0)
            avataractionwalk(av, TFormedX(), TFormedY(), TFormedZ(), 2, Null)
            cur_wp = Null
            Exit
        EndIf
    Forever
    EntityPickMode(av\entity, 1, 1)
    If cur_wp <> Null
        If Rand(0, 1) <> 0
            If gchannelplaying(av\sound_channel) = 0
                av\sound_channel = playgsound(g_res\vlad_idle_sounds(Rand(0, 1)), av\entity, 0.0, 1.0, 0.0, 0)
            EndIf
        EndIf
        avataractionwalk(av, cur_wp\x, cur_wp\y, cur_wp\z, 2, Null)
        If Rand(0, 1) <> 0
            avataractionshot(av, 0.0, 0.0, 0.0, 0, target_av, 1)
        EndIf
    EndIf
    Return 0
End Function

; === _fvladdodge @ 0x03d590 (1264 B) ===
Function vladdodge(av.avatar*)
    Local action.avataraction*
    Local unused_obj.Object
    Local fire_bolt.firebolt*
    action = av\cur_action
    If action <> Null
        If ((action\action_type = 1) And (action\mode = 3)) <> 0
            Return 0
        EndIf
    EndIf
    unused_obj = Null
    For fire_bolt = Each firebolt
        If EntityDistance(fire_bolt\entity, av\entity) < 10.0
            TFormVector(0.0, 0.0, 10.0, fire_bolt\entity, 0)
            If LinePick(EntityX(fire_bolt\entity, 0), EntityY(fire_bolt\entity, 0), EntityZ(fire_bolt\entity, 0), TFormedX(), TFormedY(), TFormedZ(), 0.0) <> 0
                If PickedEntity() = av\entity
                    avatarcancelactions(av, 0, 0)
                    If Rand(0, 1) <> 0
                        TFormPoint(-3.5, Rnd(-0.5, 1.5), 0.0, av\entity, 0)
                    Else
                        TFormPoint(3.5, Rnd(-0.5, 1.5), 0.0, av\entity, 0)
                    EndIf
                    avataractionwalk(av, TFormedX(), TFormedY(), TFormedZ(), 3, Null)
                    avataractionshot(av, 0.0, 0.0, 0.0, 0, g_game\local_player\avatars(0), 1)
                    Exit
                EndIf
            EndIf
        EndIf
    Next
    Return 0
End Function

; === _fcreatevladburnsmoke @ 0x03da80 (688 B) ===
Function createvladburnsmoke.temitter*(parent)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getsmokesprite()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.40000001, 0.40000001, 2.0, 2.2)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 255.0, 255.0, 255.0)
    particledeflifes(particle_def, 1.0, 1.5)
    particledefalphas(particle_def, 0.15000001, 0.0)
    particledefdamping(particle_def, 0.89999998)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 3.0)
    emittersetposoffset(emitter, 0.0, -0.5, 0.0, 0.2, 0.5, 0.2)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.40000001, 0.1, 0.40000001)
    emittersetglobalspeed(emitter, 0.0, 4.0, 0.0)
    emittersetautovelocity(emitter, 0)
    Return emitter
End Function

; === _fcreatevladburnfire @ 0x03dd30 (688 B) ===
Function createvladburnfire.temitter*(parent)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getfiresprite1()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.80000001, 1.0, 0.5, 0.60000002)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 0.0, 0.0, 0.0)
    particledeflifes(particle_def, 0.60000002, 0.69999999)
    particledefalphas(particle_def, 0.40000001, 0.1)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 10.0)
    emittersetposoffset(emitter, 0.0, -0.5, 0.0, 0.5, 0.0099999998, 0.5)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.5, 0.1, 0.5)
    emittersetglobalspeed(emitter, 0.0, 4.5, 0.0)
    emittersetautovelocity(emitter, 0)
    Return emitter
End Function

; === _fcreateavatar @ 0x03dfe0 (880 B) ===
Function createavatar.avatar*(avatar_list.avatar*, avatar_class, owner.player*)
    Local av.avatar*
    Local sel_class
    Local cur.avatar*
    av = New avatar
    av\avatar_class = avatar_class
    av\owner = owner
    av\health = 100.0
    av\pos_reset = 1
    sel_class = av\avatar_class
    Select sel_class
        Case 1
            avatarpetru_create(av)
        Case 2
            avatarecaterina_create(av)
        Case 3
            avatarteodor_create(av)
        Case 10
            avatarspitplant_create(av)
        Case 11
            avatarmagictree_create(av)
        Case 12
            avatarghost_create(av)
        Case 13
            avatarzombie_create(av)
        Case 14
            avatarbatdemon_create(av)
        Case 15
            avatarvlad_create(av)
    End Select
    ShowEntity(av\entity)
    cur = avatar_list
    If cur <> Null
        While cur\next_avatar <> Null
            cur = cur\next_avatar
        Wend
        cur\next_avatar = av
    EndIf
    Return av
End Function

; === _fpositionavatar @ 0x03e350 (192 B) ===
Function positionavatar(av.avatar*, x#, y#, z#)
    hideentityut(av\entity, 1)
    positionentityut(av\entity, x, y, z, 0, 1)
    showentityut(av\entity, 1)
    av\pos_reset = 1
    Return 0
End Function

; === _frotateavatar @ 0x03e410 (112 B) ===
Function rotateavatar(av.avatar*, pitch#, yaw#, roll#)
    rotateentityut(av\entity, pitch, yaw, roll, 0, 1)
    av\cam_yaw = yaw
    Return 0
End Function

; === _favatarapplyspeed @ 0x03e480 (288 B) ===
Function avatarapplyspeed(av.avatar*, vx#, vy#, vz#, lift_off)
    av\vel_x = av\vel_x + vx
    av\vel_y = av\vel_y + vy
    av\vel_z = av\vel_z + vz
    If lift_off <> 0
        If av\on_ground <> 0
            TranslateEntity(av\entity, 0.0, 0.1, 0.0, 0)
        EndIf
        av\on_ground = 0
    EndIf
    Return
End Function

; === _fdeleteavatar @ 0x03e5a0 (496 B) ===
Function deleteavatar.avatar*(avatar_list.avatar*, av.avatar*)
    Local cur.avatar*
    cur = avatar_list
    If cur <> Null
        avatarcancelactions(av, 0, 0)
        FreeEntity(av\entity)
        If av = cur
            avatar_list = av\next_avatar
            Delete av
        Else
            While cur\next_avatar <> Null
                If cur\next_avatar = av
                    cur\next_avatar = av\next_avatar
                    Delete av
                    Exit
                EndIf
                cur = cur\next_avatar
            Wend
        EndIf
    EndIf
    Return avatar_list
End Function

; === _favatarqueuedelete @ 0x03e790 (48 B) ===
Function avatarqueuedelete(av.avatar*)
    av\delete_queued = 1
    Return
End Function

; === _fclearavatars @ 0x03e7c0 (320 B) ===
Function clearavatars(avatar_list.avatar*)
    Local cur.avatar*
    Local next_av.avatar*
    cur = avatar_list
    While cur <> Null
        next_av = cur\next_avatar
        avatarcancelactions(cur, 0, 0)
        FreeEntity(cur\entity)
        cur = next_av
    Wend
    Return 0
End Function

; === _fgetavatarbyentity @ 0x03e900 (240 B) ===
Function getavatarbyentity.avatar*(avatar_list.avatar*, entity)
    Local cur.avatar*
    cur = avatar_list
    While cur <> Null
        If cur\entity = entity
            Return cur
        EndIf
        cur = cur\next_avatar
    Wend
    Return Null
End Function

; === _favataraddaction @ 0x03e9f0 (480 B) ===
Function avataraddaction(av.avatar*, action.avataraction*, append)
    Local cur.avataraction*
    If av\is_dead <> 0
        Return 0
    EndIf
    If append <> 0
        cur = av\cur_action
        If cur = Null
            av\cur_action = action
            avatarstartaction(av, action)
        Else
            While cur\next_action <> Null
                cur = cur\next_action
            Wend
            cur\next_action = action
        EndIf
    Else
        action\next_action = av\cur_action
        av\cur_action = action
        avatarstartaction(av, action)
    EndIf
    Return 0
End Function

; === _favatarremoveaction @ 0x03ebd0 (512 B) ===
Function avatarremoveaction(av.avatar*, action.avataraction*)
    Local cur.avataraction*
    cur = av\cur_action
    If cur <> Null
        If action = cur
            av\cur_action = action\next_action
            avatarendaction(av, action)
            Delete action
        Else
            While cur\next_action <> Null
                If cur\next_action = action
                    cur\next_action = action\next_action
                    avatarendaction(av, action)
                    Delete action
                    Exit
                EndIf
                cur = cur\next_action
            Wend
        EndIf
    EndIf
    Return 0
End Function

; === _favatarcancelactions @ 0x03edd0 (512 B) ===
Function avatarcancelactions(av.avatar*, action_type, skip_current)
    Local cur.avataraction*
    Local next_action.avataraction*
    If av\is_dead <> 0
        Return 0
    EndIf
    cur = av\cur_action
    If ((cur <> Null) And skip_current) <> 0
        cur = cur\next_action
    EndIf
    While cur <> Null
        next_action = cur\next_action
        If action_type <> 0
            If cur\action_type = action_type
                avatarendaction(av, cur)
                Delete cur
            EndIf
        Else
            avatarendaction(av, cur)
            Delete cur
        EndIf
        cur = next_action
    Wend
    Return 0
End Function

; === _favatarfinishaction @ 0x03efd0 (160 B) ===
Function avatarfinishaction(av.avatar*, action.avataraction*, start_next)
    avatarremoveaction(av, action)
    action = av\cur_action
    If ((action <> Null) And start_next) <> 0
        avatarstartaction(av, action)
    EndIf
    Return 0
End Function

; === _favatarstartaction @ 0x03f070 (560 B) ===
Function avatarstartaction(av.avatar*, action.avataraction*)
    Local avatar_class
    If av\is_dead <> 0
        avatarfinishaction(av, action, 1)
    EndIf
    avatar_class = av\avatar_class
    Select avatar_class
        Case 1
            avatarpetru_startaction(av, action)
        Case 2
            avatarecaterina_startaction(av, action)
        Case 3
            avatarteodor_startaction(av, action)
        Case 10
            avatarspitplant_startaction(av, action)
        Case 11
            avatarmagictree_startaction(av, action)
        Case 12
            avatarghost_startaction(av, action)
        Case 13
            avatarzombie_startaction(av, action)
        Case 14
            avatarbatdemon_startaction(av, action)
        Case 15
            avatarvlad_startaction(av, action)
    End Select
    Return
End Function

; === _favatarendaction @ 0x03f2a0 (496 B) ===
Function avatarendaction(av.avatar*, action.avataraction*)
    Local avatar_class
    avatar_class = av\avatar_class
    Select avatar_class
        Case 1
            avatarpetru_endaction(av, action)
        Case 2
            avatarecaterina_endaction(av, action)
        Case 3
            avatarteodor_endaction(av, action)
        Case 10
            avatarspitplant_endaction(av, action)
        Case 11
            avatarmagictree_endaction(av, action)
        Case 12
            avatarghost_endaction(av, action)
        Case 13
            avatarzombie_endaction(av, action)
        Case 14
            avatarbatdemon_endaction(av, action)
        Case 15
            avatarvlad_endaction(av, action)
    End Select
    Return 0
End Function

; === _favatarloop @ 0x03f490 (1824 B) ===
Function avatarloop(av.avatar*, post_update)
    Local dx#
    Local dy#
    Local dz#
    Local avatar_class
    If post_update = 0
        EntityParent(av\entity, 0, 1)
        If av\pos_reset = 0
            dx = EntityX(av\entity, 1) - av\prev_x
            dy = EntityY(av\entity, 1) - av\prev_y
            dz = EntityZ(av\entity, 1) - av\prev_z
            av\frame_vel_x = dx / g_fdeltatime
            av\frame_vel_y = dy / g_fdeltatime
            av\frame_vel_z = dz / g_fdeltatime
        EndIf
        ResetEntity(av\entity)
        If av\on_ground = 0
            gchannelvolume(av\footstep_channel, 0.0)
        EndIf
        If av\cur_action = Null
            av\fatigue = av\fatigue - (g_fdeltatime * 10.0)
            If av\fatigue < 0.0
                av\fatigue = 0.0
            EndIf
        Else
            av\fatigue = (av\cur_action\fatigue_rate * g_fdeltatime) + av\fatigue
            If av\fatigue > 100.0
                av\fatigue = 100.0
            EndIf
        EndIf
    EndIf
    ScaleEntity(av\entity, 1.0, 1.0, 1.0, 0)
    RotateEntity(av\entity, 0.0, EntityYaw(av\entity, 0), 0.0, 0)
    avatar_class = av\avatar_class
    Select avatar_class
        Case 1
            avatarpetru_loop(av, post_update)
        Case 2
            avatarecaterina_loop(av, post_update)
        Case 3
            avatarteodor_loop(av, post_update)
        Case 10
            avatarspitplant_loop(av, post_update)
        Case 11
            avatarmagictree_loop(av, post_update)
        Case 12
            avatarghost_loop(av, post_update)
        Case 13
            avatarzombie_loop(av, post_update)
        Case 14
            avatarbatdemon_loop(av, post_update)
        Case 15
            avatarvlad_loop(av, post_update)
    End Select
    If isentuntween(av\entity) = 0
        av\prev_x = EntityX(av\entity, 1)
        av\prev_y = EntityY(av\entity, 1)
        av\prev_z = EntityZ(av\entity, 1)
        av\pos_reset = 0
    EndIf
    If av\delete_queued <> 0
        g_game\avatar_list = deleteavatar(g_game\avatar_list, av)
    EndIf
    Return 0
End Function

; === _favatarrestore @ 0x03fbb0 (224 B) ===
Function avatarrestore(av.avatar*)
    EntityParent(av\entity, 0, 1)
    ScaleEntity(av\entity, 1.0, 1.0, 1.0, 0)
    RotateEntity(av\entity, 0.0, EntityYaw(av\entity, 0), 0.0, 0)
    Return 0
End Function

; === _favatardefaultcollisions @ 0x03fc90 (2224 B) ===
Function avatardefaultcollisions(av.avatar*)
    Local was_parented
    Local col_count
    Local avg_nx#
    Local avg_ny#
    Local avg_nz#
    Local normal_count#
    Local i
    Local nx#
    Local ny#
    Local nz#
    Local col_ent
    Local gent.gentity*
    Local impact_speed#
    Local vel_dot#
    Local proj_x#
    Local proj_y#
    Local proj_z#
    Local bounce#
    was_parented = av\is_parented
    av\is_parented = 0
    av\on_ground = 0
    col_count = CountCollisions(av\entity)
    avg_nx = 0.0
    avg_ny = 0.0
    avg_nz = 0.0
    normal_count = 0.0
    For i = 1 To col_count
        avg_nx = CollisionNX(av\entity, i) + avg_nx
        avg_ny = CollisionNY(av\entity, i) + avg_ny
        avg_nz = CollisionNZ(av\entity, i) + avg_nz
        normal_count = normal_count + 1.0
    Next
    If col_count > 0
        avg_nx = avg_nx / normal_count
        avg_ny = avg_ny / normal_count
        avg_nz = avg_nz / normal_count
    EndIf
    For i = 1 To col_count
        nx = CollisionNX(av\entity, i)
        ny = CollisionNY(av\entity, i)
        nz = CollisionNZ(av\entity, i)
        col_ent = CollisionEntity(av\entity, i)
        If ((av\owner = Null) And ((EntityName(col_ent) = "shieldenergy") Or (EntityName(col_ent) = "shieldcol"))) <> 0
            avataractionblocked(av, g_game\local_player\avatars(2))
        EndIf
        gent = findgentitybyent(g_game\world, col_ent)
        If gent <> Null
            If ny > 0.1
                EntityParent(av\entity, col_ent, 1)
                av\is_parented = 1
            EndIf
            If ny > 0.69999999
                impact_speed = Abs(av\vel_y)
                avataractionland(av, impact_speed)
                If impact_speed > 8.0
                    impact_speed = impact_speed - 8.0
                    avatarhurt(av, (impact_speed * 15.0), 0)
                EndIf
                av\on_ground = 1
                av\vel_y = 0.0
                av\vel_x = 0.0
                av\vel_z = 0.0
            Else
                vel_dot = ((nx * av\vel_x) + (ny * av\vel_y)) + (nz * av\vel_z)
                proj_x = nx * vel_dot
                proj_y = ny * vel_dot
                proj_z = nz * vel_dot
                bounce = 1.1
                av\vel_x = av\vel_x - (proj_x * bounce)
                av\vel_y = av\vel_y - (proj_y * bounce)
                av\vel_z = av\vel_z - (proj_z * bounce)
            EndIf
        EndIf
    Next
    If ((av\is_parented = 0) And (was_parented <> av\is_parented)) <> 0
        av\vel_x = av\vel_x + av\frame_vel_x
        av\vel_y = av\vel_y + av\frame_vel_y
        av\vel_z = av\vel_z + av\frame_vel_z
    EndIf
    Return
End Function

; === _favatarapplygravity @ 0x040540 (640 B) ===
Function avatarapplygravity(av.avatar*, fall_anim, gravity#)
    Local down_vel#
    Local action.avataraction*
    down_vel = -1.5
    action = av\cur_action
    If action <> Null
        If ((action\action_type = 1) And (action\mode = 3)) <> 0
            down_vel = -3.0
        EndIf
    EndIf
    TranslateEntity(av\entity, 0.0, (down_vel * g_fdeltatime) + (av\vel_y * g_fdeltatime), 0.0, 0)
    av\vel_y = av\vel_y - (gravity * g_fdeltatime)
    If av\on_ground = 0
        TranslateEntity(av\entity, av\vel_x * g_fdeltatime, 0.0, av\vel_z * g_fdeltatime, 0)
    EndIf
    If av\vel_y < -1.5
        avataractionfall(av, 1)
    EndIf
    Return 0
End Function

; === _favatarhurt @ 0x0407c0 (352 B) ===
Function avatarhurt(av.avatar*, damage#, damage_type)
    If av\is_dead = 0
        If av\invulnerable <> 0
            Return 0
        EndIf
        If av\owner <> Null
            fullhudflash(255.0, 0.0, 0.0)
        EndIf
        av\health = av\health - damage
        If av\health <= 0.0
            av\health = 0.0
            avataractiondeath(av)
            Return 0
        EndIf
        avataractionpain(av, damage, damage_type)
    EndIf
    Return 0
End Function

; === _favatarheal @ 0x040920 (144 B) ===
Function avatarheal(av.avatar*, amount#)
    av\health = av\health + amount
    If av\health > 100.0
        av\health = 100.0
    EndIf
    Return 0
End Function

; === _favatargetitem @ 0x0409b0 (448 B) ===
Function avatargetitem(av.avatar*, item_id)
    Local sel_item
    Local slot
    If ((av\owner = Null) Or (item_id = 0)) <> 0
        Return 0
    EndIf
    sel_item = item_id
    Select sel_item
        Case 1
            If av\avatar_class = 3
                avatarteodorgetshield(av)
                Return 1
            EndIf
        Case 2
            If av\avatar_class = 1
                avatarpetrugetcrossbow(av)
                Return 1
            EndIf
        Default
            For slot = 0 To 2
                If av\items(slot) = 0
                    av\items(slot) = item_id
                    av\item_count = av\item_count + 1
                    Return 1
                EndIf
            Next
    End Select
    Return 0
End Function

; === _favatardropitem @ 0x040b70 (192 B) ===
Function avatardropitem(av.avatar*, item_id)
    Local slot
    While slot <= 2
        If av\items(slot) = item_id
            av\items(slot) = 0
            av\item_count = av\item_count - 1
            Return 1
        EndIf
        slot = slot + 1
    Wend
    Return 0
End Function

; === _favataractionwalk @ 0x040c30 (512 B) ===
Function avataractionwalk.avataraction*(av.avatar*, x#, y#, z#, walk_mode, target_gent.gentity*)
    Local action.avataraction*
    Local ref_ent
    avatarcancelactions(av, 1, 0)
    avatarcancelactions(av, 2, 1)
    action = New avataraction
    action\action_type = 1
    action\mode = walk_mode
    action\target_gentity = target_gent
    ref_ent = 0
    If target_gent <> Null
        ref_ent = target_gent\entity
    EndIf
    TFormPoint(x, y, z, 0, ref_ent)
    action\target_x = TFormedX()
    action\target_y = TFormedY()
    action\target_z = TFormedZ()
    avataraddaction(av, action, 1)
    Return action
End Function

; === _favatarwalkdefaultloop @ 0x040e30 (1792 B) ===
Function avatarwalkdefaultloop(av.avatar*, action.avataraction*, sneak_speed#, walk_speed#, run_speed#, stop_dist#)
    Local ref_ent
    Local target_x#
    Local target_y#
    Local target_z#
    Local dx#
    Local dy#
    Local dz#
    Local moving
    Local dist#
    Local fwd_dot#
    Local dist_delta#
    Local walk_mode
    If action\target_avatar <> Null
        action\target_x = EntityX(action\target_avatar\entity, 1)
        action\target_y = EntityY(action\target_avatar\entity, 1)
        action\target_z = EntityZ(action\target_avatar\entity, 1)
    EndIf
    ref_ent = 0
    If action\target_gentity <> Null
        ref_ent = action\target_gentity\entity
    EndIf
    TFormPoint(action\target_x, action\target_y, action\target_z, ref_ent, 0)
    target_x = TFormedX()
    target_y = TFormedY()
    target_z = TFormedZ()
    action\timer = action\timer + g_fdeltatime
    dx = target_x - EntityX(av\entity, 1)
    dy = 0.0
    dz = target_z - EntityZ(av\entity, 1)
    moving = 1
    dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
    If dist > stop_dist
        dx = dx / dist
        dy = dy / dist
        dz = dz / dist
        TFormVector(0.0, 0.0, 1.0, av\entity, 0)
        fwd_dot = ((TFormedX() * dx) + (TFormedY() * dy)) + (TFormedZ() * dz)
        If ((fwd_dot < 0.0) And (dist < 0.40000001)) <> 0
            moving = 0
        EndIf
        dist_delta = Abs((dist - action\last_dist))
        If dist_delta < 0.0099999998
            action\stuck_timer = action\stuck_timer + g_fdeltatime
        EndIf
        If action\stuck_timer > 0.5
            moving = 0
        EndIf
        action\last_dist = dist
    Else
        moving = 0
    EndIf
    If moving = 0
        avatarfinishaction(av, action, 1)
    Else
        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
        walk_mode = action\mode
        Select walk_mode
            Case 1
                action\speed = sneak_speed
            Case 2
                action\speed = walk_speed
            Case 3
                action\speed = run_speed
        End Select
        MoveEntity(av\entity, 0.0, 0.0, action\speed * g_fdeltatime)
    EndIf
    Return
End Function

; === _favatarwalkdefaultstart @ 0x041530 (656 B) ===
Function avatarwalkdefaultstart(av.avatar*, action.avataraction*, sneak_anim, walk_anim, run_anim)
    Local walk_mode
    If av\on_ground = 0
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    walk_mode = action\mode
    Select walk_mode
        Case 1
            If AnimSeq(av\entity) <> sneak_anim
                Animate(av\entity, 1, 24.0, sneak_anim, 0.2)
            EndIf
            action\fatigue_rate = -4.0
        Case 2
            If AnimSeq(av\entity) <> walk_anim
                Animate(av\entity, 1, 24.0, walk_anim, 0.2)
            EndIf
            action\fatigue_rate = -2.0
        Case 3
            If AnimSeq(av\entity) <> run_anim
                If av\avatar_class = 3
                    Animate(av\entity, 1, 19.200001, run_anim, 0.2)
                Else
                    Animate(av\entity, 1, 24.0, run_anim, 0.2)
                EndIf
            EndIf
            action\fatigue_rate = 4.0
    End Select
    Return 0
End Function

; === _favataractionshot @ 0x0417c0 (416 B) ===
Function avataractionshot.avataraction*(av.avatar*, x#, y#, z#, mode, target_av.avatar*, keep_actions)
    Local action.avataraction*
    Local fatigue_rate
    If keep_actions = 0
        avatarcancelactions(av, 1, 0)
        avatarcancelactions(av, 2, 1)
    EndIf
    action = New avataraction
    action\action_type = 2
    action\mode = mode
    action\target_x = x
    action\target_y = y
    action\target_z = z
    action\target_avatar = target_av
    action\fatigue_rate = Float(fatigue_rate)
    avataraddaction(av, action, 1)
    Return action
End Function

; === _favatarshotdefaultstart @ 0x041960 (96 B) ===
Function avatarshotdefaultstart(av.avatar*, action.avataraction*, anim_seq)
    Animate(av\entity, 3, 24.0, anim_seq, 0.2)
    Return 0
End Function

; === _favatarshotdefaultloop @ 0x0419c0 (832 B) ===
Function avatarshotdefaultloop(av.avatar*, action.avataraction*, anim_seq, fire_time#)
    Local dx#
    Local dy#
    Local dz#
    If ((AnimTime(av\entity) > fire_time) And (action\phase = 0)) <> 0
        action\phase = 1
        Return 1
    EndIf
    If ((AnimSeq(av\entity) <> anim_seq) Or (Animating(av\entity) = 0)) <> 0
        avatarfinishaction(av, action, 1)
    Else
        If action\target_avatar <> Null
            action\target_x = EntityX(action\target_avatar\entity, 1)
            action\target_y = EntityY(action\target_avatar\entity, 1)
            action\target_z = EntityZ(action\target_avatar\entity, 1)
        EndIf
        dx = action\target_x - EntityX(av\entity, 0)
        dy = 0.0
        dz = action\target_z - EntityZ(av\entity, 0)
        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
    EndIf
    Return 0
End Function

; === _favataractionuse @ 0x041d00 (240 B) ===
Function avataractionuse.avataraction*(av.avatar*, target_gent.gentity*)
    Local action.avataraction*
    action = New avataraction
    action\action_type = 3
    action\target_gentity = target_gent
    avataraddaction(av, action, 1)
    Return action
End Function

; === _favatarusedefaultstart @ 0x041df0 (192 B) ===
Function avatarusedefaultstart(av.avatar*, action.avataraction*)
    If EntityDistance(av\entity, action\target_gentity\entity) < 1.5
        activategentity(action\target_gentity)
    EndIf
    avatarfinishaction(av, action, 1)
    Return
End Function

; === _favataractionjump @ 0x041eb0 (480 B) ===
Function avataractionjump.avataraction*(av.avatar*, x#, y#, z#)
    Local walk_mode
    Local action.avataraction*
    If av\cur_action <> Null
        If av\cur_action\action_type = 1
            walk_mode = av\cur_action\mode
        EndIf
    EndIf
    avatarcancelactions(av, 1, 0)
    avatarcancelactions(av, 4, 1)
    action = New avataraction
    action\action_type = 4
    action\target_x = x
    action\target_y = y
    action\target_z = z
    action\mode = walk_mode
    avataraddaction(av, action, 1)
    avataractionfall(av, 0)
    Return action
End Function

; === _favatarjumpdefaultstart @ 0x042090 (224 B) ===
Function avatarjumpdefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If av\on_ground = 0
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    If AnimSeq(av\entity) <> anim_seq
        Animate(av\entity, 3, 24.0, anim_seq, 0.1)
    EndIf
    Return 1
End Function

; === _favatarjumpdefaultloop @ 0x042170 (1216 B) ===
Function avatarjumpdefaultloop(av.avatar*, action.avataraction*, anim_seq, jump_time#)
    Local dx#
    Local dy#
    Local dz#
    Local dist#
    Local walk_mode
    dx = action\target_x - EntityX(av\entity, 1)
    dy = 0.0
    dz = action\target_z - EntityZ(av\entity, 1)
    dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
    walk_mode = action\mode
    Select walk_mode
        Case 1
            If dist > 1.2
                dist = 1.2
            EndIf
        Case 2
            If dist > 2.2
                dist = 2.2
            EndIf
        Case 3
            If dist > 4.3000002
                dist = 4.3000002
            EndIf
        Default
            If dist > 0.0
                dist = 0.0
            EndIf
    End Select
    If ((AnimTime(av\entity) > jump_time) And (action\phase = 0)) <> 0
        TFormVector(0.0, 0.0, dist, av\entity, 0)
        av\vel_x = av\vel_x + TFormedX()
        av\vel_z = av\vel_z + TFormedZ()
        av\vel_y = av\vel_y + 6.0
        action\phase = 1
        Return 1
    EndIf
    If dist > 0.0
        AlignToVector(av\entity, dx, dy, dz, 3, 6.0 * g_fdeltatime)
    EndIf
    If ((AnimSeq(av\entity) <> anim_seq) Or (Animating(av\entity) = 0)) <> 0
        avatarfinishaction(av, action, 1)
    EndIf
    Return 0
End Function

; === _favataractionfall @ 0x042630 (528 B) ===
Function avataractionfall.avataraction*(av.avatar*, immediate)
    Local action.avataraction*
    If av\cur_action <> Null
        action = av\cur_action
        If action\action_type = 5
            Return Null
        EndIf
        If action\action_type = 1
            TFormVector(0.0, 0.0, action\speed, av\entity, 0)
            av\vel_x = av\vel_x + TFormedX()
            av\vel_z = av\vel_z + TFormedZ()
        EndIf
    EndIf
    action = New avataraction
    action\action_type = 5
    avataraddaction(av, action, (immediate = 0))
    Return action
End Function

; === _favatarfalldefaultstart @ 0x042840 (128 B) ===
Function avatarfalldefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If AnimSeq(av\entity) <> anim_seq
        Animate(av\entity, 1, 24.0, anim_seq, 0.2)
    EndIf
    Return
End Function

; === _favatarfalldefaultloop @ 0x0428c0 (32 B) ===
Function avatarfalldefaultloop()
    Return
End Function

; === _favataractionland @ 0x0428e0 (352 B) ===
Function avataractionland.avataraction*(av.avatar*, impact_speed#)
    Local action.avataraction*
    If av\cur_action <> Null
        If av\cur_action\action_type = 5
            avatarfinishaction(av, av\cur_action, 0)
            action = New avataraction
            action\action_type = 6
            action\target_y = impact_speed
            avataraddaction(av, action, 0)
            Return action
        EndIf
    EndIf
    Return Null
End Function

; === _favatarlanddefaultstart @ 0x042a40 (128 B) ===
Function avatarlanddefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If AnimSeq(av\entity) <> anim_seq
        Animate(av\entity, 3, 24.0, anim_seq, 0.16000001)
    EndIf
    Return 0
End Function

; === _favatarlanddefaultloop @ 0x042ac0 (192 B) ===
Function avatarlanddefaultloop(av.avatar*, action.avataraction*, anim_seq)
    If ((AnimSeq(av\entity) <> anim_seq) Or (Animating(av\entity) = 0)) <> 0
        avatarfinishaction(av, action, 1)
    EndIf
    Return
End Function

; === _favataractionpain @ 0x042b80 (352 B) ===
Function avataractionpain.avataraction*(av.avatar*, damage#, damage_type)
    Local action.avataraction*
    If av\cur_action <> Null
        If av\cur_action\action_type = 7
            Return Null
        EndIf
    EndIf
    avatarcancelactions(av, 0, 0)
    action = New avataraction
    action\mode = damage_type
    action\action_type = 7
    avataraddaction(av, action, 0)
    Return action
End Function

; === _favatarpaindefaultstart @ 0x042ce0 (160 B) ===
Function avatarpaindefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If action\mode <> 1
        If AnimSeq(av\entity) <> anim_seq
            Animate(av\entity, 3, 21.599998, anim_seq, 0.16000001)
        EndIf
    EndIf
    Return 0
End Function

; === _favatarpaindefaultloop @ 0x042d80 (256 B) ===
Function avatarpaindefaultloop(av.avatar*, action.avataraction*, anim_seq)
    If action\mode <> 1
        If ((AnimSeq(av\entity) <> anim_seq) Or (Animating(av\entity) = 0)) <> 0
            avatarfinishaction(av, action, 1)
        EndIf
    Else
        avatarfinishaction(av, action, 1)
    EndIf
    Return
End Function

; === _favataractiondeath @ 0x042e80 (256 B) ===
Function avataractiondeath.avataraction*(av.avatar*)
    Local action.avataraction*
    avatarcancelactions(av, 0, 0)
    action = New avataraction
    action\action_type = 8
    avataraddaction(av, action, 1)
    av\is_dead = 1
    Return action
End Function

; === _favatardeathdefaultstart @ 0x042f80 (160 B) ===
Function avatardeathdefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If AnimSeq(av\entity) <> anim_seq
        Animate(av\entity, 3, 24.0, anim_seq, 0.2)
    EndIf
    action\timer = 1.0
    Return
End Function

; === _favatardeathdefaultloop @ 0x043020 (1264 B) ===
Function avatardeathdefaultloop(av.avatar*, action.avataraction*)
    Local spawn.gentity*
    If Animating(av\entity) = 0
        If action\timer <> 0.0
            action\timer = action\timer - (g_fdeltatime * 0.5)
            If action\timer < 0.0
                action\timer = 0.0
                spawn = findplayerspawn(g_game\world, av\avatar_class, av\spawn_level)
                If spawn <> Null
                    EntityParent(av\entity, 0, 1)
                    positionavatar(av, EntityX(spawn\entity, 1), EntityY(spawn\entity, 1), EntityZ(spawn\entity, 1))
                    rotateavatar(av, EntityPitch(spawn\entity, 0), EntityYaw(spawn\entity, 0), EntityRoll(spawn\entity, 0))
                    spawneffect(EntityX(spawn\entity, 1), EntityY(spawn\entity, 1), EntityZ(spawn\entity, 1))
                    entityalphaut(av\entity, 1.0, 1)
                    av\is_dead = 0
                    av\health = 100.0
                    av\mana = 0.0
                    av\fatigue = 0.0
                    av\vel_x = 0.0
                    av\vel_y = 0.0
                    av\vel_z = 0.0
                    If (av\selected And (g_numselavatars > 1)) <> 0
                        av\selected = 0
                        g_numselavatars = g_numselavatars - 1
                    EndIf
                    avatarfinishaction(av, action, 1)
                EndIf
            EndIf
        EndIf
    EndIf
    Return
End Function

; === _favataractionblocked @ 0x043510 (336 B) ===
Function avataractionblocked.avataraction*(av.avatar*, blocker.avatar*)
    Local action.avataraction*
    avatarcancelactions(av, 0, 0)
    action = New avataraction
    action\action_type = 11
    action\last_dist = EntityDistance(av\entity, blocker\entity)
    action\target_avatar = blocker
    avataraddaction(av, action, 0)
    Return action
End Function

; === _favatarblockeddefaultstart @ 0x043660 (128 B) ===
Function avatarblockeddefaultstart(av.avatar*, action.avataraction*, anim_seq)
    If AnimSeq(av\entity) <> anim_seq
        Animate(av\entity, 1, 24.0, anim_seq, 0.2)
    EndIf
    Return
End Function

; === _favatarblockeddefaultloop @ 0x0436e0 (288 B) ===
Function avatarblockeddefaultloop(av.avatar*, action.avataraction*)
    If Abs((action\last_dist - EntityDistance(av\entity, action\target_avatar\entity))) > 0.1
        avatarfinishaction(av, action, 1)
        Return 0
    EndIf
    If action\target_avatar\is_dead <> 0
        avatarfinishaction(av, action, 1)
    EndIf
    Return 0
End Function

; === _favatarfstepssounds @ 0x043800 (464 B) ===
Function avatarfstepssounds(av.avatar*, action.avataraction*, sneak_pitch#, walk_pitch#, run_pitch#)
    Local walk_mode
    If gchannelplaying(av\footstep_channel) = 0
        av\footstep_channel = playgsound(g_res\walk_run_sound, av\entity, 0.0, 0.0, 0.0, 11025)
    EndIf
    walk_mode = action\mode
    Select walk_mode
        Case 1
            gchannelrelpitch(av\footstep_channel, sneak_pitch)
            gchannelvolume(av\footstep_channel, 0.60000002)
        Case 2
            gchannelrelpitch(av\footstep_channel, walk_pitch)
            gchannelvolume(av\footstep_channel, 0.80000001)
        Case 3
            gchannelrelpitch(av\footstep_channel, run_pitch)
            gchannelvolume(av\footstep_channel, 1.0)
    End Select
    Return
End Function

; === _favatarbreathsounds @ 0x0439d0 (400 B) ===
Function avatarbreathsounds(av.avatar*, breath_snd, base_pitch#, pitch_range#)
    Local intensity#
    If ((av\is_dead = 0) And (av\fatigue > 40.0)) <> 0
        If gchannelplaying(av\sound_channel) = 0
            av\sound_channel = playgsound(breath_snd, av\entity, 0.0, 1.0, 0.0, 22050)
            intensity = (av\fatigue - 40.0) / 40.0
            gchannelrelpitch(av\sound_channel, ((intensity * pitch_range) + base_pitch))
            gchannelvolume(av\sound_channel, intensity)
        EndIf
    EndIf
    Return 0
End Function

; === _favatarlandsounds @ 0x043b60 (608 B) ===
Function avatarlandsounds(av.avatar*, action.avataraction*, light_snd, medium_snd, heavy_snd)
    Local sound_idx
    Local sel_idx
    sound_idx = -1
    If action\target_y > 3.0
        sound_idx = 0
    EndIf
    If action\target_y > 4.0
        sound_idx = 1
    EndIf
    If action\target_y > 7.0
        sound_idx = 2
    EndIf
    sel_idx = sound_idx
    Select sel_idx
        Case 0
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(light_snd, av\entity, 0.0, 1.0, 0.0, 0)
        Case 1
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(medium_snd, av\entity, 0.0, 1.0, 0.0, 0)
        Case 2
            stopgchannel(av\sound_channel)
            av\sound_channel = playgsound(heavy_snd, av\entity, 0.0, 1.0, 0.0, 0)
    End Select
    Return
End Function
