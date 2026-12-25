; Auto-lifted from vog.exe RT_RCDATA/1111 — module 19_resources (functions 601..620)

; === _fsetupcamera @ 0x061b30 (176 B) ===
Function setupcamera()
    g_camtarget = CreatePivot(0)
    EntityType(g_camtarget, 1, 0)
    EntityRadius(g_camtarget, 0.5)
    g_fcamheight = 0.80000001
    g_fcamdist = 2.0
    g_bdirtyangle = 0
    g_bcancenter = 0
    Return
End Function

; === _ffreecamera @ 0x061be0 (80 B) ===
Function freecamera()
    If g_camtarget <> 0
        FreeEntity(g_camtarget)
        g_camtarget = 0
    EndIf
    Return
End Function

; === _fsetupcollisions @ 0x061c30 (688 B) ===
Function setupcollisions()
    ClearCollisions()
    Collisions(1, 2, 2, 2)
    Collisions(3, 2, 2, 3)
    Collisions(3, 3, 1, 2)
    Collisions(3, 4, 3, 2)
    Collisions(3, 8, 3, 1)
    Collisions(4, 2, 2, 3)
    Collisions(4, 3, 3, 2)
    Collisions(4, 4, 3, 2)
    Collisions(4, 10, 2, 2)
    Collisions(6, 2, 2, 1)
    Collisions(6, 3, 2, 1)
    Collisions(6, 4, 2, 1)
    Collisions(6, 7, 2, 1)
    Collisions(6, 9, 3, 1)
    Collisions(6, 10, 2, 1)
    Collisions(9, 8, 3, 1)
    Collisions(9, 9, 1, 2)
    Collisions(11, 4, 2, 1)
    Return 0
End Function

