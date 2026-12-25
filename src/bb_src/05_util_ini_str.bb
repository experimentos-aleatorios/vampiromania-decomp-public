; Auto-lifted from vog.exe RT_RCDATA/1111 — module 05_util_ini_str (functions 55..79)

; === _fglruntimeerror @ 0x0061c0 (144 B) ===
Function glruntimeerror(message$)
    Graphics(640, 480, 16, 2)
    RuntimeError(message)
    Return 0
End Function

; === _fcopyxform @ 0x006250 (432 B) ===
Function copyxform(src_entity, dst_entity, tween)
    If tween = 0
        HideEntity(dst_entity)
    EndIf
    RotateEntity(dst_entity, EntityPitch(src_entity, 0), EntityYaw(src_entity, 0), EntityRoll(src_entity, 0), 0)
    PositionEntity(dst_entity, EntityX(src_entity, 0), EntityY(src_entity, 0), EntityZ(src_entity, 0), 0)
    If tween = 0
        ShowEntity(dst_entity)
    EndIf
    Return
End Function

; === _fcurvevalue @ 0x006400 (96 B) ===
Function curvevalue#(cur_val#, dest_val#, smooth)
    cur_val = ((dest_val - cur_val) / Float(smooth)) + cur_val
    Return cur_val
End Function

; === _fwrapvalue @ 0x006460 (144 B) ===
Function wrapvalue#(value#, min_val, max_val)
    Local wraps#
    wraps = Floor((value / Float((max_val - min_val))))
    Return (value - (wraps * Float((max_val - min_val)))) + Float(min_val)
End Function

; === _fdampvalue @ 0x0064f0 (144 B) ===
Function dampvalue#(value#, damping#, dt#)
    Local result#
    result = value - ((damping * value) * dt)
    If result < 0.0
        result = 0.0
    EndIf
    Return result
End Function

