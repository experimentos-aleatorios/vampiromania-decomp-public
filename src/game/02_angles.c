/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 02_angles (functions 8..16) */
#include "vog_funcs.h"

/* _fcreateangles @ 0x0011c0 (144 B) */
struct _ttangles * _fcreateangles(void) {
    struct _ttangles * _ret = NULL;
    struct _ttangles * angles = NULL;
    (void)angles;
    __bbObjStore(&angles, (BBObj *)((struct _ttangles *)__bbObjNew(&_ttangles_type)));
    _ret = angles;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)angles);
    return _ret;
}

/* _ffreeangles @ 0x001250 (48 B) */
void _ffreeangles(struct _ttangles * angles) {
    (void)angles;
    __bbObjDelete((BBObj *)(angles));
    return;
}

/* _fanglescontrolpoints @ 0x001280 (112 B) */
void _fanglescontrolpoints(struct _ttangles * angles, int32_t point_idx, float x, float y, float z) {
    (void)angles;
    (void)point_idx;
    (void)x;
    (void)y;
    (void)z;
    (angles)->x[point_idx] = x;
    (angles)->y[point_idx] = y;
    (angles)->z[point_idx] = z;
    return;
}

/* _fcurveangle @ 0x0012f0 (784 B) */
float _fcurveangle(float start_angle, float end_angle, float factor) {
    (void)start_angle;
    (void)end_angle;
    (void)factor;
    float delta = 0.0f;
    (void)delta;
    delta = _fsqr(((end_angle - start_angle) * (end_angle - start_angle)));
    if (__bbFAbs(delta) < 0.0099999998f) {
        return start_angle;
    }
    if (end_angle > start_angle) {
        if (delta > 180.0f) {
            delta = 360.0f - delta;
            start_angle = start_angle - (delta * factor);
            if (start_angle < -180.0f) {
                start_angle = start_angle + 360.0f;
            }
        } else {
            start_angle = (delta * factor) + start_angle;
            if (start_angle > 180.0f) {
                start_angle = start_angle - 360.0f;
            }
        }
    } else if (delta > 180.0f) {
        delta = 360.0f - delta;
        start_angle = (delta * factor) + start_angle;
        if (start_angle > 180.0f) {
            start_angle = start_angle - 360.0f;
        }
    } else {
        start_angle = start_angle - (delta * factor);
        if (start_angle < -180.0f) {
            start_angle = start_angle + 360.0f;
        }
    }
    return start_angle;
}

/* _fanglediff @ 0x001600 (400 B) */
float _fanglediff(float from_angle, float to_angle) {
    (void)from_angle;
    (void)to_angle;
    float diff = 0.0f;
    (void)diff;
    diff = _fsqr(((to_angle - from_angle) * (to_angle - from_angle)));
    if (__bbFAbs(diff) < 0.0099999998f) {
        return 0.0f;
    }
    if (to_angle > from_angle) {
        if (diff > 180.0f) {
            diff = -((360.0f - diff));
        }
    } else if (diff > 180.0f) {
        diff = 360.0f - diff;
    } else {
        diff = -(diff);
    }
    return diff;
}

/* _fanglesinterpolate @ 0x001790 (368 B) */
void _fanglesinterpolate(struct _ttangles * angles, float factor) {
    (void)angles;
    (void)factor;
    if (factor > 1.0f) {
        factor = 1.0f;
    }
    if (factor < 0.0f) {
        factor = 0.0f;
    }
    _vanglesix = _fcurveangle((angles)->x[0], (angles)->x[1], factor);
    _vanglesiy = _fcurveangle((angles)->y[0], (angles)->y[1], factor);
    _vanglesiz = _fcurveangle((angles)->z[0], (angles)->z[1], factor);
    return;
}

/* _fanglesx @ 0x001900 (48 B) */
float _fanglesx(void) {
    return _vanglesix;
}

/* _fanglesy @ 0x001930 (48 B) */
float _fanglesy(void) {
    return _vanglesiy;
}

/* _fanglesz @ 0x001960 (48 B) */
float _fanglesz(void) {
    return _vanglesiz;
}