; === _floadresources @ 0x061ee0 (9712 B) ===
Function loadresources()
    Local temp_tex
    Local shield_energy_mesh
    Local shield_col_pivot
    Local prev_dir$
    If g_res <> Null
        Return 0
    EndIf
    g_res = New resources
    g_res\petru_mesh = LoadAnimMesh("gfx\avatars\petru.b3d", 0)
    ExtractAnimSeq(g_res\petru_mesh, 1, 145, 0)
    ExtractAnimSeq(g_res\petru_mesh, 146, 166, 0)
    ExtractAnimSeq(g_res\petru_mesh, 167, 207, 0)
    ExtractAnimSeq(g_res\petru_mesh, 208, 220, 0)
    ExtractAnimSeq(g_res\petru_mesh, 226, 240, 0)
    ExtractAnimSeq(g_res\petru_mesh, 242, 245, 0)
    ExtractAnimSeq(g_res\petru_mesh, 250, 260, 0)
    ExtractAnimSeq(g_res\petru_mesh, 261, 271, 0)
    ExtractAnimSeq(g_res\petru_mesh, 272, 285, 0)
    ExtractAnimSeq(g_res\petru_mesh, 286, 354, 0)
    EntityType(g_res\petru_mesh, 4, 0)
    EntityRadius(g_res\petru_mesh, 0.5)
    EntityBox(g_res\petru_mesh, -0.15666699, -0.39333299, -0.123333, 0.2, 0.91666597, 0.2)
    HideEntity(g_res\petru_mesh)
    g_res\petru_pain_sounds(0) = loadgsound("sfx\petru\pain1.wav", 1, 1)
    g_res\petru_pain_sounds(1) = loadgsound("sfx\petru\pain2.wav", 1, 1)
    g_res\petru_pain_sounds(2) = loadgsound("sfx\petru\pain3.wav", 1, 1)
    g_res\petru_dead_sound = loadgsound("sfx\petru\dead.wav", 1, 1)
    g_res\petru_breath_sound = loadgsound("sfx\petru\breath.wav", 1, 1)
    g_res\petru_jump_up_sounds(0) = loadgsound("sfx\petru\jumpshortup.wav", 1, 1)
    g_res\petru_jump_up_sounds(1) = loadgsound("sfx\petru\jumpnormalup.wav", 1, 1)
    g_res\petru_jump_up_sounds(2) = loadgsound("sfx\petru\jumplongup.wav", 1, 1)
    g_res\petru_jump_down_sounds(0) = loadgsound("sfx\petru\jumpnormaldown.wav", 1, 1)
    g_res\petru_jump_down_sounds(1) = loadgsound("sfx\petru\jumpshortdown.wav", 1, 1)
    g_res\petru_jump_down_sounds(2) = loadgsound("sfx\petru\jumplongdown.wav", 1, 1)
    g_res\petru_respawn_sounds(0) = loadgsound("sfx\petru\respawn1.wav", 1, 1)
    g_res\petru_respawn_sounds(1) = loadgsound("sfx\petru\respawn2.wav", 1, 1)
    g_res\petru_respawn_sounds(2) = loadgsound("sfx\petru\respawn3.wav", 1, 1)
    g_res\petru_crossbow_mesh = LoadMesh("gfx\avatars\crossbow.b3d", 0)
    EntityShininess(g_res\petru_crossbow_mesh, 0.60000002)
    NameEntity(g_res\petru_crossbow_mesh, "weapon")
    HideEntity(g_res\petru_crossbow_mesh)
    g_res\petru_fire_sound = loadgsound("sfx\petru\fire.wav", 1, 1)
    g_res\firebolt_mesh = LoadMesh("gfx\flecha.3ds", 0)
    ScaleEntity(g_res\firebolt_mesh, 2.0, 2.0, 2.0, 0)
    RotateMesh(g_res\firebolt_mesh, 0.0, 90.0, 0.0)
    EntityBlend(g_res\firebolt_mesh, 3)
    EntityAlpha(g_res\firebolt_mesh, 0.5)
    EntityType(g_res\firebolt_mesh, 6, 0)
    HideEntity(g_res\firebolt_mesh)
    EntityRadius(g_res\firebolt_mesh, 0.1)
    g_res\ecaterina_mesh = LoadAnimMesh("gfx\avatars\ecaterina.b3d", 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 1, 240, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 241, 261, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 262, 302, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 303, 319, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 325, 339, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 339, 346, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 347, 357, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 358, 373, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 373, 412, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 413, 448, 0)
    ExtractAnimSeq(g_res\ecaterina_mesh, 458, 528, 0)
    EntityType(g_res\ecaterina_mesh, 4, 0)
    EntityRadius(g_res\ecaterina_mesh, 0.85000002)
    EntityBox(g_res\ecaterina_mesh, -0.16, -0.64999998, -0.2, 0.30000001, 1.42, 0.30000001)
    UpdateNormals(g_res\ecaterina_mesh)
    HideEntity(g_res\ecaterina_mesh)
    g_res\ecaterina_pain_sounds(0) = loadgsound("sfx\ecaterina\pain1.wav", 1, 1)
    g_res\ecaterina_pain_sounds(1) = loadgsound("sfx\ecaterina\pain2.wav", 1, 1)
    g_res\ecaterina_pain_sounds(2) = loadgsound("sfx\ecaterina\pain3.wav", 1, 1)
    g_res\ecaterina_dead_sound = loadgsound("sfx\ecaterina\dead.wav", 1, 1)
    g_res\ecaterina_breath_sound = loadgsound("sfx\ecaterina\breath.wav", 1, 1)
    g_res\ecaterina_jump_up_sounds(0) = loadgsound("sfx\ecaterina\jumpshortup.wav", 1, 1)
    g_res\ecaterina_jump_up_sounds(1) = loadgsound("sfx\ecaterina\jumpnormalup.wav", 1, 1)
    g_res\ecaterina_jump_up_sounds(2) = loadgsound("sfx\ecaterina\jumplongup.wav", 1, 1)
    g_res\ecaterina_jump_down_sounds(0) = loadgsound("sfx\ecaterina\jumpshortdown.wav", 1, 1)
    g_res\ecaterina_jump_down_sounds(1) = loadgsound("sfx\ecaterina\jumpnormaldown.wav", 1, 1)
    g_res\ecaterina_jump_down_sounds(2) = loadgsound("sfx\ecaterina\jumplongdown.wav", 1, 1)
    g_res\ecaterina_respawn_sounds(0) = loadgsound("sfx\ecaterina\respawn1.wav", 1, 1)
    g_res\ecaterina_respawn_sounds(1) = loadgsound("sfx\ecaterina\respawn2.wav", 1, 1)
    g_res\ecaterina_respawn_sounds(2) = loadgsound("sfx\ecaterina\respawn3.wav", 1, 1)
    g_res\mana_sprite = LoadSprite("gfx\mana.png", 1, 0)
    EntityFX(g_res\mana_sprite, 9)
    EntityBlend(g_res\mana_sprite, 3)
    HideEntity(g_res\mana_sprite)
    g_res\manabolt_mesh = CreateSphere(4, 0)
    temp_tex = LoadTexture("gfx\energia.jpg", 9)
    EntityColor(g_res\manabolt_mesh, 10.0, 10.0, 255.0)
    EntityTexture(g_res\manabolt_mesh, temp_tex, 0, 0)
    ScaleMesh(g_res\manabolt_mesh, 0.15000001, 0.15000001, 0.15000001)
    EntityFX(g_res\manabolt_mesh, 1)
    EntityRadius(g_res\manabolt_mesh, 0.15000001)
    EntityAlpha(g_res\manabolt_mesh, 0.2)
    EntityBlend(g_res\manabolt_mesh, 3)
    HideEntity(g_res\manabolt_mesh)
    EntityType(g_res\manabolt_mesh, 6, 0)
    FreeTexture(temp_tex)
    g_res\ecaterina_fire_sound = loadgsound("sfx\ecaterina\fire.wav", 1, 1)
    g_res\ecaterina_hit_sound = loadgsound("sfx\ecaterina\hit.wav", 1, 1)
    g_res\ecaterina_charge_life_sound = loadgsound("sfx\ecaterina\chargelife.wav", 1, 1)
    g_res\ecaterina_mana_charge_sound = loadgsound("sfx\ecaterina\manacharge.wav", 1, 1)
    loopgsound(g_res\ecaterina_mana_charge_sound)
    g_res\teodor_mesh = LoadAnimMesh("gfx\avatars\teodor.b3d", 0)
    ExtractAnimSeq(g_res\teodor_mesh, 1, 60, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 61, 81, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 82, 122, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 123, 135, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 141, 157, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 159, 169, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 170, 180, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 181, 194, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 195, 205, 0)
    ExtractAnimSeq(g_res\teodor_mesh, 206, 242, 0)
    EntityType(g_res\teodor_mesh, 4, 0)
    EntityRadius(g_res\teodor_mesh, 0.85000002)
    EntityBox(g_res\teodor_mesh, -0.338833, -0.64999998, -0.44999999, 0.44549999, 1.1833301, 0.55000001)
    HideEntity(g_res\teodor_mesh)
    g_res\teodor_pain_sounds(0) = loadgsound("sfx\teodor\pain1.wav", 1, 1)
    g_res\teodor_pain_sounds(1) = loadgsound("sfx\teodor\pain2.wav", 1, 1)
    g_res\teodor_pain_sounds(2) = loadgsound("sfx\teodor\pain3.wav", 1, 1)
    g_res\teodor_dead_sound = loadgsound("sfx\teodor\dead.wav", 1, 1)
    g_res\teodor_breath_sound = loadgsound("sfx\teodor\breath.wav", 1, 1)
    g_res\teodor_jump_up_sounds(0) = loadgsound("sfx\teodor\jumpshortup.wav", 1, 1)
    g_res\teodor_jump_up_sounds(1) = loadgsound("sfx\teodor\jumpnormalup.wav", 1, 1)
    g_res\teodor_jump_up_sounds(2) = loadgsound("sfx\teodor\jumplongup.wav", 1, 1)
    g_res\teodor_jump_down_sounds(0) = loadgsound("sfx\teodor\jumpshortdown.wav", 1, 1)
    g_res\teodor_jump_down_sounds(1) = loadgsound("sfx\teodor\jumpnormaldown.wav", 1, 1)
    g_res\teodor_jump_down_sounds(2) = loadgsound("sfx\teodor\jumplongdown.wav", 1, 1)
    g_res\teodor_respawn_sounds(0) = loadgsound("sfx\teodor\respawn1.wav", 1, 1)
    g_res\teodor_respawn_sounds(1) = loadgsound("sfx\teodor\respawn2.wav", 1, 1)
    g_res\teodor_respawn_sounds(2) = loadgsound("sfx\teodor\respawn3.wav", 1, 1)
    g_res\teodor_shield_up_sound = loadgsound("sfx\teodor\ShieldUp.wav", 1, 1)
    g_res\teodor_shield_mesh = LoadMesh("gfx\avatars\shield.b3d", 0)
    EntityShininess(g_res\teodor_shield_mesh, 0.60000002)
    NameEntity(g_res\teodor_shield_mesh, "shield")
    shield_energy_mesh = LoadMesh("gfx\avatars\shield_energy.b3d", g_res\teodor_shield_mesh)
    EntityAlpha(shield_energy_mesh, 0.60000002)
    EntityFX(shield_energy_mesh, 17)
    EntityBlend(shield_energy_mesh, 3)
    temp_tex = LoadTexture("gfx\avatars\shield_energy.jpg", 73)
    EntityTexture(shield_energy_mesh, temp_tex, 0, 0)
    NameEntity(shield_energy_mesh, "shieldenergy")
    EntityType(shield_energy_mesh, 7, 0)
    FreeTexture(temp_tex)
    shield_col_pivot = CreatePivot(shield_energy_mesh)
    NameEntity(shield_col_pivot, "shieldcol")
    RotateEntity(shield_col_pivot, -10.0, 0.0, -25.0, 1)
    EntityType(shield_col_pivot, 8, 0)
    EntityBox(shield_col_pivot, 0.016000001, -0.766666, -0.73666602, 0.62, 1.20667, 1.72333)
    HideEntity(g_res\teodor_shield_mesh)
    prev_dir = CurrentDir()
    ChangeDir("gfx")
    g_res\font_bold = LoadFont("flora.ttf", 20, 1, 0, 0)
    ChangeDir(prev_dir)
    g_res\font_regular = LoadFont("flora.ttf", 18, 0, 0, 0)
    SetFont(g_res\font_regular)
    g_res\screen_message_sound = loadgsound("sfx\shared\scrmessage.wav", 0, 1)
    g_res\eyes_sprite = LoadSprite("gfx\eyes.png", 1, 0)
    EntityFX(g_res\eyes_sprite, 1)
    EntityBlend(g_res\eyes_sprite, 3)
    EntityAutoFade(g_res\eyes_sprite, 25.0, 30.0)
    HideEntity(g_res\eyes_sprite)
    g_res\move_target_sprite = LoadSprite("gfx\mvtarget.png", 9, 0)
    ScaleSprite(g_res\move_target_sprite, 0.5, 0.5)
    SpriteViewMode(g_res\move_target_sprite, 2)
    EntityBlend(g_res\move_target_sprite, 3)
    EntityFX(g_res\move_target_sprite, 9)
    g_res\anchor_sprite = LoadSprite("gfx\anchor.png", 9, 0)
    EntityFX(g_res\anchor_sprite, 9)
    ScaleSprite(g_res\anchor_sprite, 0.2, 0.2)
    EntityAlpha(g_res\anchor_sprite, 0.0)
    HandleSprite(g_res\anchor_sprite, 0.0, -2.0)
    g_res\select_avatar_sound = loadgsound("sfx\shared\selavatar.wav", 0, 1)
    g_res\end_level_sound = loadgsound("sfx\shared\endlevel.wav", 0, 1)
    g_res\walk_run_sound = loadgsound("sfx\shared\walk_run.wav", 1, 1)
    loopgsound(g_res\walk_run_sound)
    Return 0
