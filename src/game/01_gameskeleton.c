/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 01_gameskeleton (functions 1..7) */
#include "vog_funcs.h"

/* _frungame @ 0x000a40 (1424 B) */
void _frungame(int32_t target_fps, int32_t use_tween, int32_t use_update_world, int32_t use_render_world) {
    (void)target_fps;
    (void)use_tween;
    (void)use_update_world;
    (void)use_render_world;
    int32_t effective_fps = 0;
    (void)effective_fps;
    int32_t elapsed_ms = 0;
    (void)elapsed_ms;
    int32_t num_ticks = 0;
    (void)num_ticks;
    int32_t tick = 0;
    (void)tick;
    int32_t do_tween = 0;
    (void)do_tween;
    int32_t fps_elapsed_ms = 0;
    (void)fps_elapsed_ms;
    (_vg_gameskeleton)->end_game = 0;
    (_vg_gameskeleton)->target_fps = target_fps;
    (_vg_gameskeleton)->use_tween = use_tween;
    (_vg_gameskeleton)->use_update_world = use_update_world;
    (_vg_gameskeleton)->use_render_world = use_render_world;
    (_vg_gameskeleton)->game_speed = 1.0f;
    (_vg_gameskeleton)->frame_period = 1000 / (_vg_gameskeleton)->target_fps;
    (_vg_gameskeleton)->frame_time = _fmillisecs() - (_vg_gameskeleton)->frame_period;
    (_vg_gameskeleton)->fps_timer = (float)(_fmillisecs());
    (_vg_gameskeleton)->frame_count = 0;
    _vg_fdeltatime = 1.0f / (float)((_vg_gameskeleton)->target_fps);
    _vg_ideltatime = 1000 / (_vg_gameskeleton)->target_fps;
    while ((_vg_gameskeleton)->end_game == 0) {
        effective_fps = bb_f2i(((float)((_vg_gameskeleton)->target_fps) * (_vg_gameskeleton)->game_speed));
        (_vg_gameskeleton)->frame_period = 1000 / effective_fps;
        elapsed_ms = 0;
        do {
            elapsed_ms = _fmillisecs() - (_vg_gameskeleton)->frame_time;
        } while (elapsed_ms == 0);
        num_ticks = elapsed_ms / (_vg_gameskeleton)->frame_period;
        if ((_vg_gameskeleton)->use_tween != 0) {
            (_vg_gameskeleton)->tween = (float)(__bbMod(elapsed_ms, (_vg_gameskeleton)->frame_period)) / (float)((_vg_gameskeleton)->frame_period);
        } else {
            (_vg_gameskeleton)->tween = 1.0f;
        }
        for (tick = 1; tick <= num_ticks; tick = tick + 1) {
            (_vg_gameskeleton)->frame_time = (_vg_gameskeleton)->frame_time + (_vg_gameskeleton)->frame_period;
            (void)_fupdateappnotween();
            do_tween = 0;
            if (((tick == num_ticks) & (_vg_gameskeleton)->use_tween) != 0) {
                do_tween = 1;
                _fcaptureworld();
            }
            (void)_fupdateapp(do_tween);
            if ((_vg_gameskeleton)->use_update_world != 0) {
                _fupdateworld(_vg_fdeltatime);
            }
            if ((_vg_gameskeleton)->resume_flag != 0) {
                (_vg_gameskeleton)->resume_flag = 0;
                break;
            }
        }
        if ((_vg_gameskeleton)->use_render_world != 0) {
            if ((_vg_gameskeleton)->use_tween != 0) {
                _frenderworld((_vg_gameskeleton)->tween);
            } else {
                _frenderworld(1.0f);
            }
        }
        (_vg_gameskeleton)->frame_count = (_vg_gameskeleton)->frame_count + 1;
        fps_elapsed_ms = bb_f2i(((float)(_fmillisecs()) - (_vg_gameskeleton)->fps_timer));
        if (fps_elapsed_ms > 1000) {
            (_vg_gameskeleton)->avg_fps = (float)((_vg_gameskeleton)->frame_count);
            (_vg_gameskeleton)->fps_timer = (float)(_fmillisecs());
            (_vg_gameskeleton)->frame_count = 0;
        } else {
            (_vg_gameskeleton)->cur_fps = (float)((_vg_gameskeleton)->frame_count) / ((float)(fps_elapsed_ms) / 1000.0f);
        }
        (void)_fupdatescreen();
        if (((_vg_gameskeleton)->use_render_world & ((_vg_gameskeleton)->end_game == 0)) != 0) {
            _fflip(1);
        }
    }
    return;
}

/* _fgetavgfps @ 0x000fd0 (64 B) */
float _fgetavgfps(void) {
    return (_vg_gameskeleton)->avg_fps;
}

/* _fgetcurfps @ 0x001010 (64 B) */
int32_t _fgetcurfps(void) {
    return bb_f2i((_vg_gameskeleton)->cur_fps);
}

/* _fgamesetfps @ 0x001050 (128 B) */
int32_t _fgamesetfps(int32_t target_fps) {
    (void)target_fps;
    (_vg_gameskeleton)->target_fps = target_fps;
    _vg_fdeltatime = 1.0f / (float)((_vg_gameskeleton)->target_fps);
    _vg_ideltatime = 1000 / (_vg_gameskeleton)->target_fps;
    return 0;
}

/* _fresumegame @ 0x0010d0 (144 B) */
int32_t _fresumegame(void) {
    if ((_vg_gameskeleton)->target_fps != 0) {
        (_vg_gameskeleton)->frame_time = _fmillisecs() - (1000 / (_vg_gameskeleton)->target_fps);
        (_vg_gameskeleton)->resume_flag = 1;
    }
    return 0;
}

/* _fendgame @ 0x001160 (48 B) */
int32_t _fendgame(void) {
    (_vg_gameskeleton)->end_game = 1;
    return 0;
}

/* _fsetgamespeed @ 0x001190 (48 B) */
void _fsetgamespeed(float game_speed) {
    (void)game_speed;
    (_vg_gameskeleton)->game_speed = game_speed;
    return;
}
