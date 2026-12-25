/* Auto-lifted from vog.exe RT_RCDATA/1111 — module 06_glworld (functions 80..119) */
#include "vog_funcs.h"

/* _fglwsetfile @ 0x00b430 (48 B) */
int32_t _fglwsetfile(int32_t file_handle) {
    (void)file_handle;
    _vglw_tos = 0;
    _vglw_file = file_handle;
    return 0;
}

/* _fglwreadbyte @ 0x00b460 (64 B) */
int32_t _fglwreadbyte(void) {
    return _freadbyte(_vglw_file);
}

/* _fglwreadint @ 0x00b4a0 (64 B) */
int32_t _fglwreadint(void) {
    return _freadint(_vglw_file);
}

/* _fglwreadfloat @ 0x00b4e0 (64 B) */
float _fglwreadfloat(void) {
    return _freadfloat(_vglw_file);
}

/* _fglwreadstring @ 0x00b520 (256 B) */
BBStr * _fglwreadstring(void) {
    BBStr * _ret = NULL;
    int32_t byte_val = 0;
    (void)byte_val;
    BBStr * result = NULL;
    (void)result;
    while (1) {
        byte_val = _fglwreadbyte();
        if (byte_val == 0) {
            _ret = __bbStrLoad(&result);
            goto L_leave;
        }
        __bbStrStore(&result, __bbStrConcat(__bbStrLoad(&result), _fchr(byte_val)));
    }
L_leave:;
    __bbStrRelease(result);
    return _ret;
}

/* _fglwreadchunk @ 0x00b620 (352 B) */
BBStr * _fglwreadchunk(void) {
    BBStr * _ret = NULL;
    int32_t i = 0;
    (void)i;
    BBStr * tag = NULL;
    (void)tag;
    int32_t chunk_size = 0;
    (void)chunk_size;
    for (i = 1; i <= 4; i = i + 1) {
        __bbStrStore(&tag, __bbStrConcat(__bbStrLoad(&tag), _fchr(_fglwreadbyte())));
    }
    chunk_size = _freadint(_vglw_file);
    _vglw_tos = _vglw_tos + 1;
    ((int32_t *)_aglw_stack.data)[_vglw_tos] = _ffilepos(_vglw_file) + chunk_size;
    _ret = __bbStrLoad(&tag);
    goto L_leave;
L_leave:;
    __bbStrRelease(tag);
    return _ret;
}

/* _fglwexitchunk @ 0x00b780 (80 B) */
void _fglwexitchunk(void) {
    (void)_fseekfile(_vglw_file, ((int32_t *)_aglw_stack.data)[_vglw_tos]);
    _vglw_tos = _vglw_tos - 1;
    return;
}

/* _fglwchunksize @ 0x00b7d0 (96 B) */
int32_t _fglwchunksize(void) {
    return ((int32_t *)_aglw_stack.data)[_vglw_tos] - _ffilepos(_vglw_file);
}

/* _fglwwritebyte @ 0x00b830 (64 B) */
void _fglwwritebyte(int32_t byte_val) {
    (void)byte_val;
    _fwritebyte(_vglw_file, byte_val);
    return;
}

/* _fglwwriteint @ 0x00b870 (64 B) */
int32_t _fglwwriteint(int32_t int_val) {
    (void)int_val;
    _fwriteint(_vglw_file, int_val);
    return 0;
}

/* _fglwwritefloat @ 0x00b8b0 (64 B) */
void _fglwwritefloat(float float_val) {
    (void)float_val;
    _fwritefloat(_vglw_file, float_val);
    return;
}

/* _fglwwritestring @ 0x00b8f0 (288 B) */
int32_t _fglwwritestring(BBStr * str_val) {
    (void)str_val;
    int32_t _ret = 0;
    int32_t i = 0;
    (void)i;
    int32_t byte_val = 0;
    (void)byte_val;
    for (i = 1; i <= _flen(__bbStrLoad(&str_val)); i = i + 1) {
        byte_val = _fasc(_fmid(__bbStrLoad(&str_val), i, 1));
        _fglwwritebyte(byte_val);
        if (byte_val == 0) {
            _ret = 0;
            goto L_leave;
        }
    }
    _fglwwritebyte(0);
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbStrRelease(str_val);
    return _ret;
}

/* _fglwbeginchunk @ 0x00ba10 (256 B) */
void _fglwbeginchunk(BBStr * tag) {
    (void)tag;
    int32_t i = 0;
    (void)i;
    _vglw_tos = _vglw_tos + 1;
    for (i = 1; i <= 4; i = i + 1) {
        _fglwwritebyte(_fasc(_fmid(__bbStrLoad(&tag), i, 1)));
    }
    (void)_fglwwriteint(0);
    ((int32_t *)_aglw_stack.data)[_vglw_tos] = _ffilepos(_vglw_file);
    goto L_leave;
L_leave:;
    __bbStrRelease(tag);
}

/* _fglwendchunk @ 0x00bb10 (192 B) */
void _fglwendchunk(void) {
    int32_t end_pos = 0;
    (void)end_pos;
    end_pos = _ffilepos(_vglw_file);
    (void)_fseekfile(_vglw_file, (((int32_t *)_aglw_stack.data)[_vglw_tos] - 4));
    (void)_fglwwriteint((end_pos - ((int32_t *)_aglw_stack.data)[_vglw_tos]));
    (void)_fseekfile(_vglw_file, end_pos);
    _vglw_tos = _vglw_tos - 1;
    return;
}

/* _floadglworld @ 0x00bbd0 (1168 B) */
struct _tglworld * _floadglworld(BBStr * filename) {
    (void)filename;
    struct _tglworld * _ret = NULL;
    int32_t file_handle = 0;
    (void)file_handle;
    BBStr * saved_dir = NULL;
    (void)saved_dir;
    struct _tglworld * world = NULL;
    (void)world;
    int32_t version = 0;
    (void)version;
    int32_t major_ver = 0;
    (void)major_ver;
    int32_t minor_ver = 0;
    (void)minor_ver;
    int32_t major_sel = 0;
    (void)major_sel;
    struct _tgmesh * cur_mesh = NULL;
    (void)cur_mesh;
    struct _tgmesh * next_mesh = NULL;
    (void)next_mesh;
    file_handle = _freadfile(__bbStrLoad(&filename));
    (void)_fglwsetfile(file_handle);
    __bbStrStore(&saved_dir, _fcurrentdir());
    _fchangedir(_fbbgetdir(__bbStrLoad(&filename)));
    __bbObjStore(&world, NULL);
    if (__bbStrCompare(_fglwreadchunk(), __bbStrConst("GLWF")) == 0) {
        __bbObjStore(&world, (BBObj *)((struct _tglworld *)__bbObjNew(&_tglworld_type)));
        __bbObjStore(&_vgcurglworld, (BBObj *)(world));
        __bbObjStore(&(world)->env, (BBObj *)((struct _tgenv *)__bbObjNew(&_tgenv_type)));
        version = _fglwreadint();
        major_ver = version / 100;
        minor_ver = __bbMod(version, 100);
        major_sel = major_ver;
        if (major_sel != 1) {
        } else {
            _freadglwchunks(minor_ver);
        }
        _fglwexitchunk();
        (world)->camera = _fcreatecamera(0);
        (void)_fapplygenv();
        __bbStrStore(&(world)->filename, __bbStrLoad(&filename));
    }
    _fclosefile(file_handle);
    __bbObjStore(&cur_mesh, (BBObj *)(_vg_otempmeshes));
    __bbObjStore(&next_mesh, NULL);
    while (__bbObjCompare((BBObj *)(cur_mesh), NULL) != 0) {
        __bbObjStore(&next_mesh, (BBObj *)((cur_mesh)->next_mesh));
        if ((((cur_mesh)->mesh_type == 0) | ((cur_mesh)->mesh_type == 2)) != 0) {
            _ffreeentity((cur_mesh)->entity);
        }
        __bbObjDelete((BBObj *)(cur_mesh));
        __bbObjStore(&cur_mesh, (BBObj *)(next_mesh));
    }
    _fchangedir(__bbStrLoad(&saved_dir));
    _ret = world;
    goto L_leave;
L_leave:;
    __bbStrRelease(filename);
    __bbStrRelease(saved_dir);
    __bbObjRelease((BBObj *)world);
    __bbObjRelease((BBObj *)cur_mesh);
    __bbObjRelease((BBObj *)next_mesh);
    return _ret;
}