End Function

; === _ffreeresources @ 0x0644d0 (1856 B) ===
Function freeresources()
    If g_res <> Null
        FreeEntity(g_res\petru_mesh)
        freegsound(g_res\petru_pain_sounds(0))
        freegsound(g_res\petru_pain_sounds(1))
        freegsound(g_res\petru_pain_sounds(2))
        freegsound(g_res\petru_dead_sound)
        freegsound(g_res\petru_breath_sound)
        freegsound(g_res\petru_jump_up_sounds(0))
        freegsound(g_res\petru_jump_up_sounds(1))
        freegsound(g_res\petru_jump_up_sounds(2))
        freegsound(g_res\petru_jump_down_sounds(0))
        freegsound(g_res\petru_jump_down_sounds(1))
        freegsound(g_res\petru_jump_down_sounds(2))
        freegsound(g_res\petru_respawn_sounds(0))
        freegsound(g_res\petru_respawn_sounds(1))
        freegsound(g_res\petru_respawn_sounds(2))
        FreeEntity(g_res\petru_crossbow_mesh)
        FreeEntity(g_res\firebolt_mesh)
        freegsound(g_res\petru_fire_sound)
        FreeEntity(g_res\ecaterina_mesh)
        freegsound(g_res\ecaterina_pain_sounds(0))
        freegsound(g_res\ecaterina_pain_sounds(1))
        freegsound(g_res\ecaterina_pain_sounds(2))
        freegsound(g_res\ecaterina_dead_sound)
        freegsound(g_res\ecaterina_breath_sound)
        freegsound(g_res\ecaterina_jump_up_sounds(0))
        freegsound(g_res\ecaterina_jump_up_sounds(1))
        freegsound(g_res\ecaterina_jump_up_sounds(2))
        freegsound(g_res\ecaterina_jump_down_sounds(0))
        freegsound(g_res\ecaterina_jump_down_sounds(1))
        freegsound(g_res\ecaterina_jump_down_sounds(2))
        freegsound(g_res\ecaterina_respawn_sounds(0))
        freegsound(g_res\ecaterina_respawn_sounds(1))
        freegsound(g_res\ecaterina_respawn_sounds(2))
        FreeEntity(g_res\mana_sprite)
        FreeEntity(g_res\manabolt_mesh)
        freegsound(g_res\ecaterina_fire_sound)
        freegsound(g_res\ecaterina_hit_sound)
        freegsound(g_res\ecaterina_charge_life_sound)
        freegsound(g_res\ecaterina_mana_charge_sound)
        FreeEntity(g_res\teodor_mesh)
        freegsound(g_res\teodor_pain_sounds(0))
        freegsound(g_res\teodor_pain_sounds(1))
        freegsound(g_res\teodor_pain_sounds(2))
        freegsound(g_res\teodor_dead_sound)
        freegsound(g_res\teodor_breath_sound)
        freegsound(g_res\teodor_jump_up_sounds(0))
        freegsound(g_res\teodor_jump_up_sounds(1))
        freegsound(g_res\teodor_jump_up_sounds(2))
        freegsound(g_res\teodor_jump_down_sounds(0))
        freegsound(g_res\teodor_jump_down_sounds(1))
        freegsound(g_res\teodor_jump_down_sounds(2))
        freegsound(g_res\teodor_respawn_sounds(0))
        freegsound(g_res\teodor_respawn_sounds(1))
        freegsound(g_res\teodor_respawn_sounds(2))
        freegsound(g_res\teodor_shield_up_sound)
        FreeEntity(g_res\teodor_shield_mesh)
        FreeFont(g_res\font_regular)
        FreeFont(g_res\font_bold)
        freegsound(g_res\screen_message_sound)
        FreeEntity(g_res\eyes_sprite)
        FreeEntity(g_res\move_target_sprite)
        FreeEntity(g_res\anchor_sprite)
        freegsound(g_res\select_avatar_sound)
        freegsound(g_res\end_level_sound)
        Delete g_res
        g_res = Null
    EndIf
    Return
