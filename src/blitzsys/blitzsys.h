/*
 * src/blitzsys/blitzsys.h -- Decompiled interface for game/blitzsys.dll (BlitzSys v1.05).
 *
 * Original binary: 12,800 B, LCC-Win32 (linker 1.3), 43 exported CallDLL wrappers.
 * All CallDLL entrypoints follow Blitz3D's standard C ABI:
 *   int fn(const void *in_buf, int in_sz, void *out_buf, int out_sz);
 *
 * Runtime call-graph analysis of Vampiromania (RT_RCDATA/1111) proves the game
 * invokes only 2 of the 43 exports at runtime, both inside _fcdrom_exists:
 *   1. InitialiseDLL       (returns 105 = 0x69)
 *   2. GetDriveInfoWrapper (wraps Win32 GetVolumeInformationA)
 */
#ifndef VOG_BLITZSYS_H
#define VOG_BLITZSYS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BLITZSYS_VERSION 105 /* 0x69 in original blitzsys.dll @ 0x10003034 */

/* Active exports called by Vampiromania (_fcdrom_exists) */
int blitzsys_InitialiseDLL(const void *in_buf, int in_sz, void *out_buf, int out_sz);
int blitzsys_GetDriveInfoWrapper(const void *in_buf, int in_sz, void *out_buf, int out_sz);

/* Pure computational exports (portable across Linux & Windows) */
int blitzsys_CRCBuffer(const void *in_buf, int in_sz, void *out_buf, int out_sz);
int blitzsys_CRCFile(const void *in_buf, int in_sz, void *out_buf, int out_sz);

/* Dispatch any of the 43 blitzsys.dll export names cleanly (for Blitz3D CallDLL). */
int blitzsys_dispatch(const char *func_name,
                      const void *in_buf, int in_sz,
                      void *out_buf, int out_sz);

#ifdef __cplusplus
}
#endif

#endif /* VOG_BLITZSYS_H */
