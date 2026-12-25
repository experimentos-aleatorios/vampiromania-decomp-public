/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 04_particles (functions 21..54) */
#include "vog_funcs.h"

/* _fparticledefentity @ 0x002da0 (48 B) */
int32_t _fparticledefentity(struct _ttparticle_def * pdef, int32_t entity) {
    (void)pdef;
    (void)entity;
    (pdef)->entity = entity;
    return 0;
}

/* _fparticledefsizes @ 0x002dd0 (160 B) */
int32_t _fparticledefsizes(struct _ttparticle_def * pdef, float start_min, float start_max, float end_min, float end_max) {
    (void)pdef;
    (void)start_min;
    (void)start_max;
    (void)end_min;
    (void)end_max;
    ((pdef)->sizes[0])->min_val = start_min;
    ((pdef)->sizes[0])->max_val = start_max;
    ((pdef)->sizes[1])->min_val = end_min;
    ((pdef)->sizes[1])->max_val = end_max;
    return 0;
}

/* _fparticledefcolors @ 0x002e70 (240 B) */
int32_t _fparticledefcolors(struct _ttparticle_def * pdef, float start_r, float start_g, float start_b, float end_r, float end_g, float end_b) {
    (void)pdef;
    (void)start_r;
    (void)start_g;
    (void)start_b;
    (void)end_r;
    (void)end_g;
    (void)end_b;
    ((pdef)->colors[0])->r = start_r;
    ((pdef)->colors[0])->g = start_g;
    ((pdef)->colors[0])->b = start_b;
    ((pdef)->colors[1])->r = end_r;
    ((pdef)->colors[1])->g = end_g;
    ((pdef)->colors[1])->b = end_b;
    return 0;
}

/* _fparticledeflifes @ 0x002f60 (80 B) */
int32_t _fparticledeflifes(struct _ttparticle_def * pdef, float min_life, float max_life) {
    (void)pdef;
    (void)min_life;
    (void)max_life;
    ((pdef)->life_range)->min_val = min_life;
    ((pdef)->life_range)->max_val = max_life;
    return 0;
}

/* _fparticledefalphas @ 0x002fb0 (80 B) */
int32_t _fparticledefalphas(struct _ttparticle_def * pdef, float start_alpha, float end_alpha) {
    (void)pdef;
    (void)start_alpha;
    (void)end_alpha;
    (pdef)->alphas[0] = start_alpha;
    (pdef)->alphas[1] = end_alpha;
    return 0;
}

/* _fparticledefdamping @ 0x003000 (48 B) */
int32_t _fparticledefdamping(struct _ttparticle_def * pdef, float damping) {
    (void)pdef;
    (void)damping;
    (pdef)->damping = damping;
    return 0;
}

/* _fparticledefchaos @ 0x003030 (48 B) */
int32_t _fparticledefchaos(struct _ttparticle_def * pdef, float chaos) {
    (void)pdef;
    (void)chaos;
    (pdef)->chaos = chaos;
    return 0;
}

/* _fparticledefbounce @ 0x003060 (48 B) */
int32_t _fparticledefbounce(struct _ttparticle_def * pdef, float bounce) {
    (void)pdef;
    (void)bounce;
    (pdef)->bounce = bounce;
    return 0;
}

/* _fparticledefstrech @ 0x003090 (48 B) */
int32_t _fparticledefstrech(struct _ttparticle_def * pdef, float stretch) {
    (void)pdef;
    (void)stretch;
    (pdef)->stretch = stretch;
    return 0;
}

/* _fparticledefrotate @ 0x0030c0 (48 B) */
int32_t _fparticledefrotate(struct _ttparticle_def * pdef, int32_t rotate) {
    (void)pdef;
    (void)rotate;
    (pdef)->rotate = rotate;
    return 0;
}

