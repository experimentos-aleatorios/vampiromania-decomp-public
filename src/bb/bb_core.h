#ifndef VOG_BB_CORE_H
#define VOG_BB_CORE_H

#include <stdint.h>
#include <stddef.h>
#include <math.h>

/* Core Blitz3D runtime data types (64-bit portable C11 representation). */

typedef struct BBStr {
    char *data;
    int32_t len;
    int32_t cap;
} BBStr;

typedef struct BBObjType BBObjType;
typedef struct BBVecType BBVecType;

typedef struct BBObj {
    void *fields;
    struct BBObj *next;
    struct BBObj *prev;
    BBObjType *type;
    int32_t ref_cnt;
} BBObj;

struct BBObjType {
    int32_t tag;
    BBObj used;
    BBObj free_list;
    int32_t field_cnt;
    const char *name;
};

struct BBVecType {
    int32_t tag;
    int32_t size;
    int32_t elem_tag;
};

typedef struct BBArray {
    void *data;
    int32_t elem_tag;
    int32_t dims;
    int32_t scales[4];
} BBArray;

typedef enum BBDataTag {
    BB_DATA_END = 0,
    BB_DATA_INT = 1,
    BB_DATA_FLT = 2,
    BB_DATA_STR = 4
} BBDataTag;

typedef struct BBDataItem {
    int32_t tag;
    int32_t i;
    float f;
    const char *s;
} BBDataItem;

/* Blitz3D float <-> int32 bitcast helpers (matching x86 GP-register float passing). */
static inline int32_t bb_f2i_bits(float f) {
    union { float f; int32_t i; } u; u.f = f; return u.i;
}
static inline float bb_i2f_bits(int32_t i) {
    union { float f; int32_t i; } u; u.i = i; return u.f;
}
static inline int32_t bb_f2i(float x) {
    return (int32_t)lrintf(x);
}
static inline int32_t *bb_field_i32(BBObj *o, int32_t idx) {
    return &((int32_t *)o->fields)[idx];
}
static inline float *bb_field_f32(BBObj *o, int32_t idx) {
    return &((float *)o->fields)[idx];
}
static inline BBStr **bb_field_str(BBObj *o, int32_t idx) {
    return &((BBStr **)o->fields)[idx];
}
static inline BBObj **bb_field_obj(BBObj *o, int32_t idx) {
    return &((BBObj **)o->fields)[idx];
}
static inline void **bb_field_vec(BBObj *o, int32_t idx) {
    return &((void **)o->fields)[idx];
}

/* Core 33 Blitz3D runtime helpers (__bb*). */
void __bbDimArray(BBArray * arr);
float __bbFAbs(float x);
float __bbFPow(float x, float y);
float __bbFSgn(float x);
int32_t __bbMod(int32_t a, int32_t b);
int32_t __bbObjCompare(BBObj * a, BBObj * b);
void __bbObjDelete(BBObj * o);
int32_t __bbObjEachFirst(void * var, BBObjType * type);
int32_t __bbObjEachNext(void * var);
BBObj * __bbObjFirst(BBObjType * type);
BBObj * __bbObjFromHandle(int32_t handle, BBObjType * type);
BBObj * __bbObjLast(BBObjType * type);
BBObj * __bbObjNew(BBObjType * type);
BBObj * __bbObjNext(BBObj * o);
void __bbObjRelease(BBObj * o);
void __bbObjStore(void * var, BBObj * val);
int32_t __bbObjToHandle(BBObj * o);
int32_t __bbReadInt(void);
BBStr * __bbReadStr(void);
void __bbRestore(const BBDataItem * data);
int32_t __bbStrCompare(BBStr * a, BBStr * b);
BBStr * __bbStrConcat(BBStr * a, BBStr * b);
BBStr * __bbStrConst(const char * s);
BBStr * __bbStrFromFloat(float x);
BBStr * __bbStrFromInt(int32_t x);
BBStr * __bbStrLoad(BBStr ** var);
void __bbStrRelease(BBStr * s);
void __bbStrStore(BBStr ** var, BBStr * val);
float __bbStrToFloat(BBStr * s);
int32_t __bbStrToInt(BBStr * s);
void __bbUndimArray(BBArray * arr);
void * __bbVecAlloc(BBVecType * type);
void __bbVecFree(void * vec, BBVecType * type);

#endif /* VOG_BB_CORE_H */
