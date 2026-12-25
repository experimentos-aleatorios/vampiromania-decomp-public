/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 03_glm (functions 17..20) */
#include "vog_funcs.h"

/* _fcreateflex @ 0x001990 (96 B) */
int32_t _fcreateflex(int32_t segments, int32_t parent) {
    (void)segments;
    (void)parent;
    int32_t mesh = 0;
    (void)mesh;
    mesh = _fcreateflexface(segments, 0, parent);
    return mesh;
}

/* _fflexupdate @ 0x0019f0 (608 B) */
void _fflexupdate(int32_t mesh) {
    (void)mesh;
    int32_t surf = 0;
    (void)surf;
    int32_t last_vert = 0;
    (void)last_vert;
    int32_t vert_idx = 0;
    (void)vert_idx;
    float vx = 0.0f;
    (void)vx;
    float vy = 0.0f;
    (void)vy;
    float vz = 0.0f;
    (void)vz;
    surf = _fgetsurface(mesh, 1);
    last_vert = _fcountvertices(surf) - 1;
    for (vert_idx = 0; vert_idx <= last_vert; vert_idx = vert_idx + 1) {
        vx = _fvertexx(surf, vert_idx);
        vy = 0.0f;
        vz = _fvertexz(surf, vert_idx);
        _ftformpoint(vx, vy, vz, mesh, 0);
        vx = _ftformedx();
        vy = _ftformedy();
        vz = _ftformedz();
        (void)_flinepick(vx, (vy + 0.050000001f), vz, vx, (vy - 500.0f), vz, 0.0f);
        vy = _fpickedy() + 0.0099999998f;
        _ftformpoint(vx, vy, vz, 0, mesh);
        vx = _ftformedx();
        vy = _ftformedy();
        vz = _ftformedz();
        _fvertexcoords(surf, vert_idx, vx, vy, vz);
    }
    return;
}

/* _fcreateflexface @ 0x001c50 (736 B) */
int32_t _fcreateflexface(int32_t segments, int32_t double_sided, int32_t parent) {
    (void)segments;
    (void)double_sided;
    (void)parent;
    int32_t mesh = 0;
    (void)mesh;
    int32_t surf = 0;
    (void)surf;
    int32_t start_x = 0;
    (void)start_x;
    int32_t start_z = 0;
    (void)start_z;
    float cell_size = 0.0f;
    (void)cell_size;
    float pos_z = 0.0f;
    (void)pos_z;
    int32_t row = 0;
    (void)row;
    float pos_x = 0.0f;
    (void)pos_x;
    float tex_v = 0.0f;
    (void)tex_v;
    int32_t col = 0;
    (void)col;
    float tex_u = 0.0f;
    (void)tex_u;
    int32_t v0 = 0;
    (void)v0;
    int32_t v1 = 0;
    (void)v1;
    int32_t v2 = 0;
    (void)v2;
    int32_t v3 = 0;
    (void)v3;
    mesh = _fcreatemesh(parent);
    surf = _fcreatesurface(mesh, 0);
    start_x = -1090519040;
    start_z = start_x;
    cell_size = 1.0f / (float)(segments);
    pos_z = bb_i2f_bits(start_z);
    for (row = 0; row <= segments; row = row + 1) {
        pos_x = bb_i2f_bits(start_x);
        tex_v = (float)(row) / (float)(segments);
        for (col = 0; col <= segments; col = col + 1) {
            tex_u = (float)(col) / (float)(segments);
            (void)_faddvertex(surf, pos_x, 0.0f, pos_z, tex_u, tex_v, 1.0f);
            pos_x = pos_x + cell_size;
        }
        pos_z = pos_z + cell_size;
    }
    for (row = 0; row <= (segments - 1); row = row + 1) {
        for (col = 0; col <= (segments - 1); col = col + 1) {
            v0 = ((segments + 1) * row) + col;
            v1 = v0 + 1;
            v2 = (((row + 1) * (segments + 1)) + col) + 1;
            v3 = v2 - 1;
            (void)_faddtriangle(surf, v0, v2, v1);
            (void)_faddtriangle(surf, v0, v3, v2);
        }
    }
    _fupdatenormals(mesh);
    if (double_sided == 1) {
        _fentityfx(mesh, 16);
    }
    return mesh;
}