/* _fcreateemitter @ 0x0030f0 (1744 B) */
struct _ttemitter * _fcreateemitter(int32_t parent, int32_t pool_size) {
    (void)parent;
    (void)pool_size;
    struct _ttemitter * _ret = NULL;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    int32_t i = 0;
    (void)i;
    __bbObjStore(&emitter, (BBObj *)((struct _ttemitter *)__bbObjNew(&_ttemitter_type)));
    __bbObjStore(&(emitter)->particle_def, (BBObj *)((struct _ttparticle_def *)__bbObjNew(&_ttparticle_def_type)));
    __bbObjStore(&(((emitter)->particle_def)->sizes[0]), (BBObj *)((struct _ttparticle_range *)__bbObjNew(&_ttparticle_range_type)));
    __bbObjStore(&(((emitter)->particle_def)->sizes[1]), (BBObj *)((struct _ttparticle_range *)__bbObjNew(&_ttparticle_range_type)));
    __bbObjStore(&(((emitter)->particle_def)->colors[0]), (BBObj *)((struct _ttparticle_color *)__bbObjNew(&_ttparticle_color_type)));
    __bbObjStore(&(((emitter)->particle_def)->colors[1]), (BBObj *)((struct _ttparticle_color *)__bbObjNew(&_ttparticle_color_type)));
    __bbObjStore(&((emitter)->particle_def)->life_range, (BBObj *)((struct _ttparticle_range *)__bbObjNew(&_ttparticle_range_type)));
    (void)_fparticledefsizes((emitter)->particle_def, 1.0f, 1.0f, 1.0f, 1.0f);
    (void)_fparticledefcolors((emitter)->particle_def, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f);
    (void)_fparticledeflifes((emitter)->particle_def, 1.0f, 1.0f);
    (void)_fparticledefalphas((emitter)->particle_def, 1.0f, 1.0f);
    (void)_fparticledefdamping((emitter)->particle_def, 0.0f);
    (void)_fparticledefchaos((emitter)->particle_def, 0.0f);
    (void)_fparticledefstrech((emitter)->particle_def, 1.0f);
    __bbObjStore(&(emitter)->pos_offset, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->pos_spread, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->speed_offset, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->speed_spread, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->velocity, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->global_speed, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    __bbObjStore(&(emitter)->prev_pos, (BBObj *)((struct _ttparticle_vector *)__bbObjNew(&_ttparticle_vector_type)));
    if (parent == 0) {
        parent = _fcreatepivot(0);
        (emitter)->owns_parent = 1;
    }
    (emitter)->parent = parent;
    (emitter)->spawn_pivot = _fcreatepivot(0);
    ((emitter)->prev_pos)->x = _fentityx((emitter)->parent, 1);
    ((emitter)->prev_pos)->y = _fentityy((emitter)->parent, 1);
    ((emitter)->prev_pos)->z = _fentityz((emitter)->parent, 1);
    (emitter)->state = 0;
    for (i = 0; i <= (pool_size - 1); i = i + 1) {
        __bbObjStore(&((emitter)->particles[i]), (BBObj *)((struct _ttparticle *)__bbObjNew(&_ttparticle_type)));
    }
    (emitter)->pool_size = pool_size;
    (emitter)->auto_velocity = 1;
    _ret = emitter;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
    return _ret;
}

/* _fupdateemitternotween @ 0x0037c0 (240 B) */
int32_t _fupdateemitternotween(struct _ttemitter * emitter, float dt) {
    (void)emitter;
    (void)dt;
    if ((emitter)->state == 1) {
        (emitter)->spawn_accum = (dt * (emitter)->rate) + (emitter)->spawn_accum;
        while ((emitter)->spawn_accum >= 1.0f) {
            (void)_fspawnnewparticle(emitter);
            (emitter)->spawn_accum = (emitter)->spawn_accum - 1.0f;
        }
    }
    return 0;
}

/* _fupdateemittertween @ 0x0038b0 (5072 B) */
int32_t _fupdateemittertween(struct _ttemitter * emitter, float dt) {
    (void)emitter;
    (void)dt;
    int32_t _ret = 0;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    int32_t last_idx = 0;
    (void)last_idx;
    int32_t i = 0;
    (void)i;
    struct _ttparticle * particle = NULL;
    (void)particle;
    float damp_factor = 0.0f;
    (void)damp_factor;
    float seek_dist = 0.0f;
    (void)seek_dist;
    float life_ratio = 0.0f;
    (void)life_ratio;
    float col_r = 0.0f;
    (void)col_r;
    float col_g = 0.0f;
    (void)col_g;
    float col_b = 0.0f;
    (void)col_b;
    float alpha = 0.0f;
    (void)alpha;
    float size = 0.0f;
    (void)size;
    int32_t cam_entity = 0;
    (void)cam_entity;
    float tform_x = 0.0f;
    (void)tform_x;
    float tform_y = 0.0f;
    (void)tform_y;
    float dot_nv = 0.0f;
    (void)dot_nv;
    float proj_x = 0.0f;
    (void)proj_x;
    float proj_y = 0.0f;
    (void)proj_y;
    float proj_z = 0.0f;
    (void)proj_z;
    float bounce = 0.0f;
    (void)bounce;
    (emitter)->time_left = (emitter)->time_left - dt;
    if ((emitter)->time_left < 0.0f) {
        (emitter)->time_left = 0.0f;
        if ((emitter)->auto_free != 0) {
            (emitter)->state = 2;
        } else {
            (emitter)->state = 0;
        }
    }
    if ((emitter)->state == 2) {
        if ((emitter)->num_particles == 0) {
            (void)_ffreeemitter(emitter);
            _ret = 0;
            goto L_leave;
        }
    }
    if ((((emitter)->state == 1) & (emitter)->auto_velocity) != 0) {
        dx = _fentityx((emitter)->parent, 1) - ((emitter)->prev_pos)->x;
        dy = _fentityy((emitter)->parent, 1) - ((emitter)->prev_pos)->y;
        dz = _fentityz((emitter)->parent, 1) - ((emitter)->prev_pos)->z;
        ((emitter)->velocity)->x = dx / dt;
        ((emitter)->velocity)->y = dy / dt;
        ((emitter)->velocity)->z = dz / dt;
        ((emitter)->prev_pos)->x = _fentityx((emitter)->parent, 1);
        ((emitter)->prev_pos)->y = _fentityy((emitter)->parent, 1);
        ((emitter)->prev_pos)->z = _fentityz((emitter)->parent, 1);
    }
    last_idx = (emitter)->pool_size - 1;
    for (i = 0; i <= last_idx; i = i + 1) {
        if (((emitter)->particles[i])->active != 0) {
            __bbObjStore(&particle, (BBObj *)((emitter)->particles[i]));
            (particle)->life = (particle)->life - dt;
            if ((particle)->life < 0.0f) {
                (particle)->active = 0;
                _fhideentity((particle)->entity);
                (emitter)->num_particles = (emitter)->num_particles - 1;
            } else {
                _fmoveentity((particle)->entity, ((particle)->vel_x * dt), ((particle)->vel_y * dt), ((particle)->vel_z * dt));
                if (((emitter)->particle_def)->chaos != 0.0f) {
                    (particle)->vel_x = _frnd((-(((emitter)->particle_def)->chaos)), ((emitter)->particle_def)->chaos) + (particle)->vel_x;
                    (particle)->vel_y = _frnd((-(((emitter)->particle_def)->chaos)), ((emitter)->particle_def)->chaos) + (particle)->vel_y;
                    (particle)->vel_z = _frnd((-(((emitter)->particle_def)->chaos)), ((emitter)->particle_def)->chaos) + (particle)->vel_z;
                }
                if (((emitter)->particle_def)->damping != 0.0f) {
                    damp_factor = ((emitter)->particle_def)->damping * dt;
                    if (damp_factor > 1.0f) {
                        damp_factor = 1.0f;
                    }
                    (particle)->vel_x = (1.0f - damp_factor) * (particle)->vel_x;
                    (particle)->vel_y = (1.0f - damp_factor) * (particle)->vel_y;
                    (particle)->vel_z = (1.0f - damp_factor) * (particle)->vel_z;
                }
                if ((emitter)->seek_entity != 0) {
                    dx = _fentityx((emitter)->seek_entity, 1) - _fentityx((particle)->entity, 0);
                    dy = (_fentityy((emitter)->seek_entity, 1) + 0.75f) - _fentityy((particle)->entity, 0);
                    dz = _fentityz((emitter)->seek_entity, 1) - _fentityz((particle)->entity, 0);
                    seek_dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f)));
                    if (seek_dist > 0.30000001f) {
                        dx = dx * (emitter)->seek_force;
                        dy = dy * (emitter)->seek_force;
                        dz = dz * (emitter)->seek_force;
                        (particle)->vel_x = (particle)->vel_x + dx;
                        (particle)->vel_y = (particle)->vel_y + dy;
                        (particle)->vel_z = (particle)->vel_z + dz;
                    } else {
                        (particle)->vel_x = 0.0f;
                        (particle)->vel_y = 0.0f;
                        (particle)->vel_z = 0.0f;
                    }
                } else {
                    (particle)->vel_x = (((emitter)->global_speed)->x * dt) + (particle)->vel_x;
                    (particle)->vel_y = (((emitter)->global_speed)->y * dt) + (particle)->vel_y;
                    (particle)->vel_z = (((emitter)->global_speed)->z * dt) + (particle)->vel_z;
                }
                life_ratio = ((particle)->max_life - (particle)->life) / (particle)->max_life;
                col_r = (((((emitter)->particle_def)->colors[1])->r - (((emitter)->particle_def)->colors[0])->r) * life_ratio) + (((emitter)->particle_def)->colors[0])->r;
                col_g = (((((emitter)->particle_def)->colors[1])->g - (((emitter)->particle_def)->colors[0])->g) * life_ratio) + (((emitter)->particle_def)->colors[0])->g;
                col_b = (((((emitter)->particle_def)->colors[1])->b - (((emitter)->particle_def)->colors[0])->b) * life_ratio) + (((emitter)->particle_def)->colors[0])->b;
                _fentitycolor((particle)->entity, col_r, col_g, col_b);
                alpha = ((((emitter)->particle_def)->alphas[1] - ((emitter)->particle_def)->alphas[0]) * life_ratio) + ((emitter)->particle_def)->alphas[0];
                _fentityalpha((particle)->entity, alpha);
                size = (((particle)->end_size - (particle)->start_size) * life_ratio) + (particle)->start_size;
                _fscalesprite((particle)->entity, (size * ((emitter)->particle_def)->stretch), size);
                if (((emitter)->particle_def)->rotate != 0) {
                    _ftformnormal((particle)->vel_x, (particle)->vel_y, (particle)->vel_z, 0, cam_entity);
                    tform_x = _ftformedx();
                    tform_y = _ftformedy();
                    _frotatesprite((particle)->entity, (_fatan2(tform_y, tform_x) + 180.0f));
                }
                if (_fcountcollisions((particle)->entity) > 0) {
                    dot_nv = ((_fcollisionnx((particle)->entity, 1) * (particle)->vel_x) + (_fcollisionny((particle)->entity, 1) * (particle)->vel_y)) + (_fcollisionnz((particle)->entity, 1) * (particle)->vel_z);
                    proj_x = _fcollisionnx((particle)->entity, 1) * dot_nv;
                    proj_y = _fcollisionny((particle)->entity, 1) * dot_nv;
                    proj_z = _fcollisionnz((particle)->entity, 1) * dot_nv;
                    bounce = ((emitter)->particle_def)->bounce;
                    (particle)->vel_x = (particle)->vel_x - (proj_x * bounce);
                    (particle)->vel_y = (particle)->vel_y - (proj_y * bounce);
                    (particle)->vel_z = (particle)->vel_z - (proj_z * bounce);
                    _fresetentity((particle)->entity);
                }
            }
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle);
    return _ret;
}