End Function

; === _ffreemapresources @ 0x064c10 (1952 B) ===
Function freemapresources()
    If g_res\spitplant_mesh <> 0
        FreeEntity(g_res\spitplant_mesh)
        g_res\spitplant_mesh = 0
        FreeEntity(g_res\spitslime_mesh)
        FreeEntity(g_res\spitslime_sprite)
        freegsound(g_res\spitplant_shot_sounds(0))
        freegsound(g_res\spitplant_shot_sounds(1))
        freegsound(g_res\spitplant_fire_sounds(0))
        freegsound(g_res\spitplant_fire_sounds(1))
        freegsound(g_res\spitplant_laugh_sound)
    EndIf
    If g_res\magic_tree_mesh <> 0
        FreeEntity(g_res\magic_tree_mesh)
        g_res\magic_tree_mesh = 0
        freegsound(g_res\magic_tree_hit_sound)
    EndIf
    If g_res\falling_rock_mesh <> 0
        FreeEntity(g_res\falling_rock_mesh)
        freegsound(g_res\falling_rock_hit_sound)
        g_res\falling_rock_mesh = 0
    EndIf
    If g_res\ghost_mesh <> 0
        freegsound(g_res\ghost_spawn_sound)
        freegsound(g_res\ghost_die_sound)
        freegsound(g_res\ghost_hurt_sound)
        freegsound(g_res\ghost_attack_sound)
        g_res\ghost_mesh = 0
    EndIf
    If g_res\zombie_mesh <> 0
        FreeEntity(g_res\zombie_mesh)
        freegsound(g_res\zombie_spawn_sound)
        freegsound(g_res\zombie_die_sound)
        freegsound(g_res\zombie_hurt_sound)
        freegsound(g_res\zombie_attack_sound)
        g_res\zombie_mesh = 0
    EndIf
    If g_res\glass_piece_sprite <> 0
        FreeEntity(g_res\glass_piece_sprite)
        freegsound(g_res\glass_break_sound)
        g_res\glass_piece_sprite = 0
    EndIf
    If g_res\batdemon_mesh <> 0
        FreeEntity(g_res\batdemon_mesh)
        freegsound(g_res\batdemon_idle_sounds(0))
        freegsound(g_res\batdemon_idle_sounds(0))
        freegsound(g_res\batdemon_die_sound)
        freegsound(g_res\batdemon_hurt_sounds(0))
        freegsound(g_res\batdemon_hurt_sounds(1))
        freegsound(g_res\batdemon_hurt_sounds(2))
        freegsound(g_res\batdemon_attack_sounds(0))
        freegsound(g_res\batdemon_attack_sounds(1))
        g_res\batdemon_mesh = 0
    EndIf
    If g_res\vlad_mesh <> 0
        FreeEntity(g_res\vlad_mesh)
        freegsound(g_res\vlad_idle_sounds(0))
        freegsound(g_res\vlad_idle_sounds(0))
        freegsound(g_res\vlad_die_sound)
        freegsound(g_res\vlad_hurt_sounds(0))
        freegsound(g_res\vlad_hurt_sounds(1))
        freegsound(g_res\vlad_hurt_sounds(2))
        freegsound(g_res\vlad_fire_sounds(0))
        freegsound(g_res\vlad_fire_sounds(1))
        g_res\vlad_mesh = 0
    EndIf
    If g_res\fireball_mesh <> 0
        FreeEntity(g_res\fireball_mesh)
        freegsound(g_res\fireball_hit_sound)
        freegsound(g_res\fireball_shot_sound)
        g_res\fireball_mesh = 0
    EndIf
    If g_res\smoke_sprite <> 0
        FreeEntity(g_res\smoke_sprite)
        g_res\smoke_sprite = 0
    EndIf
    If g_res\fire_sprite <> 0
        FreeEntity(g_res\fire_sprite)
        g_res\fire_sprite = 0
    EndIf
    If g_res\homing_bat_texture <> 0
        FreeTexture(g_res\homing_bat_texture)
        g_res\homing_bat_texture = 0
    EndIf
    Return