/* _floadglm @ 0x001f30 (3696 B) */
int32_t _floadglm(BBStr * filename, BBStr * tex_dir, int32_t max_layers) {
    (void)filename;
    (void)tex_dir;
    (void)max_layers;
    int32_t _ret = 0;
    int32_t file_handle = 0;
    (void)file_handle;
    int32_t last_slash = 0;
    (void)last_slash;
    int32_t slash_pos = 0;
    (void)slash_pos;
    BBStr * magic = NULL;
    (void)magic;
    int32_t num_textures = 0;
    (void)num_textures;
    int32_t num_surfaces = 0;
    (void)num_surfaces;
    int32_t textures[32] = {0};
    (void)textures;
    int32_t i = 0;
    (void)i;
    BBStr * tex_name = NULL;
    (void)tex_name;
    int32_t flags = 0;
    (void)flags;
    int32_t layer_tex_idx[6] = {0};
    (void)layer_tex_idx;
    int32_t layer_blend[6] = {0};
    (void)layer_blend;
    int32_t layer_uv_set[6] = {0};
    (void)layer_uv_set;
    int32_t mesh = 0;
    (void)mesh;
    int32_t num_layers = 0;
    (void)num_layers;
    int32_t j = 0;
    (void)j;
    float shininess = 0.0f;
    (void)shininess;
    float transparency = 0.0f;
    (void)transparency;
    int32_t num_verts = 0;
    (void)num_verts;
    int32_t num_tris = 0;
    (void)num_tris;
    int32_t brush = 0;
    (void)brush;
    int32_t surf = 0;
    (void)surf;
    float tex_u[4] = {0};
    (void)tex_u;
    float tex_v[4] = {0};
    (void)tex_v;
    int32_t vert_idx = 0;
    (void)vert_idx;
    float vx = 0.0f;
    (void)vx;
    float vy = 0.0f;
    (void)vy;
    float vz = 0.0f;
    (void)vz;
    int32_t vert = 0;
    (void)vert;
    int32_t tri_idx = 0;
    (void)tri_idx;
    int32_t tri_v0 = 0;
    (void)tri_v0;
    int32_t tri_v1 = 0;
    (void)tri_v1;
    int32_t tri_v2 = 0;
    (void)tri_v2;
    BBStr * t_7;
    BBStr * t_10;
    file_handle = _freadfile(__bbStrLoad(&filename));
    if (file_handle == 0) {
        _ret = 0;
        goto L_leave;
    }
    if (_flen(__bbStrLoad(&tex_dir)) < 1) {
        last_slash = 1;
        while (1) {
            slash_pos = _finstr(__bbStrLoad(&filename), __bbStrConst("\\"), (last_slash + 1));
            if (slash_pos > 0) {
                last_slash = slash_pos;
                __bbStrStore(&tex_dir, _fmid(__bbStrLoad(&tex_dir), (slash_pos + 1), (-1)));
            } else {
                break;
            }
        }
        __bbStrStore(&tex_dir, _fmid(__bbStrLoad(&filename), 1, last_slash));
    }
    t_7 = _fchr(_freadbyte(file_handle));
    (void)t_7;
    t_10 = __bbStrConcat(t_7, _fchr(_freadbyte(file_handle)));
    (void)t_10;
    __bbStrStore(&magic, __bbStrConcat(t_10, _fchr(_freadbyte(file_handle))));
    if (__bbStrCompare(__bbStrLoad(&magic), __bbStrConst("GLM")) != 0) {
        _fclosefile(file_handle);
        _ret = 0;
        goto L_leave;
    }
    (void)_freadbyte(file_handle);
    if (_freadint(file_handle) != 1) {
        _fclosefile(file_handle);
        _ret = 0;
        goto L_leave;
    }
    num_textures = _freadint(file_handle);
    num_surfaces = _freadint(file_handle);
    _fcleartexturefilters();
    for (i = 0; i <= (num_textures - 1); i = i + 1) {
        __bbStrStore(&tex_name, _freadstring(file_handle));
        flags = 9;
        if (_finstr(_fupper(__bbStrLoad(&tex_name)), __bbStrConst("TGA"), 1) != 0) {
            flags = 11;
        }
        textures[i] = _floadtexture(__bbStrConcat(__bbStrLoad(&tex_dir), __bbStrLoad(&tex_name)), flags);
    }
    mesh = _fcreatemesh(0);
    for (i = 0; i <= (num_surfaces - 1); i = i + 1) {
        num_layers = _freadint(file_handle);
        if (num_layers > max_layers) {
            num_layers = max_layers;
        }
        if (((i == 9) | (i == 10)) != 0) {
            num_layers = 1;
        }
        for (j = 0; j <= 3; j = j + 1) {
            layer_tex_idx[j] = _freadint(file_handle);
        }
        for (j = 0; j <= 3; j = j + 1) {
            layer_blend[j] = _freadint(file_handle);
        }
        for (j = 0; j <= 3; j = j + 1) {
            layer_uv_set[j] = _freadint(file_handle);
        }
        flags = _freadint(file_handle);
        shininess = _freadfloat(file_handle);
        transparency = _freadfloat(file_handle);
        num_verts = _freadint(file_handle);
        num_tris = _freadint(file_handle);
        brush = _fcreatebrush(255.0f, 255.0f, 255.0f);
        for (j = 0; j <= (num_layers - 1); j = j + 1) {
            if (layer_blend[j] == 4) {
                _fscaletexture(textures[layer_tex_idx[j]], 0.02f, 0.02f);
                layer_blend[j] = 2;
            }
            _ftexturecoords(textures[layer_tex_idx[j]], layer_uv_set[j]);
            _ftextureblend(textures[layer_tex_idx[j]], layer_blend[j]);
            _fbrushtexture(brush, textures[layer_tex_idx[j]], 0, j);
        }
        _fbrushalpha(brush, (1.0f - transparency));
        _fbrushshininess(brush, shininess);
        surf = _fcreatesurface(mesh, brush);
        for (vert_idx = 0; vert_idx <= (num_verts - 1); vert_idx = vert_idx + 1) {
            vx = _freadfloat(file_handle);
            vy = _freadfloat(file_handle);
            vz = _freadfloat(file_handle);
            vert = _faddvertex(surf, vx, vy, vz, 0.0f, 0.0f, 1.0f);
            for (j = 0; j <= 1; j = j + 1) {
                tex_u[j] = _freadfloat(file_handle);
            }
            for (j = 0; j <= 1; j = j + 1) {
                tex_v[j] = _freadfloat(file_handle);
            }
            for (j = 0; j <= 1; j = j + 1) {
                _fvertextexcoords(surf, vert, tex_u[j], tex_v[j], 0.0f, j);
            }
        }
        for (tri_idx = 0; tri_idx <= (num_tris - 1); tri_idx = tri_idx + 1) {
            tri_v0 = _freadint(file_handle);
            tri_v1 = _freadint(file_handle);
            tri_v2 = _freadint(file_handle);
            (void)_faddtriangle(surf, tri_v0, tri_v1, tri_v2);
        }
        _ffreebrush(brush);
    }
    for (i = 0; i <= (num_textures - 1); i = i + 1) {
        _ffreetexture(textures[i]);
    }
    _fclosefile(file_handle);
    _fupdatenormals(mesh);
    _ret = mesh;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(tex_dir);
    __bbStrRelease(magic);
    __bbStrRelease(tex_name);
    return _ret;
}