/* _fspawnnewparticle @ 0x004c80 (2864 B) */
int32_t _fspawnnewparticle(struct _ttemitter * emitter) {
    (void)emitter;
    int32_t _ret = 0;
    struct _ttparticle * particle = NULL;
    (void)particle;
    int32_t free_slots = 0;
    (void)free_slots;
    int32_t last_idx = 0;
    (void)last_idx;
    int32_t i = 0;
    (void)i;
    float vec_x = 0.0f;
    (void)vec_x;
    float vec_y = 0.0f;
    (void)vec_y;
    float vec_z = 0.0f;
    (void)vec_z;
    __bbObjStore(&particle, NULL);
    free_slots = (emitter)->pool_size - (emitter)->num_particles;
    if (free_slots > 0) {
        last_idx = (emitter)->pool_size - 1;
        for (i = 0; i <= last_idx; i = i + 1) {
            if (((emitter)->particles[i])->active == 0) {
                __bbObjStore(&particle, (BBObj *)((emitter)->particles[i]));
                break;
            }
        }
    } else if ((emitter)->pool_size < 200) {
        __bbObjStore(&((emitter)->particles[(emitter)->pool_size]), (BBObj *)((struct _ttparticle *)__bbObjNew(&_ttparticle_type)));
        __bbObjStore(&particle, (BBObj *)((emitter)->particles[(emitter)->pool_size]));
        (emitter)->pool_size = (emitter)->pool_size + 1;
        (particle)->entity = _fcopyentity(((emitter)->particle_def)->entity, 0);
    } else {
        _ret = 0;
        goto L_leave;
    }
    (particle)->active = 1;
    (emitter)->num_particles = (emitter)->num_particles + 1;
    _fentityparent((emitter)->spawn_pivot, (emitter)->parent, 1);
    _fpositionentity((emitter)->spawn_pivot, 0.0f, 0.0f, 0.0f, 0);
    _frotateentity((emitter)->spawn_pivot, 0.0f, 0.0f, 0.0f, 0);
    vec_x = _frnd((-(((emitter)->pos_spread)->x)), ((emitter)->pos_spread)->x) + ((emitter)->pos_offset)->x;
    vec_y = _frnd((-(((emitter)->pos_spread)->y)), ((emitter)->pos_spread)->y) + ((emitter)->pos_offset)->y;
    vec_z = _frnd((-(((emitter)->pos_spread)->z)), ((emitter)->pos_spread)->z) + ((emitter)->pos_offset)->z;
    _fmoveentity((emitter)->spawn_pivot, vec_x, vec_y, vec_z);
    _fpositionentity((particle)->entity, _fentityx((emitter)->spawn_pivot, 1), _fentityy((emitter)->spawn_pivot, 1), _fentityz((emitter)->spawn_pivot, 1), 0);
    vec_x = _frnd((-(((emitter)->speed_spread)->x)), ((emitter)->speed_spread)->x) + ((emitter)->speed_offset)->x;
    vec_y = _frnd((-(((emitter)->speed_spread)->y)), ((emitter)->speed_spread)->y) + ((emitter)->speed_offset)->y;
    vec_z = _frnd((-(((emitter)->speed_spread)->z)), ((emitter)->speed_spread)->z) + ((emitter)->speed_offset)->z;
    _ftformvector(vec_x, vec_y, vec_z, (emitter)->spawn_pivot, 0);
    (particle)->vel_x = _ftformedx();
    (particle)->vel_y = _ftformedy();
    (particle)->vel_z = _ftformedz();
    (particle)->vel_x = (particle)->vel_x + ((emitter)->velocity)->x;
    (particle)->vel_y = (particle)->vel_y + ((emitter)->velocity)->y;
    (particle)->vel_z = (particle)->vel_z + ((emitter)->velocity)->z;
    (particle)->max_life = _frnd((((emitter)->particle_def)->life_range)->min_val, (((emitter)->particle_def)->life_range)->max_val);
    (particle)->life = (particle)->max_life;
    (particle)->start_size = _frnd((((emitter)->particle_def)->sizes[0])->min_val, (((emitter)->particle_def)->sizes[0])->max_val);
    (particle)->end_size = _frnd((((emitter)->particle_def)->sizes[1])->min_val, (((emitter)->particle_def)->sizes[1])->max_val);
    _fentityparent((emitter)->spawn_pivot, 0, 1);
    _fentitycolor((particle)->entity, (((emitter)->particle_def)->colors[0])->r, (((emitter)->particle_def)->colors[0])->g, (((emitter)->particle_def)->colors[0])->b);
    _fentityalpha((particle)->entity, ((emitter)->particle_def)->alphas[0]);
    _fscalesprite((particle)->entity, ((particle)->start_size * ((emitter)->particle_def)->stretch), (particle)->start_size);
    _fshowentity((particle)->entity);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)particle);
    return _ret;
}