End Function

; === _fgetspitplantmesh @ 0x0653b0 (1152 B) ===
Function getspitplantmesh()
    If g_res\spitplant_mesh = 0
        g_res\spitplant_mesh = LoadAnimMesh("gfx\avatars\spitplant.b3d", 0)
        ExtractAnimSeq(g_res\spitplant_mesh, 1, 131, 0)
        ExtractAnimSeq(g_res\spitplant_mesh, 132, 174, 0)
        EntityType(g_res\spitplant_mesh, 3, 0)
        EntityRadius(g_res\spitplant_mesh, 0.5)
        HideEntity(g_res\spitplant_mesh)
        g_res\spitslime_mesh = LoadMesh("gfx\avatars\spitslime.b3d", 0)
        EntityAlpha(g_res\spitslime_mesh, 0.80000001)
        EntityType(g_res\spitslime_mesh, 6, 0)
        HideEntity(g_res\spitslime_mesh)
        EntityRadius(g_res\spitslime_mesh, 0.40000001)
        g_res\spitslime_sprite = LoadSprite("gfx\avatars\spitslimesprite.png", 11, 0)
        SpriteViewMode(g_res\spitslime_sprite, 4)
        EntityFX(g_res\spitslime_sprite, 1)
        HideEntity(g_res\spitslime_sprite)
        g_res\spitplant_shot_sounds(0) = loadgsound("sfx\spitplant\shot_1.wav", 1, 1)
        g_res\spitplant_shot_sounds(1) = loadgsound("sfx\spitplant\shot_2.wav", 1, 1)
        g_res\spitplant_fire_sounds(0) = loadgsound("sfx\spitplant\fire_1.wav", 1, 1)
        g_res\spitplant_fire_sounds(1) = loadgsound("sfx\spitplant\fire_2.wav", 1, 1)
        g_res\spitplant_laugh_sound = loadgsound("sfx\spitplant\laugh.wav", 1, 1)
    EndIf
    Return g_res\spitplant_mesh