/* _ffreeglworld @ 0x00c060 (176 B) */
void _ffreeglworld(struct _tglworld * world) {
    (void)world;
    (void)_ffreeglworldentitites(world);
    if (((world)->env)->skybox_entity != 0) {
        _ffreeentity(((world)->env)->skybox_entity);
    }
    __bbObjDelete((BBObj *)((world)->env));
    _ffreeentity((world)->camera);
    return;
}

/* _ffreeglworldentitites @ 0x00c110 (480 B) */
int32_t _ffreeglworldentitites(struct _tglworld * world) {
    (void)world;
    int32_t _ret = 0;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    struct _tgentity * next_ent = NULL;
    (void)next_ent;
    __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
        _fentityparent((cur_ent)->entity, 0, 1);
        __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
    }
    __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
    __bbObjStore(&next_ent, NULL);
    while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
        __bbObjStore(&next_ent, (BBObj *)((cur_ent)->next_entity));
        (void)_fglworldfreeentity(cur_ent);
        __bbObjDelete((BBObj *)(cur_ent));
        __bbObjStore(&cur_ent, (BBObj *)(next_ent));
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_ent);
    __bbObjRelease((BBObj *)next_ent);
    return _ret;
}

/* _fglworldfreeentity @ 0x00c2f0 (640 B) */
int32_t _fglworldfreeentity(struct _tgentity * gent) {
    (void)gent;
    int32_t _ret = 0;
    struct _tgentframe * cur_frame = NULL;
    (void)cur_frame;
    struct _tgentframe * next_frame = NULL;
    (void)next_frame;
    struct _tgentfield * cur_field = NULL;
    (void)cur_field;
    struct _tgentfield * next_field = NULL;
    (void)next_field;
    _fentityparent((gent)->entity, 0, 1);
    _ffreeentity((gent)->entity);
    __bbObjDelete((BBObj *)((gent)->base_frame));
    __bbObjStore(&cur_frame, (BBObj *)((gent)->keyframes));
    while (__bbObjCompare((BBObj *)(cur_frame), NULL) != 0) {
        __bbObjStore(&next_frame, (BBObj *)((cur_frame)->next_frame));
        __bbObjDelete((BBObj *)(cur_frame));
        __bbObjStore(&cur_frame, (BBObj *)(next_frame));
    }
    __bbObjStore(&cur_field, (BBObj *)((gent)->fields));
    while (__bbObjCompare((BBObj *)(cur_field), NULL) != 0) {
        __bbObjStore(&next_field, (BBObj *)((cur_field)->next_field));
        __bbObjDelete((BBObj *)(cur_field));
        __bbObjStore(&cur_field, (BBObj *)(next_field));
    }
    __bbObjDelete((BBObj *)((gent)->user_data));
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_frame);
    __bbObjRelease((BBObj *)next_frame);
    __bbObjRelease((BBObj *)cur_field);
    __bbObjRelease((BBObj *)next_field);
    return _ret;
}

/* _freadglwchunks @ 0x00c570 (3472 B) */
void _freadglwchunks(int32_t minor_ver) {
    (void)minor_ver;
    BBStr * saved_indent = NULL;
    (void)saved_indent;
    BBStr * indent = NULL;
    (void)indent;
    BBStr * tag = NULL;
    (void)tag;
    BBStr * tag_sel = NULL;
    (void)tag_sel;
    struct _tgentframe * keyframe = NULL;
    (void)keyframe;
    struct _tgentframe * tail_frame = NULL;
    (void)tail_frame;
    struct _tgentfield * fld = NULL;
    (void)fld;
    struct _tgentfield * tail_field = NULL;
    (void)tail_field;
    __bbStrStore(&saved_indent, __bbStrLoad(&indent));
    __bbStrStore(&indent, __bbStrConcat(__bbStrLoad(&indent), __bbStrConst(" ")));
    while (_fglwchunksize() != 0) {
        __bbStrStore(&tag, _fglwreadchunk());
        __bbStrStore(&tag_sel, __bbStrLoad(&tag));
        if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("ENVI")) == 0) {
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("AMBL")) == 0) {
            ((_vgcurglworld)->env)->ambient_r = _fglwreadfloat();
            ((_vgcurglworld)->env)->ambient_g = _fglwreadfloat();
            ((_vgcurglworld)->env)->ambient_b = _fglwreadfloat();
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("SKYB")) == 0) {
            ((_vgcurglworld)->env)->skybox_enabled = _fglwreadbyte();
            __bbStrStore(&((_vgcurglworld)->env)->skybox_path, _fglwreadstring());
            ((_vgcurglworld)->env)->skybox_scale = _fglwreadfloat();
            ((_vgcurglworld)->env)->skybox_offset_y = _fglwreadfloat();
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("CAME")) == 0) {
            ((_vgcurglworld)->env)->cls_r = _fglwreadfloat();
            ((_vgcurglworld)->env)->cls_g = _fglwreadfloat();
            ((_vgcurglworld)->env)->cls_b = _fglwreadfloat();
            ((_vgcurglworld)->env)->cam_near = _fglwreadfloat();
            ((_vgcurglworld)->env)->cam_far = _fglwreadfloat();
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("FOGP")) == 0) {
            ((_vgcurglworld)->env)->fog_mode = _fglwreadbyte();
            ((_vgcurglworld)->env)->fog_r = _fglwreadfloat();
            ((_vgcurglworld)->env)->fog_g = _fglwreadfloat();
            ((_vgcurglworld)->env)->fog_b = _fglwreadfloat();
            ((_vgcurglworld)->env)->fog_near = _fglwreadfloat();
            ((_vgcurglworld)->env)->fog_far = _fglwreadfloat();
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("MSHS")) == 0) {
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("MESH")) == 0) {
            _freadglwmesh();
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("ENTS")) == 0) {
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("ENTI")) == 0) {
            __bbObjStore(&_vgcurgent, (BBObj *)(_freadglwentity()));
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("EFRM")) == 0) {
            __bbObjStore(&(_vgcurgent)->base_frame, (BBObj *)(_freadglwframe()));
            (void)_fgentitysettime(_vgcurgent, 0.0f);
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("EANM")) == 0) {
            (_vgcurgent)->anim_length = _fglwreadfloat();
            (_vgcurgent)->anim_speed = 1.0f;
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("EKFR")) == 0) {
            __bbObjStore(&keyframe, (BBObj *)(_freadglwframe()));
            __bbObjStore(&tail_frame, (BBObj *)((_vgcurgent)->keyframes));
            if (__bbObjCompare((BBObj *)(tail_frame), NULL) == 0) {
                __bbObjStore(&(_vgcurgent)->keyframes, (BBObj *)(keyframe));
            } else {
                while (__bbObjCompare((BBObj *)((tail_frame)->next_frame), NULL) != 0) {
                    __bbObjStore(&tail_frame, (BBObj *)((tail_frame)->next_frame));
                }
                __bbObjStore(&(tail_frame)->next_frame, (BBObj *)(keyframe));
            }
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("EFDS")) == 0) {
        } else if (__bbStrCompare(__bbStrLoad(&tag_sel), __bbStrConst("EFLD")) == 0) {
            __bbObjStore(&fld, (BBObj *)((struct _tgentfield *)__bbObjNew(&_tgentfield_type)));
            __bbStrStore(&(fld)->name, _fglwreadstring());
            __bbStrStore(&(fld)->value, _fglwreadstring());
            __bbObjStore(&tail_field, (BBObj *)((_vgcurgent)->fields));
            if (__bbObjCompare((BBObj *)(tail_field), NULL) == 0) {
                __bbObjStore(&(_vgcurgent)->fields, (BBObj *)(fld));
            } else {
                while (__bbObjCompare((BBObj *)((tail_field)->next_field), NULL) != 0) {
                    __bbObjStore(&tail_field, (BBObj *)((tail_field)->next_field));
                }
                __bbObjStore(&(tail_field)->next_field, (BBObj *)(fld));
            }
        }
        _freadglwchunks(minor_ver);
        _fglwexitchunk();
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(saved_indent);
    __bbStrRelease(indent);
    __bbStrRelease(tag);
    __bbStrRelease(tag_sel);
    __bbObjRelease((BBObj *)keyframe);
    __bbObjRelease((BBObj *)tail_frame);
    __bbObjRelease((BBObj *)fld);
    __bbObjRelease((BBObj *)tail_field);
}