/* _ffreeemitter @ 0x0057b0 (688 B) */
int32_t _ffreeemitter(struct _ttemitter * emitter) {
    (void)emitter;
    int32_t last_idx = 0;
    (void)last_idx;
    int32_t i = 0;
    (void)i;
    last_idx = (emitter)->pool_size - 1;
    for (i = 0; i <= last_idx; i = i + 1) {
        if (((emitter)->particles[i])->entity != 0) {
            _ffreeentity(((emitter)->particles[i])->entity);
        }
        __bbObjDelete((BBObj *)((emitter)->particles[i]));
    }
    __bbObjDelete((BBObj *)(((emitter)->particle_def)->sizes[0]));
    __bbObjDelete((BBObj *)(((emitter)->particle_def)->sizes[1]));
    __bbObjDelete((BBObj *)(((emitter)->particle_def)->colors[0]));
    __bbObjDelete((BBObj *)(((emitter)->particle_def)->colors[1]));
    __bbObjDelete((BBObj *)(((emitter)->particle_def)->life_range));
    __bbObjDelete((BBObj *)((emitter)->particle_def));
    __bbObjDelete((BBObj *)((emitter)->pos_offset));
    __bbObjDelete((BBObj *)((emitter)->pos_spread));
    __bbObjDelete((BBObj *)((emitter)->speed_offset));
    __bbObjDelete((BBObj *)((emitter)->speed_spread));
    __bbObjDelete((BBObj *)((emitter)->velocity));
    __bbObjDelete((BBObj *)((emitter)->global_speed));
    __bbObjDelete((BBObj *)((emitter)->prev_pos));
    _ffreeentity((emitter)->spawn_pivot);
    if ((emitter)->owns_parent != 0) {
        _ffreeentity((emitter)->parent);
        (emitter)->owns_parent = 0;
    }
    __bbObjDelete((BBObj *)(emitter));
    return 0;
}