End Function

; === _fgetmagictreemesh @ 0x065830 (432 B) ===
Function getmagictreemesh()
    If g_res\magic_tree_mesh = 0
        g_res\magic_tree_mesh = LoadAnimMesh("gfx\avatars\magic_tree.b3d", 0)
        ExtractAnimSeq(g_res\magic_tree_mesh, 1, 1, 0)
        ExtractAnimSeq(g_res\magic_tree_mesh, 12, 72, 0)
        EntityType(g_res\magic_tree_mesh, 3, 0)
        EntityRadius(g_res\magic_tree_mesh, 0.5)
        HideEntity(g_res\magic_tree_mesh)
        g_res\magic_tree_hit_sound = loadgsound("sfx\magictree\hit.wav", 1, 1)
    EndIf
    Return g_res\magic_tree_mesh
End Function

; === _fgetfallingrockmesh @ 0x0659e0 (480 B) ===
Function getfallingrockmesh()
    If g_res\falling_rock_mesh = 0
        g_res\falling_rock_mesh = LoadMesh("gfx\fallingrock.b3d", 0)
        EntityType(g_res\falling_rock_mesh, 6, 0)
        EntityRadius(g_res\falling_rock_mesh, 0.80000001)
        HideEntity(g_res\falling_rock_mesh)
        g_res\rock_fragment_sprite = LoadSprite("gfx\rockfragment.png", 11, 0)
        SpriteViewMode(g_res\rock_fragment_sprite, 1)
        HideEntity(g_res\rock_fragment_sprite)
        g_res\falling_rock_hit_sound = loadgsound("sfx\mine\fallingrock_hit.wav", 1, 1)
    EndIf
    Return g_res\falling_rock_mesh
End Function

; === _fgetghostmesh @ 0x065bc0 (944 B) ===
Function getghostmesh()
    If g_res\ghost_mesh = 0
        g_res\ghost_spawn_sound = loadgsound("sfx\ghost\spawn.wav", 1, 1)
        g_res\ghost_die_sound = loadgsound("sfx\ghost\die.wav", 1, 1)
        g_res\ghost_hurt_sound = loadgsound("sfx\ghost\hurt.wav", 1, 1)
        g_res\ghost_attack_sound = loadgsound("sfx\ghost\attack.wav", 1, 1)
    EndIf
    g_res\ghost_mesh = LoadAnimMesh("gfx\avatars\ghost.b3d", 0)
    ExtractAnimSeq(g_res\ghost_mesh, 1, 80, 0)
    ExtractAnimSeq(g_res\ghost_mesh, 81, 121, 0)
    ExtractAnimSeq(g_res\ghost_mesh, 122, 150, 0)
    ExtractAnimSeq(g_res\ghost_mesh, 151, 194, 0)
    ExtractAnimSeq(g_res\ghost_mesh, 195, 250, 0)
    ExtractAnimSeq(g_res\ghost_mesh, 251, 297, 0)
    EntityType(g_res\ghost_mesh, 9, 0)
    EntityRadius(g_res\ghost_mesh, 0.62)
    EntityPickMode(g_res\ghost_mesh, 1, 0)
    EntityBlend(g_res\ghost_mesh, 3)
    HideEntity(g_res\ghost_mesh)
    Return g_res\ghost_mesh
End Function

