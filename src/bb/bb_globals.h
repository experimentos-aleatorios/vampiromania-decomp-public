#ifndef VOG_BB_GLOBALS_H
#define VOG_BB_GLOBALS_H

#include "bb_types.h"

/* All 85 global variables (_v*) inferred from RT_RCDATA/1111. */
extern struct _tgameskeleton * _vg_gameskeleton; /* @ 0x06bef0 (_tgameskeleton*) */
extern float _vg_fdeltatime; /* @ 0x06bef4 (float) */
extern int32_t _vg_ideltatime; /* @ 0x06bef8 (int) */
extern float _vanglesix; /* @ 0x06befc (float) */
extern float _vanglesiy; /* @ 0x06bf00 (float) */
extern float _vanglesiz; /* @ 0x06bf04 (float) */
extern int32_t _vgnumparsed; /* @ 0x06bf18 (int) */
extern struct _tgmesh * _vg_otempmeshes; /* @ 0x06bf1c (_tgmesh*) */
extern int32_t _vglw_file; /* @ 0x06bf30 (int) */
extern int32_t _vglw_tos; /* @ 0x06bf34 (int) */
extern struct _tgentity * _vgcurgent; /* @ 0x06bf38 (_tgentity*) */
extern struct _tglworld * _vgcurglworld; /* @ 0x06bf3c (_tglworld*) */
extern int32_t _vcurguid8; /* @ 0x06bf40 (int) */
extern int32_t _vcurguid16; /* @ 0x06bf44 (int) */
extern int32_t _vcurguid32; /* @ 0x06bf48 (int) */
extern int32_t _vglangfile; /* @ 0x06bf4c (int) */
extern int32_t _vglangdescription; /* @ 0x06bf50 (int) */
extern BBStr * _vglangindex; /* @ 0x06bf54 (string) */
extern struct _tsoundparams * _vg_sound; /* @ 0x06bf58 (_tsoundparams*) */
extern int32_t _vg_hq_exitnow; /* @ 0x06bf5c (int) */
extern int32_t _vg_hq_subtitle; /* @ 0x06bf60 (int) */
extern int32_t _vg_hq_sound; /* @ 0x06bf64 (int) */
extern int32_t _vg_hq_width; /* @ 0x06bf68 (int) */
extern int32_t _vg_hq_height; /* @ 0x06bf6c (int) */
extern BBStr * _vsblitzsysdllnamea101b6; /* @ 0x06bf70 (string) */
extern BBStr * _vsblitzsysdllversiona101b6; /* @ 0x06bf80 (string) */
extern int32_t _vbchoosecolorfailedflaga101b6; /* @ 0x06bf8c (int) */
extern int32_t _viblitzsyslasterrornumbera101b6; /* @ 0x06bf90 (int) */
extern BBStr * _vsblitzsyslasterrordescriptiona101b6; /* @ 0x06bf94 (string) */
extern int32_t _vg_bboxent; /* @ 0x06bf9c (int) */
extern float _vg_bboxx; /* @ 0x06bfa0 (float) */
extern float _vg_bboxy; /* @ 0x06bfa4 (float) */
extern float _vg_bboxz; /* @ 0x06bfa8 (float) */
extern float _vg_bboxsx; /* @ 0x06bfac (float) */
extern float _vg_bboxsy; /* @ 0x06bfb0 (float) */
extern float _vg_bboxsz; /* @ 0x06bfb4 (float) */
extern int32_t _vg_showcredits; /* @ 0x06bfb8 (int) */
extern struct _tgame * _vg_game; /* @ 0x06bfbc (_tgame*) */
extern struct _tavatar * _vg_curavatar; /* @ 0x06bfc0 (_tavatar*) */
extern int32_t _vg_numselavatars; /* @ 0x06bfc4 (int) */
extern int32_t _vg_ijumptotime; /* @ 0x06bfc8 (int) */
extern float _vg_selcenterx; /* @ 0x06bfcc (float) */
extern float _vg_selcentery; /* @ 0x06bfd0 (float) */
extern float _vg_selcenterz; /* @ 0x06bfd4 (float) */
extern struct _tinterface * _vg_interface; /* @ 0x06bfd8 (_tinterface*) */
extern struct _ttsavegame * _vg_savegame; /* @ 0x06bfdc (_ttsavegame*) */
extern BBStr * _vg_savegamepath; /* @ 0x06bfe0 (string) */
extern BBStr * _vg_savegamefilename; /* @ 0x06bfe8 (string) */
extern int32_t _vg_savegamecurrentslot; /* @ 0x06bff0 (int) */
extern struct _ttscrolltext * _vg_scrolltext; /* @ 0x06c004 (_ttscrolltext*) */
extern struct _ttscrollsets * _vg_scrolltimer; /* @ 0x06c008 (_ttscrollsets*) */
extern int32_t _vg_camtarget; /* @ 0x06c00c (int) */
extern float _vg_fcamheight; /* @ 0x06c010 (float) */
extern float _vg_fcamdist; /* @ 0x06c014 (float) */
extern float _vg_flastcamx; /* @ 0x06c018 (float) */
extern float _vg_flastcamy; /* @ 0x06c01c (float) */
extern float _vg_flastcamz; /* @ 0x06c020 (float) */
extern int32_t _vg_bdirtyangle; /* @ 0x06c024 (int) */
extern int32_t _vg_bcancenter; /* @ 0x06c028 (int) */
extern float _vg_fcampitch; /* @ 0x06c02c (float) */
extern float _vg_fcamyaw; /* @ 0x06c030 (float) */
extern struct _tresources * _vg_res; /* @ 0x06c034 (_tresources*) */
extern struct _tvcr * _vg_vcr; /* @ 0x06c038 (_tvcr*) */
extern struct _tcontrols * _vg_controls; /* @ 0x06c03c (_tcontrols*) */
extern int32_t _vg_walkmode; /* @ 0x06c040 (int) */
extern int32_t _vg_iscrwidth; /* @ 0x06c044 (int) */
extern int32_t _vg_iscrheight; /* @ 0x06c048 (int) */
extern int32_t _vg_iscrdepth; /* @ 0x06c04c (int) */
extern int32_t _vg_iscrmode; /* @ 0x06c050 (int) */
extern int32_t _vg_bscrinfo; /* @ 0x06c054 (int) */
extern int32_t _vg_bwire; /* @ 0x06c058 (int) */
extern int32_t _vg_bwbuffer; /* @ 0x06c05c (int) */
extern int32_t _vg_bhwmultitex; /* @ 0x06c060 (int) */
extern int32_t _vg_bdither; /* @ 0x06c064 (int) */
extern int32_t _vg_mirror; /* @ 0x06c068 (int) */
extern int32_t _vg_detail; /* @ 0x06c06c (int) */
extern int32_t _vg_voiceon; /* @ 0x06c070 (int) */
extern int32_t _vg_musicon; /* @ 0x06c074 (int) */
extern int32_t _vg_sfxon; /* @ 0x06c078 (int) */
extern int32_t _vg_imusicvolume; /* @ 0x06c07c (int) */
extern int32_t _vg_isfxvolume; /* @ 0x06c080 (int) */
extern BBStr * _vg_playername; /* @ 0x06c084 (string) */
extern BBStr * _vg_drive_letter; /* @ 0x06c088 (string) */
extern int32_t _vg_mousex; /* @ 0x06c1b8 (int) */
extern int32_t _vg_mousey; /* @ 0x06c1bc (int) */

/* All 3 global arrays (_a*) decoded from RT_RCDATA/1111. */
extern BBArray _agparsedstr; /* @ 0x06bf08 (string[1D]) */
extern BBArray _aglw_stack; /* @ 0x06bf20 (int[1D]) */
extern BBArray _amd5_x; /* @ 0x06bff4 (int[1D]) */

/* Decoded __DATA table (2,732 items) & 4 Restore entry indices. */
#define BB_DATA_COUNT 2732
extern const BBDataItem bb_data_table[BB_DATA_COUNT + 1];
#define BB_DATA___MAIN (&bb_data_table[0]) /* __DATA+0x0000 */
#define BB_DATA_FILESIZE_CHECKLIST (&bb_data_table[0]) /* __DATA+0x0000 */
#define BB_DATA_SCROLLTEXT_INITIALIZE (&bb_data_table[1793]) /* __DATA+0x3808 */
#define BB_DATA_MENU_CHARGE (&bb_data_table[2087]) /* __DATA+0x4138 */
#define BB_DATA_CHARGECREDITSIMAGE (&bb_data_table[2678]) /* __DATA+0x53b0 */

#endif /* VOG_BB_GLOBALS_H */