/* _femittergetparticledef @ 0x005a60 (48 B) */
struct _ttparticle_def * _femittergetparticledef(struct _ttemitter * emitter) {
    (void)emitter;
    return (emitter)->particle_def;
}

/* _femittersetrate @ 0x005a90 (48 B) */
int32_t _femittersetrate(struct _ttemitter * emitter, float rate) {
    (void)emitter;
    (void)rate;
    (emitter)->rate = rate;
    return 0;
}

/* _femittergetrate @ 0x005ac0 (64 B) */
float _femittergetrate(struct _ttemitter * emitter) {
    (void)emitter;
    return (emitter)->rate;
}

/* _femittergetnumparticles @ 0x005b00 (48 B) */
int32_t _femittergetnumparticles(struct _ttemitter * emitter) {
    (void)emitter;
    return (emitter)->num_particles;
}

/* _femittersetparent @ 0x005b30 (112 B) */
void _femittersetparent(struct _ttemitter * emitter, int32_t parent) {
    (void)emitter;
    (void)parent;
    if ((emitter)->owns_parent != 0) {
        _ffreeentity((emitter)->parent);
        (emitter)->owns_parent = 0;
    }
    (emitter)->parent = parent;
    return;
}

/* _femittergetparent @ 0x005ba0 (48 B) */
int32_t _femittergetparent(struct _ttemitter * emitter) {
    (void)emitter;
    return (emitter)->parent;
}

