; Auto-lifted from vog.exe RT_RCDATA/1111 — module 04_particles (functions 21..54)

; === _fparticledefentity @ 0x002da0 (48 B) ===
Function particledefentity(pdef.tparticle_def*, entity)
    pdef\entity = entity
    Return 0
End Function

; === _fparticledefsizes @ 0x002dd0 (160 B) ===
Function particledefsizes(pdef.tparticle_def*, start_min#, start_max#, end_min#, end_max#)
    pdef\sizes(0)\min_val = start_min
    pdef\sizes(0)\max_val = start_max
    pdef\sizes(1)\min_val = end_min
    pdef\sizes(1)\max_val = end_max
    Return 0
End Function

; === _fparticledefcolors @ 0x002e70 (240 B) ===
Function particledefcolors(pdef.tparticle_def*, start_r#, start_g#, start_b#, end_r#, end_g#, end_b#)
    pdef\colors(0)\r = start_r
    pdef\colors(0)\g = start_g
    pdef\colors(0)\b = start_b
    pdef\colors(1)\r = end_r
    pdef\colors(1)\g = end_g
    pdef\colors(1)\b = end_b
    Return 0
End Function

; === _fparticledeflifes @ 0x002f60 (80 B) ===
Function particledeflifes(pdef.tparticle_def*, min_life#, max_life#)
    pdef\life_range\min_val = min_life
    pdef\life_range\max_val = max_life
    Return 0
End Function

; === _fparticledefalphas @ 0x002fb0 (80 B) ===
Function particledefalphas(pdef.tparticle_def*, start_alpha#, end_alpha#)
    pdef\alphas(0) = start_alpha
    pdef\alphas(1) = end_alpha
    Return 0
End Function

; === _fparticledefdamping @ 0x003000 (48 B) ===
Function particledefdamping(pdef.tparticle_def*, damping#)
    pdef\damping = damping
    Return 0
End Function

; === _fparticledefchaos @ 0x003030 (48 B) ===
Function particledefchaos(pdef.tparticle_def*, chaos#)
    pdef\chaos = chaos
    Return 0
End Function

; === _fparticledefbounce @ 0x003060 (48 B) ===
Function particledefbounce(pdef.tparticle_def*, bounce#)
    pdef\bounce = bounce
    Return 0
End Function

; === _fparticledefstrech @ 0x003090 (48 B) ===
Function particledefstrech(pdef.tparticle_def*, stretch#)
    pdef\stretch = stretch
    Return 0
End Function

; === _fparticledefrotate @ 0x0030c0 (48 B) ===
Function particledefrotate(pdef.tparticle_def*, rotate)
    pdef\rotate = rotate
    Return 0
End Function

; === _fcreateemitter @ 0x0030f0 (1744 B) ===
Function createemitter.temitter*(parent, pool_size)
    Local emitter.temitter*
    Local i
    emitter = New temitter
    emitter\particle_def = New tparticle_def
    emitter\particle_def\sizes(0) = New tparticle_range
    emitter\particle_def\sizes(1) = New tparticle_range
    emitter\particle_def\colors(0) = New tparticle_color
    emitter\particle_def\colors(1) = New tparticle_color
    emitter\particle_def\life_range = New tparticle_range
    particledefsizes(emitter\particle_def, 1.0, 1.0, 1.0, 1.0)
    particledefcolors(emitter\particle_def, 255.0, 255.0, 255.0, 255.0, 255.0, 255.0)
    particledeflifes(emitter\particle_def, 1.0, 1.0)
    particledefalphas(emitter\particle_def, 1.0, 1.0)
    particledefdamping(emitter\particle_def, 0.0)
    particledefchaos(emitter\particle_def, 0.0)
    particledefstrech(emitter\particle_def, 1.0)
    emitter\pos_offset = New tparticle_vector
    emitter\pos_spread = New tparticle_vector
    emitter\speed_offset = New tparticle_vector
    emitter\speed_spread = New tparticle_vector
    emitter\velocity = New tparticle_vector
    emitter\global_speed = New tparticle_vector
    emitter\prev_pos = New tparticle_vector
    If parent = 0
        parent = CreatePivot(0)
        emitter\owns_parent = 1
    EndIf
    emitter\parent = parent
    emitter\spawn_pivot = CreatePivot(0)
    emitter\prev_pos\x = EntityX(emitter\parent, 1)
    emitter\prev_pos\y = EntityY(emitter\parent, 1)
    emitter\prev_pos\z = EntityZ(emitter\parent, 1)
    emitter\state = 0
    For i = 0 To pool_size - 1
        emitter\particles(i) = New tparticle
    Next
    emitter\pool_size = pool_size
    emitter\auto_velocity = 1
    Return emitter
End Function

; === _fupdateemitternotween @ 0x0037c0 (240 B) ===
Function updateemitternotween(emitter.temitter*, dt#)
    If emitter\state = 1
        emitter\spawn_accum = (dt * emitter\rate) + emitter\spawn_accum
        While emitter\spawn_accum >= 1.0
            spawnnewparticle(emitter)
            emitter\spawn_accum = emitter\spawn_accum - 1.0
        Wend
    EndIf
    Return 0
End Function

; === _fupdateemittertween @ 0x0038b0 (5072 B) ===
Function updateemittertween(emitter.temitter*, dt#)
    Local dx#
    Local dy#
    Local dz#
    Local last_idx
    Local i
    Local particle.tparticle*
    Local damp_factor#
    Local seek_dist#
    Local life_ratio#
    Local col_r#
    Local col_g#
    Local col_b#
    Local alpha#
    Local size#
    Local cam_entity
    Local tform_x#
    Local tform_y#
    Local dot_nv#
    Local proj_x#
    Local proj_y#
    Local proj_z#
    Local bounce#
    emitter\time_left = emitter\time_left - dt
    If emitter\time_left < 0.0
        emitter\time_left = 0.0
        If emitter\auto_free <> 0
            emitter\state = 2
        Else
            emitter\state = 0
        EndIf
    EndIf
    If emitter\state = 2
        If emitter\num_particles = 0
            freeemitter(emitter)
            Return 0
        EndIf
    EndIf
    If ((emitter\state = 1) And emitter\auto_velocity) <> 0
        dx = EntityX(emitter\parent, 1) - emitter\prev_pos\x
        dy = EntityY(emitter\parent, 1) - emitter\prev_pos\y
        dz = EntityZ(emitter\parent, 1) - emitter\prev_pos\z
        emitter\velocity\x = dx / dt
        emitter\velocity\y = dy / dt
        emitter\velocity\z = dz / dt
        emitter\prev_pos\x = EntityX(emitter\parent, 1)
        emitter\prev_pos\y = EntityY(emitter\parent, 1)
        emitter\prev_pos\z = EntityZ(emitter\parent, 1)
    EndIf
    last_idx = emitter\pool_size - 1
    For i = 0 To last_idx
        If emitter\particles(i)\active <> 0
            particle = emitter\particles(i)
            particle\life = particle\life - dt
            If particle\life < 0.0
                particle\active = 0
                HideEntity(particle\entity)
                emitter\num_particles = emitter\num_particles - 1
            Else
                MoveEntity(particle\entity, particle\vel_x * dt, particle\vel_y * dt, particle\vel_z * dt)
                If emitter\particle_def\chaos <> 0.0
                    particle\vel_x = Rnd((-emitter\particle_def\chaos), emitter\particle_def\chaos) + particle\vel_x
                    particle\vel_y = Rnd((-emitter\particle_def\chaos), emitter\particle_def\chaos) + particle\vel_y
                    particle\vel_z = Rnd((-emitter\particle_def\chaos), emitter\particle_def\chaos) + particle\vel_z
                EndIf
                If emitter\particle_def\damping <> 0.0
                    damp_factor = emitter\particle_def\damping * dt
                    If damp_factor > 1.0
                        damp_factor = 1.0
                    EndIf
                    particle\vel_x = (1.0 - damp_factor) * particle\vel_x
                    particle\vel_y = (1.0 - damp_factor) * particle\vel_y
                    particle\vel_z = (1.0 - damp_factor) * particle\vel_z
                EndIf
                If emitter\seek_entity <> 0
                    dx = EntityX(emitter\seek_entity, 1) - EntityX(particle\entity, 0)
                    dy = (EntityY(emitter\seek_entity, 1) + 0.75) - EntityY(particle\entity, 0)
                    dz = EntityZ(emitter\seek_entity, 1) - EntityZ(particle\entity, 0)
                    seek_dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0)))
                    If seek_dist > 0.30000001
                        dx = dx * emitter\seek_force
                        dy = dy * emitter\seek_force
                        dz = dz * emitter\seek_force
                        particle\vel_x = particle\vel_x + dx
                        particle\vel_y = particle\vel_y + dy
                        particle\vel_z = particle\vel_z + dz
                    Else
                        particle\vel_x = 0.0
                        particle\vel_y = 0.0
                        particle\vel_z = 0.0
                    EndIf
                Else
                    particle\vel_x = (emitter\global_speed\x * dt) + particle\vel_x
                    particle\vel_y = (emitter\global_speed\y * dt) + particle\vel_y
                    particle\vel_z = (emitter\global_speed\z * dt) + particle\vel_z
                EndIf
                life_ratio = (particle\max_life - particle\life) / particle\max_life
                col_r = ((emitter\particle_def\colors(1)\r - emitter\particle_def\colors(0)\r) * life_ratio) + emitter\particle_def\colors(0)\r
                col_g = ((emitter\particle_def\colors(1)\g - emitter\particle_def\colors(0)\g) * life_ratio) + emitter\particle_def\colors(0)\g
                col_b = ((emitter\particle_def\colors(1)\b - emitter\particle_def\colors(0)\b) * life_ratio) + emitter\particle_def\colors(0)\b
                EntityColor(particle\entity, col_r, col_g, col_b)
                alpha = ((emitter\particle_def\alphas(1) - emitter\particle_def\alphas(0)) * life_ratio) + emitter\particle_def\alphas(0)
                EntityAlpha(particle\entity, alpha)
                size = ((particle\end_size - particle\start_size) * life_ratio) + particle\start_size
                ScaleSprite(particle\entity, size * emitter\particle_def\stretch, size)
                If emitter\particle_def\rotate <> 0
                    TFormNormal(particle\vel_x, particle\vel_y, particle\vel_z, 0, cam_entity)
                    tform_x = TFormedX()
                    tform_y = TFormedY()
                    RotateSprite(particle\entity, ATan2(tform_y, tform_x) + 180.0)
                EndIf
                If CountCollisions(particle\entity) > 0
                    dot_nv = ((CollisionNX(particle\entity, 1) * particle\vel_x) + (CollisionNY(particle\entity, 1) * particle\vel_y)) + (CollisionNZ(particle\entity, 1) * particle\vel_z)
                    proj_x = CollisionNX(particle\entity, 1) * dot_nv
                    proj_y = CollisionNY(particle\entity, 1) * dot_nv
                    proj_z = CollisionNZ(particle\entity, 1) * dot_nv
                    bounce = emitter\particle_def\bounce
                    particle\vel_x = particle\vel_x - (proj_x * bounce)
                    particle\vel_y = particle\vel_y - (proj_y * bounce)
                    particle\vel_z = particle\vel_z - (proj_z * bounce)
                    ResetEntity(particle\entity)
                EndIf
            EndIf
        EndIf
    Next
    Return 0
End Function

; === _fspawnnewparticle @ 0x004c80 (2864 B) ===
Function spawnnewparticle(emitter.temitter*)
    Local particle.tparticle*
    Local free_slots
    Local last_idx
    Local i
    Local vec_x#
    Local vec_y#
    Local vec_z#
    particle = Null
    free_slots = emitter\pool_size - emitter\num_particles
    If free_slots > 0
        last_idx = emitter\pool_size - 1
        For i = 0 To last_idx
            If emitter\particles(i)\active = 0
                particle = emitter\particles(i)
                Exit
            EndIf
        Next
    ElseIf emitter\pool_size < 200
        emitter\particles(emitter\pool_size) = New tparticle
        particle = emitter\particles(emitter\pool_size)
        emitter\pool_size = emitter\pool_size + 1
        particle\entity = CopyEntity(emitter\particle_def\entity, 0)
    Else
        Return 0
    EndIf
    particle\active = 1
    emitter\num_particles = emitter\num_particles + 1
    EntityParent(emitter\spawn_pivot, emitter\parent, 1)
    PositionEntity(emitter\spawn_pivot, 0.0, 0.0, 0.0, 0)
    RotateEntity(emitter\spawn_pivot, 0.0, 0.0, 0.0, 0)
    vec_x = Rnd((-emitter\pos_spread\x), emitter\pos_spread\x) + emitter\pos_offset\x
    vec_y = Rnd((-emitter\pos_spread\y), emitter\pos_spread\y) + emitter\pos_offset\y
    vec_z = Rnd((-emitter\pos_spread\z), emitter\pos_spread\z) + emitter\pos_offset\z
    MoveEntity(emitter\spawn_pivot, vec_x, vec_y, vec_z)
    PositionEntity(particle\entity, EntityX(emitter\spawn_pivot, 1), EntityY(emitter\spawn_pivot, 1), EntityZ(emitter\spawn_pivot, 1), 0)
    vec_x = Rnd((-emitter\speed_spread\x), emitter\speed_spread\x) + emitter\speed_offset\x
    vec_y = Rnd((-emitter\speed_spread\y), emitter\speed_spread\y) + emitter\speed_offset\y
    vec_z = Rnd((-emitter\speed_spread\z), emitter\speed_spread\z) + emitter\speed_offset\z
    TFormVector(vec_x, vec_y, vec_z, emitter\spawn_pivot, 0)
    particle\vel_x = TFormedX()
    particle\vel_y = TFormedY()
    particle\vel_z = TFormedZ()
    particle\vel_x = particle\vel_x + emitter\velocity\x
    particle\vel_y = particle\vel_y + emitter\velocity\y
    particle\vel_z = particle\vel_z + emitter\velocity\z
    particle\max_life = Rnd(emitter\particle_def\life_range\min_val, emitter\particle_def\life_range\max_val)
    particle\life = particle\max_life
    particle\start_size = Rnd(emitter\particle_def\sizes(0)\min_val, emitter\particle_def\sizes(0)\max_val)
    particle\end_size = Rnd(emitter\particle_def\sizes(1)\min_val, emitter\particle_def\sizes(1)\max_val)
    EntityParent(emitter\spawn_pivot, 0, 1)
    EntityColor(particle\entity, emitter\particle_def\colors(0)\r, emitter\particle_def\colors(0)\g, emitter\particle_def\colors(0)\b)
    EntityAlpha(particle\entity, emitter\particle_def\alphas(0))
    ScaleSprite(particle\entity, particle\start_size * emitter\particle_def\stretch, particle\start_size)
    ShowEntity(particle\entity)
    Return 0
End Function

; === _ffreeemitter @ 0x0057b0 (688 B) ===
Function freeemitter(emitter.temitter*)
    Local last_idx
    Local i
    last_idx = emitter\pool_size - 1
    For i = 0 To last_idx
        If emitter\particles(i)\entity <> 0
            FreeEntity(emitter\particles(i)\entity)
        EndIf
        Delete emitter\particles(i)
    Next
    Delete emitter\particle_def\sizes(0)
    Delete emitter\particle_def\sizes(1)
    Delete emitter\particle_def\colors(0)
    Delete emitter\particle_def\colors(1)
    Delete emitter\particle_def\life_range
    Delete emitter\particle_def
    Delete emitter\pos_offset
    Delete emitter\pos_spread
    Delete emitter\speed_offset
    Delete emitter\speed_spread
    Delete emitter\velocity
    Delete emitter\global_speed
    Delete emitter\prev_pos
    FreeEntity(emitter\spawn_pivot)
    If emitter\owns_parent <> 0
        FreeEntity(emitter\parent)
        emitter\owns_parent = 0
    EndIf
    Delete emitter
    Return 0
End Function

; === _femittergetparticledef @ 0x005a60 (48 B) ===
Function emittergetparticledef.tparticle_def*(emitter.temitter*)
    Return emitter\particle_def
End Function

; === _femittersetrate @ 0x005a90 (48 B) ===
Function emittersetrate(emitter.temitter*, rate#)
    emitter\rate = rate
    Return 0
End Function

; === _femittergetrate @ 0x005ac0 (64 B) ===
Function emittergetrate#(emitter.temitter*)
    Return emitter\rate
End Function

; === _femittergetnumparticles @ 0x005b00 (48 B) ===
Function emittergetnumparticles(emitter.temitter*)
    Return emitter\num_particles
End Function

; === _femittersetparent @ 0x005b30 (112 B) ===
Function emittersetparent(emitter.temitter*, parent)
    If emitter\owns_parent <> 0
        FreeEntity(emitter\parent)
        emitter\owns_parent = 0
    EndIf
    emitter\parent = parent
    Return
End Function

; === _femittergetparent @ 0x005ba0 (48 B) ===
Function emittergetparent(emitter.temitter*)
    Return emitter\parent
End Function

; === _femitterplay @ 0x005bd0 (80 B) ===
Function emitterplay(emitter.temitter*, duration#, auto_free)
    emitter\state = 1
    emitter\time_left = duration
    emitter\auto_free = auto_free
    Return 0
End Function

; === _femitterpause @ 0x005c20 (48 B) ===
Function emitterpause(emitter.temitter*)
    emitter\state = 0
    Return
End Function

; === _femitterstop @ 0x005c50 (96 B) ===
Function emitterstop(emitter.temitter*)
    If emitter\state <> 2
        emitter\state = 2
        emitter\auto_free = 1
    EndIf
    Return 0
End Function

; === _femittergetstate @ 0x005cb0 (48 B) ===
Function emittergetstate(emitter.temitter*)
    Return emitter\state
End Function

; === _femittersetposoffset @ 0x005ce0 (192 B) ===
Function emittersetposoffset(emitter.temitter*, off_x#, off_y#, off_z#, spread_x#, spread_y#, spread_z#)
    emitter\pos_offset\x = off_x
    emitter\pos_offset\y = off_y
    emitter\pos_offset\z = off_z
    emitter\pos_spread\x = spread_x
    emitter\pos_spread\y = spread_y
    emitter\pos_spread\z = spread_z
    Return 0
End Function

; === _femittersetspeedoffset @ 0x005da0 (192 B) ===
Function emittersetspeedoffset(emitter.temitter*, speed_x#, speed_y#, speed_z#, spread_x#, spread_y#, spread_z#)
    emitter\speed_offset\x = speed_x
    emitter\speed_offset\y = speed_y
    emitter\speed_offset\z = speed_z
    emitter\speed_spread\x = spread_x
    emitter\speed_spread\y = spread_y
    emitter\speed_spread\z = spread_z
    Return 0
End Function

; === _femittersetvelocity @ 0x005e60 (128 B) ===
Function emittersetvelocity(emitter.temitter*, vx#, vy#, vz#)
    emitter\velocity\x = vx
    emitter\velocity\y = vy
    emitter\velocity\z = vz
    emitter\auto_velocity = 0
    Return 0
End Function

; === _femittersetglobalspeed @ 0x005ee0 (112 B) ===
Function emittersetglobalspeed(emitter.temitter*, speed_x#, speed_y#, speed_z#)
    emitter\global_speed\x = speed_x
    emitter\global_speed\y = speed_y
    emitter\global_speed\z = speed_z
    Return 0
End Function

; === _femittersetautovelocity @ 0x005f50 (48 B) ===
Function emittersetautovelocity(emitter.temitter*, auto_velocity)
    emitter\auto_velocity = auto_velocity
    Return
End Function

; === _femittersetseek @ 0x005f80 (64 B) ===
Function emittersetseek(emitter.temitter*, seek_entity, seek_force#)
    emitter\seek_entity = seek_entity
    emitter\seek_force = seek_force
    Return 0
End Function

; === _fupdateparticlesnotween @ 0x005fc0 (176 B) ===
Function updateparticlesnotween(dt#)
    Local emitter.temitter*
    For emitter = Each temitter
        updateemitternotween(emitter, dt)
    Next
    Return
End Function

; === _fupdateparticlestween @ 0x006070 (176 B) ===
Function updateparticlestween(dt#)
    Local emitter.temitter*
    For emitter = Each temitter
        updateemittertween(emitter, dt)
    Next
    Return
End Function

; === _ffreeparticles @ 0x006120 (160 B) ===
Function freeparticles()
    Local emitter.temitter*
    For emitter = Each temitter
        freeemitter(emitter)
    Next
    Return
End Function
