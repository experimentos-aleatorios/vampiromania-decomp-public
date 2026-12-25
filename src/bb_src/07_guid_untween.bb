; Auto-lifted from vog.exe RT_RCDATA/1111 — module 07_guid_untween (functions 120..137)

; === _fmakeguid8 @ 0x012780 (304 B) ===
Function makeguid8()
    Local wrapped
    Local candidate_id
    Local cur_guid.guid8*
    Repeat
        curguid8 = curguid8 + 1
        If curguid8 > 255
            If wrapped = 1
                curguid8 = 0
                Return 0
            EndIf
            curguid8 = 1
            wrapped = 1
        EndIf
        candidate_id = curguid8
        For cur_guid = Each guid8
            If cur_guid\id = candidate_id
                candidate_id = 0
                Exit
            EndIf
        Next
        If candidate_id <> 0
            Exit
        EndIf
    Forever
    Return candidate_id
End Function

; === _freleaseguid8 @ 0x0128b0 (192 B) ===
Function releaseguid8(guid_id)
    Local cur_guid.guid8*
    For cur_guid = Each guid8
        If cur_guid\id = guid_id
            Delete cur_guid
            Exit
        EndIf
    Next
    Return
End Function

; === _fpositionentityut @ 0x012970 (256 B) ===
Function positionentityut(entity, x#, y#, z#, is_global, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 1
    ut_cmd\entity = entity
    ut_cmd\delay_frames = delay_frames
    ut_cmd\param_1 = x
    ut_cmd\param_2 = y
    ut_cmd\param_3 = z
    ut_cmd\is_global = is_global
    Return 0
End Function

; === _ftranslateentityut @ 0x012a70 (256 B) ===
Function translateentityut(entity, dx#, dy#, dz#, is_global, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 2
    ut_cmd\entity = entity
    ut_cmd\delay_frames = delay_frames
    ut_cmd\param_1 = dx
    ut_cmd\param_2 = dy
    ut_cmd\param_3 = dz
    ut_cmd\is_global = is_global
    Return
End Function

; === _frotateentityut @ 0x012b70 (256 B) ===
Function rotateentityut(entity, pitch#, yaw#, roll#, is_global, delay_frames)
    Local ut_cmd.untweenparams*
    Local cmd_rotate
    ut_cmd = New untweenparams
    ut_cmd\command = cmd_rotate
    ut_cmd\entity = entity
    ut_cmd\delay_frames = delay_frames
    ut_cmd\param_1 = pitch
    ut_cmd\param_2 = yaw
    ut_cmd\param_3 = roll
    ut_cmd\is_global = is_global
    Return 0
End Function

; === _fscaleentityut @ 0x012c70 (256 B) ===
Function scaleentityut(entity, sx#, sy#, sz#, is_global, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 4
    ut_cmd\entity = entity
    ut_cmd\delay_frames = delay_frames
    ut_cmd\param_1 = sx
    ut_cmd\param_2 = sy
    ut_cmd\param_3 = sz
    ut_cmd\is_global = is_global
    Return
End Function

; === _fentityalphaut @ 0x012d70 (208 B) ===
Function entityalphaut(entity, alpha#, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 5
    ut_cmd\delay_frames = delay_frames
    ut_cmd\entity = entity
    ut_cmd\param_1 = alpha
    Return 0
End Function

; === _fshowentityut @ 0x012e40 (192 B) ===
Function showentityut(entity, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 6
    ut_cmd\delay_frames = delay_frames
    ut_cmd\entity = entity
    Return
End Function

; === _fhideentityut @ 0x012f00 (192 B) ===
Function hideentityut(entity, delay_frames)
    Local ut_cmd.untweenparams*
    ut_cmd = New untweenparams
    ut_cmd\command = 7
    ut_cmd\delay_frames = delay_frames
    ut_cmd\entity = entity
    Return 0
End Function

; === _fprocessuntweened @ 0x012fc0 (896 B) ===
Function processuntweened()
    Local ut_cmd.untweenparams*
    Local cmd_sel
    Local cmd_rotate
    For ut_cmd = Each untweenparams
        ut_cmd\delay_frames = ut_cmd\delay_frames - 1
        If ut_cmd\delay_frames = 0
            cmd_sel = ut_cmd\command
            Select cmd_sel
                Case 1
                    PositionEntity(ut_cmd\entity, ut_cmd\param_1, ut_cmd\param_2, ut_cmd\param_3, ut_cmd\is_global)
                Case 2
                    TranslateEntity(ut_cmd\entity, ut_cmd\param_1, ut_cmd\param_2, ut_cmd\param_3, ut_cmd\is_global)
                Case cmd_rotate
                    RotateEntity(ut_cmd\entity, ut_cmd\param_1, ut_cmd\param_2, ut_cmd\param_3, ut_cmd\is_global)
                Case 4
                    RotateEntity(ut_cmd\entity, ut_cmd\param_1, ut_cmd\param_2, ut_cmd\param_3, ut_cmd\is_global)
                Case 5
                    EntityAlpha(ut_cmd\entity, ut_cmd\param_1)
                Case 6
                    ShowEntity(ut_cmd\entity)
                Case 7
                    HideEntity(ut_cmd\entity)
            End Select
            Delete ut_cmd
        EndIf
    Next
    Return 0
End Function

; === _fisentuntween @ 0x013340 (192 B) ===
Function isentuntween(entity)
    Local ut_cmd.untweenparams*
    For ut_cmd = Each untweenparams
        If ut_cmd\entity = entity
            Return 1
        EndIf
    Next
    Return 0
End Function

; === _fremoveentuntween @ 0x013400 (192 B) ===
Function removeentuntween(entity)
    Local ut_cmd.untweenparams*
    For ut_cmd = Each untweenparams
        If ut_cmd\entity = entity
            Delete ut_cmd
        EndIf
    Next
    Return
End Function

; === _fclearuntweened @ 0x0134c0 (160 B) ===
Function clearuntweened()
    Local ut_cmd.untweenparams*
    For ut_cmd = Each untweenparams
        Delete ut_cmd
    Next
    Return
End Function

; === _fchildname @ 0x013560 (432 B) ===
Function childname(entity, prefix$, node_idx)
    Local child_count
    Local child_idx
    prefix = prefix + Str(node_idx)
    NameEntity(entity, prefix)
    child_count = CountChildren(entity)
    For child_idx = 1 To child_count
        childname(GetChild(entity, child_idx), (prefix + "\"), child_idx)
    Next
    Return 0
End Function

; === _fchildorder @ 0x013710 (176 B) ===
Function childorder(entity, order)
    Local child_count
    Local child_idx
    EntityOrder(entity, order)
    child_count = CountChildren(entity)
    For child_idx = 1 To child_count
        childorder(GetChild(entity, child_idx), order)
    Next
    Return 0
End Function

; === _fchildpickmode @ 0x0137c0 (192 B) ===
Function childpickmode(entity, pick_mode)
    Local child_count
    Local child_idx
    EntityPickMode(entity, pick_mode, 1)
    child_count = CountChildren(entity)
    For child_idx = 1 To child_count
        childpickmode(GetChild(entity, child_idx), pick_mode)
    Next
    Return 0
End Function

; === _fchildfx @ 0x013880 (176 B) ===
Function childfx(entity, fx)
    Local child_count
    Local child_idx
    EntityFX(entity, fx)
    child_count = CountChildren(entity)
    For child_idx = 1 To child_count
        childfx(GetChild(entity, child_idx), fx)
    Next
    Return 0
End Function

; === _fchildalpha @ 0x013930 (176 B) ===
Function childalpha(entity, alpha#)
    Local child_count
    Local child_idx
    EntityAlpha(entity, alpha)
    child_count = CountChildren(entity)
    For child_idx = 1 To child_count
        childalpha(GetChild(entity, child_idx), alpha)
    Next
    Return 0
End Function