/* _freadglwmesh @ 0x00d300 (2384 B) */
void _freadglwmesh(void) {
    BBStr * mesh_name = NULL;
    (void)mesh_name;
    BBStr * filename = NULL;
    (void)filename;
    int32_t mesh_type = 0;
    (void)mesh_type;
    int32_t tex_count = 0;
    (void)tex_count;
    int32_t entity = 0;
    (void)entity;
    int32_t mesh_type_sel = 0;
    (void)mesh_type_sel;
    BBStr * light_type_sel = NULL;
    (void)light_type_sel;
    struct _tgmesh * mesh = NULL;
    (void)mesh;
    int32_t layer_idx = 0;
    (void)layer_idx;
    BBStr * tex_file = NULL;
    (void)tex_file;
    int32_t tex_flags = 0;
    (void)tex_flags;
    int32_t tex_blend = 0;
    (void)tex_blend;
    float scale_u = 0.0f;
    (void)scale_u;
    float scale_v = 0.0f;
    (void)scale_v;
    int32_t tex_handle = 0;
    (void)tex_handle;
    struct _tgmesh * tail_mesh = NULL;
    (void)tail_mesh;
    __bbStrStore(&mesh_name, _fglwreadstring());
    __bbStrStore(&filename, _fglwreadstring());
    mesh_type = _fglwreadbyte();
    tex_count = _fglwreadbyte();
    _fcleartexturefilters();
    entity = 0;
    mesh_type_sel = mesh_type;
    switch (mesh_type_sel) {
    case 0:
        _ftexturefilter(__bbStrConst(""), 9);
        if (_finstr(_fupper(__bbStrLoad(&filename)), __bbStrConst(".GLM"), 1) != 0) {
            entity = _floadglm(__bbStrLoad(&filename), __bbStrConst(""), 4);
        } else {
            entity = _floadmesh(__bbStrLoad(&filename), 0);
        }
        break;
    case 1:
        entity = _floadterrain(__bbStrLoad(&filename), 0);
        break;
    case 3:
        entity = _fcreateplane(2, 0);
        break;
    case 2:
        entity = _floadsprite(__bbStrLoad(&filename), 9, 0);
        break;
    case 4:
        __bbStrStore(&light_type_sel, __bbStrLoad(&filename));
        if (__bbStrCompare(__bbStrLoad(&light_type_sel), __bbStrConst("1")) == 0) {
            entity = _fcreatelight(1, 0);
        } else if (__bbStrCompare(__bbStrLoad(&light_type_sel), __bbStrConst("2")) == 0) {
            entity = _fcreatelight(2, 0);
        } else if (__bbStrCompare(__bbStrLoad(&light_type_sel), __bbStrConst("3")) == 0) {
            entity = _fcreatelight(3, 0);
        }
        break;
    case 5:
        entity = _fcreatepivot(0);
        break;
    case 6:
        entity = _fcreatepivot(0);
        break;
    case 7:
        entity = _fcreatepivot(0);
        break;
    }
    _fhideentity(entity);
    __bbObjStore(&mesh, (BBObj *)((struct _tgmesh *)__bbObjNew(&_tgmesh_type)));
    __bbStrStore(&(mesh)->name, __bbStrLoad(&mesh_name));
    (mesh)->entity = entity;
    (mesh)->mesh_type = mesh_type;
    for (layer_idx = 0; layer_idx <= (tex_count - 1); layer_idx = layer_idx + 1) {
        __bbStrStore(&tex_file, _fglwreadstring());
        tex_flags = _fglwreadint();
        tex_blend = _fglwreadint();
        scale_u = _fglwreadfloat();
        scale_v = _fglwreadfloat();
        if (((mesh_type != 4) & (mesh_type != 5)) != 0) {
            tex_handle = _floadtexture(__bbStrLoad(&tex_file), tex_flags);
            if (tex_handle != 0) {
                _ftextureblend(tex_handle, tex_blend);
                _fscaletexture(tex_handle, scale_u, scale_v);
                _fentitytexture((mesh)->entity, tex_handle, 0, layer_idx);
                if (((layer_idx == 1) & (mesh_type == 1)) != 0) {
                    (mesh)->detail_texture = tex_handle;
                } else {
                    _ffreetexture(tex_handle);
                }
            }
        }
    }
    _ftexturefilter(__bbStrConst(""), 9);
    __bbObjStore(&tail_mesh, (BBObj *)(_vg_otempmeshes));
    if (__bbObjCompare((BBObj *)(tail_mesh), NULL) == 0) {
        __bbObjStore(&_vg_otempmeshes, (BBObj *)(mesh));
    } else {
        while (__bbObjCompare((BBObj *)((tail_mesh)->next_mesh), NULL) != 0) {
            __bbObjStore(&tail_mesh, (BBObj *)((tail_mesh)->next_mesh));
        }
        __bbObjStore(&(tail_mesh)->next_mesh, (BBObj *)(mesh));
    }
    goto L_leave;
L_leave:;
    __bbStrRelease(mesh_name);
    __bbStrRelease(filename);
    __bbStrRelease(light_type_sel);
    __bbStrRelease(tex_file);
    __bbObjRelease((BBObj *)mesh);
    __bbObjRelease((BBObj *)tail_mesh);
}

