; Auto-lifted from vog.exe RT_RCDATA/1111 — module 12_bbox_mapsound (functions 245..251)

; === _fsetupbbox @ 0x01e920 (240 B) ===
Function setupbbox(parent, x#, y#, z#, width#, height#, depth#)
    g_bboxent = CreateCube(parent)
    EntityAlpha(g_bboxent, 0.5)
    g_bboxx = x
    g_bboxy = y
    g_bboxz = z
    g_bboxsx = width
    g_bboxsy = height
    g_bboxsz = depth
    FitMesh(g_bboxent, g_bboxx, g_bboxy, g_bboxz, g_bboxsx, g_bboxsy, g_bboxsz, 0)
    Return
End Function

; === _fupdatebbox @ 0x01ea10 (1216 B) ===
Function updatebbox()
    If g_bboxent <> 0
        If KeyDown(54) <> 0
            If KeyDown(38) <> 0
                g_bboxsx = (0.1 * g_fdeltatime) + g_bboxsx
            EndIf
            If KeyDown(36) <> 0
                g_bboxsx = g_bboxsx - (0.1 * g_fdeltatime)
            EndIf
            If KeyDown(23) <> 0
                g_bboxsy = (0.1 * g_fdeltatime) + g_bboxsy
            EndIf
            If KeyDown(37) <> 0
                g_bboxsy = g_bboxsy - (0.1 * g_fdeltatime)
            EndIf
            If KeyDown(24) <> 0
                g_bboxsz = (0.1 * g_fdeltatime) + g_bboxsz
            EndIf
            If KeyDown(22) <> 0
                g_bboxsz = g_bboxsz - (0.1 * g_fdeltatime)
            EndIf
        Else
            If KeyDown(38) <> 0
                g_bboxx = (0.1 * g_fdeltatime) + g_bboxx
            EndIf
            If KeyDown(36) <> 0
                g_bboxx = g_bboxx - (0.1 * g_fdeltatime)
            EndIf
            If KeyDown(23) <> 0
                g_bboxy = (0.1 * g_fdeltatime) + g_bboxy
            EndIf
            If KeyDown(37) <> 0
                g_bboxy = g_bboxy - (0.1 * g_fdeltatime)
            EndIf
            If KeyDown(24) <> 0
                g_bboxz = (0.1 * g_fdeltatime) + g_bboxz
            EndIf
            If KeyDown(22) <> 0
                g_bboxz = g_bboxz - (0.1 * g_fdeltatime)
            EndIf
        EndIf
        FitMesh(g_bboxent, g_bboxx, g_bboxy, g_bboxz, g_bboxsx, g_bboxsy, g_bboxsz, 0)
        EntityBox(GetParent(g_bboxent), g_bboxx, g_bboxy, g_bboxz, g_bboxsx, g_bboxsy, g_bboxsz)
    EndIf
    Return
End Function

; === _fdisplaybbox @ 0x01eed0 (864 B) ===
Function displaybbox()
    Local bbox_str$
    If g_bboxent <> 0
        bbox_str = (((((((((("BBOX: " + Str(g_bboxx)) + ", ") + Str(g_bboxy)) + ", ") + Str(g_bboxz)) + ", ") + Str(g_bboxsx)) + ", ") + Str(g_bboxsy)) + ", ") + Str(g_bboxsz)
        Text(0, 120, bbox_str, 0, 0)
        If KeyHit(10) <> 0
            DebugLog(bbox_str)
        EndIf
    EndIf
    Return
End Function

; === _faddmapsound @ 0x01f230 (752 B) ===
Function addmapsound.mapsound*(filename$, is_3d)
    Local msnd.mapsound*
    Local ref_count
    filename = Lower(filename)
    msnd = getmapsoundbyfname(filename)
    If msnd = Null
        msnd = New mapsound
        msnd\filename = filename
        msnd\sound_handle = loadgsound(("sfx\" + filename), is_3d, 1)
        msnd\is_3d = is_3d
        If Instr(filename, "loop", 1) <> 0
            loopgsound(msnd\sound_handle)
        EndIf
        msnd\ref_count = 1
        Return msnd
    EndIf
    msnd\ref_count = ref_count + 1
    Return msnd
End Function

; === _fplaymapsound @ 0x01f520 (272 B) ===
Function playmapsound(msnd.mapsound*, entity, volume#)
    If msnd <> Null
        If ((entity <> 0) And msnd\is_3d) <> 0
            Return playgsound(msnd\sound_handle, entity, 0.0, volume, 0.0, 0)
        EndIf
        Return playgsound(msnd\sound_handle, 0, 0.0, volume, 0.0, 0)
    EndIf
    Return 0
End Function

; === _fgetmapsoundbyfname @ 0x01f630 (368 B) ===
Function getmapsoundbyfname.mapsound*(filename$)
    Local msnd.mapsound*
    filename = Lower(filename)
    For msnd = Each mapsound
        If msnd\filename = filename
            Return msnd
        EndIf
    Next
    Return Null
End Function

; === _fclearmapssounds @ 0x01f7a0 (176 B) ===
Function clearmapssounds()
    Local msnd.mapsound*
    For msnd = Each mapsound
        freegsound(msnd\sound_handle)
        Delete msnd
    Next
    Return 0
End Function
