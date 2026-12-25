; Auto-lifted from vog.exe RT_RCDATA/1111 — module 15_player_proj (functions 494..527)

; === _fcreateplayer @ 0x043dc0 (496 B) ===
Function createplayer.player*(player_list.player*, name$, id)
    Local new_player.player*
    Local cur_player.player*
    new_player = New player
    new_player\name = name
    If id = 0
        id = makeguid8()
    EndIf
    new_player\id = id
    cur_player = player_list
    If cur_player <> Null
        While cur_player\next_player <> Null
            cur_player = cur_player\next_player
        Wend
        cur_player\next_player = new_player
    EndIf
    Return new_player
End Function

; === _fdeleteplayer @ 0x043fb0 (448 B) ===
Function deleteplayer.player*(player_list.player*, target_player.player*)
    Local cur_player.player*
    cur_player = player_list
    If cur_player <> Null
        If target_player = cur_player
            player_list = target_player\next_player
            Delete target_player
        Else
            While cur_player\next_player <> Null
                If cur_player\next_player = target_player
                    cur_player\next_player = target_player\next_player
                    Delete target_player
                    Exit
                EndIf
                cur_player = cur_player\next_player
            Wend
        EndIf
    EndIf
    Return player_list
End Function

; === _fgetuniqueplayername @ 0x044170 (1152 B) ===
Function getuniqueplayername$(player_list.player*, name$)
    Local existing_player.player*
    Local suffix$
    Local zero_pos
    Local suffix_num
    Local suffix_str$
    existing_player = getplayerbyname(player_list, Lower(name))
    While existing_player <> Null
        suffix = "001"
        zero_pos = Instr(name, "0", 1)
        If zero_pos <> 0
            suffix_num = Int(Mid(name, zero_pos, -1))
            suffix_num = suffix_num + 1
            suffix_str = Str(suffix_num)
            name = Mid(name, 1, (zero_pos - 1))
            suffix = String("0", (3 - Len(suffix_str))) + suffix_str
        EndIf
        name = name + suffix
        existing_player = getplayerbyname(player_list, Lower(name))
    Wend
    Return name
End Function

; === _fgetplayeravatarbyclass @ 0x0445f0 (176 B) ===
Function getplayeravatarbyclass.avatar*(plr.player*, avatar_class)
    Local i
    While i <= (plr\avatar_count - 1)
        If plr\avatars(i)\avatar_class = avatar_class
            Return plr\avatars(i)
        EndIf
        i = i + 1
    Wend
    Return Null
End Function

; === _fgetplayerbyname @ 0x0446a0 (336 B) ===
Function getplayerbyname.player*(player_list.player*, name$)
    Local cur_player.player*
    cur_player = player_list
    While cur_player <> Null
        If cur_player\name = name
            Return cur_player
        EndIf
        cur_player = cur_player\next_player
    Wend
    Return Null
End Function

; === _fgetplayerbyid @ 0x0447f0 (240 B) ===
Function getplayerbyid.player*(player_list.player*, id)
    Local cur_player.player*
    cur_player = player_list
    While cur_player <> Null
        If cur_player\id = id
            Return cur_player
        EndIf
        cur_player = cur_player\next_player
    Wend
    Return Null
End Function

; === _fcreatemanabolt @ 0x0448e0 (416 B) ===
Function createmanabolt.manabolt*(supercharged)
    Local bolt.manabolt*
    bolt = New manabolt
    bolt\entity = CopyEntity(g_res\manabolt_mesh, 0)
    bolt\trail_emitter = createmanaboltemitter(bolt\entity)
    emitterplay(bolt\trail_emitter, 9999999.0, 0)
    bolt\supercharged = supercharged
    If bolt\supercharged <> 0
        ScaleEntity(bolt\entity, 2.5, 2.5, 2.5, 0)
    EndIf
    Return bolt
End Function