/* _freadglwentity @ 0x00dc50 (6688 B) */
struct _tgentity * _freadglwentity(void) {
    struct _tgentity * _ret = NULL;
    struct _tgentity * gent = NULL;
    (void)gent;
    BBStr * ent_name = NULL;
    (void)ent_name;
    BBStr * mesh_name = NULL;
    (void)mesh_name;
    struct _tgmesh * mesh = NULL;
    (void)mesh;
    int32_t param_count = 0;
    (void)param_count;
    int32_t param_idx = 0;
    (void)param_idx;
    int32_t mesh_type_sel = 0;
    (void)mesh_type_sel;
    int32_t mirror_ent = 0;
    (void)mirror_ent;
    int32_t cross_sprite = 0;
    (void)cross_sprite;
    int32_t bounds_cube = 0;
    (void)bounds_cube;
    float cube_xz = 0.0f;
    (void)cube_xz;
    float cube_y = 0.0f;
    (void)cube_y;
    int32_t proxy_mesh = 0;
    (void)proxy_mesh;
    int32_t sprite_ent = 0;
    (void)sprite_ent;
    int32_t cross_face = 0;
    (void)cross_face;
    struct _tgentity * tail_ent = NULL;
    (void)tail_ent;
    float t_26;
    float t_40;
    float t_47;
    float t_56;
    float t_58;
    float t_65;
    float t_71;
    float t_76;
    __bbObjStore(&gent, (BBObj *)((struct _tgentity *)__bbObjNew(&_tgentity_type)));
    __bbStrStore(&ent_name, _fglwreadstring());
    __bbStrStore(&mesh_name, _fglwreadstring());
    __bbStrStore(&(gent)->name, __bbStrLoad(&ent_name));
    __bbObjStore(&mesh, (BBObj *)(_ffindgmesh(__bbStrLoad(&mesh_name))));
    (gent)->mesh_type = (mesh)->mesh_type;
    __bbObjStore(&(gent)->user_data, (BBObj *)((struct _tgentusr *)__bbObjNew(&_tgentusr_type)));
    if ((((mesh)->mesh_type != 0) & ((mesh)->mesh_type != 2)) != 0) {
        (gent)->entity = (mesh)->entity;
    } else {
        (gent)->entity = _fcopyentity((mesh)->entity, 0);
    }
    (gent)->shininess = _fglwreadfloat();
    (gent)->alpha = _fglwreadfloat();
    (gent)->color_r = _fglwreadfloat();
    (gent)->color_g = _fglwreadfloat();
    (gent)->color_b = _fglwreadfloat();
    (gent)->blend = _fglwreadbyte();
    (gent)->fx = _fglwreadint();
    (gent)->visible = _fglwreadbyte();
    param_count = _fglwreadbyte();
    for (param_idx = 0; param_idx <= (param_count - 1); param_idx = param_idx + 1) {
        __bbStrStore(&((gent)->params[param_idx]), _fglwreadstring());
    }
    mesh_type_sel = (mesh)->mesh_type;
    switch (mesh_type_sel) {
    case 1:
        _fterraindetail((gent)->entity, __bbStrToInt(__bbStrLoad(&((gent)->params[0]))), __bbStrToInt(__bbStrLoad(&((gent)->params[1]))));
        _fterrainshading((gent)->entity, __bbStrToInt(__bbStrLoad(&((gent)->params[2]))));
        break;
    case 3:
        if (__bbStrCompare(__bbStrLoad(&((gent)->params[0])), __bbStrConst("1")) == 0) {
            mirror_ent = _fcreatemirror((gent)->entity);
            _fpositionentity(mirror_ent, 0.0f, 0.0f, 0.0f, 0);
            _fnameentity(mirror_ent, __bbStrConst("mirror"));
        }
        break;
    case 2:
        _frotatesprite((gent)->entity, __bbStrToFloat(__bbStrLoad(&((gent)->params[0]))));
        if (_flen(__bbStrLoad(&((gent)->params[1]))) > 2) {
            (void)_fparsestring(__bbStrLoad(&((gent)->params[1])), __bbStrConst(" "));
            t_26 = __bbStrToFloat(_fgetparsedstring(0));
            (void)t_26;
            _fscalesprite((gent)->entity, t_26, __bbStrToFloat(_fgetparsedstring(1)));
        }
        if (__bbStrCompare(__bbStrLoad(&((gent)->params[2])), __bbStrConst("5")) < 0) {
            _fspriteviewmode((gent)->entity, __bbStrToInt(__bbStrLoad(&((gent)->params[2]))));
        } else {
            (gent)->fx = (gent)->fx | 16;
            _fspriteviewmode((gent)->entity, 2);
            cross_sprite = _fcopyentity((gent)->entity, 0);
            _fnameentity(cross_sprite, __bbStrConst("_child"));
            _fentityparent(cross_sprite, (gent)->entity, 1);
            _fpositionentity(cross_sprite, 0.0f, 0.0f, 0.0f, 0);
            _frotateentity(cross_sprite, 0.0f, 90.0f, 0.0f, 0);
            _fentityshininess(cross_sprite, (gent)->shininess);
            _fentityalpha(cross_sprite, (gent)->alpha);
            _fentitycolor(cross_sprite, (gent)->color_r, (gent)->color_g, (gent)->color_b);
            _fentityblend(cross_sprite, (gent)->blend);
            _fentityfx(cross_sprite, (gent)->fx);
            bounds_cube = _fcreatecube((gent)->entity);
            cube_xz = __bbStrToFloat(_fgetparsedstring(0)) / 4.0f;
            cube_y = __bbStrToFloat(_fgetparsedstring(0));
            _fscaleentity(bounds_cube, cube_xz, cube_y, cube_xz, 0);
            _fpositionentity(bounds_cube, 0.0f, -0.69999999f, 0.0f, 0);
            _fentityalpha(bounds_cube, 0.0f);
        }
        if (_flen(__bbStrLoad(&((gent)->params[3]))) > 2) {
            (void)_fparsestring(__bbStrLoad(&((gent)->params[3])), __bbStrConst(" "));
            t_40 = __bbStrToFloat(_fgetparsedstring(0));
            (void)t_40;
            _fhandlesprite((gent)->entity, t_40, __bbStrToFloat(_fgetparsedstring(1)));
        }
        break;
    case 4:
        _flightrange((gent)->entity, __bbStrToFloat(__bbStrLoad(&((gent)->params[0]))));
        if (_flen(__bbStrLoad(&((gent)->params[1]))) > 2) {
            (void)_fparsestring(__bbStrLoad(&((gent)->params[1])), __bbStrConst(" "));
            t_47 = __bbStrToFloat(_fgetparsedstring(0));
            (void)t_47;
            _flightconeangles((gent)->entity, t_47, __bbStrToFloat(_fgetparsedstring(1)));
        }
        break;
    }
    if ((((((mesh)->mesh_type != 4) & ((mesh)->mesh_type != 5)) & ((mesh)->mesh_type != 6)) & ((mesh)->mesh_type != 7)) != 0) {
        _fentityshininess((gent)->entity, (gent)->shininess);
        _fentityalpha((gent)->entity, (gent)->alpha);
        _fentitycolor((gent)->entity, (gent)->color_r, (gent)->color_g, (gent)->color_b);
        _fentityblend((gent)->entity, (gent)->blend);
        _fentityfx((gent)->entity, (gent)->fx);
    } else if ((mesh)->mesh_type == 4) {
        _flightcolor((gent)->entity, (gent)->color_r, (gent)->color_g, (gent)->color_b);
    }
    if ((mesh)->mesh_type == 2) {
        if ((((__bbStrCompare(__bbStrLoad(&((gent)->params[2])), __bbStrConst("1")) == 0) | (__bbStrCompare(__bbStrLoad(&((gent)->params[2])), __bbStrConst("3")) == 0)) | (__bbStrCompare(__bbStrLoad(&((gent)->params[2])), __bbStrConst("4")) == 0)) != 0) {
            proxy_mesh = _fcreatesphere(2, (gent)->entity);
            (void)_fparsestring(__bbStrLoad(&((gent)->params[1])), __bbStrConst(" "));
            t_56 = __bbStrToFloat(_fgetparsedstring(1));
            (void)t_56;
            t_58 = __bbStrToFloat(_fgetparsedstring(0));
            (void)t_58;
            _fscalemesh(proxy_mesh, __bbStrToFloat(_fgetparsedstring(0)), t_56, t_58);
            _fentityalpha(proxy_mesh, 0.0f);
            _fentityparent(proxy_mesh, 0, 1);
            sprite_ent = (gent)->entity;
            (gent)->entity = proxy_mesh;
            _fentityparent(sprite_ent, (gent)->entity, 1);
        } else if (__bbStrCompare(__bbStrLoad(&((gent)->params[2])), __bbStrConst("2")) == 0) {
            proxy_mesh = _fglwcreateface((gent)->entity, 1);
            (void)_fparsestring(__bbStrLoad(&((gent)->params[1])), __bbStrConst(" "));
            t_65 = __bbStrToFloat(_fgetparsedstring(1));
            (void)t_65;
            _fscalemesh(proxy_mesh, __bbStrToFloat(_fgetparsedstring(0)), t_65, 1.0f);
            _fentityalpha(proxy_mesh, 0.0f);
            _fentityparent(proxy_mesh, 0, 1);
            sprite_ent = (gent)->entity;
            (gent)->entity = proxy_mesh;
            _fentityparent(sprite_ent, (gent)->entity, 1);
        } else {
            proxy_mesh = _fglwcreateface((gent)->entity, 1);
            (void)_fparsestring(__bbStrLoad(&((gent)->params[1])), __bbStrConst(" "));
            t_71 = __bbStrToFloat(_fgetparsedstring(1));
            (void)t_71;
            _fscalemesh(proxy_mesh, __bbStrToFloat(_fgetparsedstring(0)), t_71, 1.0f);
            _fentityalpha(proxy_mesh, 0.0f);
            _fentityparent(proxy_mesh, 0, 1);
            sprite_ent = (gent)->entity;
            (gent)->entity = proxy_mesh;
            _fentityparent(sprite_ent, (gent)->entity, 1);
            cross_face = _fglwcreateface(proxy_mesh, 1);
            t_76 = __bbStrToFloat(_fgetparsedstring(1));
            (void)t_76;
            _fscalemesh(cross_face, __bbStrToFloat(_fgetparsedstring(0)), t_76, 1.0f);
            _frotateentity(cross_face, 0.0f, 90.0f, 0.0f, 0);
            _fentityalpha(cross_face, 0.0f);
        }
    }
    (gent)->detail_texture = (mesh)->detail_texture;
    if ((gent)->visible != 0) {
        _fshowentity((gent)->entity);
    } else {
        _fhideentity((gent)->entity);
    }
    __bbObjStore(&(gent)->world, (BBObj *)(_vgcurglworld));
    __bbObjStore(&tail_ent, (BBObj *)((_vgcurglworld)->entities));
    if (__bbObjCompare((BBObj *)(tail_ent), NULL) == 0) {
        __bbObjStore(&(_vgcurglworld)->entities, (BBObj *)(gent));
    } else {
        while (__bbObjCompare((BBObj *)((tail_ent)->next_entity), NULL) != 0) {
            __bbObjStore(&tail_ent, (BBObj *)((tail_ent)->next_entity));
        }
        __bbObjStore(&(tail_ent)->next_entity, (BBObj *)(gent));
    }
    _ret = gent;
    goto L_leave;
L_leave:;
    __bbStrRelease(ent_name);
    __bbStrRelease(mesh_name);
    __bbObjRelease((BBObj *)gent);
    __bbObjRelease((BBObj *)mesh);
    __bbObjRelease((BBObj *)tail_ent);
    return _ret;
}