/* _femitterplay @ 0x005bd0 (80 B) */
int32_t _femitterplay(struct _ttemitter * emitter, float duration, int32_t auto_free) {
    (void)emitter;
    (void)duration;
    (void)auto_free;
    (emitter)->state = 1;
    (emitter)->time_left = duration;
    (emitter)->auto_free = auto_free;
    return 0;
}

/* _femitterpause @ 0x005c20 (48 B) */
void _femitterpause(struct _ttemitter * emitter) {
    (void)emitter;
    (emitter)->state = 0;
    return;
}

/* _femitterstop @ 0x005c50 (96 B) */
int32_t _femitterstop(struct _ttemitter * emitter) {
    (void)emitter;
    if ((emitter)->state != 2) {
        (emitter)->state = 2;
        (emitter)->auto_free = 1;
    }
    return 0;
}

/* _femittergetstate @ 0x005cb0 (48 B) */
int32_t _femittergetstate(struct _ttemitter * emitter) {
    (void)emitter;
    return (emitter)->state;
}

/* _femittersetposoffset @ 0x005ce0 (192 B) */
int32_t _femittersetposoffset(struct _ttemitter * emitter, float off_x, float off_y, float off_z, float spread_x, float spread_y, float spread_z) {
    (void)emitter;
    (void)off_x;
    (void)off_y;
    (void)off_z;
    (void)spread_x;
    (void)spread_y;
    (void)spread_z;
    ((emitter)->pos_offset)->x = off_x;
    ((emitter)->pos_offset)->y = off_y;
    ((emitter)->pos_offset)->z = off_z;
    ((emitter)->pos_spread)->x = spread_x;
    ((emitter)->pos_spread)->y = spread_y;
    ((emitter)->pos_spread)->z = spread_z;
    return 0;
}