; === _fgetzombiemesh @ 0x065f70 (976 B) ===
Function getzombiemesh()
    If g_res\zombie_mesh = 0
        g_res\zombie_mesh = LoadAnimMesh("gfx\avatars\zombie.b3d", 0)
        ExtractAnimSeq(g_res\zombie_mesh, 1, 200, 0)
        ExtractAnimSeq(g_res\zombie_mesh, 201, 241, 0)
        ExtractAnimSeq(g_res\zombie_mesh, 242, 257, 0)
        ExtractAnimSeq(g_res\zombie_mesh, 258, 314, 0)
        ExtractAnimSeq(g_res\zombie_mesh, 315, 358, 0)
        ExtractAnimSeq(g_res\zombie_mesh, 359, 395, 0)
        EntityType(g_res\zombie_mesh, 3, 0)
        EntityRadius(g_res\zombie_mesh, 0.62)
        EntityBox(g_res\zombie_mesh, -0.166667, -0.57999998, -0.2, 0.313333, 0.86333299, 0.33000001)
        EntityPickMode(g_res\zombie_mesh, 1, 0)
        HideEntity(g_res\zombie_mesh)
        g_res\zombie_spawn_sound = loadgsound("sfx\zombie\spawn.wav", 1, 1)
        g_res\zombie_die_sound = loadgsound("sfx\zombie\die.wav", 1, 1)
        g_res\zombie_hurt_sound = loadgsound("sfx\zombie\hurt.wav", 1, 1)
        g_res\zombie_attack_sound = loadgsound("sfx\zombie\attack.wav", 1, 1)
    EndIf
    Return g_res\zombie_mesh
End Function

; === _fgetbatdemonmesh @ 0x066340 (1216 B) ===
Function getbatdemonmesh()
    If g_res\batdemon_mesh = 0
        g_res\batdemon_mesh = LoadAnimMesh("gfx\avatars\batmonster.b3d", 0)
        ExtractAnimSeq(g_res\batdemon_mesh, 1, 48, 0)
        ExtractAnimSeq(g_res\batdemon_mesh, 49, 97, 0)
        ExtractAnimSeq(g_res\batdemon_mesh, 98, 110, 0)
        ExtractAnimSeq(g_res\batdemon_mesh, 111, 135, 0)
        ExtractAnimSeq(g_res\batdemon_mesh, 136, 245, 0)
        EntityType(g_res\batdemon_mesh, 3, 0)
        EntityRadius(g_res\batdemon_mesh, 1.2)
        EntityPickMode(g_res\batdemon_mesh, 1, 0)
        HideEntity(g_res\batdemon_mesh)
        g_res\batdemon_idle_sounds(0) = loadgsound("sfx\batdemon\attack_1.wav", 1, 1)
        g_res\batdemon_idle_sounds(1) = loadgsound("sfx\batdemon\attack_2.wav", 1, 1)
        g_res\batdemon_die_sound = loadgsound("sfx\batdemon\die.wav", 1, 1)
        g_res\batdemon_hurt_sounds(0) = loadgsound("sfx\batdemon\hurt_1.wav", 1, 1)
        g_res\batdemon_hurt_sounds(1) = loadgsound("sfx\batdemon\hurt_2.wav", 1, 1)
        g_res\batdemon_hurt_sounds(2) = loadgsound("sfx\batdemon\hurt_3.wav", 1, 1)
        g_res\batdemon_attack_sounds(0) = loadgsound("sfx\batdemon\attack_1.wav", 1, 1)
        g_res\batdemon_attack_sounds(1) = loadgsound("sfx\batdemon\attack_2.wav", 1, 1)
    EndIf
    Return g_res\batdemon_mesh
End Function

; === _fgetvladmesh @ 0x066800 (1216 B) ===
Function getvladmesh()
    If g_res\vlad_mesh = 0
        g_res\vlad_mesh = LoadAnimMesh("gfx\avatars\vlad.b3d", 0)
        ExtractAnimSeq(g_res\vlad_mesh, 1, 100, 0)
        ExtractAnimSeq(g_res\vlad_mesh, 101, 200, 0)
        ExtractAnimSeq(g_res\vlad_mesh, 210, 240, 0)
        ExtractAnimSeq(g_res\vlad_mesh, 241, 254, 0)
        ExtractAnimSeq(g_res\vlad_mesh, 255, 300, 0)
        EntityType(g_res\vlad_mesh, 3, 0)
        EntityRadius(g_res\vlad_mesh, 1.2)
        EntityPickMode(g_res\vlad_mesh, 1, 0)
        HideEntity(g_res\vlad_mesh)
        g_res\vlad_idle_sounds(0) = loadgsound("sfx\vlad\idle_1.wav", 1, 1)
        g_res\vlad_idle_sounds(1) = loadgsound("sfx\vlad\idle_2.wav", 1, 1)
        g_res\vlad_die_sound = loadgsound("sfx\vlad\die.wav", 1, 1)
        g_res\vlad_hurt_sounds(0) = loadgsound("sfx\vlad\hurt_1.wav", 1, 1)
        g_res\vlad_hurt_sounds(1) = loadgsound("sfx\vlad\hurt_2.wav", 1, 1)
        g_res\vlad_hurt_sounds(2) = loadgsound("sfx\vlad\hurt_3.wav", 1, 1)
        g_res\vlad_fire_sounds(0) = loadgsound("sfx\vlad\fire_1.wav", 1, 1)
        g_res\vlad_fire_sounds(1) = loadgsound("sfx\vlad\fire_2.wav", 1, 1)
    EndIf
    Return g_res\vlad_mesh