/* _fglwcreateface @ 0x00f670 (528 B) */
int32_t _fglwcreateface(int32_t parent, int32_t double_sided) {
    (void)parent;
    (void)double_sided;
    int32_t mesh = 0;
    (void)mesh;
    int32_t surface = 0;
    (void)surface;
    mesh = _fcreatemesh(parent);
    surface = _fcreatesurface(mesh, 0);
    (void)_faddvertex(surface, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    (void)_faddvertex(surface, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    (void)_faddvertex(surface, 1.0f, -1.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    (void)_faddvertex(surface, -1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    (void)_faddtriangle(surface, 0, 1, 2);
    (void)_faddtriangle(surface, 0, 2, 3);
    if (double_sided != 0) {
        (void)_faddtriangle(surface, 2, 1, 0);
        (void)_faddtriangle(surface, 3, 2, 0);
    }
    return mesh;
}

/* _freadglwframe @ 0x00f880 (1840 B) */
struct _tgentframe * _freadglwframe(void) {
    struct _tgentframe * _ret = NULL;
    struct _tgentframe * frame = NULL;
    (void)frame;
    BBStr * debug_str = NULL;
    (void)debug_str;
    __bbObjStore(&frame, (BBObj *)((struct _tgentframe *)__bbObjNew(&_tgentframe_type)));
    (frame)->frame_time = _fglwreadfloat();
    (frame)->pos_x = _fglwreadfloat();
    (frame)->pos_y = _fglwreadfloat();
    (frame)->pos_z = _fglwreadfloat();
    (frame)->pitch = _fglwreadfloat();
    (frame)->yaw = _fglwreadfloat();
    (frame)->roll = _fglwreadfloat();
    (frame)->scale_x = _fglwreadfloat();
    (frame)->scale_y = _fglwreadfloat();
    (frame)->scale_z = _fglwreadfloat();
    __bbStrStore(&debug_str, __bbStrConcat(__bbStrFromFloat((frame)->frame_time), __bbStrConst("(")));
    __bbStrStore(&debug_str, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrLoad(&debug_str), __bbStrConst("Pos=")), __bbStrFromFloat((frame)->pos_x)), __bbStrConst(",")), __bbStrFromFloat((frame)->pos_y)), __bbStrConst(",")), __bbStrFromFloat((frame)->pos_z)), __bbStrConst("  ")));
    __bbStrStore(&debug_str, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrLoad(&debug_str), __bbStrConst("Angles=")), __bbStrFromFloat((frame)->pitch)), __bbStrConst(",")), __bbStrFromFloat((frame)->yaw)), __bbStrConst(",")), __bbStrFromFloat((frame)->roll)), __bbStrConst("  ")));
    __bbStrStore(&debug_str, __bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrConcat(__bbStrLoad(&debug_str), __bbStrConst("Scale=")), __bbStrFromFloat((frame)->scale_x)), __bbStrConst(",")), __bbStrFromFloat((frame)->scale_y)), __bbStrConst(",")), __bbStrFromFloat((frame)->scale_z)), __bbStrConst(")")));
    _ret = frame;
    goto L_leave;
