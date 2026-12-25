; Auto-lifted from vog.exe RT_RCDATA/1111 — module 01_gameskeleton (functions 1..7)

; === _frungame @ 0x000a40 (1424 B) ===
Function rungame(target_fps, use_tween, use_update_world, use_render_world)
    Local effective_fps
    Local elapsed_ms
    Local num_ticks
    Local tick
    Local do_tween
    Local fps_elapsed_ms
    g_gameskeleton\end_game = 0
    g_gameskeleton\target_fps = target_fps
    g_gameskeleton\use_tween = use_tween
    g_gameskeleton\use_update_world = use_update_world
    g_gameskeleton\use_render_world = use_render_world
    g_gameskeleton\game_speed = 1.0
    g_gameskeleton\frame_period = 1000 / g_gameskeleton\target_fps
    g_gameskeleton\frame_time = MilliSecs() - g_gameskeleton\frame_period
    g_gameskeleton\fps_timer = Float(MilliSecs())
    g_gameskeleton\frame_count = 0
    g_fdeltatime = 1.0 / Float(g_gameskeleton\target_fps)
    g_ideltatime = 1000 / g_gameskeleton\target_fps
    While g_gameskeleton\end_game = 0
        effective_fps = Int((Float(g_gameskeleton\target_fps) * g_gameskeleton\game_speed))
        g_gameskeleton\frame_period = 1000 / effective_fps
        elapsed_ms = 0
        Repeat
            elapsed_ms = MilliSecs() - g_gameskeleton\frame_time
        Until elapsed_ms <> 0
        num_ticks = elapsed_ms / g_gameskeleton\frame_period
        If g_gameskeleton\use_tween <> 0
            g_gameskeleton\tween = Float((elapsed_ms Mod g_gameskeleton\frame_period)) / Float(g_gameskeleton\frame_period)
        Else
            g_gameskeleton\tween = 1.0
        EndIf
        For tick = 1 To num_ticks
            g_gameskeleton\frame_time = g_gameskeleton\frame_time + g_gameskeleton\frame_period
            updateappnotween()
            do_tween = 0
            If ((tick = num_ticks) And g_gameskeleton\use_tween) <> 0
                do_tween = 1
                CaptureWorld()
            EndIf
            updateapp(do_tween)
            If g_gameskeleton\use_update_world <> 0
                UpdateWorld(g_fdeltatime)
            EndIf
            If g_gameskeleton\resume_flag <> 0
                g_gameskeleton\resume_flag = 0
                Exit
            EndIf
        Next
        If g_gameskeleton\use_render_world <> 0
            If g_gameskeleton\use_tween <> 0
                RenderWorld(g_gameskeleton\tween)
            Else
                RenderWorld(1.0)
            EndIf
        EndIf
        g_gameskeleton\frame_count = g_gameskeleton\frame_count + 1
        fps_elapsed_ms = Int((Float(MilliSecs()) - g_gameskeleton\fps_timer))
        If fps_elapsed_ms > 1000
            g_gameskeleton\avg_fps = Float(g_gameskeleton\frame_count)
            g_gameskeleton\fps_timer = Float(MilliSecs())
            g_gameskeleton\frame_count = 0
        Else
            g_gameskeleton\cur_fps = Float(g_gameskeleton\frame_count) / (Float(fps_elapsed_ms) / 1000.0)
        EndIf
        updatescreen()
        If (g_gameskeleton\use_render_world And (g_gameskeleton\end_game = 0)) <> 0
            Flip(1)
        EndIf
    Wend
    Return
End Function

; === _fgetavgfps @ 0x000fd0 (64 B) ===
Function getavgfps#()
    Return g_gameskeleton\avg_fps
End Function

; === _fgetcurfps @ 0x001010 (64 B) ===
Function getcurfps()
    Return Int(g_gameskeleton\cur_fps)
End Function

; === _fgamesetfps @ 0x001050 (128 B) ===
Function gamesetfps(target_fps)
    g_gameskeleton\target_fps = target_fps
    g_fdeltatime = 1.0 / Float(g_gameskeleton\target_fps)
    g_ideltatime = 1000 / g_gameskeleton\target_fps
    Return 0
End Function

; === _fresumegame @ 0x0010d0 (144 B) ===
Function resumegame()
    If g_gameskeleton\target_fps <> 0
        g_gameskeleton\frame_time = MilliSecs() - (1000 / g_gameskeleton\target_fps)
        g_gameskeleton\resume_flag = 1
    EndIf
    Return 0
End Function

; === _fendgame @ 0x001160 (48 B) ===
Function endgame()
    g_gameskeleton\end_game = 1
    Return 0
End Function

; === _fsetgamespeed @ 0x001190 (48 B) ===
Function setgamespeed(game_speed#)
    g_gameskeleton\game_speed = game_speed
    Return
End Function