End Function

; === _fgetfireballmesh @ 0x066cc0 (656 B) ===
Function getfireballmesh()
    Local fireball_tex
    If g_res\fireball_mesh = 0
        g_res\fireball_mesh = CreateSphere(4, 0)
        fireball_tex = LoadTexture("gfx\fireball.jpg", 9)
        EntityTexture(g_res\fireball_mesh, fireball_tex, 0, 0)
        ScaleMesh(g_res\fireball_mesh, 0.2, 0.2, 0.2)
        EntityFX(g_res\fireball_mesh, 1)
        EntityRadius(g_res\fireball_mesh, 0.2)
        EntityAlpha(g_res\fireball_mesh, 0.1)
        EntityBlend(g_res\fireball_mesh, 2)
        HideEntity(g_res\fireball_mesh)
        EntityType(g_res\fireball_mesh, 6, 0)
        FreeTexture(fireball_tex)
        g_res\fireball_hit_sound = loadgsound("sfx\shared\fireballhit.wav", 1, 1)
        g_res\fireball_shot_sound = loadgsound("sfx\shared\fireballshot.wav", 1, 1)
    EndIf
    Return g_res\fireball_mesh
End Function

; === _fgetfiresprite1 @ 0x066f50 (192 B) ===
Function getfiresprite1()
    If g_res\fire_sprite = 0
        g_res\fire_sprite = LoadSprite("gfx\fire.png", 11, 0)
        HideEntity(g_res\fire_sprite)
    EndIf
    Return g_res\fire_sprite
End Function

; === _fgetsmokesprite @ 0x067010 (192 B) ===
Function getsmokesprite()
    If g_res\smoke_sprite = 0
        g_res\smoke_sprite = LoadSprite("gfx\smoke.png", 11, 0)
        HideEntity(g_res\smoke_sprite)
    EndIf
    Return g_res\smoke_sprite
End Function

; === _fgethomingbattexture @ 0x0670d0 (176 B) ===
Function gethomingbattexture()
    If g_res\homing_bat_texture = 0
        g_res\homing_bat_texture = LoadAnimTexture("gfx\bat_fly.png", 269, 64, 64, 0, 4)
    EndIf
    Return g_res\homing_bat_texture
End Function

; === _fgetglasspiecesprite @ 0x067180 (304 B) ===
Function getglasspiecesprite()
    If g_res\glass_piece_sprite = 0
        g_res\glass_piece_sprite = LoadSprite("gfx\glasspiece.png", 11, 0)
        EntityFX(g_res\glass_piece_sprite, 17)
        HideEntity(g_res\glass_piece_sprite)
        g_res\glass_break_sound = loadgsound("sfx\bighall\glassbreak.wav", 1, 1)
    EndIf
    Return g_res\glass_piece_sprite
End Function

; === _fspawneffectent @ 0x0672b0 (192 B) ===
Function spawneffectent(entity)
    spawneffect(EntityX(entity, 1), EntityY(entity, 1), EntityZ(entity, 1))
    Return 0
End Function

; === _fspawneffect @ 0x067370 (784 B) ===
Function spawneffect(x#, y#, z#)
    Local emitter.temitter*
    Local particle_def.tparticle_def*
    emitter = createemitter(0, 0)
    PositionEntity(emitter\parent, x, y, z, 0)
    particle_def = emittergetparticledef(emitter)
    particledefentity(particle_def, g_res\mana_sprite)
    particledefsizes(particle_def, 1.2, 1.4, 0.5, 0.80000001)
    particledefcolors(particle_def, 255.0, 255.0, 255.0, 10.0, 10.0, 10.0)
    particledeflifes(particle_def, 1.0, 1.2)
    particledefalphas(particle_def, 0.89999998, 0.0)
    particledefdamping(particle_def, 0.1)
    particledefchaos(particle_def, 0.30000001)
    emittersetrate(emitter, 40.0)
    emittersetposoffset(emitter, 0.0, 0.0, 0.0, 0.2, 1.0, 0.2)
    emittersetspeedoffset(emitter, 0.0, 0.0, 0.0, 0.30000001, 0.1, 0.30000001)
    emittersetglobalspeed(emitter, 0.0, 3.5, 0.0)
    emittersetvelocity(emitter, 0.0, 0.0, 0.0)
    emitterplay(emitter, 0.5, 0)
    Return 0
End Function