; === _floadskybox @ 0x006580 (2976 B) ===
Function loadskybox(base_path$, ext$, scale#, offset_y#)
    Local v_max#
    Local mesh
    Local brush
    Local surf
    v_max = 1.0
    mesh = CreateMesh(0)
    brush = LoadBrush(((base_path + "_FR") + ext), 49, 1.0, 1.0)
    surf = CreateSurface(mesh, brush)
    AddVertex(surf, -1.0, 1.0, -1.0, 0.0, 0.0, 1.0)
    AddVertex(surf, 1.0, 1.0, -1.0, 1.0, 0.0, 1.0)
    AddVertex(surf, 1.0, -1.0, -1.0, 1.0, v_max, 1.0)
    AddVertex(surf, -1.0, -1.0, -1.0, 0.0, v_max, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    FreeBrush(brush)
    brush = LoadBrush(((base_path + "_LF") + ext), 49, 1.0, 1.0)
    surf = CreateSurface(mesh, brush)
    AddVertex(surf, 1.0, 1.0, -1.0, 0.0, 0.0, 1.0)
    AddVertex(surf, 1.0, 1.0, 1.0, 1.0, 0.0, 1.0)
    AddVertex(surf, 1.0, -1.0, 1.0, 1.0, v_max, 1.0)
    AddVertex(surf, 1.0, -1.0, -1.0, 0.0, v_max, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    FreeBrush(brush)
    brush = LoadBrush(((base_path + "_BK") + ext), 49, 1.0, 1.0)
    surf = CreateSurface(mesh, brush)
    AddVertex(surf, 1.0, 1.0, 1.0, 0.0, 0.0, 1.0)
    AddVertex(surf, -1.0, 1.0, 1.0, 1.0, 0.0, 1.0)
    AddVertex(surf, -1.0, -1.0, 1.0, 1.0, v_max, 1.0)
    AddVertex(surf, 1.0, -1.0, 1.0, 0.0, v_max, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    FreeBrush(brush)
    brush = LoadBrush(((base_path + "_RT") + ext), 49, 1.0, 1.0)
    surf = CreateSurface(mesh, brush)
    AddVertex(surf, -1.0, 1.0, 1.0, 0.0, 0.0, 1.0)
    AddVertex(surf, -1.0, 1.0, -1.0, 1.0, 0.0, 1.0)
    AddVertex(surf, -1.0, -1.0, -1.0, 1.0, v_max, 1.0)
    AddVertex(surf, -1.0, -1.0, 1.0, 0.0, v_max, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    FreeBrush(brush)
    brush = LoadBrush(((base_path + "_UP") + ext), 49, 1.0, 1.0)
    surf = CreateSurface(mesh, brush)
    AddVertex(surf, -1.0, 1.0, 1.0, 0.0, 1.0, 1.0)
    AddVertex(surf, 1.0, 1.0, 1.0, 0.0, 0.0, 1.0)
    AddVertex(surf, 1.0, 1.0, -1.0, 1.0, 0.0, 1.0)
    AddVertex(surf, -1.0, 1.0, -1.0, 1.0, 1.0, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    FreeBrush(brush)
    ScaleMesh(mesh, scale, scale, scale)
    PositionMesh(mesh, 0.0, offset_y, 0.0)
    FlipMesh(mesh)
    EntityFX(mesh, 9)
    EntityOrder(mesh, 10)
    Return mesh
End Function

; === _fcreateface @ 0x007120 (528 B) ===
Function createface(parent, double_sided)
    Local mesh
    Local surf
    mesh = CreateMesh(parent)
    surf = CreateSurface(mesh, 0)
    AddVertex(surf, -1.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    AddVertex(surf, 1.0, 1.0, 0.0, 1.0, 0.0, 1.0)
    AddVertex(surf, 1.0, -1.0, 0.0, 1.0, 1.0, 1.0)
    AddVertex(surf, -1.0, -1.0, 0.0, 0.0, 1.0, 1.0)
    AddTriangle(surf, 0, 1, 2)
    AddTriangle(surf, 0, 2, 3)
    If double_sided <> 0
        AddTriangle(surf, 2, 1, 0)
        AddTriangle(surf, 3, 2, 0)
    EndIf
    Return mesh
End Function

; === _fgetseqfilename @ 0x007330 (496 B) ===
Function getseqfilename$(prefix$, ext$)
    Local seq_num
    Local filename$
    Repeat
        seq_num = seq_num + 1
        filename = ((prefix + String("0", (3 - Len(Str(seq_num))))) + Str(seq_num)) + ext
    Until FileType(filename) = 0
    Return filename
End Function

; === _freadinivalue @ 0x007520 (1904 B) ===
Function readinivalue$(filename$, section$, key$, default_val$)
    Local ini_path$
    Local contents$
    Local upper_contents$
    Local result$
    Local sec_pos
    Local key_pos
    Local eq_pos
    Local eol_pos
    section = ("[" + Upper(Trim(section))) + "]"
    key = Upper(Trim(key))
    ini_path = filename
    If Instr(Upper(ini_path), ".INI", 1) = 0
        ini_path = ini_path + ".ini"
    EndIf
    contents = ini_filetostring(ini_path)
    upper_contents = Upper(contents)
    result = ""
    sec_pos = Instr(upper_contents, section, 1)
    If sec_pos <> 0
        key_pos = Instr(upper_contents, key, ((Len(section) + sec_pos) + 1))
        If key_pos <> 0
            eq_pos = Instr(upper_contents, "=", (key_pos + 1))
            If eq_pos <> 0
                eol_pos = Instr(upper_contents, Chr(0), (eq_pos + 1))
                If eol_pos <> 0
                    result = Trim(Mid(contents, (eq_pos + 1), ((eol_pos - eq_pos) - 1)))
                EndIf
            EndIf
        EndIf
    EndIf
    If result <> ""
        Return result
    EndIf
    Return default_val
End Function

; === _fwriteinivalue @ 0x007c90 (3264 B) ===
Function writeinivalue(filename$, section$, key$, value$)
    Local upper_section$
    Local ini_path$
    Local contents$
    Local key_written
    Local sec_found
    Local cur_section$
    Local file_handle
    Local line_start
    Local line_end
    Local cur_line$
    Local eq_pos
    section = ("[" + Trim(section)) + "]"
    upper_section = Upper(section)
    key = Trim(key)
    value = Trim(value)
    ini_path = filename
    If Instr(Upper(ini_path), ".INI", 1) = 0
        ini_path = ini_path + ".ini"
    EndIf
    contents = ini_filetostring(ini_path)
    key_written = 0
    sec_found = 0
    cur_section = ""
    file_handle = WriteFile(ini_path)
    If file_handle = 0
        Return 0
    EndIf
    line_start = 1
    line_end = Instr(contents, Chr(0), 1)
    While line_end <> 0
        cur_line = Trim(Mid(contents, line_start, (line_end - line_start)))
        If cur_line <> ""
            If ((Left(cur_line, 1) = "[") And (Right(cur_line, 1) = "]")) <> 0
                If ((cur_section = upper_section) And (key_written = 0)) <> 0
                    key_written = ini_createkey(file_handle, key, value)
                EndIf
                cur_section = Upper(ini_createsection(file_handle, cur_line))
                If cur_section = upper_section
                    sec_found = 1
                EndIf
            Else
                eq_pos = Instr(cur_line, "=", 1)
                If eq_pos <> 0
                    If ((cur_section = upper_section) And (Upper(Trim(Left(cur_line, (eq_pos - 1)))) = Upper(key))) <> 0
                        If value <> ""
                            ini_createkey(file_handle, key, value)
                        EndIf
                        key_written = 1
                    Else
                        WriteLine(file_handle, cur_line)
                    EndIf
                EndIf
            EndIf
        EndIf
        line_start = line_end + 1
        line_end = Instr(contents, Chr(0), line_start)
    Wend
    If key_written = 0
        If sec_found = 0
            __bbStrRelease(ini_createsection(file_handle, section))
        EndIf
        ini_createkey(file_handle, key, value)
    EndIf
    CloseFile(file_handle)
    Return 1
End Function

; === _fini_filetostring @ 0x008950 (480 B) ===
Function ini_filetostring$(filename$)
    Local contents$
    Local file_handle
    contents = ""
    file_handle = ReadFile(filename)
    If file_handle <> 0
        While Eof(file_handle) = 0
            contents = (contents + ReadLine(file_handle)) + Chr(0)
        Wend
        CloseFile(file_handle)
    EndIf
    Return contents
End Function

; === _fini_createsection @ 0x008b30 (272 B) ===
Function ini_createsection$(file_handle, section$)
    If FilePos(file_handle) <> 0
        WriteLine(file_handle, "")
    EndIf
    WriteLine(file_handle, section)
    Return section
End Function

; === _fini_createkey @ 0x008c40 (272 B) ===
Function ini_createkey(file_handle, key$, value$)
    WriteLine(file_handle, (key + "=") + value)
    Return 1
End Function

; === _fbbgetdir @ 0x008d50 (448 B) ===
Function bbgetdir$(filepath$)
    Local pos
    Local ch$
    For pos = Len(filepath) To 1 Step -1
        ch = Mid(filepath, pos, 1)
        If ch = "\"
            Return Left(filepath, pos)
        EndIf
    Next
    Return ""
End Function

; === _fbbgetfile @ 0x008f10 (496 B) ===
Function bbgetfile$(filepath$)
    Local pos
    Local ch$
    For pos = Len(filepath) To 1 Step -1
        ch = Mid(filepath, pos, 1)
        If ch = "\"
            Return Right(filepath, (Len(filepath) - pos))
        EndIf
    Next
    Return filepath
End Function

; === _ffloatstring @ 0x009100 (624 B) ===
Function floatstring$(value#, decimals)
    Local digits$
    Local digits_len
    digits = Str(Int(((10.0 ^ Float(decimals)) * value)))
    digits_len = Len(digits)
    If digits_len <= decimals
        digits = Right("000000", ((decimals + 1) - digits_len)) + digits
    EndIf
    Return (Left(digits, (Len(digits) - decimals)) + ".") + Right(digits, decimals)
End Function

; === _fformat @ 0x009370 (1104 B) ===
Function format$(value#, int_width, decimals)
    Local abs_val#
    Local frac_part
    Local frac_str$
    Local int_part
    Local sign_str$
    Local int_str$
    abs_val = value * Sgn(value)
    If decimals > 0
        frac_part = Int(((abs_val - Floor(abs_val)) * (10.0 ^ Float(decimals))))
        frac_str = "." + Right(("000000" + Str(frac_part)), decimals)
    EndIf
    If frac_part > 0
        int_part = Int(Floor(abs_val))
    Else
        int_part = Int((abs_val + 1e-06))
    EndIf
    If value < 0.0
        sign_str = "-"
    EndIf
    int_str = sign_str + Str(int_part)
    If Len(int_str) > int_width
        int_str = String("*", int_width)
        If decimals > 0
            frac_str = "." + String("*", decimals)
        EndIf
    EndIf
    Return RSet(int_str, int_width) + frac_str
End Function

; === _fval @ 0x0097c0 (1936 B) ===
Function val#(input_str$)
    Local result#
    Local frac_div
    Local sign
    Local start_pos
    Local pos
    Local ch_code
    Local base
    Local base_ch$
    Local sel_code
    sign = 1
    base = 10
    start_pos = Instr(input_str, "-", 1)
    If start_pos <> 0
        sign = -1
    EndIf
    pos = Instr(input_str, "&", (start_pos + 1))
    If pos <> 0
        base_ch = Mid(input_str, (start_pos + 1), 1)
        Select base_ch
            Case "B", "b"
                base = 2
                start_pos = pos + 1
            Case "O", "o"
                base = 8
                start_pos = pos + 1
            Case "H", "h"
                base = 16
                start_pos = pos + 1
            Default
                base = 10
        End Select
    EndIf
    frac_div = 0
    For pos = start_pos + 1 To Len(input_str)
        ch_code = Asc(Mid(input_str, pos, 1))
        sel_code = ch_code
        Select sel_code
            Case 44
            Case 45
                sign = -sign
            Case 46
                frac_div = 1
            Case 48, 49, 50, 51, 52, 53, 54, 55, 56, 57
                result = ((result * Float(base)) + Float(ch_code)) - 48.0
                If frac_div <> 0
                    frac_div = frac_div * base
                EndIf
            Case 65, 66, 67, 68, 69, 60
                If base = 16
                    result = ((result * Float(base)) + Float(ch_code)) - 55.0
                    If frac_div <> 0
                        frac_div = frac_div * base
                    EndIf
                Else
                    Goto L_7393
                EndIf
            Case 97, 98, 99, 100, 101, 102
                If base = 16
                    result = ((result * Float(base)) + Float(ch_code)) - 87.0
                    If frac_div <> 0
                        frac_div = frac_div * base
                    EndIf
                Else
                    Goto L_7393
                EndIf
            Default
                Goto L_7393
        End Select
    Next
.L_7393
    If frac_div <> 0
        result = result / Float(frac_div)
    EndIf
    Return result * Float(sign)
End Function

; === _fnew_trim @ 0x009f50 (960 B) ===
Function new_trim$(input_str$)
    Local start_pos
    Local ch$
    Local end_pos
    If input_str = " "
        input_str = ""
    EndIf
    If Len(input_str) > 0
        Repeat
            start_pos = start_pos + 1
            ch = Mid(input_str, start_pos, 1)
        Until ((ch <> " ") Or (start_pos = Len(input_str))) <> 0
        end_pos = Len(input_str) + 1
        Repeat
            end_pos = end_pos - 1
            ch = Mid(input_str, end_pos, 1)
        Until ((ch <> " ") Or (end_pos = 1)) <> 0
        Return Mid(input_str, start_pos, (end_pos - (start_pos - 1)))
    EndIf
    Return ""
End Function

; === _fparsestring @ 0x00a310 (688 B) ===
Function parsestring(input_str$, delim$)
    Local delim_pos
    gnumparsed = 0
    ; __bbUndimArray(gparsedstr)
    ; Dim gparsedstr(20)
    ; __bbDimArray(gparsedstr)
    While Len(input_str) > 0
        delim_pos = Instr(input_str, delim, 1)
        If delim_pos = 0
            delim_pos = Len(input_str) + 1
        EndIf
        gparsedstr(gnumparsed) = Mid(input_str, 1, (delim_pos - 1))
        gparsedstr(gnumparsed) = new_trim(gparsedstr(gnumparsed))
        input_str = Mid(input_str, (delim_pos + 1), -1)
        gnumparsed = gnumparsed + 1
    Wend
    Return 0
End Function

; === _fgetparsedstringcount @ 0x00a5c0 (48 B) ===
Function getparsedstringcount()
    Return gnumparsed
End Function

; === _fgetparsedstring @ 0x00a5f0 (80 B) ===
Function getparsedstring$(idx)
    Return gparsedstr(idx)
End Function

; === _fgetrelativepath @ 0x00a640 (1440 B) ===
Function getrelativepath$(base_path$, target_path$)
    Local match_pos
    Local slash_pos
    Local up_count
    Local i
    Local rel_path$
    slash_pos = Int(instrrev(base_path, "\"))
    If slash_pos > 0
        base_path = Left(base_path, (slash_pos - 1))
    EndIf
    match_pos = Instr(target_path, base_path, 1)
    While Len(base_path) > 0
        If match_pos > 0
            For i = 1 To up_count
                rel_path = rel_path + "..\"
            Next
            rel_path = rel_path + Mid(target_path, ((Len(base_path) + match_pos) + 1), -1)
            Exit
        EndIf
        If Right(base_path, 1) = ":"
            rel_path = target_path
            Exit
        EndIf
        slash_pos = Int(instrrev(base_path, "\"))
        If slash_pos = 0
            If Right(base_path, 1) <> ":"
                Exit
            EndIf
        EndIf
        up_count = up_count + 1
        base_path = Left(base_path, (slash_pos - 1))
        match_pos = Instr(target_path, base_path, 1)
    Wend
    Return rel_path
End Function

; === _finstrrev @ 0x00abe0 (976 B) ===
Function instrrev$(haystack$, needle$)
    Local remaining$
    Local prefix$
    remaining = haystack
    prefix = ""
    While Instr(haystack, needle, 1) > 0
        If Instr(haystack, needle, 1) > 0
            prefix = prefix + Left(remaining, Instr(haystack, needle, 1))
            haystack = Mid(haystack, (Instr(haystack, needle, 1) + 1), -1)
            remaining = haystack
        EndIf
    Wend
    Return Str(Len(prefix))
End Function

; === _fsformat @ 0x00afb0 (1152 B) ===
Function sformat$(fmt$, arg1$, arg2$, arg3$, arg4$, arg5$, arg6$)
    Local result$
    result = Replace(fmt, "%1", arg1)
    result = Replace(result, "%2", arg2)
    result = Replace(result, "%3", arg3)
    result = Replace(result, "%4", arg4)
    result = Replace(result, "%5", arg5)
    result = Replace(result, "%6", arg6)
    Return result
End Function
