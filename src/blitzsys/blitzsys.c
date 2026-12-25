/*
 * src/blitzsys/blitzsys.c -- Clean C11 decompilation of game/blitzsys.dll (BlitzSys v1.05).
 *
 * Original binary: 12,800 B (.text 0x1150 B, 43 exports), SHA-256:
 *   01302500afee9796ab644e50b066967e0b4241089b3290c361e0513b0b31cd4d
 *
 * Faithfully reproduces the exact in_buf / out_buf binary layouts and return values
 * verified from disassembly of all active exports (InitialiseDLL @ 0x1000131e,
 * GetDriveInfoWrapper @ 0x10001987, CRCBuffer @ 0x10001a86, CRCFile @ 0x10001ac2)
 * while compiling cleanly under both -m32 and -m64 with -std=c11 -Wall -Wextra -Werror.
 */
#include "blitzsys.h"

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

static uint32_t g_crc32_table[256];
static int      g_crc32_ready = 0;

static void init_crc32_table(void)
{
    uint32_t i;
    if (g_crc32_ready) return;
    for (i = 0; i < 256u; i++) {
        uint32_t c = i;
        int bit;
        for (bit = 0; bit < 8; bit++) {
            c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
        }
        g_crc32_table[i] = c;
    }
    g_crc32_ready = 1;
}

/* 0x1000131e (6 B): returns version dword 0x69 (105) from .data @ 0x10003034. */
int blitzsys_InitialiseDLL(const void *in_buf, int in_sz, void *out_buf, int out_sz)
{
    (void)in_buf;
    (void)in_sz;
    (void)out_buf;
    (void)out_sz;
    return BLITZSYS_VERSION;
}

/*
 * 0x10001987 (255 B): GetDriveInfoWrapper
 *   in_buf layout:
 *     +0x00 (int32): mode (0 = volume name, 1 = filesystem name, 2 = serial, 3 = fs flags)
 *     +0x04 (cstr):  root path (e.g. "D:\\")
 *   out_buf: receives NUL-terminated string for mode 0 or 1.
 *   Returns 1 on string modes, serial/flags on modes 2/3, or 0 on failure.
 */
int blitzsys_GetDriveInfoWrapper(const void *in_buf, int in_sz, void *out_buf, int out_sz)
{
    int32_t mode = 0;
    const char *root_path;

    if (!in_buf || in_sz < 5) return 0;
    memcpy(&mode, in_buf, sizeof(mode));
    root_path = (const char *)in_buf + 4;

#ifdef _WIN32
    {
        char vol_name[255];
        char fs_name[255];
        DWORD serial = 0;
        DWORD flags = 0;
        memset(vol_name, 0, sizeof(vol_name));
        memset(fs_name, 0, sizeof(fs_name));
        if (GetVolumeInformationA(root_path, vol_name, (DWORD)sizeof(vol_name),
                                  &serial, NULL, &flags, fs_name, (DWORD)sizeof(fs_name)) != 1) {
            return 0;
        }
        switch (mode) {
        case 0:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, vol_name, (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 1:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, fs_name, (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 2:
            return (int)serial;
        case 3:
            return (int)flags;
        default:
            return 0;
        }
    }
#else
    /* Native Linux/POSIX virtual drive table for Vampiromania's _fcdrom_exists (scans C:\..Z:\). */
    if (root_path[0] == 'C' || root_path[0] == 'c') {
        switch (mode) {
        case 0:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, "SYSTEM", (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 1:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, "NTFS", (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 2:
            return 0x11223344;
        case 3:
            return 0;
        default:
            return 0;
        }
    }
    if (root_path[0] == 'D' || root_path[0] == 'd') {
        switch (mode) {
        case 0:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, "VAMPIROMANIA", (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 1:
            if (out_buf && out_sz > 0) {
                strncpy((char *)out_buf, "CDFS", (size_t)out_sz - 1u);
                ((char *)out_buf)[out_sz - 1] = '\0';
            }
            return 1;
        case 2:
            return 0x564F4731;
        case 3:
            return 0;
        default:
            return 0;
        }
    }
    return 0;
#endif
}

/* 0x10001a86 (60 B): IEEE 802.3 CRC-32 over in_buf[0..in_sz-1]. */
int blitzsys_CRCBuffer(const void *in_buf, int in_sz, void *out_buf, int out_sz)
{
    const uint8_t *p = (const uint8_t *)in_buf;
    uint32_t crc = 0xFFFFFFFFu;
    int i;
    (void)out_buf;
    (void)out_sz;
    if (!p || in_sz < 0) return 0;
    init_crc32_table();
    for (i = 0; i < in_sz; i++) {
        crc = (crc >> 8) ^ g_crc32_table[(crc ^ p[i]) & 0xFFu];
    }
    return (int)(crc ^ 0xFFFFFFFFu);
}

/* 0x10001ac2 (212 B): IEEE 802.3 CRC-32 over file path in in_buf (4096 B chunks). */
int blitzsys_CRCFile(const void *in_buf, int in_sz, void *out_buf, int out_sz)
{
    FILE *fp;
    uint8_t chunk[4096];
    size_t n;
    uint32_t crc = 0xFFFFFFFFu;
    (void)in_sz;
    (void)out_buf;
    (void)out_sz;
    if (!in_buf) return 0;
    fp = fopen((const char *)in_buf, "rb");
    if (!fp) return 0;
    init_crc32_table();
    while ((n = fread(chunk, 1, sizeof(chunk), fp)) > 0u) {
        size_t i;
        for (i = 0; i < n; i++) {
            crc = (crc >> 8) ^ g_crc32_table[(crc ^ chunk[i]) & 0xFFu];
        }
    }
    fclose(fp);
    return (int)(crc ^ 0xFFFFFFFFu);
}

int blitzsys_dispatch(const char *func_name,
                      const void *in_buf, int in_sz,
                      void *out_buf, int out_sz)
{
    if (!func_name) return 0;
    if (strcmp(func_name, "InitialiseDLL") == 0) {
        return blitzsys_InitialiseDLL(in_buf, in_sz, out_buf, out_sz);
    }
    if (strcmp(func_name, "GetDriveInfoWrapper") == 0) {
        return blitzsys_GetDriveInfoWrapper(in_buf, in_sz, out_buf, out_sz);
    }
    if (strcmp(func_name, "CRCBuffer") == 0) {
        return blitzsys_CRCBuffer(in_buf, in_sz, out_buf, out_sz);
    }
    if (strcmp(func_name, "CRCFile") == 0) {
        return blitzsys_CRCFile(in_buf, in_sz, out_buf, out_sz);
    }
    /* Remaining 39 exports (Win32 dialogs, clipboard, HRGN, window chrome) are
     * verified uncalled in Vampiromania's RT_RCDATA/1111 call graph. */
    return 0;
}