/* _femittersetspeedoffset @ 0x005da0 (192 B) */
int32_t _femittersetspeedoffset(struct _ttemitter * emitter, float speed_x, float speed_y, float speed_z, float spread_x, float spread_y, float spread_z) {
    (void)emitter;
    (void)speed_x;
    (void)speed_y;
    (void)speed_z;
    (void)spread_x;
    (void)spread_y;
    (void)spread_z;
    ((emitter)->speed_offset)->x = speed_x;
    ((emitter)->speed_offset)->y = speed_y;
    ((emitter)->speed_offset)->z = speed_z;
    ((emitter)->speed_spread)->x = spread_x;
    ((emitter)->speed_spread)->y = spread_y;
    ((emitter)->speed_spread)->z = spread_z;
    return 0;
}

/* _femittersetvelocity @ 0x005e60 (128 B) */
int32_t _femittersetvelocity(struct _ttemitter * emitter, float vx, float vy, float vz) {
    (void)emitter;
    (void)vx;
    (void)vy;
    (void)vz;
    ((emitter)->velocity)->x = vx;
    ((emitter)->velocity)->y = vy;
    ((emitter)->velocity)->z = vz;
    (emitter)->auto_velocity = 0;
    return 0;
}

/* _femittersetglobalspeed @ 0x005ee0 (112 B) */
int32_t _femittersetglobalspeed(struct _ttemitter * emitter, float speed_x, float speed_y, float speed_z) {
    (void)emitter;
    (void)speed_x;
    (void)speed_y;
    (void)speed_z;
    ((emitter)->global_speed)->x = speed_x;
    ((emitter)->global_speed)->y = speed_y;
    ((emitter)->global_speed)->z = speed_z;
    return 0;
}

/* _femittersetautovelocity @ 0x005f50 (48 B) */
void _femittersetautovelocity(struct _ttemitter * emitter, int32_t auto_velocity) {
    (void)emitter;
    (void)auto_velocity;
    (emitter)->auto_velocity = auto_velocity;
    return;
}

/* _femittersetseek @ 0x005f80 (64 B) */
int32_t _femittersetseek(struct _ttemitter * emitter, int32_t seek_entity, float seek_force) {
    (void)emitter;
    (void)seek_entity;
    (void)seek_force;
    (emitter)->seek_entity = seek_entity;
    (emitter)->seek_force = seek_force;
    return 0;
}

/* _fupdateparticlesnotween @ 0x005fc0 (176 B) */
void _fupdateparticlesnotween(float dt) {
    (void)dt;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    for (int32_t _each_1 = __bbObjEachFirst(&emitter, &_ttemitter_type); _each_1; _each_1 = __bbObjEachNext(&emitter)) {
        (void)_fupdateemitternotween(emitter, dt);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
}

/* _fupdateparticlestween @ 0x006070 (176 B) */
void _fupdateparticlestween(float dt) {
    (void)dt;
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    for (int32_t _each_1 = __bbObjEachFirst(&emitter, &_ttemitter_type); _each_1; _each_1 = __bbObjEachNext(&emitter)) {
        (void)_fupdateemittertween(emitter, dt);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
}

/* _ffreeparticles @ 0x006120 (160 B) */
void _ffreeparticles(void) {
    struct _ttemitter * emitter = NULL;
    (void)emitter;
    for (int32_t _each_1 = __bbObjEachFirst(&emitter, &_ttemitter_type); _each_1; _each_1 = __bbObjEachNext(&emitter)) {
        (void)_ffreeemitter(emitter);
    }
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)emitter);
}