L_leave:;
    __bbStrRelease(debug_str);
    __bbObjRelease((BBObj *)frame);
    return _ret;
}

/* _fapplygenv @ 0x00ffb0 (1856 B) */
int32_t _fapplygenv(void) {
    _fambientlight(((_vgcurglworld)->env)->ambient_r, ((_vgcurglworld)->env)->ambient_g, ((_vgcurglworld)->env)->ambient_b);
    if (((_vgcurglworld)->env)->skybox_entity != 0) {
        _ffreeentity(((_vgcurglworld)->env)->skybox_entity);
        ((_vgcurglworld)->env)->skybox_entity = 0;
    }
    if (((_vgcurglworld)->env)->skybox_enabled != 0) {
        if (_ffiletype(__bbStrConcat(__bbStrConcat(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst("_FR")), __bbStrConst(".bmp"))) != 0) {
            ((_vgcurglworld)->env)->skybox_entity = _floadskybox(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst(".bmp"), ((_vgcurglworld)->env)->skybox_scale, ((_vgcurglworld)->env)->skybox_offset_y);
        } else if (_ffiletype(__bbStrConcat(__bbStrConcat(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst("_FR")), __bbStrConst(".png"))) != 0) {
            ((_vgcurglworld)->env)->skybox_entity = _floadskybox(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst(".png"), ((_vgcurglworld)->env)->skybox_scale, ((_vgcurglworld)->env)->skybox_offset_y);
        } else if (_ffiletype(__bbStrConcat(__bbStrConcat(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst("_FR")), __bbStrConst(".jpg"))) != 0) {
            ((_vgcurglworld)->env)->skybox_entity = _floadskybox(__bbStrLoad(&((_vgcurglworld)->env)->skybox_path), __bbStrConst(".jpg"), ((_vgcurglworld)->env)->skybox_scale, ((_vgcurglworld)->env)->skybox_offset_y);
        }
    }
    _fcamerafogmode((_vgcurglworld)->camera, ((_vgcurglworld)->env)->fog_mode);
    _fcamerafogcolor((_vgcurglworld)->camera, ((_vgcurglworld)->env)->fog_r, ((_vgcurglworld)->env)->fog_g, ((_vgcurglworld)->env)->fog_b);
    _fcamerafogrange((_vgcurglworld)->camera, ((_vgcurglworld)->env)->fog_near, ((_vgcurglworld)->env)->fog_far);
    _fcameraclscolor((_vgcurglworld)->camera, ((_vgcurglworld)->env)->cls_r, ((_vgcurglworld)->env)->cls_g, ((_vgcurglworld)->env)->cls_b);
    _fcamerarange((_vgcurglworld)->camera, ((_vgcurglworld)->env)->cam_near, ((_vgcurglworld)->env)->cam_far);
    return 0;
}