; === _fshotmanabolt @ 0x044a80 (240 B) ===
Function shotmanabolt(bolt.manabolt*, x#, y#, z#, dir_x#, dir_y#, dir_z#)
    HideEntity(bolt\entity)
    PositionEntity(bolt\entity, x, y, z, 0)
    AlignToVector(bolt\entity, dir_x, dir_y, dir_z, 3, 1.0)
    ShowEntity(bolt\entity)
    bolt\launched = 1
    bolt\life = 2.0
    Return 0
End Function

; === _fdestroymanabolt @ 0x044b70 (192 B) ===
Function destroymanabolt(bolt.manabolt*)
    If bolt\seek_emitter <> Null
        emittersetseek(bolt\seek_emitter, 0, 0.0)
    EndIf
    emitterstop(bolt\trail_emitter)
    FreeEntity(bolt\entity)
    Delete bolt
    Return 0
End Function

; === _fupdatemanabolts @ 0x044c30 (1744 B) ===
Function updatemanabolts(check_collisions)
    Local bolt.manabolt*
    Local hit_emitter.temitter*
    Local hit_entity.gentity*
    Local hit_avatar.avatar*
    For bolt = Each manabolt
        If bolt\launched <> 0
            If check_collisions <> 0
                If CountCollisions(bolt\entity) > 0
                    hit_emitter = Null
                    hit_entity = findgentitybyent(g_game\world, CollisionEntity(bolt\entity, 1))
                    If hit_entity <> Null
                        If bolt\supercharged <> 0
                            entityhurt(hit_entity, 100.0, 2)
                        Else
                            entityhurt(hit_entity, 20.0, 1)
                        EndIf
                    Else
                        hit_avatar = getavatarbyentity(g_game\avatar_list, CollisionEntity(bolt\entity, 1))
                        If hit_avatar <> Null
                            If hit_avatar\owner <> Null
                                playgsound(g_res\ecaterina_charge_life_sound, bolt\entity, 0.0, 1.0, 0.0, 0)
                                avatarheal(hit_avatar, 40.0)
                                hit_emitter = createmanabolthealemitter()
                            Else
                                avatarhurt(hit_avatar, 20.0, 0)
                            EndIf
                        EndIf
                    EndIf
                    If hit_emitter = Null
                        hit_emitter = createmanabolthitemitter()
                        playgsound(g_res\ecaterina_hit_sound, bolt\entity, 0.0, 1.0, 0.0, 0)
                    EndIf
                    emitterplay(hit_emitter, 0.30000001, 0)
                    PositionEntity(hit_emitter\parent, EntityX(bolt\entity, 0), EntityY(bolt\entity, 0), EntityZ(bolt\entity, 0), 0)
                    bolt\life = 0.0
                EndIf
            Else
                bolt\life = bolt\life - g_fdeltatime
                If bolt\life < 0.0
                    bolt\life = 0.0
                EndIf
                If bolt\life > 0.0
                    MoveEntity(bolt\entity, 0.0, 0.0, 15.0 * g_fdeltatime)
                    If bolt\life < 1.0
                        EntityAlpha(bolt\entity, bolt\life)
                    EndIf
                Else
                    destroymanabolt(bolt)
                EndIf
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearmanabolts @ 0x045300 (304 B) ===
Function clearmanabolts()
    Local bolt.manabolt*
    For bolt = Each manabolt
        If bolt\seek_emitter <> Null
            emittersetseek(bolt\seek_emitter, 0, 0.0)
        EndIf
        freeemitter(bolt\trail_emitter)
        FreeEntity(bolt\entity)
        Delete bolt
    Next
    Return
End Function

; === _fcreatemanaboltemitter @ 0x045430 (688 B) ===
Function createmanaboltemitter.temitter*(parent_entity)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 1.3, 1.8, 0.30000001, 0.5)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 255.0)
    particledeflifes(particle_def, 0.5, 0.89999998)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 10.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.1, 0.1, 0.1)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.30000001, 0.1, 0.30000001)
    emittersetglobalspeed(emitter, 0.0, 1.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fcreatemanabolthitemitter @ 0x0456e0 (688 B) ===
Function createmanabolthitemitter.temitter*()
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(0, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 1.3, 1.8, 0.30000001, 0.5)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 255.0)
    particledeflifes(particle_def, 0.5, 0.89999998)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 60.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.1, 0.1, 0.1)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 5.3000002, 5.0999999, 5.3000002)
    emittersetglobalspeed(emitter, 0.0, 1.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fcreatemanabolthealemitter @ 0x045990 (688 B) ===
Function createmanabolthealemitter.temitter*()
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(0, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 1.0, 1.2, 0.5, 0.80000001)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 255.0)
    particledeflifes(particle_def, 1.2, 1.4)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.60000002)
    emittersetrate(emitter, 30.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.30000001, 0.1, 0.30000001)
    emittersetglobalspeed(emitter, 0.0, 3.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fshotfirebolt @ 0x045c40 (384 B) ===
Function shotfirebolt(x#, y#, z#, dir_x#, dir_y#, dir_z#)
    Local bolt.firebolt*
    bolt = New firebolt
    bolt\entity = CopyEntity(g_res\firebolt_mesh, 0)
    HideEntity(bolt\entity)
    PositionEntity(bolt\entity, x, y, z, 0)
    AlignToVector(bolt\entity, dir_x, dir_y, dir_z, 3, 1.0)
    ShowEntity(bolt\entity)
    bolt\life = 4.0
    Return
End Function

; === _fupdatefirebolts @ 0x045dc0 (976 B) ===
Function updatefirebolts(check_collisions)
    Local bolt.firebolt*
    Local hit_entity.gentity*
    Local hit_avatar.avatar*
    For bolt = Each firebolt
        If check_collisions <> 0
            If CountCollisions(bolt\entity) > 0
                bolt\life = 0.0
                hit_entity = findgentitybyent(g_game\world, CollisionEntity(bolt\entity, 1))
                If hit_entity <> Null
                Else
                    hit_avatar = getavatarbyentity(g_game\avatar_list, CollisionEntity(bolt\entity, 1))
                    If hit_avatar <> Null
                        avatarhurt(hit_avatar, 20.0, 2)
                    EndIf
                EndIf
            EndIf
        Else
            bolt\life = bolt\life - g_fdeltatime
            If bolt\life < 0.0
                bolt\life = 0.0
            EndIf
            If bolt\life > 0.0
                MoveEntity(bolt\entity, 0.0, 0.0, 25.0 * g_fdeltatime)
                If bolt\life < 1.0
                    EntityAlpha(bolt\entity, bolt\life)
                EndIf
            Else
                FreeEntity(bolt\entity)
                Delete bolt
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearfirebolts @ 0x046190 (176 B) ===
Function clearfirebolts()
    Local bolt.firebolt*
    For bolt = Each firebolt
        FreeEntity(bolt\entity)
        Delete bolt
    Next
    Return
End Function

; === _fshotspitslime @ 0x046240 (384 B) ===
Function shotspitslime(x#, y#, z#, dir_x#, dir_y#, dir_z#)
    Local slime.spitslime*
    slime = New spitslime
    slime\entity = CopyEntity(g_res\spitslime_mesh, 0)
    HideEntity(slime\entity)
    PositionEntity(slime\entity, x, y, z, 0)
    AlignToVector(slime\entity, dir_x, dir_y, dir_z, 3, 1.0)
    ShowEntity(slime\entity)
    slime\life = 4.0
    Return 0
End Function

; === _fupdatespitslimes @ 0x0463c0 (1680 B) ===
Function updatespitslimes(check_collisions)
    Local slime.spitslime*
    Local hit_entity.gentity*
    Local hit_avatar.avatar*
    Local hit_emitter.temitter*
    For slime = Each spitslime
        If check_collisions <> 0
            If CountCollisions(slime\entity) > 0
                slime\life = 0.0
                hit_entity = findgentitybyent(g_game\world, CollisionEntity(slime\entity, 1))
                If hit_entity <> Null
                Else
                    hit_avatar = getavatarbyentity(g_game\avatar_list, CollisionEntity(slime\entity, 1))
                    If hit_avatar <> Null
                        avatarhurt(hit_avatar, 40.0, 0)
                    EndIf
                EndIf
                hit_emitter = createspitslimehitemitter()
                PositionEntity(hit_emitter\parent, EntityX(slime\entity, 0), EntityY(slime\entity, 0), EntityZ(slime\entity, 0), 0)
                AlignToVector(hit_emitter\parent, CollisionNX(slime\entity, 1), CollisionNY(slime\entity, 1), CollisionNZ(slime\entity, 1), 2, 1.0)
                emitterplay(hit_emitter, 0.15000001, 0)
                t_18 = Rand(0, 1)
                playgsound(g_res\spitplant_fire_sounds(t_18), slime\entity, 0.0, 1.0, 0.0, 0)
            EndIf
        Else
            TurnEntity(slime\entity, 0.0, 0.0, 360.0 * g_fdeltatime, 0)
            slime\life = slime\life - g_fdeltatime
            If slime\life < 0.0
                slime\life = 0.0
            EndIf
            If slime\life > 0.0
                MoveEntity(slime\entity, 0.0, 0.0, 25.0 * g_fdeltatime)
                If slime\life < 1.0
                    EntityAlpha(slime\entity, slime\life)
                EndIf
            Else
                FreeEntity(slime\entity)
                Delete slime
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearspitslimes @ 0x046a50 (176 B) ===
Function clearspitslimes()
    Local slime.spitslime*
    For slime = Each spitslime
        FreeEntity(slime\entity)
        Delete slime
    Next
    Return
End Function

; === _fcreatespitslimehitemitter @ 0x046b00 (688 B) ===
Function createspitslimehitemitter.temitter*()
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(0, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\spitslime_sprite)
    particledefsizes(particle_def, 0.2, 0.2, 0.0, 0.0)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 255.0, 255.0, 255.0)
    particledeflifes(particle_def, 0.80000001, 1.2)
    particledefalphas(particle_def, 1.0, 1.0)
    particledefdamping(particle_def, 0.0)
    particledefchaos(particle_def, 0.0)
    emittersetrate(emitter, 60.0)
    emittersetposoffset(emitter, 0.0, -0.30000001, 0.0, 0.1, 0.0, 0.1)
    emittersetspeedoffset(emitter, 0.0, 2.0, 0.0, 3.0, 0.0, 3.0)
    emittersetglobalspeed(emitter, 0.0, -9.8000002, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fshotfallingrock @ 0x046db0 (320 B) ===
Function shotfallingrock(x#, y#, z#)
    Local rock.fallingrock*
    rock = New fallingrock
    rock\entity = CopyEntity(getfallingrockmesh(), 0)
    HideEntity(rock\entity)
    PositionEntity(rock\entity, x, y, z, 0)
    ShowEntity(rock\entity)
    rock\vel_y = 0.0
    rock\life = 5.0
    Return 0
End Function

; === _fupdatefallingrocks @ 0x046ef0 (1776 B) ===
Function updatefallingrocks(check_collisions)
    Local rock.fallingrock*
    Local hit_entity.gentity*
    Local hit_avatar.avatar*
    Local hit_emitter.temitter*
    For rock = Each fallingrock
        If check_collisions <> 0
            If CountCollisions(rock\entity) > 0
                rock\life = 0.0
                hit_entity = findgentitybyent(g_game\world, CollisionEntity(rock\entity, 1))
                If hit_entity <> Null
                Else
                    hit_avatar = getavatarbyentity(g_game\avatar_list, CollisionEntity(rock\entity, 1))
                    If hit_avatar <> Null
                        avatarhurt(hit_avatar, 100.0, 0)
                    EndIf
                EndIf
                hit_emitter = createfallingrockhitemitter()
                PositionEntity(hit_emitter\parent, EntityX(rock\entity, 0), EntityY(rock\entity, 0), EntityZ(rock\entity, 0), 0)
                AlignToVector(hit_emitter\parent, CollisionNX(rock\entity, 1), CollisionNY(rock\entity, 1), CollisionNZ(rock\entity, 1), 2, 1.0)
                emitterplay(hit_emitter, 0.15000001, 0)
                playgsound(g_res\falling_rock_hit_sound, rock\entity, 0.0, 1.0, 0.0, 0)
            EndIf
        Else
            TurnEntity(rock\entity, 180.0 * g_fdeltatime, -180.0 * g_fdeltatime, 180.0 * g_fdeltatime, 0)
            rock\life = rock\life - g_fdeltatime
            If rock\life < 0.0
                rock\life = 0.0
            EndIf
            If rock\life > 0.0
                rock\vel_y = rock\vel_y - (9.8000002 * g_fdeltatime)
                TranslateEntity(rock\entity, 0.0, rock\vel_y * g_fdeltatime, 0.0, 0)
                If rock\life < 1.0
                    EntityAlpha(rock\entity, rock\life)
                EndIf
            Else
                FreeEntity(rock\entity)
                Delete rock
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearfallingrocks @ 0x0475e0 (176 B) ===
Function clearfallingrocks()
    Local rock.fallingrock*
    For rock = Each fallingrock
        FreeEntity(rock\entity)
        Delete rock
    Next
    Return
End Function

; === _fcreatefallingrockhitemitter @ 0x047690 (688 B) ===
Function createfallingrockhitemitter.temitter*()
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(0, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\rock_fragment_sprite)
    particledefsizes(particle_def, 0.30000001, 0.30000001, 0.2, 0.2)
    particledefcolors(particle_def, 200.0, 200.0, 200.0, 200.0, 200.0, 200.0)
    particledeflifes(particle_def, 0.80000001, 1.2)
    particledefalphas(particle_def, 1.0, 1.0)
    particledefdamping(particle_def, 0.0)
    particledefchaos(particle_def, 0.0)
    emittersetrate(emitter, 60.0)
    emittersetposoffset(emitter, 0.0, -0.30000001, 0.0, 0.1, 0.0, 0.1)
    emittersetspeedoffset(emitter, 0.0, 4.0, 0.0, 2.5, 0.0, 2.5)
    emittersetglobalspeed(emitter, 0.0, -9.8000002, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    Return emitter
End Function

; === _fshotfireball @ 0x047940 (672 B) ===
Function shotfireball(x#, y#, z#, vel_x#, vel_y#, vel_z#)
    Local ball.fireball*
    ball = New fireball
    ball\entity = CopyEntity(getfireballmesh(), 0)
    HideEntity(ball\entity)
    PositionEntity(ball\entity, x, y, z, 0)
    ShowEntity(ball\entity)
    ball\fire_emitter = createfireballfire(ball\entity)
    emitterplay(ball\fire_emitter, 9999999.0, 0)
    ball\smoke_emitter = createfireballsmoke(ball\entity)
    emitterplay(ball\smoke_emitter, 9999999.0, 0)
    ball\vel_x = vel_x
    ball\vel_y = vel_y
    ball\vel_z = vel_z
    ball\life = 4.0
    ball\bounce_count = 0
    playgsound(g_res\fireball_shot_sound, ball\entity, 0.0, 1.0, 0.0, 0)
    Return 0
End Function

; === _fupdatefireballs @ 0x047be0 (3072 B) ===
Function updatefireballs(check_collisions)
    Local ball.fireball*
    Local col_count
    Local ent
    Local vel_dot#
    Local norm_vel_x#
    Local norm_vel_y#
    Local norm_vel_z#
    Local bounce_factor#
    Local damping#
    Local speed_sq#
    Local i
    Local cur_avatar.avatar*
    Local dist
    Local explosion_emitter.temitter*
    For ball = Each fireball
        If check_collisions <> 0
            col_count = CountCollisions(ball\entity)
            If col_count > 0
                ent = CollisionEntity(ball\entity, 1)
                vel_dot = ((CollisionNX(ball\entity, 1) * ball\vel_x) + (CollisionNY(ball\entity, 1) * ball\vel_y)) + (CollisionNZ(ball\entity, 1) * ball\vel_z)
                norm_vel_x = CollisionNX(ball\entity, 1) * vel_dot
                norm_vel_y = CollisionNY(ball\entity, 1) * vel_dot
                norm_vel_z = CollisionNZ(ball\entity, 1) * vel_dot
                bounce_factor = 1.2
                ball\vel_x = ball\vel_x - (norm_vel_x * bounce_factor)
                ball\vel_y = ball\vel_y - ((bounce_factor + 0.2) * norm_vel_y)
                ball\vel_z = ball\vel_z - (norm_vel_z * bounce_factor)
                damping = 28.0 * g_fdeltatime
                If damping > 1.0
                    damping = 1.0
                EndIf
                ball\vel_x = ball\vel_x * damping
                ball\vel_y = ball\vel_y * damping
                ball\vel_z = ball\vel_z * damping
                speed_sq = ((ball\vel_x ^ 2.0) + (ball\vel_y ^ 2.0)) + (ball\vel_z ^ 2.0)
                If (((EntityName(ent) <> "shieldenergy") And (EntityName(ent) <> "shieldcol")) And (ball\bounce_count = 0)) <> 0
                    For i = 0 To g_game\local_player\avatar_count - 1
                        cur_avatar = g_game\local_player\avatars(i)
                        If cur_avatar\is_dead = 0
                            dist = Int(EntityDistance(cur_avatar\entity, ball\entity))
                            If Float(dist) < 2.0
                                avatarhurt(cur_avatar, ((1.0 - (Float(dist) / 2.0)) * 40.0), 0)
                            EndIf
                        EndIf
                    Next
                    ball\life = ball\life / 2.0
                EndIf
                If ((speed_sq > 5.0) And (ball\bounce_count = 0)) <> 0
                    explosion_emitter = createfireballexplosion(0)
                    ent = emittergetparent(explosion_emitter)
                    PositionEntity(ent, EntityX(ball\entity, 0), EntityY(ball\entity, 0), EntityZ(ball\entity, 0), 0)
                    emitterplay(explosion_emitter, 0.1, 1)
                    playgsound(g_res\fireball_hit_sound, ball\entity, 0.0, 1.0, 0.0, 0)
                EndIf
                ball\bounce_count = ball\bounce_count + 1
                ResetEntity(ball\entity)
            EndIf
        Else
            ball\life = ball\life - g_fdeltatime
            If ball\life > 0.0
                TurnEntity(ball\entity, 90.0 * g_fdeltatime, 0.0, 90.0 * g_fdeltatime, 0)
                ball\vel_y = ball\vel_y - (9.8000002 * g_fdeltatime)
                TranslateEntity(ball\entity, ball\vel_x * g_fdeltatime, ball\vel_y * g_fdeltatime, ball\vel_z * g_fdeltatime, 0)
                If ball\life < 0.30000001
                    EntityAlpha(ball\entity, ball\life)
                EndIf
            Else
                emitterstop(ball\fire_emitter)
                emitterstop(ball\smoke_emitter)
                FreeEntity(ball\entity)
                Delete ball
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearfireballs @ 0x0487e0 (224 B) ===
Function clearfireballs()
    Local ball.fireball*
    For ball = Each fireball
        freeemitter(ball\fire_emitter)
        freeemitter(ball\smoke_emitter)
        FreeEntity(ball\entity)
        Delete ball
    Next
    Return
End Function

; === _fcreatefireballsmoke @ 0x0488c0 (688 B) ===
Function createfireballsmoke.temitter*(parent_entity)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getsmokesprite()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.30000001, 0.5, 2.0, 2.2)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 255.0, 255.0, 255.0)
    particledeflifes(particle_def, 1.0, 1.5)
    particledefalphas(particle_def, 0.15000001, 0.0)
    particledefdamping(particle_def, 0.89999998)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 3.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.40000001, 0.1, 0.40000001)
    emittersetglobalspeed(emitter, 0.0, 4.0, 0.0)
    emittersetautovelocity(emitter, 0)
    Return emitter
End Function

; === _fcreatefireballfire @ 0x048b70 (688 B) ===
Function createfireballfire.temitter*(parent_entity)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getfiresprite1()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.5, 0.60000002, 0.2, 0.30000001)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 0.0, 0.0, 0.0)
    particledeflifes(particle_def, 0.60000002, 0.69999999)
    particledefalphas(particle_def, 0.40000001, 0.1)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.1)
    emittersetrate(emitter, 12.0)
    emittersetposoffset(emitter, 0.0, 0.029999999, 0.0, 0.0099999998, 0.0099999998, 0.0099999998)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.5, 0.1, 0.5)
    emittersetglobalspeed(emitter, 0.0, 4.5, 0.0)
    emittersetautovelocity(emitter, 0)
    Return emitter