/* _ffindgmesh @ 0x0106f0 (336 B) */
struct _tgmesh * _ffindgmesh(BBStr * mesh_name) {
    (void)mesh_name;
    struct _tgmesh * _ret = NULL;
    struct _tgmesh * cur_mesh = NULL;
    (void)cur_mesh;
    __bbObjStore(&cur_mesh, (BBObj *)(_vg_otempmeshes));
    while (__bbObjCompare((BBObj *)(cur_mesh), NULL) != 0) {
        if (__bbStrCompare(__bbStrLoad(&(cur_mesh)->name), __bbStrLoad(&mesh_name)) == 0) {
            _ret = cur_mesh;
            goto L_leave;
        }
        __bbObjStore(&cur_mesh, (BBObj *)((cur_mesh)->next_mesh));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbStrRelease(mesh_name);
    __bbObjRelease((BBObj *)cur_mesh);
    return _ret;
}

/* _ffindgentity @ 0x010840 (352 B) */
struct _tgentity * _ffindgentity(struct _tglworld * world, BBStr * ent_name) {
    (void)world;
    (void)ent_name;
    struct _tgentity * _ret = NULL;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
        if (__bbStrCompare(__bbStrLoad(&(cur_ent)->name), __bbStrLoad(&ent_name)) == 0) {
            _ret = cur_ent;
            goto L_leave;
        }
        __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbStrRelease(ent_name);
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}

/* _ffindgentitybyent @ 0x0109a0 (240 B) */
struct _tgentity * _ffindgentitybyent(struct _tglworld * world, int32_t entity) {
    (void)world;
    (void)entity;
    struct _tgentity * _ret = NULL;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
        if ((cur_ent)->entity == entity) {
            _ret = cur_ent;
            goto L_leave;
        }
        __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}

/* _fgentitysettime @ 0x010a90 (2672 B) */
int32_t _fgentitysettime(struct _tgentity * gent, float anim_time) {
    (void)gent;
    (void)anim_time;
    int32_t _ret = 0;
    struct _tgentframe * prev_frame = NULL;
    (void)prev_frame;
    struct _tgentframe * next_frame = NULL;
    (void)next_frame;
    int32_t orig_parent = 0;
    (void)orig_parent;
    int32_t temp_pivot = 0;
    (void)temp_pivot;
    struct _tgentframe * base_frame = NULL;
    (void)base_frame;
    float frame_span = 0.0f;
    (void)frame_span;
    float elapsed_time = 0.0f;
    (void)elapsed_time;
    float interp_t = 0.0f;
    (void)interp_t;
    float pos_x = 0.0f;
    (void)pos_x;
    float pos_y = 0.0f;
    (void)pos_y;
    float pos_z = 0.0f;
    (void)pos_z;
    float pitch = 0.0f;
    (void)pitch;
    float yaw = 0.0f;
    (void)yaw;
    float roll = 0.0f;
    (void)roll;
    float scale_x = 0.0f;
    (void)scale_x;
    float scale_y = 0.0f;
    (void)scale_y;
    float scale_z = 0.0f;
    (void)scale_z;
    if (anim_time > (gent)->anim_length) {
        anim_time = (gent)->anim_length;
    }
    if (anim_time < 0.0f) {
        anim_time = 0.0f;
    }
    if (__bbObjCompare((BBObj *)((gent)->keyframes), NULL) == 0) {
        __bbObjStore(&prev_frame, (BBObj *)((gent)->base_frame));
        _fpositionentity((gent)->entity, (prev_frame)->pos_x, (prev_frame)->pos_y, (prev_frame)->pos_z, 0);
        _frotateentity((gent)->entity, (prev_frame)->pitch, (prev_frame)->yaw, (prev_frame)->roll, 0);
        if ((((gent)->mesh_type != 6) & ((gent)->mesh_type != 7)) != 0) {
            _fscaleentity((gent)->entity, (prev_frame)->scale_x, (prev_frame)->scale_y, (prev_frame)->scale_z, 0);
        }
        _ret = 0;
        goto L_leave;
    }
    __bbObjStore(&next_frame, (BBObj *)((gent)->keyframes));
    __bbObjStore(&prev_frame, NULL);
    while (__bbObjCompare((BBObj *)(next_frame), NULL) != 0) {
        if ((next_frame)->frame_time > anim_time) {
            break;
        }
        if ((next_frame)->frame_time == anim_time) {
            __bbObjStore(&prev_frame, (BBObj *)(next_frame));
            __bbObjStore(&next_frame, NULL);
            break;
        }
        __bbObjStore(&prev_frame, (BBObj *)(next_frame));
        __bbObjStore(&next_frame, (BBObj *)((next_frame)->next_frame));
    }
    orig_parent = _fgetparent((gent)->entity);
    temp_pivot = _fcreatepivot(orig_parent);
    __bbObjStore(&base_frame, (BBObj *)((gent)->base_frame));
    _fpositionentity(temp_pivot, (base_frame)->pos_x, (base_frame)->pos_y, (base_frame)->pos_z, 0);
    _frotateentity(temp_pivot, (base_frame)->pitch, (base_frame)->yaw, (base_frame)->roll, 0);
    _fentityparent((gent)->entity, temp_pivot, 1);
    if (__bbObjCompare((BBObj *)(next_frame), NULL) != 0) {
        frame_span = (next_frame)->frame_time - (prev_frame)->frame_time;
        elapsed_time = anim_time - (prev_frame)->frame_time;
        interp_t = elapsed_time / frame_span;
        if (frame_span == 0.0f) {
            interp_t = 0.0f;
        }
        pos_x = ((1.0f - interp_t) * (prev_frame)->pos_x) + (interp_t * (next_frame)->pos_x);
        pos_y = ((1.0f - interp_t) * (prev_frame)->pos_y) + (interp_t * (next_frame)->pos_y);
        pos_z = ((1.0f - interp_t) * (prev_frame)->pos_z) + (interp_t * (next_frame)->pos_z);
        pitch = _fcurveangle((prev_frame)->pitch, (next_frame)->pitch, interp_t);
        yaw = _fcurveangle((prev_frame)->yaw, (next_frame)->yaw, interp_t);
        roll = _fcurveangle((prev_frame)->roll, (next_frame)->roll, interp_t);
        scale_x = ((1.0f - interp_t) * (prev_frame)->scale_x) + (interp_t * (next_frame)->scale_x);
        scale_y = ((1.0f - interp_t) * (prev_frame)->scale_y) + (interp_t * (next_frame)->scale_y);
        scale_z = ((1.0f - interp_t) * (prev_frame)->scale_z) + (interp_t * (next_frame)->scale_z);
        _fpositionentity((gent)->entity, pos_x, pos_y, pos_z, 0);
        _frotateentity((gent)->entity, pitch, yaw, roll, 0);
        if ((((gent)->mesh_type != 6) & ((gent)->mesh_type != 7)) != 0) {
        }
    } else {
        _fpositionentity((gent)->entity, (prev_frame)->pos_x, (prev_frame)->pos_y, (prev_frame)->pos_z, 0);
        _frotateentity((gent)->entity, (prev_frame)->pitch, (prev_frame)->yaw, (prev_frame)->roll, 0);
        if ((((gent)->mesh_type != 6) & ((gent)->mesh_type != 7)) != 0) {
        }
    }
    _fentityparent((gent)->entity, orig_parent, 1);
    _ffreeentity(temp_pivot);
    (gent)->anim_time = anim_time;
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)prev_frame);
    __bbObjRelease((BBObj *)next_frame);
    __bbObjRelease((BBObj *)base_frame);
    return _ret;
}

/* _fgentitysetparent @ 0x011500 (576 B) */
int32_t _fgentitysetparent(struct _tgentity * gent, int32_t parent) {
    (void)gent;
    (void)parent;
    _fentityparent((gent)->entity, parent, 1);
    _fnameentity((gent)->entity, __bbStrConst("_child"));
    (gent)->parent = parent;
    ((gent)->base_frame)->pos_x = _fentityx((gent)->entity, 0);
    ((gent)->base_frame)->pos_y = _fentityy((gent)->entity, 0);
    ((gent)->base_frame)->pos_z = _fentityz((gent)->entity, 0);
    ((gent)->base_frame)->pitch = _fentitypitch((gent)->entity, 0);
    ((gent)->base_frame)->yaw = _fentityyaw((gent)->entity, 0);
    ((gent)->base_frame)->roll = _fentityroll((gent)->entity, 0);
    return 0;
}

/* _fglworldgetgentities @ 0x011740 (48 B) */
struct _tgentity * _fglworldgetgentities(struct _tglworld * world) {
    (void)world;
    return (world)->entities;
}

/* _fglworldnextgentity @ 0x011770 (48 B) */
struct _tgentity * _fglworldnextgentity(struct _tgentity * gent) {
    (void)gent;
    return (gent)->next_entity;
}

/* _fgentitygetfields @ 0x0117a0 (48 B) */
struct _tgentfield * _fgentitygetfields(struct _tgentity * gent) {
    (void)gent;
    return (gent)->fields;
}

/* _fgentitynextfield @ 0x0117d0 (48 B) */
struct _tgentfield * _fgentitynextfield(struct _tgentfield * fld) {
    (void)fld;
    return (fld)->next_field;
}

/* _fgentitygetfield @ 0x011800 (352 B) */
struct _tgentfield * _fgentitygetfield(struct _tgentity * gent, BBStr * field_name) {
    (void)gent;
    (void)field_name;
    struct _tgentfield * _ret = NULL;
    struct _tgentfield * cur_field = NULL;
    (void)cur_field;
    __bbObjStore(&cur_field, (BBObj *)((gent)->fields));
    while (__bbObjCompare((BBObj *)(cur_field), NULL) != 0) {
        if (__bbStrCompare(__bbStrLoad(&(cur_field)->name), __bbStrLoad(&field_name)) == 0) {
            _ret = cur_field;
            goto L_leave;
        }
        __bbObjStore(&cur_field, (BBObj *)((cur_field)->next_field));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbStrRelease(field_name);
    __bbObjRelease((BBObj *)cur_field);
    return _ret;
}

/* _fgentitygetfieldvalue @ 0x011960 (416 B) */
BBStr * _fgentitygetfieldvalue(struct _tgentity * gent, BBStr * field_name) {
    (void)gent;
    (void)field_name;
    BBStr * _ret = NULL;
    struct _tgentfield * cur_field = NULL;
    (void)cur_field;
    __bbObjStore(&cur_field, (BBObj *)((gent)->fields));
    while (__bbObjCompare((BBObj *)(cur_field), NULL) != 0) {
        if (__bbStrCompare(__bbStrLoad(&(cur_field)->name), __bbStrLoad(&field_name)) == 0) {
            _ret = __bbStrLoad(&(cur_field)->value);
            goto L_leave;
        }
        __bbObjStore(&cur_field, (BBObj *)((cur_field)->next_field));
    }
    _ret = __bbStrConst("");
    goto L_leave;
L_leave:;
    __bbStrRelease(field_name);
    __bbObjRelease((BBObj *)cur_field);
    return _ret;
}

/* _fglworldupdate @ 0x011b00 (480 B) */
int32_t _fglworldupdate(struct _tglworld * world, int32_t update_entities) {
    (void)world;
    (void)update_entities;
    int32_t _ret = 0;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    if (((world)->env)->skybox_entity != 0) {
        _fpositionentity(((world)->env)->skybox_entity, _fentityx((world)->camera, 0), _fentityy((world)->camera, 0), _fentityz((world)->camera, 0), 0);
    }
    if (update_entities != 0) {
        __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
        while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
            (void)_fupdategentity(cur_ent);
            __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
        }
    }
    _ret = 0;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}

/* _fupdategentity @ 0x011ce0 (768 B) */
int32_t _fupdategentity(struct _tgentity * gent) {
    (void)gent;
    if ((gent)->anim_playing != 0) {
        if ((gent)->anim_forward != 0) {
            (gent)->anim_time = (_vg_fdeltatime * (gent)->anim_speed) + (gent)->anim_time;
        } else {
            (gent)->anim_time = (gent)->anim_time - (_vg_fdeltatime * (gent)->anim_speed);
        }
        if ((gent)->anim_time > (gent)->anim_length) {
            if ((gent)->anim_mode == 1) {
                (gent)->anim_time = 0.0f;
            } else if ((gent)->anim_mode == 2) {
                (gent)->anim_forward = (gent)->anim_forward == 0;
                (gent)->anim_time = (gent)->anim_length;
            } else if ((gent)->anim_mode == 3) {
                (gent)->anim_time = (gent)->anim_length;
                (gent)->anim_playing = 0;
            }
        }
        if ((gent)->anim_time < 0.0f) {
            if ((gent)->anim_mode == 1) {
                (gent)->anim_time = (gent)->anim_length;
            } else if ((gent)->anim_mode == 2) {
                (gent)->anim_forward = (gent)->anim_forward == 0;
                (gent)->anim_time = (gent)->anim_length;
            } else if ((gent)->anim_mode == 3) {
                (gent)->anim_time = 0.0f;
                (gent)->anim_playing = 0;
            }
        }
        (void)_fgentitysettime(gent, (gent)->anim_time);
    }
    return 0;
}

/* _fanimategentity @ 0x011fe0 (176 B) */
int32_t _fanimategentity(struct _tgentity * gent, int32_t anim_mode, float start_time) {
    (void)gent;
    (void)anim_mode;
    (void)start_time;
    (gent)->anim_time = start_time;
    if (anim_mode == 0) {
        (gent)->anim_playing = 0;
    } else {
        (gent)->anim_playing = 1;
        (void)_fgentitysettime(gent, (gent)->anim_time);
    }
    (gent)->anim_mode = anim_mode;
    (gent)->anim_forward = 1;
    return 0;
}

/* _fgentityspheretest @ 0x012090 (1488 B) */
int32_t _fgentityspheretest(struct _tgentity * gent, float x, float y, float z, float radius) {
    (void)gent;
    (void)x;
    (void)y;
    (void)z;
    (void)radius;
    float max_x = 0.0f;
    (void)max_x;
    float max_y = 0.0f;
    (void)max_y;
    float max_z = 0.0f;
    (void)max_z;
    float min_x = 0.0f;
    (void)min_x;
    float min_y = 0.0f;
    (void)min_y;
    float min_z = 0.0f;
    (void)min_z;
    float dist_sq = 0.0f;
    (void)dist_sq;
    float dx = 0.0f;
    (void)dx;
    float dy = 0.0f;
    (void)dy;
    float dz = 0.0f;
    (void)dz;
    float surface_dist = 0.0f;
    (void)surface_dist;
    if ((gent)->mesh_type == 6) {
        _ftformpoint(x, y, z, 0, (gent)->entity);
        x = _ftformedx();
        y = _ftformedy();
        z = _ftformedz();
        max_x = ((gent)->base_frame)->scale_x;
        max_y = ((gent)->base_frame)->scale_y;
        max_z = ((gent)->base_frame)->scale_z;
        min_x = -(max_x);
        min_y = -(max_y);
        min_z = -(max_z);
        dist_sq = 0.0f;
        if (x < min_x) {
            dist_sq = __bbFPow((x - min_x), 2.0f) + dist_sq;
        } else if (x > max_x) {
            dist_sq = __bbFPow((x - max_x), 2.0f) + dist_sq;
        }
        if (y < min_y) {
            dist_sq = __bbFPow((y - min_y), 2.0f) + dist_sq;
        } else if (y > max_y) {
            dist_sq = __bbFPow((y - max_y), 2.0f) + dist_sq;
        }
        if (z < min_z) {
            dist_sq = __bbFPow((z - min_z), 2.0f) + dist_sq;
        } else if (z > max_z) {
            dist_sq = __bbFPow((z - max_z), 2.0f) + dist_sq;
        }
        if (__bbFPow(radius, 2.0f) > dist_sq) {
            return 1;
        }
    } else if ((gent)->mesh_type == 7) {
        dx = _fentityx((gent)->entity, 1) - x;
        dy = _fentityy((gent)->entity, 1) - y;
        dz = _fentityz((gent)->entity, 1) - z;
        surface_dist = _fsqr(((__bbFPow(dx, 2.0f) + __bbFPow(dy, 2.0f)) + __bbFPow(dz, 2.0f))) - ((gent)->base_frame)->scale_x;
        if (surface_dist < radius) {
            return 1;
        }
    }
    return 0;
}

/* _fgetbspheregentity @ 0x012660 (288 B) */
struct _tgentity * _fgetbspheregentity(struct _tglworld * world, float x, float y, float z, float radius) {
    (void)world;
    (void)x;
    (void)y;
    (void)z;
    (void)radius;
    struct _tgentity * _ret = NULL;
    struct _tgentity * cur_ent = NULL;
    (void)cur_ent;
    __bbObjStore(&cur_ent, (BBObj *)((world)->entities));
    while (__bbObjCompare((BBObj *)(cur_ent), NULL) != 0) {
        if (_fgentityspheretest(cur_ent, x, y, z, radius) != 0) {
            _ret = cur_ent;
            goto L_leave;
        }
        __bbObjStore(&cur_ent, (BBObj *)((cur_ent)->next_entity));
    }
    _ret = NULL;
    goto L_leave;
L_leave:;
    __bbObjRelease((BBObj *)cur_ent);
    return _ret;
}