End Function

; === _fcreatefireballexplosion @ 0x048e20 (656 B) ===
Function createfireballexplosion.temitter*(parent_entity)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(parent_entity, 0)
    particle_def = emittergetparticledef(emitter)
    t_3 = getfiresprite1()
    particledefentity(particle_def, t_3)
    particledefsizes(particle_def, 0.80000001, 1.0, 0.2, 0.30000001)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 0.0, 0.0, 0.0)
    particledeflifes(particle_def, 0.89999998, 1.0)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.0099999998)
    particledefchaos(particle_def, 0.0)
    emittersetrate(emitter, 50.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.1, 0.1, 0.1)
    emittersetspeedoffset(emitter, 0.0, 5.0, 0.0, 1.6, 0.1, 1.6)
    emittersetglobalspeed(emitter, 0.0, -12.0, 0.0)
    Return emitter
End Function

; === _fshothomingbat @ 0x0490b0 (592 B) ===
Function shothomingbat(x#, y#, z#, pitch#, yaw#, roll#, target_entity)
    Local bat.homingbat*
    bat = New homingbat
    bat\entity = CreateSprite(0)
    ScaleSprite(bat\entity, 0.30000001, 0.30000001)
    HideEntity(bat\entity)
    PositionEntity(bat\entity, x, y, z, 0)
    RotateEntity(bat\entity, pitch, yaw, roll, 0)
    EntityRadius(bat\entity, 0.1)
    ShowEntity(bat\entity)
    bat\life = 4.5
    bat\homing_timer = 0.80000001
    bat\target_entity = target_entity
    bat\speed = 8.0
    bat\anim_timer = 0.0
    bat\anim_frame = 0
    EntityTexture(bat\entity, gethomingbattexture(), bat\anim_frame, 0)
    Return
End Function

; === _fupdatehomingbats @ 0x049300 (1872 B) ===
Function updatehomingbats(check_collisions)
    Local bat.homingbat*
    Local hit_avatar.avatar*
    Local dx#
    Local dy#
    Local dz#
    For bat = Each homingbat
        If check_collisions <> 0
            If bat\homing_timer < 0.0
                If CountCollisions(bat\entity) > 0
                    bat\life = 0.0
                    hit_avatar = getavatarbyentity(g_game\avatar_list, CollisionEntity(bat\entity, 1))
                    If hit_avatar <> Null
                        avatarhurt(hit_avatar, 8.0, 0)
                    EndIf
                EndIf
            EndIf
        Else
            bat\life = bat\life - g_fdeltatime
            If bat\life < 0.0
                bat\life = 0.0
            EndIf
            If bat\life > 0.0
                bat\anim_timer = (g_fdeltatime * 8.0) + bat\anim_timer
                While bat\anim_timer >= 1.0
                    bat\anim_frame = bat\anim_frame + 1
                    If bat\anim_frame > 3
                        bat\anim_frame = 0
                    EndIf
                    EntityTexture(bat\entity, g_res\homing_bat_texture, bat\anim_frame, 0)
                    bat\anim_timer = bat\anim_timer - 1.0
                Wend
                bat\homing_timer = bat\homing_timer - g_fdeltatime
                If bat\homing_timer < 0.0
                    dx = EntityX(bat\target_entity, 0) - EntityX(bat\entity, 0)
                    dy = EntityY(bat\target_entity, 0) - EntityY(bat\entity, 0)
                    dz = EntityZ(bat\target_entity, 0) - EntityZ(bat\entity, 0)
                    AlignToVector(bat\entity, dx, dy, dz, 3, 3.0 * g_fdeltatime)
                    EntityType(bat\entity, 11, 0)
                    bat\speed = (3.0 * g_fdeltatime) + bat\speed
                    If bat\speed > 8.0
                        bat\speed = 8.0
                    EndIf
                Else
                    bat\speed = bat\speed - (1.0 * g_fdeltatime)
                    If bat\speed < 0.0
                        bat\speed = 0.0
                    EndIf
                EndIf
                MoveEntity(bat\entity, 0.0, 0.0, bat\speed * g_fdeltatime)
            Else
                FreeEntity(bat\entity)
                Delete bat
            EndIf
        EndIf
    Next
    Return
End Function

; === _fclearhomingbats @ 0x049a50 (176 B) ===
Function clearhomingbats()
    Local bat.homingbat*
    For bat = Each homingbat
        FreeEntity(bat\entity)
        Delete bat
    Next
    Return
End Function
